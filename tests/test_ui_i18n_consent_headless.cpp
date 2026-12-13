// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPushButton>
#include <QSet>
#include <QSignalSpy>
#include <QString>
#include <QStringList>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QtTest>

#include "common/test_helpers.h"
#include "source/security/secore_04_traduzir_strings_ui.h"
#include "source/ui/GerenciamentoMenusUI/gmui_28_EulaConsentDialog.h"
#include "source/ui/Manual/common_Manual.h"
#include "source/ui/ui_12_LocalizadorQt.h"
#include "source/ui/ui_14_OpcoesSobre.h"
#include "source/ui/ui_15_Manual.h"

class TestUiI18nConsentHeadless : public QObject {
    Q_OBJECT

private slots:
    void test_localizador_qt_all_6_languages_and_new_keys();
    void test_localizador_language_preference_persistence();
    void test_security_ui_string_translator();
    void test_opcoes_sobre_official_assets_and_fork_placeholders();
    void test_eula_consent_dialog_clickwrap_lifecycle();
    void test_eula_auto_accept_env_override();
    void test_manual_documentation_all_6_languages();
};

void TestUiI18nConsentHeadless::test_localizador_qt_all_6_languages_and_new_keys() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    source::ui::LocalizadorQt loc;
    const QVariantMap available = loc.get_idiomas_disponiveis();
    const QStringList expected_langs = {
        QStringLiteral("pt_BR"), QStringLiteral("en_US"), QStringLiteral("es_ES"),
        QStringLiteral("fr_FR"), QStringLiteral("it_IT"), QStringLiteral("de_DE")
    };
    for (const QString& lang : expected_langs) {
        QVERIFY2(available.contains(lang), qPrintable(lang));
    }

    const QStringList required_new_keys = {
        QStringLiteral("security_quarantine_logical_notice"),
        QStringLiteral("eula_consent_window_title"),
        QStringLiteral("eula_consent_header_title"),
        QStringLiteral("eula_consent_language_label"),
        QStringLiteral("eula_consent_summary_text"),
        QStringLiteral("eula_consent_tab_terms"),
        QStringLiteral("eula_consent_tab_privacy"),
        QStringLiteral("eula_consent_checkbox_text"),
        QStringLiteral("eula_consent_decline_button"),
        QStringLiteral("eula_consent_accept_button"),
        QStringLiteral("fork_placeholder_eula"),
        QStringLiteral("fork_placeholder_privacy"),
        QStringLiteral("fork_placeholder_generic"),
        QStringLiteral("security_quarantine_empty_content_error"),
        QStringLiteral("security_quarantine_dpapi_size_limit_error"),
        QStringLiteral("security_quarantine_dpapi_protect_error"),
        QStringLiteral("security_quarantine_dpapi_invalid_size_error"),
        QStringLiteral("security_quarantine_dpapi_unprotect_error"),
        QStringLiteral("security_quarantine_sha256_mismatch_error"),
    };

    // Garante que o primeiro set_idioma tambem dispare transicao real mesmo se o sistema iniciar em pt_BR
    loc.set_idioma(QStringLiteral("en_US"));

    QSignalSpy lang_changed_spy(&loc, &source::ui::LocalizadorQt::idioma_alterado);
    QSignalSpy loaded_spy(&loc, &source::ui::LocalizadorQt::traducoes_carregadas);

    QHash<QString, QString> button_by_lang;
    for (const QString& lang : expected_langs) {
        loc.set_idioma(lang);
        for (const QString& key : required_new_keys) {
            const QString val = loc.get_text(key);
            QVERIFY2(!val.trimmed().isEmpty(), qPrintable(QStringLiteral("Empty key %1 in %2").arg(key, lang)));
            QVERIFY2(val != key, qPrintable(QStringLiteral("Untranslated key %1 in %2").arg(key, lang)));
        }
        button_by_lang.insert(lang, loc.get_text(QStringLiteral("eula_consent_accept_button")));
    }

    QVERIFY(lang_changed_spy.count() >= expected_langs.size());
    QVERIFY(loaded_spy.count() >= expected_langs.size());
    // Confirma que traducoes distintas entre si realmente carregam dinamicamente
    QVERIFY(button_by_lang.value(QStringLiteral("pt_BR")) != button_by_lang.value(QStringLiteral("en_US")));
    QVERIFY(button_by_lang.value(QStringLiteral("en_US")) != button_by_lang.value(QStringLiteral("de_DE")));
}

