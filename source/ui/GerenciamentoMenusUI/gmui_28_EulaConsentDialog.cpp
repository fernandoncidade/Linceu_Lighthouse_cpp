// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gmui_28_EulaConsentDialog.h"

#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLocale>
#include <QPushButton>
#include <QTabWidget>
#include <QTextBrowser>
#include <QTranslator>
#include <QVBoxLayout>

#include "source/ui/GerenciamentoLocalizadorQt/glqt_08_salvar_preferencia_idioma.h"
#include "source/ui/ui_14_OpcoesSobre.h"
#include "source/utils/CaminhoPersistenteUtils.h"
#include "source/utils/LogManager.h"

namespace source::ui::GerenciamentoMenusUI {
namespace {

QString translate_key_with_fallback(const char* key, const QString& fallback) {
    const QString translated = QCoreApplication::translate("LinceuLighthouse", key);
    if (!translated.isEmpty() && translated != QString::fromUtf8(key)) {
        return translated;
    }
    return fallback;
}

QString find_qm_file_for_language(const QString& lang) {
    const QString file_name = QStringLiteral("linceu_%1.qm").arg(lang);
    const QString app_dir = QDir(QCoreApplication::applicationDirPath()).absolutePath();
    const QString parent_dir = QDir(app_dir + QStringLiteral("/..")).absolutePath();
    const QString grandparent_dir = QDir(parent_dir + QStringLiteral("/..")).absolutePath();
    const QStringList candidate_dirs = {
        QDir(app_dir).filePath(QStringLiteral("source/locale")),
        QDir(app_dir).filePath(QStringLiteral("locale")),
        QDir(parent_dir).filePath(QStringLiteral("source/locale")),
        QDir(parent_dir).filePath(QStringLiteral("locale")),
        QDir(grandparent_dir).filePath(QStringLiteral("source/locale")),
        QDir(grandparent_dir).filePath(QStringLiteral("locale")),
    };
    for (const QString& dir_path : candidate_dirs) {
        const QString full_path = QDir(dir_path).filePath(file_name);
        if (QFileInfo::exists(full_path)) {
            return full_path;
        }
    }
    return {};
}

QString normalize_supported_language(const QString& candidate) {
    const QString trimmed = candidate.trimmed();
    if (trimmed == QStringLiteral("pt_BR") || trimmed == QStringLiteral("en_US") ||
        trimmed == QStringLiteral("es_ES") || trimmed == QStringLiteral("fr_FR") ||
        trimmed == QStringLiteral("it_IT") || trimmed == QStringLiteral("de_DE")) {
        return trimmed;
    }
    if (trimmed.startsWith(QStringLiteral("pt"), Qt::CaseInsensitive)) return QStringLiteral("pt_BR");
    if (trimmed.startsWith(QStringLiteral("es"), Qt::CaseInsensitive)) return QStringLiteral("es_ES");
    if (trimmed.startsWith(QStringLiteral("fr"), Qt::CaseInsensitive)) return QStringLiteral("fr_FR");
    if (trimmed.startsWith(QStringLiteral("it"), Qt::CaseInsensitive)) return QStringLiteral("it_IT");
    if (trimmed.startsWith(QStringLiteral("de"), Qt::CaseInsensitive)) return QStringLiteral("de_DE");
    return QStringLiteral("en_US");
}

QString consent_file_path() {
    return QDir(source::utils::obter_caminho_persistente()).filePath(QStringLiteral("legal_consent.json"));
}

QString detect_initial_language() {
    const QString lang_path =
        QDir(source::utils::obter_caminho_persistente()).filePath(QStringLiteral("language_config.json"));
    QFile file(lang_path);
    if (file.exists() && file.open(QIODevice::ReadOnly)) {
        const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        file.close();
        if (doc.isObject()) {
            const QString saved = doc.object().value(QStringLiteral("idioma")).toString();
            if (!saved.isEmpty()) {
                return normalize_supported_language(saved);
            }
        }
    }
    return normalize_supported_language(QLocale::system().name());
}

QString terms_text_for_language(const QString& lang) {
    QString raw;
    if (lang == QStringLiteral("pt_BR")) raw = source::ui::OpcoesSobre::LICENSE_TEXT_PT_BR;
    else if (lang == QStringLiteral("es_ES")) raw = source::ui::OpcoesSobre::LICENSE_TEXT_ES_ES;
    else if (lang == QStringLiteral("fr_FR")) raw = source::ui::OpcoesSobre::LICENSE_TEXT_FR_FR;
    else if (lang == QStringLiteral("it_IT")) raw = source::ui::OpcoesSobre::LICENSE_TEXT_IT_IT;
    else if (lang == QStringLiteral("de_DE")) raw = source::ui::OpcoesSobre::LICENSE_TEXT_DE_DE;
    else raw = source::ui::OpcoesSobre::LICENSE_TEXT_EN_US;

    if (raw.trimmed().isEmpty()) {
        return source::ui::OpcoesSobre::build_fork_neutral_placeholder(QStringLiteral("eula"), lang);
    }
    return raw;
}

QString privacy_text_for_language(const QString& lang) {
    QString raw;
    if (lang == QStringLiteral("pt_BR")) raw = source::ui::OpcoesSobre::PRIVACY_POLICY_PT_BR;
    else if (lang == QStringLiteral("es_ES")) raw = source::ui::OpcoesSobre::PRIVACY_POLICY_ES_ES;
    else if (lang == QStringLiteral("fr_FR")) raw = source::ui::OpcoesSobre::PRIVACY_POLICY_FR_FR;
    else if (lang == QStringLiteral("it_IT")) raw = source::ui::OpcoesSobre::PRIVACY_POLICY_IT_IT;
    else if (lang == QStringLiteral("de_DE")) raw = source::ui::OpcoesSobre::PRIVACY_POLICY_DE_DE;
    else raw = source::ui::OpcoesSobre::PRIVACY_POLICY_EN_US;

    if (raw.trimmed().isEmpty()) {
        return source::ui::OpcoesSobre::build_fork_neutral_placeholder(QStringLiteral("privacy"), lang);
    }
    return raw;
}

bool save_consent_record(const QString& language) {
    const QString path = consent_file_path();
    const QFileInfo info(path);
    QDir().mkpath(info.absolutePath());

    QJsonObject obj;
    obj.insert(QStringLiteral("accepted"), true);
    obj.insert(QStringLiteral("terms_version"), QString::fromUtf8(kCurrentTermsVersion));
    obj.insert(QStringLiteral("language"), language);
    obj.insert(QStringLiteral("accepted_at_utc"),
               QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs));
    obj.insert(QStringLiteral("official_assets"), source::ui::OpcoesSobre::has_official_legal_assets());

