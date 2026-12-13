// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QByteArray>
#include <QString>
#include <QVariantMap>

#include <expected>

namespace source::security {

[[nodiscard]] bool is_quarantine_blob_protected(const QByteArray& data);
[[nodiscard]] std::expected<QByteArray, QString> protect_quarantine_blob(const QByteArray& plain_data);
[[nodiscard]] std::expected<QByteArray, QString> unprotect_quarantine_blob(const QByteArray& stored_data);

class QuarentenaManager {
public:
    explicit QuarentenaManager(const QString& storage_root = QString());

    void set_storage_root(const QString& storage_root);
    void ensure_schema(const QString& db_path) const;
    QVariantMap process(const QVariantMap& evento, const QVariantMap& contexto) const;

private:
    QString storage_root_;
};

}  // namespace source::security