void TestUiI18nConsentHeadless::test_localizador_language_preference_persistence() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    source::ui::LocalizadorQt loc;
    loc.salvar_preferencia_idioma(QStringLiteral("fr_FR"));
    QCOMPARE(loc.carregar_preferencia_idioma(), QStringLiteral("fr_FR"));

    loc.salvar_preferencia_idioma(QStringLiteral("de_DE"));
    QCOMPARE(loc.carregar_preferencia_idioma(), QStringLiteral("de_DE"));
}

void TestUiI18nConsentHeadless::test_security_ui_string_translator() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    source::ui::LocalizadorQt loc;
    loc.set_idioma(QStringLiteral("en_US"));

    QVERIFY(source::security::is_ui_translatable_field(QStringLiteral("risk_level")));
    QVERIFY(source::security::is_ui_translatable_field(QStringLiteral("baseline_status")));

    const QString risk_crit =
        source::security::traduzir_valor_ui(&loc, QStringLiteral("risk_level"), QStringLiteral("critical"));
    QVERIFY(!risk_crit.trimmed().isEmpty());

    const QString base_changed =
        source::security::traduzir_valor_ui(&loc, QStringLiteral("baseline_status"), QStringLiteral("changed"));
    QVERIFY(!base_changed.trimmed().isEmpty());
}

void TestUiI18nConsentHeadless::test_opcoes_sobre_official_assets_and_fork_placeholders() {
    source::ui::OpcoesSobre::carregar_conteudos();
    QVERIFY(source::ui::OpcoesSobre::has_official_legal_assets());

    QVERIFY(source::ui::OpcoesSobre::GNU_AGPL_V3_LICENSE_TEXT.contains(
        QStringLiteral("GNU AFFERO GENERAL PUBLIC LICENSE")));
    QVERIFY(source::ui::OpcoesSobre::GNU_LGPL_V3_LICENSE_TEXT.contains(
        QStringLiteral("GNU LESSER GENERAL PUBLIC LICENSE")));

    // Notas de lancamento 2026.12.1.0 carregadas nos 6 idiomas
    QVERIFY(source::ui::OpcoesSobre::RELEASE_NOTES_PT_BR.contains(QStringLiteral("2026.12.1.0")));
    QVERIFY(source::ui::OpcoesSobre::RELEASE_NOTES_EN_US.contains(QStringLiteral("2026.12.1.0")));
    QVERIFY(source::ui::OpcoesSobre::RELEASE_NOTES_ES_ES.contains(QStringLiteral("2026.12.1.0")));
    QVERIFY(source::ui::OpcoesSobre::RELEASE_NOTES_FR_FR.contains(QStringLiteral("2026.12.1.0")));
    QVERIFY(source::ui::OpcoesSobre::RELEASE_NOTES_IT_IT.contains(QStringLiteral("2026.12.1.0")));
    QVERIFY(source::ui::OpcoesSobre::RELEASE_NOTES_DE_DE.contains(QStringLiteral("2026.12.1.0")));

    // Placeholders neutros de fork geram texto nao-vazio mencionando AGPL em todos os idiomas/secoes
    const QStringList langs = {
        QStringLiteral("pt_BR"), QStringLiteral("en_US"), QStringLiteral("es_ES"),
        QStringLiteral("fr_FR"), QStringLiteral("it_IT"), QStringLiteral("de_DE")
    };
    const QStringList sections = {
        QStringLiteral("eula"), QStringLiteral("privacy"), QStringLiteral("about"),
        QStringLiteral("history"), QStringLiteral("notices")
    };
    for (const QString& lang : langs) {
        for (const QString& sec : sections) {
            const QString placeholder = source::ui::OpcoesSobre::build_fork_neutral_placeholder(sec, lang);
            QVERIFY2(placeholder.size() > 40, qPrintable(QStringLiteral("%1/%2").arg(lang, sec)));
            if (sec == QStringLiteral("privacy")) {
                QVERIFY2(placeholder.contains(QStringLiteral("Privac"), Qt::CaseInsensitive) ||
                             placeholder.contains(QStringLiteral("Confidentialit"), Qt::CaseInsensitive) ||
                             placeholder.contains(QStringLiteral("Datenschutz"), Qt::CaseInsensitive),
                         qPrintable(QStringLiteral("Missing privacy notice wording in %1/%2").arg(lang, sec)));
            } else {
                QVERIFY2(placeholder.contains(QStringLiteral("AGPL")),
                         qPrintable(QStringLiteral("Missing AGPL reference in %1/%2").arg(lang, sec)));
            }
        }
    }
}