    QFile out(path);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        source::utils::LogManager::get_logger().warning(
            QStringLiteral("Falha ao gravar registro de consentimento legal em %1").arg(path));
        return false;
    }
    out.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
    out.close();
    return true;
}

}  // namespace

bool has_accepted_current_terms() {
    if (qEnvironmentVariable("LINCEU_ACCEPT_EULA_AUTO") == QStringLiteral("1")) {
        return true;
    }

    const QString path = consent_file_path();
    QFile file(path);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return false;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    if (!doc.isObject()) {
        return false;
    }

    const QJsonObject obj = doc.object();
    return obj.value(QStringLiteral("accepted")).toBool(false) &&
           obj.value(QStringLiteral("terms_version")).toString() == QString::fromUtf8(kCurrentTermsVersion);
}

bool ensure_eula_consent_accepted(QWidget* parent) {
    if (has_accepted_current_terms()) {
        return true;
    }

    EulaConsentDialog dialog(parent);
    return dialog.exec() == QDialog::Accepted;
}

EulaConsentDialog::EulaConsentDialog(QWidget* parent)
    : QDialog(parent),
      title_label_(nullptr),
      language_label_(nullptr),
      language_combo_(nullptr),
      summary_label_(nullptr),
      tabs_(nullptr),
      eula_browser_(nullptr),
      privacy_browser_(nullptr),
      accept_checkbox_(nullptr),
      decline_button_(nullptr),
      accept_button_(nullptr),
      translator_(new QTranslator(this)),
      current_language_(detect_initial_language()) {
    source::ui::OpcoesSobre::carregar_conteudos();
    load_dialog_translator(current_language_);

    setModal(true);
    setMinimumSize(720, 520);
    resize(860, 660);

    auto* main_layout = new QVBoxLayout(this);
    main_layout->setContentsMargins(16, 14, 16, 14);
    main_layout->setSpacing(10);

    auto* top_bar = new QHBoxLayout();
    title_label_ = new QLabel(this);
    QFont title_font = title_label_->font();
    title_font.setPointSize(title_font.pointSize() + 2);
    title_font.setBold(true);
    title_label_->setFont(title_font);
    title_label_->setWordWrap(true);
    top_bar->addWidget(title_label_, 1);

    language_label_ = new QLabel(this);
    language_combo_ = new QComboBox(this);
    language_combo_->addItem(QStringLiteral("Português (Brasil)"), QStringLiteral("pt_BR"));
    language_combo_->addItem(QStringLiteral("English (US)"), QStringLiteral("en_US"));
    language_combo_->addItem(QStringLiteral("Español (ES)"), QStringLiteral("es_ES"));
    language_combo_->addItem(QStringLiteral("Français (FR)"), QStringLiteral("fr_FR"));
    language_combo_->addItem(QStringLiteral("Italiano (IT)"), QStringLiteral("it_IT"));
    language_combo_->addItem(QStringLiteral("Deutsch (DE)"), QStringLiteral("de_DE"));
    const int initial_idx = language_combo_->findData(current_language_);
    if (initial_idx >= 0) {
        language_combo_->setCurrentIndex(initial_idx);
    }
    top_bar->addWidget(language_label_);
    top_bar->addWidget(language_combo_);
    main_layout->addLayout(top_bar);

    summary_label_ = new QLabel(this);
    summary_label_->setWordWrap(true);
    summary_label_->setStyleSheet(
        QStringLiteral("padding: 8px; border: 1px solid palette(mid); border-radius: 4px;"));
    main_layout->addWidget(summary_label_);

    tabs_ = new QTabWidget(this);
    eula_browser_ = new QTextBrowser(this);
    eula_browser_->setOpenExternalLinks(true);
    privacy_browser_ = new QTextBrowser(this);
    privacy_browser_->setOpenExternalLinks(true);
    tabs_->addTab(eula_browser_, QString());
    tabs_->addTab(privacy_browser_, QString());
    main_layout->addWidget(tabs_, 1);

    accept_checkbox_ = new QCheckBox(this);
    accept_checkbox_->setChecked(false);
    main_layout->addWidget(accept_checkbox_);

    auto* buttons_layout = new QHBoxLayout();
    buttons_layout->addStretch(1);
    decline_button_ = new QPushButton(this);
    accept_button_ = new QPushButton(this);
    accept_button_->setDefault(true);
    accept_button_->setEnabled(false);
    buttons_layout->addWidget(decline_button_);
    buttons_layout->addWidget(accept_button_);
    main_layout->addLayout(buttons_layout);

    connect(language_combo_, &QComboBox::currentIndexChanged, this, &EulaConsentDialog::on_language_changed);
    connect(accept_checkbox_, &QCheckBox::toggled, accept_button_, &QPushButton::setEnabled);
    connect(decline_button_, &QPushButton::clicked, this, &QDialog::reject);
    connect(accept_button_, &QPushButton::clicked, this, &EulaConsentDialog::on_accept_clicked);

    apply_translations();
}

