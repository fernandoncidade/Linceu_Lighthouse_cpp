// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include <QByteArray>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSignalSpy>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include <QtTest>

#include <atomic>
#include <memory>
#include <thread>
#include <vector>

#include "common/test_helpers.h"
#include "source/security/quar_01_quarentena.h"
#include "source/security/secore_01_postgres_utils.h"
#include "source/security/secore_02_SecurityManager.h"
#include "source/security/secore_03_evento_campos.h"
#include "source/security/secore_05_SecurityDbWriter.h"
#include "source/services/GerenciamentoBaseEvento/gbank_02_criar_banco_de_dados.h"
#include "source/services/GerenciamentoBaseEvento/gbank_20_db_writer.h"

namespace {

// Garante encerramento deterministico de writers/conexoes SQLite antes que QTemporaryDir remova os arquivos
struct ScopedDbCleanup final {
    ~ScopedDbCleanup() {
        source::security::SecurityDbWriter::instance().wait_until_idle(3000);
        source::security::SecurityDbWriter::instance().stop();
        source::security::pg::close_all_local_cache_connections();
    }
};

}  // namespace

class TestPersistenceConcurrency : public QObject {
    Q_OBJECT

private slots:
    void test_sqlite_wal_runtime_isolation();
    void test_quarantine_end_to_end_dpapi_restore_and_tamper_rejection();
    void test_sql_injection_and_unicode_adversarial_resilience();
    void test_clear_security_database_expected();
    void test_database_writer_multithread_stress_and_suspend_resume();
    void test_security_db_writer_concurrent_alerts();
};

void TestPersistenceConcurrency::test_sqlite_wal_runtime_isolation() {
    linceu::test::ScopedLocalAppData sandbox;
    ScopedDbCleanup db_cleanup;
    QVERIFY(sandbox.is_valid());

    source::security::pg::prepare_runtime();
    QVERIFY(source::security::pg::is_driver_available());
    QCOMPARE(source::security::pg::effective_backend_name(), QStringLiteral("sqlite"));
    QVERIFY(QDir::cleanPath(source::security::pg::local_cache_path())
                .startsWith(QDir::cleanPath(sandbox.linceu_app_data_dir()), Qt::CaseInsensitive));

    {
        QSqlDatabase db = source::security::pg::open_database(QStringLiteral("test_wal_check"));
        QVERIFY(db.isValid());
        QVERIFY(db.isOpen());

        QSqlQuery pragma_q(db);
        QVERIFY(pragma_q.exec(QStringLiteral("PRAGMA journal_mode")));
        QVERIFY(pragma_q.next());
        QCOMPARE(pragma_q.value(0).toString().toLower(), QStringLiteral("wal"));
        db.close();
    }
}