void TestUiI18nConsentHeadless::test_eula_consent_dialog_clickwrap_lifecycle() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const bool had_auto = qEnvironmentVariableIsSet("LINCEU_ACCEPT_EULA_AUTO");
    const QByteArray prev_auto = qgetenv("LINCEU_ACCEPT_EULA_AUTO");
    qunsetenv("LINCEU_ACCEPT_EULA_AUTO");

    const auto restore_env = [&]() {
        if (had_auto) {
            qputenv("LINCEU_ACCEPT_EULA_AUTO", prev_auto);
        } else {
            qunsetenv("LINCEU_ACCEPT_EULA_AUTO");
        }
    };

    QVERIFY(!source::ui::GerenciamentoMenusUI::has_accepted_current_terms());
    const QString consent_path = QDir(sandbox.linceu_app_data_dir()).filePath(QStringLiteral("legal_consent.json"));
    QVERIFY(!QFileInfo::exists(consent_path));

    // 1) Fluxo de Recusa: botao aceitar inicia desabilitado e Decline fecha rejeitando sem criar arquivo
    {
        source::ui::GerenciamentoMenusUI::EulaConsentDialog dlg;
        auto* combo = dlg.findChild<QComboBox*>();
        auto* check = dlg.findChild<QCheckBox*>();
        auto* tabs = dlg.findChild<QTabWidget*>();
        const QList<QPushButton*> buttons = dlg.findChildren<QPushButton*>();
        QVERIFY(combo != nullptr);
        QVERIFY(check != nullptr);
        QVERIFY(tabs != nullptr);
        QCOMPARE(combo->count(), 6);
        QCOMPARE(tabs->count(), 2);
        QVERIFY(!check->isChecked());

        QPushButton* accept_btn = nullptr;
        QPushButton* decline_btn = nullptr;
        for (QPushButton* btn : buttons) {
            if (btn->isDefault()) {
                accept_btn = btn;
            } else {
                decline_btn = btn;
            }
        }
        QVERIFY(accept_btn != nullptr && decline_btn != nullptr);
        QVERIFY(!accept_btn->isEnabled());
        QVERIFY(decline_btn->isEnabled());

        // Alterna idioma ao vivo e verifica traducao dinamica dos widgets
        const int en_idx = combo->findData(QStringLiteral("en_US"));
        const int de_idx = combo->findData(QStringLiteral("de_DE"));
        QVERIFY(en_idx >= 0 && de_idx >= 0);
        combo->setCurrentIndex(en_idx);
        const QString accept_en = accept_btn->text();
        combo->setCurrentIndex(de_idx);
        const QString accept_de = accept_btn->text();
        QVERIFY(accept_en != accept_de);

        // Textos de EULA e Privacidade carregados nas abas
        const auto browsers = dlg.findChildren<QTextBrowser*>();
        QCOMPARE(browsers.size(), 2);
        QVERIFY(browsers.at(0)->toPlainText().size() > 100);
        QVERIFY(browsers.at(1)->toPlainText().size() > 100);

        decline_btn->click();
        QCOMPARE(dlg.result(), static_cast<int>(QDialog::Rejected));
        QVERIFY(!QFileInfo::exists(consent_path));
        QVERIFY(!source::ui::GerenciamentoMenusUI::has_accepted_current_terms());
    }

    // 2) Fluxo de Aceite clickwrap: marcar checkbox habilita aceite e persiste legal_consent.json valido
    {
        source::ui::GerenciamentoMenusUI::EulaConsentDialog dlg;
        auto* combo = dlg.findChild<QComboBox*>();
        auto* check = dlg.findChild<QCheckBox*>();
        QPushButton* accept_btn = nullptr;
        for (QPushButton* btn : dlg.findChildren<QPushButton*>()) {
            if (btn->isDefault()) {
                accept_btn = btn;
                break;
            }
        }
        QVERIFY(combo != nullptr && check != nullptr && accept_btn != nullptr);

        const int pt_idx = combo->findData(QStringLiteral("pt_BR"));
        QVERIFY(pt_idx >= 0);
        combo->setCurrentIndex(pt_idx);

        check->setChecked(true);
        QVERIFY(accept_btn->isEnabled());
        check->setChecked(false);
        QVERIFY(!accept_btn->isEnabled());
        check->setChecked(true);
        QVERIFY(accept_btn->isEnabled());

        accept_btn->click();
        QCOMPARE(dlg.result(), static_cast<int>(QDialog::Accepted));
    }

    QVERIFY(QFileInfo::exists(consent_path));
    QVERIFY(source::ui::GerenciamentoMenusUI::has_accepted_current_terms());

    QFile consent_file(consent_path);
    QVERIFY(consent_file.open(QIODevice::ReadOnly));
    const QJsonDocument doc = QJsonDocument::fromJson(consent_file.readAll());
    QVERIFY(doc.isObject());
    const QJsonObject obj = doc.object();
    QCOMPARE(obj.value(QStringLiteral("accepted")).toBool(false), true);
    QCOMPARE(obj.value(QStringLiteral("terms_version")).toString(),
             QString::fromUtf8(source::ui::GerenciamentoMenusUI::kCurrentTermsVersion));
    QCOMPARE(obj.value(QStringLiteral("language")).toString(), QStringLiteral("pt_BR"));
    QVERIFY(!obj.value(QStringLiteral("accepted_at_utc")).toString().isEmpty());

    restore_env();
}

