// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gmet_22_GetAtributosArquivo.h"

#include <QFileInfo>

#ifdef _WIN32
#include <windows.h>
#endif

#include "source/ui/ui_12_LocalizadorQt.h"
#include "source/utils/LogManager.h"

namespace source::services::GerenciamentoMetadados {

QString get_atributos_arquivo(const QVariantMap& item, source::ui::LocalizadorQt* loc) {
    try {
        const QString caminho = item.value("dir_atual").toString().isEmpty() ? item.value("dir_anterior").toString() : item.value("dir_atual").toString();
        if (caminho.isEmpty()) return item.value("atributos").toString();

#ifdef _WIN32
        const std::wstring caminho_w = caminho.toStdWString();
        const DWORD win_attrs = GetFileAttributesW(caminho_w.c_str());
        if (win_attrs != INVALID_FILE_ATTRIBUTES) {
            QStringList parts;
            if (win_attrs & FILE_ATTRIBUTE_DIRECTORY) {
                parts << (loc ? loc->get_text("folder") : QStringLiteral("folder"));
            } else {
                parts << (loc ? loc->get_text("file") : QStringLiteral("file"));
            }
            if (win_attrs & FILE_ATTRIBUTE_READONLY) {
                parts << (loc ? loc->get_text("readonly") : QStringLiteral("readonly"));
            }
            if (win_attrs & FILE_ATTRIBUTE_HIDDEN) {
                parts << (loc ? loc->get_text("hidden") : QStringLiteral("hidden"));
            }
            return parts.join(QStringLiteral(", "));
        }
#endif

        QFileInfo fi(caminho);
        if (!fi.exists()) return item.value("atributos").toString();

        QStringList attrs;
        if (fi.isDir()) attrs << (loc ? loc->get_text("folder") : QStringLiteral("folder"));
        else attrs << (loc ? loc->get_text("file") : QStringLiteral("file"));
        if (!fi.isWritable()) attrs << (loc ? loc->get_text("readonly") : QStringLiteral("readonly"));
        if (fi.isHidden()) attrs << (loc ? loc->get_text("hidden") : QStringLiteral("hidden"));
        const QString atributos = attrs.join(QStringLiteral(", "));
        if (!atributos.trimmed().isEmpty()) return atributos;
        return loc ? loc->get_text("file") : QStringLiteral("file");
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao obter atributos do arquivo", true);
        return QString();
    }
}

}  // namespace source::services::GerenciamentoMetadados
