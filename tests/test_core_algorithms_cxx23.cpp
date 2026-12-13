// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QString>
#include <QtTest>

#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <future>
#include <limits>
#include <span>
#include <string_view>
#include <vector>

#include "common/test_helpers.h"
#include "source/utils/ApplicationPathUtils.h"
#include "source/utils/CaminhoPersistenteUtils.h"
#include "source/utils/Cpp23ModernCore.h"
#include "source/utils/LogManager.h"

namespace {

// Verificacoes em tempo de compilacao (consteval / static_assert)
static_assert(linceu::cxx23::ascii_tolower('A') == 'a');
static_assert(linceu::cxx23::ascii_tolower('Z') == 'z');
static_assert(linceu::cxx23::ascii_tolower('m') == 'm');
static_assert(linceu::cxx23::ascii_tolower('0') == '0');
static_assert(linceu::cxx23::ascii_tolower('_') == '_');

static_assert(linceu::cxx23::utf16_ascii_tolower(u'A') == u'a');
static_assert(linceu::cxx23::utf16_ascii_tolower(u'ç') == u'ç');

// Vetor oficial FNV-1a 64-bit
static_assert(linceu::cxx23::fnv1a_64("") == 14695981039346656037ULL);
static_assert(linceu::cxx23::fnv1a_64("a") == 0xaf63dc4c8601ec8cULL);
static_assert(linceu::cxx23::fnv1a_64("foobar") == 0x85944171f73967e8ULL);
static_assert(linceu::cxx23::fnv1a_64("exe") != linceu::cxx23::fnv1a_64("dll"));

constexpr auto kSortedValid = std::to_array<std::string_view>({"bat", "cmd", "dll", "exe", "ps1"});
constexpr auto kUnsorted = std::to_array<std::string_view>({"exe", "bat"});
constexpr auto kDuplicate = std::to_array<std::string_view>({"bat", "bat", "exe"});
constexpr auto kUppercase = std::to_array<std::string_view>({"Bat", "exe"});

static_assert(linceu::cxx23::is_strictly_sorted_lowercase(kSortedValid));
static_assert(!linceu::cxx23::is_strictly_sorted_lowercase(kUnsorted));
static_assert(!linceu::cxx23::is_strictly_sorted_lowercase(kDuplicate));
static_assert(!linceu::cxx23::is_strictly_sorted_lowercase(kUppercase));

}  // namespace

class TestCoreAlgorithmsCxx23 : public QObject {
    Q_OBJECT

private slots:
    void test_ascii_tolower_and_ci_search();
    void test_filename_view_and_extension_extraction();
    void test_copy_qstring_lower_ascii_tail_boundaries();
    void test_welford_basic_statistics();
    void test_welford_catastrophic_cancellation_and_edges();
    void test_shannon_entropy_information_theory_bounds();
    void test_shannon_entropy_thresholds_and_streaming();
    void test_persistent_path_sandbox_and_log_manager();
    void test_application_path_utils();
};

void TestCoreAlgorithmsCxx23::test_ascii_tolower_and_ci_search() {
    QCOMPARE(linceu::cxx23::ascii_tolower('Q'), 'q');
    QCOMPARE(linceu::cxx23::utf16_ascii_tolower(u'Z'), u'z');
    // Nao-ASCII preservado sem corrupcao
    QCOMPARE(linceu::cxx23::utf16_ascii_tolower(u'\u00C9'), u'\u00C9');

    QVERIFY(linceu::cxx23::contains_ascii_ci("C:\\Windows\\System32\\cmd.exe", "SYSTEM32"));
    QVERIFY(linceu::cxx23::contains_ascii_ci("StartupFolder", "startup"));
    QVERIFY(linceu::cxx23::contains_ascii_ci("abc", ""));
    QVERIFY(!linceu::cxx23::contains_ascii_ci("abc", "abcd"));
    QVERIFY(!linceu::cxx23::contains_ascii_ci("", "a"));

    QVERIFY(linceu::cxx23::qstring_contains_ascii_ci(QStringLiteral("C:/Users/Test/AppData/Local"), "appdata"));
    QVERIFY(linceu::cxx23::qstring_contains_ascii_ci(QStringLiteral("WINDOWS\\TASKS\\job"), "windows\\tasks"));
    QVERIFY(!linceu::cxx23::qstring_contains_ascii_ci(QStringLiteral("C:/Temp/doc.txt"), "system32"));

    QVERIFY(linceu::cxx23::binary_search_ext(kSortedValid, "bat"));
    QVERIFY(linceu::cxx23::binary_search_ext(kSortedValid, "dll"));
    QVERIFY(linceu::cxx23::binary_search_ext(kSortedValid, "ps1"));
    QVERIFY(!linceu::cxx23::binary_search_ext(kSortedValid, "txt"));
    QVERIFY(!linceu::cxx23::binary_search_ext(kSortedValid, ""));
}

