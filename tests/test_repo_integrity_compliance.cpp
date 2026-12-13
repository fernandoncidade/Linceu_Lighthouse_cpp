// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QDomDocument>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSet>
#include <QString>
#include <QStringConverter>
#include <QStringList>
#include <QtTest>

#include "test_build_paths.h"

namespace {

bool starts_with_spdx_header(const QString& path, const QString& expected_line_prefix) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }
    const QString head = QString::fromUtf8(file.read(512));
    const QStringList lines = head.split(QLatin1Char('\n'));
    const int check_lines = qMin(5, static_cast<int>(lines.size()));
    for (int i = 0; i < check_lines; ++i) {
        if (lines.at(i).trimmed().startsWith(expected_line_prefix)) {
            return true;
        }
    }
    return false;
}

bool is_valid_utf8_file(const QString& path) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    const QByteArray bytes = file.readAll();
    auto decoder = QStringDecoder(QStringDecoder::Utf8, QStringConverter::Flag::Stateless);
    (void)decoder.decode(bytes);
    return !decoder.hasError();
}

QString strip_cpp_comments_and_strings(const QString& src) {
    // Strip comments (// and /* */) to inspect actual C++ calls accurately without false positives
    QString out;
    out.reserve(src.size());
    const qsizetype n = src.size();
    bool in_line_comment = false;
    bool in_block_comment = false;
    for (qsizetype i = 0; i < n; ++i) {
        const QChar c = src.at(i);
        const QChar next = (i + 1 < n) ? src.at(i + 1) : QChar();
        if (in_line_comment) {
            if (c == QLatin1Char('\n')) {
                in_line_comment = false;
                out.append(c);
            }
            continue;
        }
        if (in_block_comment) {
            if (c == QLatin1Char('*') && next == QLatin1Char('/')) {
                in_block_comment = false;
                ++i;
            }
            continue;
        }
        if (c == QLatin1Char('/') && next == QLatin1Char('/')) {
            in_line_comment = true;
            ++i;
            continue;
        }
        if (c == QLatin1Char('/') && next == QLatin1Char('*')) {
            in_block_comment = true;
            ++i;
            continue;
        }
        out.append(c);
    }
    return out;
}

}  // namespace

class TestRepoIntegrityCompliance : public QObject {
    Q_OBJECT

private slots:
    void test_spdx_headers_complete_coverage();
    void test_no_leaked_secrets_certs_or_keys_outside_library();
    void test_canonical_agpl_license_and_removed_obsolete_licenses();
    void test_multilingual_assets_and_release_notes_2026_12_1_0();
    void test_translation_ts_xml_symmetry_and_qm_binaries();
    void test_no_unsafe_legacy_c_string_apis();
    void test_removed_legacy_artifacts_and_cmake_refactor();
};

void TestRepoIntegrityCompliance::test_spdx_headers_complete_coverage() {
    const QDir root(QString::fromUtf8(LINCEU_TEST_SOURCE_ROOT));
    QVERIFY(root.exists());

    // CMake root + cmake/*.cmake + tests/CMakeLists.txt
    QVERIFY2(starts_with_spdx_header(root.filePath(QStringLiteral("CMakeLists.txt")),
                                     QStringLiteral("# SPDX-License-Identifier: AGPL-3.0-only")),
             "Missing SPDX header in root CMakeLists.txt");
    QVERIFY2(starts_with_spdx_header(root.filePath(QStringLiteral("tests/CMakeLists.txt")),
                                     QStringLiteral("# SPDX-License-Identifier: AGPL-3.0-only")),
             "Missing SPDX header in tests/CMakeLists.txt");

    QDir cmake_dir(root.filePath(QStringLiteral("cmake")));
    for (const QFileInfo& fi : cmake_dir.entryInfoList({QStringLiteral("*.cmake")}, QDir::Files)) {
        QVERIFY2(starts_with_spdx_header(fi.absoluteFilePath(), QStringLiteral("# SPDX-License-Identifier: AGPL-3.0-only")),
                 qPrintable(fi.absoluteFilePath()));
    }

    QVERIFY2(starts_with_spdx_header(root.filePath(QStringLiteral("main.cpp")),
                                     QStringLiteral("// SPDX-License-Identifier: AGPL-3.0-only")),
             "Missing SPDX header in main.cpp");

    for (const QString& scan_rel : {QStringLiteral("source"), QStringLiteral("tests")}) {
        QDirIterator it(root.filePath(scan_rel),
                        {QStringLiteral("*.cpp"), QStringLiteral("*.h")},
                        QDir::Files | QDir::NoSymLinks,
                        QDirIterator::Subdirectories);
        int checked = 0;
        while (it.hasNext()) {
            const QString path = it.next();
            QVERIFY2(starts_with_spdx_header(path, QStringLiteral("// SPDX-License-Identifier: AGPL-3.0-only")),
                     qPrintable(QStringLiteral("Missing SPDX AGPL-3.0-only header: %1").arg(path)));
            ++checked;
        }
        QVERIFY(checked > 0);
    }
}

