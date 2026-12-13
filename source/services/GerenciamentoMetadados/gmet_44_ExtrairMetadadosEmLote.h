// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QList>
#include <QVariantMap>

namespace source::services { class GerenciadorColunas; }

namespace source::services::GerenciamentoMetadados {

void extrair_metadados_em_lote(source::services::GerenciadorColunas* gc, const QList<QVariantMap>& lista_itens);

}  // namespace source::services::GerenciamentoMetadados