void TestCoreAlgorithmsCxx23::test_filename_view_and_extension_extraction() {
    QCOMPARE(linceu::cxx23::filename_view(u"C:\\a\\b\\File.EXE").toString(), QStringLiteral("File.EXE"));
    QCOMPARE(linceu::cxx23::filename_view(u"/var/log/syslog").toString(), QStringLiteral("syslog"));
    QCOMPARE(linceu::cxx23::filename_view(u"C:/mixed\\path/name.tar.gz").toString(), QStringLiteral("name.tar.gz"));
    QCOMPARE(linceu::cxx23::filename_view(u"standalone.bin").toString(), QStringLiteral("standalone.bin"));
    QCOMPARE(linceu::cxx23::filename_view(u"dir/").toString(), QStringLiteral(""));
    QCOMPARE(linceu::cxx23::filename_view(u"").toString(), QStringLiteral(""));

    std::array<char, 64> buf{};
    QCOMPARE(QString::fromLatin1(linceu::cxx23::extract_lower_ext_ascii(QStringLiteral("C:/x/REPORT.PDF.EXE"), buf)),
             QStringLiteral("exe"));
    QCOMPARE(QString::fromLatin1(linceu::cxx23::extract_lower_ext_ascii(QStringLiteral("archive.TAR.GZ"), buf)),
             QStringLiteral("gz"));
    QCOMPARE(QString::fromLatin1(linceu::cxx23::extract_lower_ext_ascii(QStringLiteral("README"), buf)),
             QStringLiteral(""));
    QCOMPARE(QString::fromLatin1(linceu::cxx23::extract_lower_ext_ascii(QStringLiteral("file."), buf)),
             QStringLiteral(""));
    QCOMPARE(QString::fromLatin1(linceu::cxx23::extract_lower_ext_ascii(QStringLiteral("C:\\dir.with.dots\\noext"), buf)),
             QStringLiteral(""));

    // Extensao nao-ASCII nao deve ser aceita como ASCII valida
    QCOMPARE(QString::fromLatin1(linceu::cxx23::extract_lower_ext_ascii(QStringLiteral("teste.\u00E7\u00E3"), buf)),
             QStringLiteral(""));

    // Protecao contra overflow do buffer de saida quando extensao excede capacidade
    std::array<char, 4> small_buf{};
    QCOMPARE(QString::fromLatin1(linceu::cxx23::extract_lower_ext_ascii(QStringLiteral("file.longext"), small_buf)),
             QStringLiteral(""));
    QCOMPARE(QString::fromLatin1(linceu::cxx23::extract_lower_ext_ascii(QStringLiteral("file.JSON"), small_buf)),
             QStringLiteral("json"));
}

