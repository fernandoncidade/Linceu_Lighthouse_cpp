// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QDialog>
#include <QString>

class QCheckBox;
class QComboBox;
class QLabel;
class QPushButton;
class QTabWidget;
class QTextBrowser;
class QTranslator;

namespace source::ui::GerenciamentoMenusUI {

inline constexpr const char* kCurrentTermsVersion = "2026.12.1.0";

[[nodiscard]] bool has_accepted_current_terms();
[[nodiscard]] bool ensure_eula_consent_accepted(QWidget* parent = nullptr);

class EulaConsentDialog final : public QDialog {
    Q_OBJECT

public:
    explicit EulaConsentDialog(QWidget* parent = nullptr);
    ~EulaConsentDialog() override;

    [[nodiscard]] QString selected_language() const;

private slots:
    void on_language_changed(int index);
    void on_accept_clicked();

private:
    void load_dialog_translator(const QString& lang);
    void apply_translations();

    QLabel* title_label_;
    QLabel* language_label_;
    QComboBox* language_combo_;
    QLabel* summary_label_;
    QTabWidget* tabs_;
    QTextBrowser* eula_browser_;
    QTextBrowser* privacy_browser_;
    QCheckBox* accept_checkbox_;
    QPushButton* decline_button_;
    QPushButton* accept_button_;
    QTranslator* translator_;
    QString current_language_;
};

}  // namespace source::ui::GerenciamentoMenusUI
