// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QDialog>

class QLabel;
class QPushButton;
class QTableWidget;

namespace source::security::ui {

class AlertCenterDialog : public QDialog {
    Q_OBJECT
public:
    explicit AlertCenterDialog(QWidget* parent, QObject* interface_obj);
    ~AlertCenterDialog() override = default;

public slots:
    void refresh_data();
    void refresh_texts();

private:
    void finish_refresh(const QVariantList& rows, bool replace_all, quint64 request_id);
    void apply_rows(const QVariantList& rows, bool replace_all);

    QObject* interface_;
    QObject* loc_;
    QLabel* summary_label_;
    QTableWidget* table_;
    QPushButton* refresh_button_;
    QPushButton* close_button_;
    bool refresh_pending_;
    bool initialized_;
    bool refresh_inflight_;
    quint64 refresh_request_id_;
    qint64 last_alert_id_;
};

}  // namespace source::security::ui