void TestCoreAlgorithmsCxx23::test_copy_qstring_lower_ascii_tail_boundaries() {
    std::array<char, 5> small_buf{};
    const auto empty_view = linceu::cxx23::copy_qstring_lower_ascii_tail(QString(), small_buf);
    QCOMPARE(empty_view.size(), std::size_t{0});

    const auto exact_view = linceu::cxx23::copy_qstring_lower_ascii_tail(QStringLiteral("AbCdE"), small_buf);
    QCOMPARE(QString::fromLatin1(exact_view.data(), static_cast<qsizetype>(exact_view.size())),
             QStringLiteral("abcde"));

    // String maior que o buffer copia somente a cauda (tail)
    const auto tail_view = linceu::cxx23::copy_qstring_lower_ascii_tail(QStringLiteral("PREFIX_TaIl1"), small_buf);
    QCOMPARE(QString::fromLatin1(tail_view.data(), static_cast<qsizetype>(tail_view.size())),
             QStringLiteral("tail1"));
}

void TestCoreAlgorithmsCxx23::test_welford_basic_statistics() {
    linceu::cxx23::WelfordAccumulator acc;
    QCOMPARE(acc.count, std::uint64_t{0});
    QCOMPARE(acc.variance_population(), 0.0);
    QCOMPARE(acc.variance_sample(), 0.0);
    QCOMPARE(acc.skewness(), 0.0);
    QCOMPARE(acc.excess_kurtosis(), 0.0);

    // Conjunto conhecido: {2, 4, 4, 4, 5, 5, 7, 9}
    // Media = 5.0, variancia populacional = 4.0, desvio padrao pop = 2.0
    for (const double v : {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0}) {
        acc.push(v);
    }
    QCOMPARE(acc.count, std::uint64_t{8});
    QVERIFY(std::abs(acc.mean - 5.0) < 1e-12);
    QCOMPARE(acc.min_val, 2.0);
    QCOMPARE(acc.max_val, 9.0);
    QVERIFY(std::abs(acc.variance_population() - 4.0) < 1e-12);
    QVERIFY(std::abs(acc.std_dev_population() - 2.0) < 1e-12);
    QVERIFY(std::abs(acc.variance_sample() - (32.0 / 7.0)) < 1e-12);
    QVERIFY(acc.skewness() > 0.0);
    QVERIFY(std::isfinite(acc.excess_kurtosis()));

    acc = {};
    QCOMPARE(acc.count, std::uint64_t{0});
    QCOMPARE(acc.mean, 0.0);
    QVERIFY(acc == linceu::cxx23::WelfordAccumulator{});
}

void TestCoreAlgorithmsCxx23::test_welford_catastrophic_cancellation_and_edges() {
    // Teste classico de estabilidade numerica: valores deslocados por +1e9
    // Formula ingenua (E[X^2] - E[X]^2) perde precisao severa; Welford mantem exatidao.
    linceu::cxx23::WelfordAccumulator acc;
    constexpr double kShift = 1e9;
    for (int i = 0; i < 10000; ++i) {
        acc.push(kShift + static_cast<double>(i));
    }
    // Variancia populacional de {0..n-1} eh (n^2 - 1) / 12
    const double n = 10000.0;
    const double expected_var_pop = (n * n - 1.0) / 12.0;
    const double rel_error = std::abs(acc.variance_population() - expected_var_pop) / expected_var_pop;
    QVERIFY2(rel_error < 1e-9, qPrintable(QStringLiteral("Relative error too high: %1").arg(rel_error)));

    // Serie constante nao deve produzir NaN nem Inf
    linceu::cxx23::WelfordAccumulator constant_acc;
    for (int i = 0; i < 100; ++i) {
        constant_acc.push(42.5);
    }
    QCOMPARE(constant_acc.variance_population(), 0.0);
    QCOMPARE(constant_acc.variance_sample(), 0.0);
    QCOMPARE(constant_acc.skewness(), 0.0);
    QCOMPARE(constant_acc.excess_kurtosis(), 0.0);
    QVERIFY(std::isfinite(constant_acc.std_dev_sample()));

    // Unico elemento
    linceu::cxx23::WelfordAccumulator single_acc;
    single_acc.push(7.0);
    QCOMPARE(single_acc.variance_sample(), 0.0);
    QCOMPARE(single_acc.skewness(), 0.0);
}

