// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "quar_01_quarentena.h"

#include <QByteArrayView>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QCryptographicHash>
#include <QSqlQuery>

#include <array>
#include <cstring>
#include <limits>
#include <string_view>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wincrypt.h>
#endif

#include "source/security/secore_01_postgres_utils.h"
#include "source/security/secore_05_SecurityDbWriter.h"
#include "source/utils/Cpp23ModernCore.h"

namespace source::security {
namespace {

constexpr std::string_view kDpapiBlobMagic = "LNQDPAPI1";
constexpr std::string_view kDpapiBlobEntropy = "LinceuLighthouse.QuarantineBlob.v1";

QString translate_quarantine(const char* key, const QString& fallback) {
    const QString translated = QCoreApplication::translate("LinceuLighthouse", key);
    return (translated.isEmpty() || translated == QString::fromUtf8(key)) ? fallback : translated;
}

constexpr auto kQuarantineExts = std::to_array<std::string_view>({
    "bat", "cmd", "dll", "exe", "js", "msi", "ps1", "vbs"
});
static_assert(linceu::cxx23::is_strictly_sorted_lowercase(kQuarantineExts));

bool is_script_or_executable(const QString& name) {
    std::array<char, 64> scratch{};
    const std::string_view ext = linceu::cxx23::extract_lower_ext_ascii(name, scratch);
    return linceu::cxx23::binary_search_ext(kQuarantineExts, ext);
}

QString quarantine_reference(const QString& original_path, const QString& sha256,
                             const QString& created_at) {
    const QByteArray digest = QCryptographicHash::hash(
        (original_path + QStringLiteral("::") + sha256 + QStringLiteral("::") + created_at).toUtf8(),
        QCryptographicHash::Sha1).toHex();
    return QStringLiteral("sqlite://security_quarantine/%1").arg(QString::fromLatin1(digest));
}

}  // namespace

bool is_quarantine_blob_protected(const QByteArray& data) {
    return data.size() > static_cast<qsizetype>(kDpapiBlobMagic.size()) &&
           data.startsWith(QByteArrayView(kDpapiBlobMagic.data(), static_cast<qsizetype>(kDpapiBlobMagic.size())));
}

std::expected<QByteArray, QString> protect_quarantine_blob(const QByteArray& plain_data) {
    if (plain_data.isEmpty()) {
        return std::unexpected(translate_quarantine(
            "security_quarantine_empty_content_error",
            QStringLiteral("Não é possível proteger conteúdo vazio na quarentena lógica.")));
    }
    if (is_quarantine_blob_protected(plain_data)) {
        return plain_data;
    }

#ifdef _WIN32
    if (plain_data.size() > static_cast<qsizetype>(std::numeric_limits<DWORD>::max())) {
        return std::unexpected(translate_quarantine(
            "security_quarantine_dpapi_size_limit_error",
            QStringLiteral("Snapshot excede o limite máximo suportado pela DPAPI.")));
    }

    DATA_BLOB in_blob{};
    in_blob.cbData = static_cast<DWORD>(plain_data.size());
    in_blob.pbData = reinterpret_cast<BYTE*>(const_cast<char*>(plain_data.constData()));

    DATA_BLOB entropy_blob{};
    entropy_blob.cbData = static_cast<DWORD>(kDpapiBlobEntropy.size());
    entropy_blob.pbData = reinterpret_cast<BYTE*>(const_cast<char*>(kDpapiBlobEntropy.data()));

    DATA_BLOB out_blob{};
    if (!CryptProtectData(&in_blob,
                          L"LinceuLighthouseQuarantineBlob",
                          &entropy_blob,
                          nullptr,
                          nullptr,
                          CRYPTPROTECT_UI_FORBIDDEN,
                          &out_blob)) {
        const DWORD err = GetLastError();
        return std::unexpected(
            translate_quarantine(
                "security_quarantine_dpapi_protect_error",
                QStringLiteral("Falha ao proteger blob de quarentena via Windows DPAPI (erro %1)."))
                .arg(err));
    }

    QByteArray protected_payload;
    protected_payload.reserve(static_cast<qsizetype>(kDpapiBlobMagic.size()) +
                              static_cast<qsizetype>(out_blob.cbData));
    protected_payload.append(kDpapiBlobMagic.data(), static_cast<qsizetype>(kDpapiBlobMagic.size()));
    protected_payload.append(reinterpret_cast<const char*>(out_blob.pbData),
                             static_cast<qsizetype>(out_blob.cbData));
    LocalFree(out_blob.pbData);
    return protected_payload;
#else
    return plain_data;
#endif
}

std::expected<QByteArray, QString> unprotect_quarantine_blob(const QByteArray& stored_data) {
    if (stored_data.isEmpty()) {
        return std::unexpected(QStringLiteral("Arquivo em quarentena não está mais disponível."));
    }
    if (!is_quarantine_blob_protected(stored_data)) {
        // Blobs legados anteriores à proteção DPAPI permanecem legíveis por compatibilidade.
        return stored_data;
    }

#ifdef _WIN32
    const qsizetype prefix_len = static_cast<qsizetype>(kDpapiBlobMagic.size());
    const qsizetype cipher_len = stored_data.size() - prefix_len;
    if (cipher_len <= 0 || cipher_len > static_cast<qsizetype>(std::numeric_limits<DWORD>::max())) {
        return std::unexpected(translate_quarantine(
            "security_quarantine_dpapi_invalid_size_error",
            QStringLiteral("Blob protegido em quarentena possui tamanho inválido.")));
    }

    DATA_BLOB in_blob{};
    in_blob.cbData = static_cast<DWORD>(cipher_len);
    in_blob.pbData = reinterpret_cast<BYTE*>(const_cast<char*>(stored_data.constData() + prefix_len));

    DATA_BLOB entropy_blob{};
    entropy_blob.cbData = static_cast<DWORD>(kDpapiBlobEntropy.size());
    entropy_blob.pbData = reinterpret_cast<BYTE*>(const_cast<char*>(kDpapiBlobEntropy.data()));

    DATA_BLOB out_blob{};
    if (!CryptUnprotectData(&in_blob,
                            nullptr,
                            &entropy_blob,
                            nullptr,
                            nullptr,
                            CRYPTPROTECT_UI_FORBIDDEN,
                            &out_blob)) {
        const DWORD err = GetLastError();
        return std::unexpected(
            translate_quarantine(
                "security_quarantine_dpapi_unprotect_error",
                QStringLiteral("Falha ao decifrar blob da quarentena via Windows DPAPI (erro %1). "
                               "Verifique se a restauração ocorre no mesmo usuário/máquina do Windows."))
                .arg(err));
    }

    QByteArray plain_payload(reinterpret_cast<const char*>(out_blob.pbData),
                             static_cast<qsizetype>(out_blob.cbData));
    LocalFree(out_blob.pbData);
    return plain_payload;
#else
    return stored_data;
#endif
}

QuarentenaManager::QuarentenaManager(const QString& storage_root) : storage_root_(storage_root) {}

void QuarentenaManager::set_storage_root(const QString& storage_root) { storage_root_ = storage_root; }

void QuarentenaManager::ensure_schema(const QString& db_path) const {
    Q_UNUSED(db_path)

    QSqlDatabase db = source::security::pg::open_database(QStringLiteral("quarantine_schema"));
    if (!db.isValid() || !db.isOpen()) {
        return;
    }

    QSqlQuery query(db);
    query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS security_quarantine ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "created_at TEXT, "
        "evidence_id TEXT, "
        "original_path TEXT, "
        "quarantine_path TEXT, "
        "quarantine_blob BLOB, "
        "original_name TEXT, "
        "sha256 TEXT, "
        "status TEXT, "
        "blob_state TEXT, "
        "blob_size_b BIGINT, "
        "blob_updated_at TEXT)"));
    query.exec(QStringLiteral(
        "CREATE TABLE IF NOT EXISTS security_quarantine_blobs ("
        "quarantine_path TEXT PRIMARY KEY, "
        "original_name TEXT, "
        "blob_content BLOB, "
        "size_b BIGINT, "
        "created_at TEXT)"));
    query.exec(QStringLiteral("ALTER TABLE security_quarantine ADD COLUMN blob_state TEXT"));
    query.exec(QStringLiteral("ALTER TABLE security_quarantine ADD COLUMN blob_size_b BIGINT"));
    query.exec(QStringLiteral("ALTER TABLE security_quarantine ADD COLUMN blob_updated_at TEXT"));
    query.exec(QStringLiteral(
        "CREATE INDEX IF NOT EXISTS idx_security_quarantine_created "
        "ON security_quarantine (created_at DESC)"));
    query.exec(QStringLiteral(
        "CREATE INDEX IF NOT EXISTS idx_security_quarantine_evidence "
        "ON security_quarantine (evidence_id)"));
    query.exec(QStringLiteral(
        "CREATE INDEX IF NOT EXISTS idx_security_quarantine_status "
        "ON security_quarantine (status, created_at DESC)"));
}