void TestPersistenceConcurrency::test_quarantine_end_to_end_dpapi_restore_and_tamper_rejection() {
    linceu::test::ScopedLocalAppData sandbox;
    ScopedDbCleanup db_cleanup;
    QVERIFY(sandbox.is_valid());

    const QString startup_dir = sandbox.make_subdir(QStringLiteral("monitored/Startup"));
    const QByteArray script_bytes("Write-Output 'Linceu quarantine test payload #1'\r\n# Padding 1234567890\r\n");
    const QString script_path = sandbox.write_file(QStringLiteral("monitored/Startup/dropper.ps1"), script_bytes);
    const QString expected_sha = QString::fromLatin1(
        QCryptographicHash::hash(script_bytes, QCryptographicHash::Sha256).toHex());

    qint64 quarantine_id = -1;
    QString quarantine_ref;

    auto iface = std::make_unique<QObject>();
    source::security::SecurityManager sec(iface.get());
    sec.configure_primary_directory(startup_dir);
    QSignalSpy alert_spy(&sec, &source::security::SecurityManager::runtime_alert_detected);

    QVariantMap evt;
    evt.insert(QStringLiteral("nome"), QStringLiteral("dropper.ps1"));
    evt.insert(QStringLiteral("dir_atual"), script_path);
    evt.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Adicionado"));
    evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 22:30:00.000"));
    const QVariantMap enriched = sec.enrich_event(evt);

    QCOMPARE(enriched.value(QStringLiteral("sha256_atual")).toString(), expected_sha);
    QCOMPARE(enriched.value(QStringLiteral("risk_level")).toString(), QStringLiteral("critical"));
    QCOMPARE(enriched.value(QStringLiteral("quarantine_status")).toString(), QStringLiteral("queued"));
    QVERIFY(alert_spy.count() >= 1);

    QVERIFY(source::security::SecurityDbWriter::instance().wait_until_idle(5000));

    const QVariantList q_items = sec.list_quarantine_items(50);
    QVERIFY(!q_items.isEmpty());
    const QVariantMap item = q_items.first().toMap();
    quarantine_id = item.value(QStringLiteral("id")).toLongLong();
    quarantine_ref = item.value(QStringLiteral("quarantine_path")).toString();
    QVERIFY(quarantine_id > 0);
    QCOMPARE(item.value(QStringLiteral("sha256")).toString(), expected_sha);
    QCOMPARE(item.value(QStringLiteral("status")).toString(), QStringLiteral("captured"));

    // Verifica que o blob salvo no SQLite esta protegido por Windows DPAPI ("LNQDPAPI1")
    {
        QSqlDatabase db = source::security::pg::open_database(QStringLiteral("inspect_q_blob"));
        QVERIFY(db.isValid() && db.isOpen());
        QSqlQuery blob_q(db);
        blob_q.prepare(QStringLiteral(
            "SELECT blob_content FROM security_quarantine_blobs WHERE quarantine_path = ?"));
        blob_q.addBindValue(quarantine_ref);
        QVERIFY(blob_q.exec());
        QVERIFY(blob_q.next());
        const QByteArray stored = blob_q.value(0).toByteArray();
        QVERIFY(source::security::is_quarantine_blob_protected(stored));
        QVERIFY(!stored.contains("Linceu quarantine test payload"));
    }

    // Restaura quarentena integra e compara byte a byte
    const QString restored_path = QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("restored/dropper.ps1"));
    const auto restore_ok = sec.restore_quarantine_item_expected(quarantine_id, restored_path);
    QVERIFY2(restore_ok.has_value(), qPrintable(restore_ok.error_or(QString())));
    {
        QFile restored_file(restored_path);
        QVERIFY(restored_file.open(QIODevice::ReadOnly));
        QCOMPARE(restored_file.readAll(), script_bytes);
        restored_file.close();
    }

    // Adulteracao direta no banco deve falhar na restauracao (DPAPI ou SHA-256)
    {
        QSqlDatabase db = source::security::pg::open_database(QStringLiteral("tamper_q_blob"));
        QSqlQuery upd(db);
        upd.prepare(QStringLiteral("UPDATE security_quarantine_blobs SET blob_content = ? WHERE quarantine_path = ?"));
        upd.addBindValue(QByteArray("TAMPERED_LEGACY_CONTENT"));
        upd.addBindValue(quarantine_ref);
        QVERIFY(upd.exec());
    }
    const QString tampered_dest = QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("restored/tampered.ps1"));
    const auto tamper_res = sec.restore_quarantine_item_expected(quarantine_id, tampered_dest);
    QVERIFY(!tamper_res.has_value());
    QVERIFY(!QFileInfo::exists(tampered_dest));
}