void TestCoreAlgorithmsCxx23::test_shannon_entropy_information_theory_bounds() {
    // Buffer vazio -> entropia 0.0
    const auto empty_res = linceu::cxx23::compute_shannon_entropy(std::span<const std::uint8_t>{});
    QCOMPARE(empty_res.total_bytes, std::uint64_t{0});
    QCOMPARE(empty_res.bits_per_byte, 0.0);
    QCOMPARE(empty_res.distinct_bytes, std::uint32_t{0});
    QVERIFY(!empty_res.is_high_entropy_payload);

    // Constante (1 simbolo -> H = 0.0)
    std::vector<std::uint8_t> zeros(1024, 0xAA);
    const auto zero_res = linceu::cxx23::compute_shannon_entropy(zeros);
    QCOMPARE(zero_res.bits_per_byte, 0.0);
    QCOMPARE(zero_res.distinct_bytes, std::uint32_t{1});
    QVERIFY(!zero_res.is_high_entropy_payload);

    // 50% 0x00 / 50% 0xFF -> H = 1.0 bit/byte
    std::vector<std::uint8_t> binary(1024);
    for (std::size_t i = 0; i < binary.size(); ++i) {
        binary[i] = (i % 2 == 0) ? 0x00 : 0xFF;
    }
    const auto bin_res = linceu::cxx23::compute_shannon_entropy(binary);
    QVERIFY(std::abs(bin_res.bits_per_byte - 1.0) < 1e-12);
    QCOMPARE(bin_res.distinct_bytes, std::uint32_t{2});
    QVERIFY(!bin_res.is_high_entropy_payload);

    // 256 simbolos equiprovaveis -> H = log2(256) = 8.0 bits/byte
    const QByteArray uniform_ba = linceu::test::make_uniform_256_bytes(16);
    const auto uniform_res = linceu::cxx23::compute_shannon_entropy(std::span<const std::uint8_t>(
        reinterpret_cast<const std::uint8_t*>(uniform_ba.constData()),
        static_cast<std::size_t>(uniform_ba.size())));
    QVERIFY(std::abs(uniform_res.bits_per_byte - 8.0) < 1e-12);
    QVERIFY(std::abs(uniform_res.normalized_ratio - 1.0) < 1e-12);
    QCOMPARE(uniform_res.distinct_bytes, std::uint32_t{256});
    QVERIFY(uniform_res.is_high_entropy_payload);
}