void TestRepoIntegrityCompliance::test_no_leaked_secrets_certs_or_keys_outside_library() {
    const QDir root(QString::fromUtf8(LINCEU_TEST_SOURCE_ROOT));

    const QList<QRegularExpression> forbidden_patterns = {
        QRegularExpression(QStringLiteral("CN=F1FFF36E-09E6-42F5-BAE5-3124C3054234"),
                           QRegularExpression::CaseInsensitiveOption),
        QRegularExpression(QStringLiteral("F1FFF36E-09E6-42F5-BAE5-3124C3054234"),
                           QRegularExpression::CaseInsensitiveOption),
        QRegularExpression(QStringLiteral("-----BEGIN (RSA |EC |DSA |OPENSSH )?PRIVATE KEY-----")),
        QRegularExpression(QStringLiteral("AKIA[0-9A-Z]{16}")),
        QRegularExpression(QStringLiteral("ghp_[A-Za-z0-9]{36}")),
    };

    const QStringList top_files = {
        QStringLiteral("README.md"),
        QStringLiteral("MANUAL.md"),
        QStringLiteral("OBSERVACAO.md"),
        QStringLiteral("CMakeLists.txt"),
        QStringLiteral("CMakePresets.json"),
        QStringLiteral("main.cpp"),
        QStringLiteral(".vscode/tasks.json"),
        QStringLiteral(".vscode/settings.json"),
    };

    auto check_file = [&](const QString& full_path) {
        QFile f(full_path);
        QVERIFY2(f.open(QIODevice::ReadOnly | QIODevice::Text), qPrintable(full_path));
        const QString text = QString::fromUtf8(f.readAll());
        for (const QRegularExpression& rx : forbidden_patterns) {
            QVERIFY2(!rx.match(text).hasMatch(),
                     qPrintable(QStringLiteral("Forbidden secret/cert signature (%1) found in %2")
                                    .arg(rx.pattern(), full_path)));
        }
    };

    for (const QString& rel : top_files) {
        if (QFileInfo::exists(root.filePath(rel))) {
            check_file(root.filePath(rel));
        }
    }

    for (const QString& dir_rel : {QStringLiteral("source"), QStringLiteral("cmake"), QStringLiteral("tests")}) {
        // Evita auto-correspondencia com literais de busca neste proprio arquivo de teste
        QDirIterator it(root.filePath(dir_rel),
                        {QStringLiteral("*.cpp"), QStringLiteral("*.h"), QStringLiteral("*.txt"),
                         QStringLiteral("*.ts"), QStringLiteral("*.cmake"), QStringLiteral("*.md")},
                        QDir::Files | QDir::NoSymLinks,
                        QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString path = it.next();
            if (path.endsWith(QStringLiteral("test_repo_integrity_compliance.cpp"))) {
                continue;
            }
            check_file(path);
        }
    }
}

