// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantMap>

namespace source::services {
class GerenciadorColunas;
}
namespace source::ui {
class LocalizadorQt;
}

namespace source::services::GerenciamentoMetadados {

QString get_tamanho_diretorio_arquivo(source::services::GerenciadorColunas* self, const QVariantMap& item_data, source::ui::LocalizadorQt* loc);

}  // namespace source::services::GerenciamentoMetadados