void TestCoreAlgorithmsCxx23::test_shannon_entropy_thresholds_and_streaming() {
    // Fronteira de tamanho minimo (kMinBytesForHighEntropyFlag == 256)
    std::vector<std::uint8_t> bytes_255(255);
    for (std::size_t i = 0; i < bytes_255.size(); ++i) {
        bytes_255[i] = static_cast<std::uint8_t>(i);
    }
    const auto res_255 = linceu::cxx23::compute_shannon_entropy(bytes_255);
    QVERIFY(res_255.bits_per_byte >= linceu::cxx23::ShannonEntropyCalculator::kHighEntropyThresholdBits);
    QVERIFY(!res_255.is_high_entropy_payload);  // 255 < 256

    std::vector<std::uint8_t> bytes_256 = bytes_255;
    bytes_256.push_back(255);
    const auto res_256 = linceu::cxx23::compute_shannon_entropy(bytes_256);
    QVERIFY(std::abs(res_256.bits_per_byte - 8.0) < 1e-12);
    QVERIFY(res_256.is_high_entropy_payload);  // 256 >= 256 e >= 7.25

    // Limiar abaixo de 7.25 bits/byte: 128 simbolos equiprovaveis -> H = 7.0 bits/byte
    std::vector<std::uint8_t> bits7(1024);
    for (std::size_t i = 0; i < bits7.size(); ++i) {
        bits7[i] = static_cast<std::uint8_t>(i % 128);
    }
    const auto res_bits7 = linceu::cxx23::compute_shannon_entropy(bits7);
    QVERIFY(std::abs(res_bits7.bits_per_byte - 7.0) < 1e-12);
    QVERIFY(!res_bits7.is_high_entropy_payload);

    // Streaming em fatias arbitrarias deve coincidir bit a bit com disparo unico
    const QByteArray payload = linceu::test::make_deterministic_high_entropy_bytes(8192);
    const auto single_shot = linceu::cxx23::compute_shannon_entropy(std::span<const std::uint8_t>(
        reinterpret_cast<const std::uint8_t*>(payload.constData()),
        static_cast<std::size_t>(payload.size())));

    linceu::cxx23::ShannonEntropyCalculator streaming;
    const std::array<qsizetype, 5> step_sizes = {1, 7, 13, 257, 1021};
    qsizetype offset = 0;
    std::size_t step_idx = 0;
    while (offset < payload.size()) {
        const qsizetype chunk = std::min(step_sizes[step_idx % step_sizes.size()], payload.size() - offset);
        streaming.update(std::span<const std::uint8_t>(
            reinterpret_cast<const std::uint8_t*>(payload.constData() + offset),
            static_cast<std::size_t>(chunk)));
        offset += chunk;
        ++step_idx;
    }
    const auto streamed = streaming.finalize();
    QCOMPARE(streamed.total_bytes, single_shot.total_bytes);
    QCOMPARE(streamed.distinct_bytes, single_shot.distinct_bytes);
    QVERIFY(std::abs(streamed.bits_per_byte - single_shot.bits_per_byte) < 1e-15);
    QCOMPARE(streamed.is_high_entropy_payload, single_shot.is_high_entropy_payload);
}

void TestCoreAlgorithmsCxx23::test_persistent_path_sandbox_and_log_manager() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString persistent_path = source::utils::obter_caminho_persistente();
    QVERIFY(QDir(persistent_path).exists());
    QCOMPARE(QDir::cleanPath(persistent_path), QDir::cleanPath(sandbox.linceu_app_data_dir()));

    // LogManager deve gravar em arquivo dentro da sandbox e resistir a multiplas threads
    const QString log_file_path = source::utils::LogManager::get_log_file();
    QVERIFY(!log_file_path.isEmpty());
    QVERIFY(QDir::cleanPath(log_file_path).startsWith(QDir::cleanPath(sandbox.linceu_app_data_dir()),
                                                      Qt::CaseInsensitive));

    const QString unicode_sanitized =
        source::utils::LogManager::ensure_unicode(QStringLiteral("Teste A\u00E7\u00E3o \u65E5\u672C\u8A9E"));
    QVERIFY(unicode_sanitized.contains(QStringLiteral("Teste")));

    std::vector<std::future<void>> workers;
    for (int t = 0; t < 4; ++t) {
        workers.push_back(std::async(std::launch::async, [t]() {
            for (int i = 0; i < 25; ++i) {
                source::utils::LogManager::info_fmt("Thread {} iteration {}", t, i);
            }
        }));
    }
    for (auto& w : workers) {
        w.get();
    }

    QFile log_file(log_file_path);
    QVERIFY(log_file.exists());
    QVERIFY(log_file.open(QIODevice::ReadOnly));
    const QByteArray logged = log_file.readAll();
    QVERIFY(logged.contains("Thread 0 iteration 0"));
    QVERIFY(logged.contains("Thread 3 iteration 24"));
}

void TestCoreAlgorithmsCxx23::test_application_path_utils() {
    const auto base = source::utils::get_app_base_path();
    QVERIFY(base.has_value());
    QVERIFY(QDir(*base).exists());

    // Arquivo inexistente: get_text_file_path retorna candidato e load_text_file retorna nullopt com seguranca
    const auto missing = source::utils::load_text_file(QStringLiteral("__arquivo_inexistente_test__.txt"));
    QVERIFY(!missing.has_value());
}

QTEST_MAIN(TestCoreAlgorithmsCxx23)
#include "test_core_algorithms_cxx23.moc"
