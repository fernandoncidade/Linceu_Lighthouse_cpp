// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantMap>

namespace source::services {
class GerenciadorColunas;
}

namespace source::services::GerenciamentoMetadados {

QString get_taxa_bits_arquivo(source::services::GerenciadorColunas* gerenciador, const QVariantMap& item);

}  // namespace source::services::GerenciamentoMetadados
