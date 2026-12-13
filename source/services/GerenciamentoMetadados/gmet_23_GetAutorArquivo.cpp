// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gmet_23_GetAutorArquivo.h"

#include <QFileInfo>

#include "source/ui/ui_12_LocalizadorQt.h"
#include "source/utils/LogManager.h"

namespace source::services::GerenciamentoMetadados {

QString get_autor_arquivo(const QVariantMap& item, source::ui::LocalizadorQt* loc) {
    try {
        QString autor = item.value("autor").toString().trimmed();

        if (autor.isEmpty()) {
            static const QString s_cached_user = []() {
                QString u = qEnvironmentVariable("USERNAME").trimmed();
                if (u.isEmpty()) u = qEnvironmentVariable("USER").trimmed();
                return u;
            }();
            autor = s_cached_user;
        }

        if (autor.isEmpty() && loc) autor = loc->get_text("unknown_author");

        if (loc) return loc->traduzir_metadados(autor);
        return autor;
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao obter autor do arquivo", true);
        return QString();
    }
}

}  // namespace source::services::GerenciamentoMetadados