QVariantMap QuarentenaManager::process(const QVariantMap& evento, const QVariantMap& contexto) const {
    Q_UNUSED(contexto)

    QVariantMap out;
    const QString risk_level = evento.value(QStringLiteral("risk_level")).toString();
    const QString source_path = evento.value(QStringLiteral("dir_atual")).toString();
    const QFileInfo info(source_path);

    if ((risk_level != QStringLiteral("high") && risk_level != QStringLiteral("critical")) ||
        source_path.isEmpty() || !info.exists() || !info.isFile() || !is_script_or_executable(info.fileName()) ||
        info.size() > (64 * 1024 * 1024)) {
        out.insert(QStringLiteral("quarantine_status"), QStringLiteral("not_applicable"));
        return out;
    }

    const QString created_at = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
    const QString reference =
        quarantine_reference(source_path, evento.value(QStringLiteral("sha256_atual")).toString(), created_at);
    const QString status = QStringLiteral("queued");

    out.insert(QStringLiteral("quarantine_status"), status);
    out.insert(QStringLiteral("quarantine_path"), reference);

    QVariantMap metadata_row;
    metadata_row.insert(QStringLiteral("created_at"), created_at);
    metadata_row.insert(QStringLiteral("evidence_id"), evento.value(QStringLiteral("evidence_id")).toString());
    metadata_row.insert(QStringLiteral("original_path"), source_path);
    metadata_row.insert(QStringLiteral("quarantine_path"), reference);
    metadata_row.insert(QStringLiteral("original_name"), evento.value(QStringLiteral("nome")).toString());
    metadata_row.insert(QStringLiteral("sha256"), evento.value(QStringLiteral("sha256_atual")).toString());
    metadata_row.insert(QStringLiteral("status"), status);
    metadata_row.insert(QStringLiteral("blob_state"), QStringLiteral("pending"));
    metadata_row.insert(QStringLiteral("blob_size_b"), 0);
    metadata_row.insert(QStringLiteral("blob_updated_at"), created_at);
    SecurityDbWriter::instance().enqueue_quarantine_metadata(metadata_row);

    QVariantMap blob_job;
    blob_job.insert(QStringLiteral("source_path"), source_path);
    blob_job.insert(QStringLiteral("quarantine_path"), reference);
    blob_job.insert(QStringLiteral("original_name"), evento.value(QStringLiteral("nome")).toString());
    SecurityDbWriter::instance().enqueue_quarantine_blob_capture(blob_job);
    return out;
}

}  // namespace source::security