void TestRepoIntegrityCompliance::test_canonical_agpl_license_and_removed_obsolete_licenses() {
    const QDir root(QString::fromUtf8(LINCEU_TEST_SOURCE_ROOT));
    const QString root_license_path = root.filePath(QStringLiteral("LICENSE"));
    const QString canonical_agpl_path = root.filePath(
        QStringLiteral("source/assets/LICENSES/GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt"));

    QFile root_license(root_license_path);
    QFile canonical_agpl(canonical_agpl_path);
    QVERIFY(root_license.exists());
    QVERIFY(canonical_agpl.exists());
    QVERIFY(root_license.open(QIODevice::ReadOnly));
    QVERIFY(canonical_agpl.open(QIODevice::ReadOnly));

    const QByteArray root_bytes = root_license.readAll();
    const QByteArray agpl_bytes = canonical_agpl.readAll();
    QCOMPARE(root_bytes, agpl_bytes);
    QVERIFY(!QString::fromUtf8(root_bytes).contains(QStringLiteral("Copyright ©")));

    const QString licenses_dir = root.filePath(QStringLiteral("source/assets/LICENSES"));
    QVERIFY(!QFileInfo::exists(QDir(licenses_dir).filePath(QStringLiteral("PYTHON SOFTWARE FOUNDATION LICENSE.txt"))));
    QVERIFY(!QFileInfo::exists(QDir(licenses_dir).filePath(QStringLiteral("ISC LICENSE.txt"))));
    QVERIFY(!QFileInfo::exists(QDir(licenses_dir).filePath(QStringLiteral("GNU LESSER GENERAL PUBLIC LICENSE Version 2.1.txt"))));
}

void TestRepoIntegrityCompliance::test_multilingual_assets_and_release_notes_2026_12_1_0() {
    const QDir root(QString::fromUtf8(LINCEU_TEST_SOURCE_ROOT));
    const QStringList langs = {
        QStringLiteral("pt_BR"), QStringLiteral("en_US"), QStringLiteral("es_ES"),
        QStringLiteral("fr_FR"), QStringLiteral("it_IT"), QStringLiteral("de_DE")
    };

    for (const QString& lang : langs) {
        const QStringList required_files = {
            QStringLiteral("source/assets/ABOUT/ABOUT_%1.txt").arg(lang),
            QStringLiteral("source/assets/ABOUT/History_APP_%1.txt").arg(lang),
            QStringLiteral("source/assets/CLC/CLC_%1 - Linceu Lighthouse.txt").arg(lang),
            QStringLiteral("source/assets/EULA/EULA_%1 - Linceu Lighthouse.txt").arg(lang),
            QStringLiteral("source/assets/NOTICES/NOTICE_%1.txt").arg(lang),
            QStringLiteral("source/assets/PRIVACY_POLICY/Privacy_Policy_%1.txt").arg(lang),
            QStringLiteral("source/assets/RELEASE/RELEASE NOTES_%1.txt").arg(lang),
        };
        for (const QString& rel : required_files) {
            const QString full = root.filePath(rel);
            QVERIFY2(QFileInfo::exists(full) && QFileInfo(full).size() > 50, qPrintable(full));
            QVERIFY2(is_valid_utf8_file(full), qPrintable(QStringLiteral("Invalid UTF-8 in %1").arg(full)));
        }

        // Notas de lancamento 2026.12.1.0 presentes no topo de todos os 6 idiomas
        QFile rn(root.filePath(QStringLiteral("source/assets/RELEASE/RELEASE NOTES_%1.txt").arg(lang)));
        QVERIFY(rn.open(QIODevice::ReadOnly | QIODevice::Text));
        const QString rn_head = QString::fromUtf8(rn.read(1024));
        QVERIFY2(rn_head.contains(QStringLiteral("2026.12.1.0")),
                 qPrintable(QStringLiteral("Missing 2026.12.1.0 header in %1").arg(lang)));
    }
}