void TestPersistenceConcurrency::test_sql_injection_and_unicode_adversarial_resilience() {
    linceu::test::ScopedLocalAppData sandbox;
    ScopedDbCleanup db_cleanup;
    QVERIFY(sandbox.is_valid());

    const QString evil_name = QStringLiteral("a'; DROP TABLE security_alerts; -- \u00E7\u00E3\u00F5.ps1");
    const QString evil_dir = sandbox.make_subdir(QStringLiteral("sqli_dir/sub'quote/Startup"));
    const QString evil_file = sandbox.write_file(
        QStringLiteral("sqli_dir/sub'quote/Startup/a'; DROP TABLE security_alerts; -- \u00E7\u00E3\u00F5.ps1"),
        QByteArray("Write-Output 'adversarial path sqlite binding test'"));

    auto iface = std::make_unique<QObject>();
    source::security::SecurityManager sec(iface.get());
    sec.configure_primary_directory(evil_dir);
    QVERIFY(sec.set_profile_name(QStringLiteral("Prof'); DELETE FROM security_profiles; --")));

    QVariantMap evt;
    evt.insert(QStringLiteral("nome"), evil_name);
    evt.insert(QStringLiteral("dir_atual"), evil_file);
    evt.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Adicionado"));
    evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 23:00:00.000"));
    (void)sec.enrich_event(evt);

    QVERIFY(source::security::SecurityDbWriter::instance().wait_until_idle(5000));

    // Tabelas de seguranca continuam integras no SQLite
    {
        QSqlDatabase db = source::security::pg::open_database(QStringLiteral("verify_tables_after_sqli"));
        QSqlQuery q(db);
        QVERIFY(q.exec(QStringLiteral(
            "SELECT COUNT(*) FROM sqlite_master WHERE type='table' AND name IN "
            "('security_alerts','security_profiles','security_baseline')")));
        QVERIFY(q.next());
        QCOMPARE(q.value(0).toInt(), 3);
    }

    const QVariantList alerts = sec.list_alerts(50);
    QVERIFY(!alerts.isEmpty());
    QCOMPARE(alerts.first().toMap().value(QStringLiteral("nome")).toString(), evil_name);
}

void TestPersistenceConcurrency::test_clear_security_database_expected() {
    linceu::test::ScopedLocalAppData sandbox;
    ScopedDbCleanup db_cleanup;
    QVERIFY(sandbox.is_valid());

    const QString mon_dir = sandbox.make_subdir(QStringLiteral("clear_test/Startup"));
    const QString fpath = sandbox.write_file(QStringLiteral("clear_test/Startup/exec.ps1"), QByteArray("echo 1"));

    auto iface = std::make_unique<QObject>();
    source::security::SecurityManager sec(iface.get());
    sec.configure_primary_directory(mon_dir);

    QVariantMap evt;
    evt.insert(QStringLiteral("nome"), QStringLiteral("exec.ps1"));
    evt.insert(QStringLiteral("dir_atual"), fpath);
    evt.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Adicionado"));
    evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 01:00:00.000"));
    (void)sec.enrich_event(evt);

    QVERIFY(source::security::SecurityDbWriter::instance().wait_until_idle(5000));
    QVERIFY(!sec.list_baseline_entries(50).isEmpty());
    QVERIFY(!sec.list_alerts(50).isEmpty());
    QVERIFY(!sec.list_quarantine_items(50).isEmpty());

    const auto cleared = sec.clear_security_database_expected();
    QVERIFY2(cleared.has_value(), qPrintable(cleared.error_or(QString())));

    QVERIFY(sec.list_baseline_entries(50).isEmpty());
    QVERIFY(sec.list_alerts(50).isEmpty());
    QVERIFY(sec.list_quarantine_items(50).isEmpty());
    QVERIFY(sec.list_sessions(50).isEmpty());
}