void TestUiI18nConsentHeadless::test_eula_auto_accept_env_override() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const bool had_auto = qEnvironmentVariableIsSet("LINCEU_ACCEPT_EULA_AUTO");
    const QByteArray prev_auto = qgetenv("LINCEU_ACCEPT_EULA_AUTO");

    qunsetenv("LINCEU_ACCEPT_EULA_AUTO");
    QVERIFY(!source::ui::GerenciamentoMenusUI::has_accepted_current_terms());

    qputenv("LINCEU_ACCEPT_EULA_AUTO", "1");
    QVERIFY(source::ui::GerenciamentoMenusUI::has_accepted_current_terms());
    QVERIFY(source::ui::GerenciamentoMenusUI::ensure_eula_consent_accepted(nullptr));

    if (had_auto) {
        qputenv("LINCEU_ACCEPT_EULA_AUTO", prev_auto);
    } else {
        qunsetenv("LINCEU_ACCEPT_EULA_AUTO");
    }
}

void TestUiI18nConsentHeadless::test_manual_documentation_all_6_languages() {
    QCOMPARE(source::ui::manual::normalize_language(QStringLiteral("pt-BR")), QStringLiteral("pt_BR"));
    QCOMPARE(source::ui::manual::normalize_language(QStringLiteral("en")), QStringLiteral("en_US"));
    QCOMPARE(source::ui::manual::normalize_language(QStringLiteral("de")), QStringLiteral("de_DE"));

    const QStringList langs = {
        QStringLiteral("pt_BR"), QStringLiteral("en_US"), QStringLiteral("es_ES"),
        QStringLiteral("fr_FR"), QStringLiteral("it_IT"), QStringLiteral("de_DE")
    };

    for (const QString& lang : langs) {
        const QString title = source::ui::manual::get_manual_title(lang);
        QVERIFY(!title.trimmed().isEmpty());

        const auto sections = source::ui::manual::get_manual_document(lang);
        QVERIFY2(sections.size() >= 3, qPrintable(lang));

        QSet<QString> ids;
        for (const auto& sec : sections) {
            QVERIFY(!sec.id.isEmpty());
            QVERIFY(!ids.contains(sec.id));
            ids.insert(sec.id);
        }

        const auto [blocks, ordered_ids] = source::ui::manual::get_manual_blocks(lang);
        QVERIFY(!blocks.empty());
        QCOMPARE(ordered_ids.size(), static_cast<qsizetype>(sections.size()));

        const auto [text, positions, pos_ids] = source::ui::manual::get_manual_text_with_positions(lang);
        QVERIFY(text.size() > 200);
        QCOMPARE(pos_ids.size(), static_cast<qsizetype>(sections.size()));
        for (const QString& sid : pos_ids) {
            QVERIFY(positions.contains(sid));
            QVERIFY(positions.value(sid) >= 0 && positions.value(sid) < text.size());
        }

        const auto shortcuts = source::ui::manual::shortcut_entries(lang);
        QVERIFY(!shortcuts.empty());
    }
}

int main(int argc, char* argv[]) {
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }
    linceu::test::ScopedLocalAppData pre_app_sandbox;
    QApplication app(argc, argv);
    TestUiI18nConsentHeadless tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "test_ui_i18n_consent_headless.moc"