EulaConsentDialog::~EulaConsentDialog() {
    if (QCoreApplication::instance() != nullptr && translator_ != nullptr) {
        QCoreApplication::removeTranslator(translator_);
    }
}

void EulaConsentDialog::load_dialog_translator(const QString& lang) {
    auto* app = QCoreApplication::instance();
    if (app == nullptr || translator_ == nullptr) {
        return;
    }
    app->removeTranslator(translator_);
    const QString qm_path = find_qm_file_for_language(lang);
    if (!qm_path.isEmpty() && translator_->load(qm_path)) {
        app->installTranslator(translator_);
    }
    QLocale::setDefault(QLocale(lang));
}

QString EulaConsentDialog::selected_language() const { return current_language_; }

void EulaConsentDialog::on_language_changed(int index) {
    const QString lang = language_combo_->itemData(index).toString();
    if (!lang.isEmpty()) {
        current_language_ = lang;
        load_dialog_translator(current_language_);
        apply_translations();
    }
}

void EulaConsentDialog::on_accept_clicked() {
    if (!accept_checkbox_->isChecked()) {
        return;
    }
    source::ui::GerenciamentoLocalizadorQt::salvar_preferencia_idioma(nullptr, current_language_);
    save_consent_record(current_language_);
    accept();
}

void EulaConsentDialog::apply_translations() {
    const QString terms_version = QString::fromUtf8(kCurrentTermsVersion);
    setWindowTitle(translate_key_with_fallback(
        "eula_consent_window_title",
        QStringLiteral("Linceu Lighthouse — Terms of Use and Privacy")));
    title_label_->setText(translate_key_with_fallback(
        "eula_consent_header_title",
        QStringLiteral("LINCEU LIGHTHOUSE — Required Terms Acceptance (Version %1)"))
                              .arg(terms_version));
    language_label_->setText(
        translate_key_with_fallback("eula_consent_language_label", QStringLiteral("Language:")));
    summary_label_->setText(translate_key_with_fallback(
        "eula_consent_summary_text",
        QStringLiteral("Before starting monitoring, please review the Terms of Use (EULA / License) and "
                       "Privacy Policy. Linceu Lighthouse runs 100% locally as an auxiliary file auditing "
                       "and security utility (new logical-quarantine snapshots are protected with Windows "
                       "DPAPI without deleting original files; it does not replace antivirus/EDR or "
                       "certified legal forensics).")));
    tabs_->setTabText(0, translate_key_with_fallback(
                             "eula_consent_tab_terms", QStringLiteral("Terms of Use / License")));
    tabs_->setTabText(1, translate_key_with_fallback(
                             "eula_consent_tab_privacy", QStringLiteral("Privacy Policy")));
    accept_checkbox_->setText(translate_key_with_fallback(
        "eula_consent_checkbox_text",
        QStringLiteral("I have read, understood, and agree to the Terms of Use and Privacy Policy, "
                       "including the auxiliary non-forensic scope of this software.")));
    decline_button_->setText(translate_key_with_fallback(
        "eula_consent_decline_button", QStringLiteral("Decline and Exit")));
    accept_button_->setText(translate_key_with_fallback(
        "eula_consent_accept_button", QStringLiteral("Accept and Continue")));

    eula_browser_->setPlainText(terms_text_for_language(current_language_));
    privacy_browser_->setPlainText(privacy_text_for_language(current_language_));
}

}  // namespace source::ui::GerenciamentoMenusUI