void TestPersistenceConcurrency::test_database_writer_multithread_stress_and_suspend_resume() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString mon_db = QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("stress_monitoramento.db"));
    source::services::GerenciamentoBaseEvento::criar_banco_de_dados_path(mon_db);
    QVERIFY(QFileInfo::exists(mon_db));

    constexpr int kThreads = 8;
    constexpr int kEventsPerThread = 100;
    constexpr int kBurstTotal = kThreads * kEventsPerThread;
    constexpr int kAfterResumeTotal = kBurstTotal + 10;

    {
        source::services::GerenciamentoBaseEvento::DatabaseWriter writer(mon_db, 128, 15);
        writer.start();

        std::vector<std::thread> producers;
        producers.reserve(kThreads);
        for (int t = 0; t < kThreads; ++t) {
            producers.emplace_back([&writer, t]() {
                const QString table = (t % 2 == 0) ? QStringLiteral("adicionado") : QStringLiteral("modificado");
                for (int i = 0; i < kEventsPerThread; ++i) {
                    QVariantMap row;
                    row.insert(QStringLiteral("nome"), QStringLiteral("file_%1_%2.dat").arg(t).arg(i));
                    row.insert(QStringLiteral("dir_atual"), QStringLiteral("C:/Stress/file_%1_%2.dat").arg(t).arg(i));
                    row.insert(QStringLiteral("tipo_operacao"), table);
                    row.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 12:00:00.000"));
                    source::security::core::garantir_campos_evento_monitoramento(row);
                    writer.enqueue_event(table, row);
                }
            });
        }

        for (auto& p : producers) {
            p.join();
        }
        QVERIFY(writer.wait_until_idle(10000));

        // Testa ciclo suspend/resume apos o drain inicial sem descartar eventos dos produtores
        QVERIFY(writer.suspend_processing(5000));
        writer.resume_processing();

        for (int i = 0; i < 10; ++i) {
            QVariantMap row;
            row.insert(QStringLiteral("nome"), QStringLiteral("resumed_%1.dat").arg(i));
            row.insert(QStringLiteral("dir_atual"), QStringLiteral("C:/Stress/resumed_%1.dat").arg(i));
            row.insert(QStringLiteral("tipo_operacao"), QStringLiteral("adicionado"));
            row.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 12:05:00.000"));
            source::security::core::garantir_campos_evento_monitoramento(row);
            writer.enqueue_event(QStringLiteral("adicionado"), row);
        }

        QVERIFY(writer.wait_until_idle(10000));
        writer.stop();
    }

    {
        const QString check_conn = QStringLiteral("verify_stress_db_counts");
        {
            QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), check_conn);
            db.setDatabaseName(mon_db);
            QVERIFY(db.open());
            QSqlQuery q(db);

            QVERIFY(q.exec(QStringLiteral("SELECT COUNT(*) FROM monitoramento")));
            QVERIFY(q.next());
            QCOMPARE(q.value(0).toInt(), kAfterResumeTotal);

            QVERIFY(q.exec(QStringLiteral(
                "SELECT (SELECT COUNT(*) FROM adicionado) + (SELECT COUNT(*) FROM modificado)")));
            QVERIFY(q.next());
            QCOMPARE(q.value(0).toInt(), kAfterResumeTotal);
            db.close();
        }
        QSqlDatabase::removeDatabase(check_conn);
    }
}

void TestPersistenceConcurrency::test_security_db_writer_concurrent_alerts() {
    linceu::test::ScopedLocalAppData sandbox;
    ScopedDbCleanup db_cleanup;
    QVERIFY(sandbox.is_valid());

    source::security::SecurityManager sec(nullptr);
    sec.ensure_schema();

    constexpr int kThreads = 4;
    constexpr int kPerThread = 50;
    std::vector<std::thread> threads;
    threads.reserve(kThreads);
    for (int t = 0; t < kThreads; ++t) {
        threads.emplace_back([t]() {
            auto& w = source::security::SecurityDbWriter::instance();
            for (int i = 0; i < kPerThread; ++i) {
                QVariantMap row;
                row.insert(QStringLiteral("created_at"), QStringLiteral("2026-12-12T12:00:00.000Z"));
                row.insert(QStringLiteral("profile_id"), QStringLiteral("stress_prof"));
                row.insert(QStringLiteral("nome"), QStringLiteral("alert_%1_%2.exe").arg(t).arg(i));
                row.insert(QStringLiteral("caminho"), QStringLiteral("C:/Alert/a_%1_%2.exe").arg(t).arg(i));
                row.insert(QStringLiteral("risk_level"), QStringLiteral("high"));
                row.insert(QStringLiteral("rules"), QStringLiteral("test_rule"));
                row.insert(QStringLiteral("summary"), QStringLiteral("concurrent stress alert"));
                w.enqueue_alert_insert(row);
            }
        });
    }

    for (auto& th : threads) {
        th.join();
    }

    QVERIFY(source::security::SecurityDbWriter::instance().wait_until_idle(10000));
    const QVariantList alerts = sec.list_alerts(kThreads * kPerThread + 10);
    QCOMPARE(alerts.size(), kThreads * kPerThread);
}

QTEST_MAIN(TestPersistenceConcurrency)
#include "test_persistence_concurrency.moc"
