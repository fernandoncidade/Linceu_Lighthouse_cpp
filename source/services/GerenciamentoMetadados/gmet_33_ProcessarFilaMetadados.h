// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::services { class GerenciadorColunas; }

namespace source::services::GerenciamentoMetadados {

void processar_fila_metadados(source::services::GerenciadorColunas* gc);

}  // namespace source::services::GerenciamentoMetadados
