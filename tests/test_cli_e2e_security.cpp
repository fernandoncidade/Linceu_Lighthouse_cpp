// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include <QByteArray>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QProcessEnvironment>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QStringList>
#include <QTimer>
#include <QtTest>

#include "common/test_helpers.h"
#include "test_build_paths.h"

namespace {

struct CliRunResult {
    bool started = false;
    bool finished = false;
    int exit_code = -1;
    QProcess::ExitStatus exit_status = QProcess::CrashExit;
    QByteArray stdout_bytes;
    QByteArray stderr_bytes;
};

CliRunResult run_cli(const QStringList& args, const QString& local_app_data, int timeout_ms = 20000) {
    CliRunResult result;
    const QString cli_exe = QString::fromUtf8(LINCEU_TEST_CLI_EXE);
    if (cli_exe.isEmpty() || !QFileInfo::exists(cli_exe)) {
        return result;
    }

    QProcess proc;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert(QStringLiteral("LOCALAPPDATA"), QDir::toNativeSeparators(local_app_data));
    proc.setProcessEnvironment(env);
    proc.setWorkingDirectory(QFileInfo(cli_exe).absolutePath());
    proc.start(cli_exe, args);
    result.started = proc.waitForStarted(5000);
    if (!result.started) {
        return result;
    }
    result.finished = proc.waitForFinished(timeout_ms);
    result.exit_code = proc.exitCode();
    result.exit_status = proc.exitStatus();
    result.stdout_bytes = proc.readAllStandardOutput();
    result.stderr_bytes = proc.readAllStandardError();
    return result;
}

}  // namespace

class TestCliE2eSecurity : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void test_version_and_help();
    void test_invalid_arguments_and_missing_paths();
    void test_scan_json_csv_depth_and_risks_only();
    void test_metadata_pe_and_shannon_entropy_json();
    void test_baseline_new_and_drift_detection();
    void test_quarantine_list_json_purity_vs_text_notice_and_restore_error();
    void test_alerts_and_sessions_json_contract();
    void test_monitor_live_filesystem_capture();
    void test_adversarial_filenames_quotes_unicode_sqli();
};

void TestCliE2eSecurity::initTestCase() {
    const QString cli_exe = QString::fromUtf8(LINCEU_TEST_CLI_EXE);
    if (cli_exe.isEmpty()) {
        QSKIP("BUILD_CLI=OFF nesta configuracao.");
    }
    QVERIFY2(QFileInfo::exists(cli_exe), qPrintable(QStringLiteral("CLI nao encontrado em: %1").arg(cli_exe)));
}

void TestCliE2eSecurity::test_version_and_help() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const CliRunResult ver = run_cli({QStringLiteral("--version")}, sandbox.local_app_data_root());
    QVERIFY(ver.started && ver.finished);
    QCOMPARE(ver.exit_status, QProcess::NormalExit);
    QCOMPARE(ver.exit_code, 0);
    const QString ver_out = QString::fromUtf8(ver.stdout_bytes);
    QVERIFY(ver_out.contains(QStringLiteral("Linceu Lighthouse CLI")));
    QVERIFY(ver_out.contains(QStringLiteral("2026.12.1.0")));

    const CliRunResult help = run_cli({QStringLiteral("--help")}, sandbox.local_app_data_root());
    QVERIFY(help.started && help.finished);
    QCOMPARE(help.exit_status, QProcess::NormalExit);
    QCOMPARE(help.exit_code, 0);
    const QString help_out = QString::fromUtf8(help.stdout_bytes);
    for (const QString& cmd : {QStringLiteral("scan"), QStringLiteral("metadata"),
                               QStringLiteral("baseline"), QStringLiteral("alerts"),
                               QStringLiteral("quarantine"), QStringLiteral("sessions"),
                               QStringLiteral("monitor")}) {
        QVERIFY2(help_out.contains(cmd), qPrintable(cmd));
    }
}

