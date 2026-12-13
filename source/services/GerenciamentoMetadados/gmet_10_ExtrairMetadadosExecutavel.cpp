// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gmet_10_ExtrairMetadadosExecutavel.h"

#include <QFile>
#include <QFileInfo>
#include <QSet>

#ifdef _WIN32
#include <windows.h>
#include <wintrust.h>
#include <Softpub.h>
#include <wincrypt.h>
#include <QStringList>
#endif

#include "source/utils/LogManager.h"

namespace source::services::GerenciamentoMetadados {

namespace {

const QSet<QString> kExecutableLikeExts = {
    ".exe", ".dll", ".bin", ".app", ".apk", ".msi", ".run", ".bat", ".cmd", ".pma", ".pbtxt", ".binarypb", ".tflite",
    ".fst", ".otf", ".ldb", ".leveldb", ".blob", ".lnk", ".hyb", ".msix", ".com", ".scr", ".jar", ".wsf", ".vbs",
    ".gadget", ".pif", ".cpl", ".sys", ".drv", ".bpl", ".ocx", ".so", ".out", ".elf", ".a", ".dylib", ".prg",
    ".appimage", ".ipa", ".deb", ".rpm", ".pkg", ".msu", ".cab", ".bsp", ".mod", ".xpi", ".crx", ".xap", ".action",
    ".cgi", ".dek", ".ear", ".ex_", ".ex4", ".fpi", ".fxp", ".gs", ".ham", ".ipf", ".isu", ".jse", ".mel", ".mrc",
    ".ms", ".mxe", ".o", ".obs", ".paf.exe", ".phar", ".pyc", ".pyo", ".rgs", ".scb", ".scar", ".scpt", ".sfx",
    ".shb", ".u3p", ".udf", ".upx", ".vpm", ".widget", ".workflow", ".ws", ".zl9",
    ".fnt", ".fon", ".ttf", ".dfont", ".eot", ".pfb", ".pfm", ".woff", ".woff2", ".afm", ".bdf", ".pcf", ".snf",
    ".acm", ".ax", ".cur", ".ani", ".ds", ".efi", ".grd", ".icl", ".ime", ".job", ".kbd", ".mui", ".nls", ".rom",
    ".rsrc", ".sdi", ".sfc", ".spl", ".sve", ".theme", ".vxd", ".win", ".cer", ".p7b", ".der", ".crt", ".icls", ".plt", ".dwg", ".dcm"
};

bool has_ext(const QString& nome_lower, const QSet<QString>& exts) {
    for (const QString& ext : exts) {
        if (!ext.isEmpty() && nome_lower.endsWith(ext)) return true;
    }
    return false;
}

QString detectar_formato_binario(const QByteArray& header) {
    if (header.size() >= 2 && header.left(2) == "MZ") return QStringLiteral("PE");
    if (header.size() >= 4 && static_cast<uchar>(header[0]) == 0x7F &&
        header[1] == 'E' && header[2] == 'L' && header[3] == 'F') {
        return QStringLiteral("ELF");
    }
    if (header.size() >= 4) {
        const quint32 magic = (static_cast<quint32>(static_cast<uchar>(header[0])) << 24) |
                              (static_cast<quint32>(static_cast<uchar>(header[1])) << 16) |
                              (static_cast<quint32>(static_cast<uchar>(header[2])) << 8) |
                              (static_cast<quint32>(static_cast<uchar>(header[3])));
        if (magic == 0xFEEDFACE || magic == 0xFEEDFACF ||
            magic == 0xCEFAEDFE || magic == 0xCFFAEDFE) {
            return QStringLiteral("Mach-O");
        }
    }
    if (header.size() >= 2 && header.left(2) == "#!") return QStringLiteral("Script");
    return QStringLiteral("Genérico");
}

}  // namespace

bool verificar_assinatura_executavel(const QString& caminho) {
    QFile f(caminho);
    if (!f.open(QIODevice::ReadOnly)) return false;

    const QByteArray dos_hdr = f.read(64);
    if (dos_hdr.size() < 64 || dos_hdr.at(0) != 'M' || dos_hdr.at(1) != 'Z') return false;

    const auto* p_pe = reinterpret_cast<const quint32*>(dos_hdr.constData() + 0x3C);
    const quint32 pe_offset = *p_pe;
    if (pe_offset > 1024 * 1024) return false;

    if (!f.seek(pe_offset)) return false;
    const QByteArray pe_hdr = f.read(256);
    if (pe_hdr.size() < 24 || pe_hdr.at(0) != 'P' || pe_hdr.at(1) != 'E' || pe_hdr.at(2) != '\0' || pe_hdr.at(3) != '\0') return false;

    const auto* p_magic = reinterpret_cast<const quint16*>(pe_hdr.constData() + 24);
    const quint16 magic = *p_magic;
    int sec_dir_offset = 0;
    if (magic == 0x10B) {
        sec_dir_offset = 24 + 128;
    } else if (magic == 0x20B) {
        sec_dir_offset = 24 + 144;
    } else {
        return false;
    }

    if (pe_hdr.size() < sec_dir_offset + 8) return false;

    const auto* p_rva = reinterpret_cast<const quint32*>(pe_hdr.constData() + sec_dir_offset);
    const auto* p_sz = reinterpret_cast<const quint32*>(pe_hdr.constData() + sec_dir_offset + 4);
    return (*p_rva > 0 && *p_sz > 0);
}

#ifdef _WIN32
QString query_version_string(const QString& caminho, const QString& key) {
    DWORD dummy = 0;
    const std::wstring caminho_w = caminho.toStdWString();
    const DWORD sz = GetFileVersionInfoSizeW(caminho_w.c_str(), &dummy);
    if (sz == 0) return QString();

    QByteArray buffer;
    buffer.resize(static_cast<int>(sz));
    if (!GetFileVersionInfoW(caminho_w.c_str(), 0, sz, buffer.data())) return QString();

    struct LANGANDCODEPAGE {
        WORD wLanguage;
        WORD wCodePage;
    } *translate = nullptr;

    UINT cb_translate = 0;
    if (!VerQueryValueW(buffer.data(), L"\\VarFileInfo\\Translation", reinterpret_cast<LPVOID*>(&translate), &cb_translate) ||
        cb_translate < sizeof(LANGANDCODEPAGE)) {
        return QString();
    }

    const QString sub_block = QStringLiteral("\\StringFileInfo\\%1%2\\%3")
                                  .arg(QString::number(translate[0].wLanguage, 16).rightJustified(4, QLatin1Char('0')))
                                  .arg(QString::number(translate[0].wCodePage, 16).rightJustified(4, QLatin1Char('0')))
                                  .arg(key);

    LPVOID value_ptr = nullptr;
    UINT value_len = 0;
    const std::wstring sub_block_w = sub_block.toStdWString();
    if (VerQueryValueW(buffer.data(), sub_block_w.c_str(), &value_ptr, &value_len) && value_ptr && value_len > 0) {
        return QString::fromWCharArray(static_cast<LPCWSTR>(value_ptr)).trimmed();
    }
    return QString();
}
#endif

QVariantMap extrair_metadados_executavel(const QString& caminho, source::ui::LocalizadorQt* loc) {
    Q_UNUSED(loc)
    QVariantMap m;
    try {
        QFileInfo fi(caminho);
        if (!fi.exists() || !fi.isFile()) return m;

        const QString nome_lower = fi.fileName().toLower();
        const bool extensao_reconhecida = has_ext(nome_lower, kExecutableLikeExts);

        QFile f(caminho);
        QByteArray header;
        if (f.open(QIODevice::ReadOnly)) header = f.read(16);

        const QString formato_binario = detectar_formato_binario(header);
        if (!extensao_reconhecida && formato_binario == QStringLiteral("Genérico")) return m;

        const bool pe_windows = (formato_binario == QStringLiteral("PE"));
        if (pe_windows) {
            const bool assinado = verificar_assinatura_executavel(caminho);
            m.insert("assinado", assinado ? QStringLiteral("Sim") : QStringLiteral("Não"));
        } else {
            m.insert("assinado", QStringLiteral("Desconhecido"));
        }

        m.insert("formato_binario", formato_binario);
        m.insert("executavel_generico", !pe_windows);
        m.insert("tamanho", fi.size());
        m.insert("binary_file_b", fi.size());
        m.insert("binary_file_kb", QString::number(fi.size() / 1024.0, 'f', 2));
        m.insert("binary_file_mb", QString::number(fi.size() / (1024.0 * 1024.0), 'f', 2));
        m.insert("binary_file_gb", QString::number(fi.size() / (1024.0 * 1024.0 * 1024.0), 'f', 2));
        m.insert("binary_file_tb", QString::number(fi.size() / (1024.0 * 1024.0 * 1024.0 * 1024.0), 'f', 2));

#ifdef _WIN32
        if (pe_windows) {
            const QString company = query_version_string(caminho, QStringLiteral("CompanyName"));
            const QString desc = query_version_string(caminho, QStringLiteral("FileDescription"));
            const QString product = query_version_string(caminho, QStringLiteral("ProductName"));
            const QString copyright = query_version_string(caminho, QStringLiteral("LegalCopyright"));
            const QString version = query_version_string(caminho, QStringLiteral("FileVersion"));

            if (!company.isEmpty()) m.insert("empresa", company);
            if (!desc.isEmpty()) m.insert("descricao", desc);
            if (!product.isEmpty()) m.insert("produto", product);
            if (!copyright.isEmpty()) m.insert("copyright", copyright);
            if (!version.isEmpty()) m.insert("versao", version);
        }
#endif
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao extrair metadados de executável", true);
    }
    return m;
}

}  // namespace source::services::GerenciamentoMetadados
