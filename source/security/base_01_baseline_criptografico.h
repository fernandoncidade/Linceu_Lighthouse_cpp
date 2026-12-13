// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>
#include <QVariantMap>

#include <expected>

namespace source::security {

struct FileCryptoAnalysis {
    QString sha256;
    double shannon_entropy = 0.0;
    bool high_entropy = false;
};

class BaselineCriptografico {
public:
    explicit BaselineCriptografico(const QString& storage_root = QString());

    void set_storage_root(const QString& storage_root);
    void ensure_schema(const QString& db_path) const;
    QVariantMap enrich(const QVariantMap& evento, const QVariantMap& contexto) const;
    void clear_runtime_cache() const;

    [[nodiscard]] static std::expected<FileCryptoAnalysis, QString> analyze_file_crypto(const QString& path);
    [[nodiscard]] static std::expected<QString, QString> compute_sha256_expected(const QString& path);

private:
    QString storage_root_;
};

}  // namespace source::security