void TestCliE2eSecurity::test_invalid_arguments_and_missing_paths() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const CliRunResult unknown = run_cli({QStringLiteral("unknown_cmd")}, sandbox.local_app_data_root());
    QVERIFY(unknown.started && unknown.finished);
    QCOMPARE(unknown.exit_status, QProcess::NormalExit);
    QVERIFY(unknown.exit_code != 0);

    const CliRunResult missing_arg = run_cli({QStringLiteral("scan")}, sandbox.local_app_data_root());
    QVERIFY(missing_arg.started && missing_arg.finished);
    QCOMPARE(missing_arg.exit_status, QProcess::NormalExit);
    QCOMPARE(missing_arg.exit_code, 3);

    const QString nonexistent = QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("does_not_exist"));
    const CliRunResult bad_dir = run_cli({QStringLiteral("scan"), nonexistent}, sandbox.local_app_data_root());
    QVERIFY(bad_dir.started && bad_dir.finished);
    QCOMPARE(bad_dir.exit_status, QProcess::NormalExit);
    QCOMPARE(bad_dir.exit_code, 2);
}

void TestCliE2eSecurity::test_scan_json_csv_depth_and_risks_only() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString scan_dir = sandbox.make_subdir(QStringLiteral("scan_root"));
    (void)sandbox.write_file(QStringLiteral("scan_root/readme.txt"), QByteArray("hello benign file"));
    (void)sandbox.write_file(QStringLiteral("scan_root/nested/deep.log"), QByteArray("line1\nline2\n"));
    (void)sandbox.write_file(QStringLiteral("scan_root/nested/Startup/risk.ps1"),
                             linceu::test::make_deterministic_high_entropy_bytes(1024));

    // Scan JSON puro sem --risks-only (inclui item high/critical -> exit code 1 e JSON integro)
    const CliRunResult scan_json = run_cli(
        {QStringLiteral("scan"), scan_dir, QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(scan_json.started && scan_json.finished);
    QCOMPARE(scan_json.exit_status, QProcess::NormalExit);
    QCOMPARE(scan_json.exit_code, 1);

    QJsonParseError json_err{};
    const QJsonDocument doc = QJsonDocument::fromJson(scan_json.stdout_bytes, &json_err);
    QVERIFY2(json_err.error == QJsonParseError::NoError && doc.isObject(),
             qPrintable(QStringLiteral("Invalid CLI scan JSON: %1").arg(json_err.errorString())));
    const QJsonObject obj = doc.object();
    QCOMPARE(obj.value(QStringLiteral("totalFiles")).toInt(), 3);
    QVERIFY(obj.contains(QStringLiteral("meanFileBytes")));
    QVERIFY(obj.contains(QStringLiteral("stdDevFileBytes")));
    QVERIFY(obj.contains(QStringLiteral("sizeSkewness")));
    QCOMPARE(obj.value(QStringLiteral("files")).toArray().size(), 3);

    // Depth = 0 restringe apenas ao diretorio raiz (readme.txt -> baixo risco -> exit code 0)
    const CliRunResult scan_depth0 = run_cli(
        {QStringLiteral("scan"), scan_dir, QStringLiteral("--depth"), QStringLiteral("0"),
         QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(scan_depth0.started && scan_depth0.finished);
    QCOMPARE(scan_depth0.exit_status, QProcess::NormalExit);
    QCOMPARE(scan_depth0.exit_code, 0);
    const QJsonDocument depth0_doc = QJsonDocument::fromJson(scan_depth0.stdout_bytes);
    QCOMPARE(depth0_doc.object().value(QStringLiteral("totalFiles")).toInt(), 1);

    // CSV --risks-only mostra cabecalho + somente itens de risco
    const CliRunResult scan_csv = run_cli(
        {QStringLiteral("scan"), scan_dir, QStringLiteral("--format"), QStringLiteral("csv"),
         QStringLiteral("--risks-only"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(scan_csv.started && scan_csv.finished);
    QCOMPARE(scan_csv.exit_status, QProcess::NormalExit);
    const QString csv_out = QString::fromUtf8(scan_csv.stdout_bytes);
    const QStringList lines = csv_out.split(QLatin1Char('\n'), Qt::SkipEmptyParts);
    QCOMPARE(lines.size(), 2);
    QVERIFY(lines.at(0).startsWith(QStringLiteral("RelativePath,FullPath,")));
    QVERIFY(lines.at(1).contains(QStringLiteral("risk.ps1")));
}

void TestCliE2eSecurity::test_metadata_pe_and_shannon_entropy_json() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    QByteArray pe_high = linceu::test::make_minimal_pe64();
    pe_high.append(linceu::test::make_deterministic_high_entropy_bytes(4096));
    const QString pe_path = sandbox.write_file(QStringLiteral("samples/sample64.exe"), pe_high);
    const QString expected_sha = QString::fromLatin1(
        QCryptographicHash::hash(pe_high, QCryptographicHash::Sha256).toHex());

    const CliRunResult meta_res = run_cli(
        {QStringLiteral("metadata"), pe_path, QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(meta_res.started && meta_res.finished);
    QCOMPARE(meta_res.exit_status, QProcess::NormalExit);
    QCOMPARE(meta_res.exit_code, 0);

    QJsonParseError json_err{};
    const QJsonDocument doc = QJsonDocument::fromJson(meta_res.stdout_bytes, &json_err);
    QVERIFY2(json_err.error == QJsonParseError::NoError && doc.isObject(),
             qPrintable(json_err.errorString()));
    const QJsonObject root = doc.object();
    QCOMPARE(root.value(QStringLiteral("fileName")).toString(), QStringLiteral("sample64.exe"));
    QCOMPARE(root.value(QStringLiteral("sha256")).toString(), expected_sha);
    QVERIFY(root.value(QStringLiteral("shannonEntropyBits")).toDouble() > 7.25);
    QCOMPARE(root.value(QStringLiteral("highEntropyPayload")).toBool(), true);
}

void TestCliE2eSecurity::test_baseline_new_and_drift_detection() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString base_dir = sandbox.make_subdir(QStringLiteral("baseline_target"));
    const QByteArray orig_bytes("original-config-v1");
    const QString target_file = sandbox.write_file(QStringLiteral("baseline_target/app.cfg"), orig_bytes);
    const QString orig_sha = QString::fromLatin1(
        QCryptographicHash::hash(orig_bytes, QCryptographicHash::Sha256).toHex());

    // Inicializa schema executando baseline inicialmente (sem drift -> exit 0)
    const CliRunResult initial = run_cli(
        {QStringLiteral("baseline"), base_dir, QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(initial.started && initial.finished);
    QCOMPARE(initial.exit_code, 0);
    QCOMPARE(QJsonDocument::fromJson(initial.stdout_bytes).object().value(QStringLiteral("newFiles")).toInt(), 1);

    // Registra linha na tabela security_baseline via SQLite e adultera o arquivo no disco para testar drift CLI
    {
        const QString db_path = QDir(sandbox.linceu_app_data_dir()).filePath(QStringLiteral("security/security.db"));
        const QString conn = QStringLiteral("cli_baseline_seed");
        {
            QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), conn);
            db.setDatabaseName(db_path);
            QVERIFY(db.open());
            QSqlQuery ins(db);
            ins.prepare(QStringLiteral(
                "INSERT INTO security_baseline "
                "(profile_id, caminho, sha256, size_b, mtime_utc, updated_at) "
                "VALUES ('test_prof', ?, ?, ?, '2026-12-12T00:00:00Z', '2026-12-12T00:00:00Z')"));
            ins.addBindValue(QDir::cleanPath(target_file));
            ins.addBindValue(orig_sha);
            ins.addBindValue(orig_bytes.size());
            QVERIFY(ins.exec());
            db.close();
        }
        QSqlDatabase::removeDatabase(conn);
    }

    // Sem alteracao -> MATCH (exit 0)
    const CliRunResult clean_check = run_cli(
        {QStringLiteral("baseline"), base_dir, QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(clean_check.started && clean_check.finished);
    QCOMPARE(clean_check.exit_code, 0);
    const QJsonObject clean_obj = QJsonDocument::fromJson(clean_check.stdout_bytes).object();
    QCOMPARE(clean_obj.value(QStringLiteral("matches")).toInt(), 1);
    QCOMPARE(clean_obj.value(QStringLiteral("driftDetected")).toBool(), false);

    // Adultera o arquivo no disco -> drift CHANGED detectado (exit 1)
    QFile f(target_file);
    QVERIFY(f.open(QIODevice::WriteOnly | QIODevice::Truncate));
    f.write("tampered-config-v2");
    f.close();

    const CliRunResult drift_check = run_cli(
        {QStringLiteral("baseline"), base_dir, QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(drift_check.started && drift_check.finished);
    QCOMPARE(drift_check.exit_code, 1);
    const QJsonObject drift_obj = QJsonDocument::fromJson(drift_check.stdout_bytes).object();
    QCOMPARE(drift_obj.value(QStringLiteral("changed")).toInt(), 1);
    QCOMPARE(drift_obj.value(QStringLiteral("driftDetected")).toBool(), true);
}

void TestCliE2eSecurity::test_quarantine_list_json_purity_vs_text_notice_and_restore_error() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    // Modo texto inclui nota explicativa de quarentena logica DPAPI
    const CliRunResult q_text = run_cli(
        {QStringLiteral("quarantine"), QStringLiteral("list"), QStringLiteral("--format"), QStringLiteral("text")},
        sandbox.local_app_data_root());
    QVERIFY(q_text.started && q_text.finished);
    QCOMPARE(q_text.exit_code, 0);
    const QString text_out = QString::fromUtf8(q_text.stdout_bytes);
    QVERIFY(text_out.contains(QStringLiteral("logical-quarantine")));
    QVERIFY(text_out.contains(QStringLiteral("DPAPI-protected")));

    // Modo JSON permanece 100% puro sem banner nem texto fora do JSON
    const CliRunResult q_json = run_cli(
        {QStringLiteral("quarantine"), QStringLiteral("list"), QStringLiteral("--format"), QStringLiteral("json")},
        sandbox.local_app_data_root());
    QVERIFY(q_json.started && q_json.finished);
    QCOMPARE(q_json.exit_code, 0);
    QJsonParseError err{};
    const QJsonDocument q_doc = QJsonDocument::fromJson(q_json.stdout_bytes, &err);
    QVERIFY2(err.error == QJsonParseError::NoError && q_doc.isObject(),
             qPrintable(QStringLiteral("JSON output contaminated: %1").arg(err.errorString())));
    QVERIFY(q_doc.object().contains(QStringLiteral("totalQuarantined")));

    // Modo CSV tambem sem banner
    const CliRunResult q_csv = run_cli(
        {QStringLiteral("quarantine"), QStringLiteral("list"), QStringLiteral("--format"), QStringLiteral("csv")},
        sandbox.local_app_data_root());
    QVERIFY(q_csv.started && q_csv.finished);
    QCOMPARE(q_csv.exit_code, 0);
    QVERIFY(QString::fromUtf8(q_csv.stdout_bytes).startsWith(QStringLiteral("ID,CreatedAt,")));

    // Restore com ID inexistente falha limpamente
    const QString dest = QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("restored/none.bin"));
    const CliRunResult q_bad_id = run_cli(
        {QStringLiteral("quarantine"), QStringLiteral("restore"), QStringLiteral("999999"), dest},
        sandbox.local_app_data_root());
    QVERIFY(q_bad_id.started && q_bad_id.finished);
    QCOMPARE(q_bad_id.exit_code, 1);
}

void TestCliE2eSecurity::test_alerts_and_sessions_json_contract() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const CliRunResult alerts = run_cli(
        {QStringLiteral("alerts"), QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(alerts.started && alerts.finished);
    QCOMPARE(alerts.exit_code, 0);
    const QJsonDocument alerts_doc = QJsonDocument::fromJson(alerts.stdout_bytes);
    QVERIFY(alerts_doc.isObject());
    QVERIFY(alerts_doc.object().contains(QStringLiteral("totalAlerts")));

    const CliRunResult sessions = run_cli(
        {QStringLiteral("sessions"), QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(sessions.started && sessions.finished);
    QCOMPARE(sessions.exit_code, 0);
    const QJsonDocument sessions_doc = QJsonDocument::fromJson(sessions.stdout_bytes);
    QVERIFY(sessions_doc.isObject());
    QVERIFY(sessions_doc.object().contains(QStringLiteral("totalSessions")));
}

void TestCliE2eSecurity::test_monitor_live_filesystem_capture() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString cli_exe = QString::fromUtf8(LINCEU_TEST_CLI_EXE);
    const QString watch_dir = sandbox.make_subdir(QStringLiteral("watch_root"));

    QProcess proc;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert(QStringLiteral("LOCALAPPDATA"), QDir::toNativeSeparators(sandbox.local_app_data_root()));
    proc.setProcessEnvironment(env);
    proc.setWorkingDirectory(QFileInfo(cli_exe).absolutePath());
    proc.start(cli_exe, {QStringLiteral("monitor"), watch_dir,
                         QStringLiteral("--duration"), QStringLiteral("1"),
                         QStringLiteral("--format"), QStringLiteral("json"),
                         QStringLiteral("--no-banner")});
    QVERIFY(proc.waitForStarted(5000));

    // Gera eventos reais: 1o durante a janela e 2o apos >1s para despertar ReadDirectoryChangesW e encerrar
    QTimer::singleShot(250, [&sandbox]() {
        (void)sandbox.write_file(QStringLiteral("watch_root/live_event_1.txt"), QByteArray("created"));
    });
    QTimer::singleShot(1350, [&sandbox]() {
        (void)sandbox.write_file(QStringLiteral("watch_root/live_event_2.txt"), QByteArray("wake-stop"));
    });

    QTRY_VERIFY_WITH_TIMEOUT(proc.state() == QProcess::NotRunning, 10000);
    QCOMPARE(proc.exitStatus(), QProcess::NormalExit);
    QCOMPARE(proc.exitCode(), 0);

    const QString out = QString::fromUtf8(proc.readAllStandardOutput());
    QVERIFY(out.contains(QStringLiteral("live_event_1.txt")));
    QVERIFY(out.contains(QStringLiteral("Monitoring ended")));
}

void TestCliE2eSecurity::test_adversarial_filenames_quotes_unicode_sqli() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString adv_dir = sandbox.make_subdir(QStringLiteral("adv dir/sub dir"));
    (void)sandbox.write_file(
        QStringLiteral("adv dir/sub dir/file 'quote' & c\u00E7\u00E3\u00F5; SELECT 1;.txt"),
        QByteArray("adversarial content"));

    const CliRunResult res = run_cli(
        {QStringLiteral("scan"), adv_dir, QStringLiteral("--format"), QStringLiteral("json"), QStringLiteral("--no-banner")},
        sandbox.local_app_data_root());
    QVERIFY(res.started && res.finished);
    QCOMPARE(res.exit_status, QProcess::NormalExit);
    QCOMPARE(res.exit_code, 0);

    const QJsonDocument doc = QJsonDocument::fromJson(res.stdout_bytes);
    QVERIFY(doc.isObject());
    QCOMPARE(doc.object().value(QStringLiteral("totalFiles")).toInt(), 1);
}

QTEST_MAIN(TestCliE2eSecurity)
#include "test_cli_e2e_security.moc"