void TestRepoIntegrityCompliance::test_translation_ts_xml_symmetry_and_qm_binaries() {
    const QDir root(QString::fromUtf8(LINCEU_TEST_SOURCE_ROOT));
    const QStringList langs = {
        QStringLiteral("pt_BR"), QStringLiteral("en_US"), QStringLiteral("es_ES"),
        QStringLiteral("fr_FR"), QStringLiteral("it_IT"), QStringLiteral("de_DE")
    };

    QSet<QString> baseline_keys;
    for (const QString& lang : langs) {
        const QString ts_path = root.filePath(QStringLiteral("source/locale/linceu_%1.ts").arg(lang));
        const QString qm_path = root.filePath(QStringLiteral("source/locale/linceu_%1.qm").arg(lang));
        QVERIFY2(QFileInfo::exists(ts_path), qPrintable(ts_path));
        QVERIFY2(QFileInfo::exists(qm_path) && QFileInfo(qm_path).size() > 1000, qPrintable(qm_path));

        QFile ts_file(ts_path);
        QVERIFY(ts_file.open(QIODevice::ReadOnly));
        QDomDocument doc;
        const QDomDocument::ParseResult parse_res = doc.setContent(&ts_file);
        QVERIFY2(parse_res,
                 qPrintable(QStringLiteral("%1 line %2: %3")
                                .arg(ts_path)
                                .arg(parse_res.errorLine)
                                .arg(parse_res.errorMessage)));

        QSet<QString> keys;
        const QDomNodeList messages = doc.elementsByTagName(QStringLiteral("message"));
        QVERIFY(messages.count() > 1500);

        for (int i = 0; i < messages.count(); ++i) {
            const QDomElement msg = messages.at(i).toElement();
            const QString src = msg.firstChildElement(QStringLiteral("source")).text();
            const QDomElement tr_elem = msg.firstChildElement(QStringLiteral("translation"));
            QVERIFY2(tr_elem.attribute(QStringLiteral("type")) != QStringLiteral("unfinished"),
                     qPrintable(QStringLiteral("Unfinished translation '%1' in %2").arg(src, lang)));
            QVERIFY2(!tr_elem.text().trimmed().isEmpty(),
                     qPrintable(QStringLiteral("Empty translation '%1' in %2").arg(src, lang)));
            keys.insert(src);
        }

        if (baseline_keys.isEmpty()) {
            baseline_keys = keys;
        } else {
            const QSet<QString> missing = baseline_keys - keys;
            const QSet<QString> extra = keys - baseline_keys;
            QVERIFY2(missing.isEmpty() && extra.isEmpty(),
                     qPrintable(QStringLiteral("Key mismatch in %1: missing=%2 extra=%3")
                                    .arg(lang).arg(missing.size()).arg(extra.size())));
        }
    }
}

void TestRepoIntegrityCompliance::test_no_unsafe_legacy_c_string_apis() {
    const QDir root(QString::fromUtf8(LINCEU_TEST_SOURCE_ROOT));
    const QRegularExpression banned_calls(
        QStringLiteral("\\b(gets|sprintf|vsprintf|strcpy|strcat|wcscpy|wcscat)\\s*\\("));

    QDirIterator it(root.filePath(QStringLiteral("source")),
                    {QStringLiteral("*.cpp"), QStringLiteral("*.h")},
                    QDir::Files | QDir::NoSymLinks,
                    QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString path = it.next();
        QFile f(path);
        QVERIFY(f.open(QIODevice::ReadOnly | QIODevice::Text));
        const QString stripped = strip_cpp_comments_and_strings(QString::fromUtf8(f.readAll()));
        const QRegularExpressionMatch m = banned_calls.match(stripped);
        QVERIFY2(!m.hasMatch(),
                 qPrintable(QStringLiteral("Banned unsafe C API '%1' detected in %2").arg(m.captured(0), path)));
    }
}

void TestRepoIntegrityCompliance::test_removed_legacy_artifacts_and_cmake_refactor() {
    const QDir root(QString::fromUtf8(LINCEU_TEST_SOURCE_ROOT));
    QVERIFY(!QFileInfo::exists(root.filePath(QStringLiteral("mocks"))));
    QVERIFY(!QFileInfo::exists(root.filePath(QStringLiteral("cmake/gerar_distribuicoes_limpas.ps1"))));
    QVERIFY(QFileInfo::exists(root.filePath(QStringLiteral("cmake/gerar_distribuicoes_limpas.cmake"))));
}

QTEST_MAIN(TestRepoIntegrityCompliance)
#include "test_repo_integrity_compliance.moc"
