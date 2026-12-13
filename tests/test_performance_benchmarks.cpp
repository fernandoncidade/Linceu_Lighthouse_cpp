// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include <QByteArray>
#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QString>
#include <QVariantMap>
#include <QtTest>

#include <array>
#include <cstdint>
#include <span>
#include <string_view>

#include "common/test_helpers.h"
#include "source/security/base_01_baseline_criptografico.h"
#include "source/security/quar_01_quarentena.h"
#include "source/security/secore_03_evento_campos.h"
#include "source/services/GerenciamentoBaseEvento/gbank_02_criar_banco_de_dados.h"
#include "source/services/GerenciamentoBaseEvento/gbank_20_db_writer.h"
#include "source/utils/Cpp23ModernCore.h"

class TestPerformanceBenchmarks : public QObject {
    Q_OBJECT

private slots:
    void benchmark_shannon_entropy_4mb();
    void benchmark_sha256_and_entropy_2mb_file();
    void benchmark_constexpr_ext_lookup_100k();
    void benchmark_welford_100k_samples();
    void benchmark_dpapi_quarantine_roundtrip_64kb();
    void benchmark_sqlite_batch_write_1000_events();
};

void TestPerformanceBenchmarks::benchmark_shannon_entropy_4mb() {
    const QByteArray payload = linceu::test::make_deterministic_high_entropy_bytes(4 * 1024 * 1024);
    const std::span<const std::uint8_t> view(
        reinterpret_cast<const std::uint8_t*>(payload.constData()),
        static_cast<std::size_t>(payload.size()));

    QElapsedTimer timer;
    timer.start();
    double bits = 0.0;
    QBENCHMARK {
        const auto res = linceu::cxx23::compute_shannon_entropy(view);
        bits = res.bits_per_byte;
    }
    const qint64 elapsed = timer.elapsed();
    QVERIFY(bits > 7.9);
    QVERIFY2(elapsed < 10000, qPrintable(QStringLiteral("4MB Shannon entropy regression: %1 ms").arg(elapsed)));
}

void TestPerformanceBenchmarks::benchmark_sha256_and_entropy_2mb_file() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    const QString path = sandbox.write_file(
        QStringLiteral("bench/payload_2mb.bin"),
        linceu::test::make_deterministic_high_entropy_bytes(2 * 1024 * 1024));

    QElapsedTimer timer;
    timer.start();
    QString sha;
    QBENCHMARK {
        const auto res = source::security::BaselineCriptografico::analyze_file_crypto(path);
        QVERIFY(res.has_value());
        sha = res->sha256;
    }
    QCOMPARE(sha.size(), 64);
    QVERIFY(timer.elapsed() < 15000);
}

void TestPerformanceBenchmarks::benchmark_constexpr_ext_lookup_100k() {
    constexpr auto kExts = std::to_array<std::string_view>({
        "7z", "bat", "bin", "bmp", "c", "cfg", "cmd", "com", "cpp", "cs",
        "csv", "db", "dll", "doc", "docx", "drv", "exe", "gif", "gz", "h",
        "hpp", "html", "ico", "ini", "iso", "jar", "java", "jpeg", "jpg", "js",
        "json", "log", "md", "mkv", "mp3", "mp4", "msi", "pdf", "png", "ps1",
        "py", "rar", "scr", "sh", "sqlite", "sys", "tar", "txt", "vbs", "wav",
        "xml", "yaml", "yml", "zip"
    });
    static_assert(linceu::cxx23::is_strictly_sorted_lowercase(kExts));

    QElapsedTimer timer;
    timer.start();
    int hits = 0;
    QBENCHMARK {
        int local_hits = 0;
        for (int i = 0; i < 100000; ++i) {
            const std::string_view candidate = (i % 3 == 0) ? "exe" : ((i % 3 == 1) ? "json" : "unknown");
            if (linceu::cxx23::binary_search_ext(kExts, candidate)) {
                ++local_hits;
            }
        }
        hits = local_hits;
    }
    QVERIFY(hits > 60000);
    QVERIFY(timer.elapsed() < 5000);
}

void TestPerformanceBenchmarks::benchmark_welford_100k_samples() {
    QElapsedTimer timer;
    timer.start();
    double last_std = 0.0;
    QBENCHMARK {
        linceu::cxx23::WelfordAccumulator acc;
        for (int i = 0; i < 100000; ++i) {
            acc.push(static_cast<double>((i * 37) % 10007));
        }
        last_std = acc.std_dev_sample();
    }
    QVERIFY(last_std > 0.0);
    QVERIFY(timer.elapsed() < 5000);
}

void TestPerformanceBenchmarks::benchmark_dpapi_quarantine_roundtrip_64kb() {
    const QByteArray payload = linceu::test::make_deterministic_high_entropy_bytes(64 * 1024);
    QElapsedTimer timer;
    timer.start();
    qsizetype dec_size = 0;
    QBENCHMARK {
        const auto enc = source::security::protect_quarantine_blob(payload);
        QVERIFY(enc.has_value());
        const auto dec = source::security::unprotect_quarantine_blob(*enc);
        QVERIFY(dec.has_value());
        dec_size = dec->size();
    }
    QCOMPARE(dec_size, payload.size());
    QVERIFY(timer.elapsed() < 15000);
}

void TestPerformanceBenchmarks::benchmark_sqlite_batch_write_1000_events() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString db_path = QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("bench_events.db"));
    source::services::GerenciamentoBaseEvento::criar_banco_de_dados_path(db_path);

    QElapsedTimer timer;
    timer.start();
    {
        source::services::GerenciamentoBaseEvento::DatabaseWriter writer(db_path, 512, 10);
        writer.start();
        for (int i = 0; i < 1000; ++i) {
            QVariantMap row;
            row.insert(QStringLiteral("nome"), QStringLiteral("bench_%1.dat").arg(i));
            row.insert(QStringLiteral("dir_atual"), QStringLiteral("C:/Bench/bench_%1.dat").arg(i));
            row.insert(QStringLiteral("tipo_operacao"), QStringLiteral("adicionado"));
            row.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 12:00:00.000"));
            source::security::core::garantir_campos_evento_monitoramento(row);
            writer.enqueue_event(QStringLiteral("adicionado"), row);
        }
        QVERIFY(writer.wait_until_idle(10000));
        writer.stop();
    }
    QVERIFY2(timer.elapsed() < 10000,
             qPrintable(QStringLiteral("1000 SQLite WAL events took %1 ms").arg(timer.elapsed())));
}

QTEST_MAIN(TestPerformanceBenchmarks)
#include "test_performance_benchmarks.moc"
