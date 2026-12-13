// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantMap>

namespace source::services { class GerenciadorColunas; }

namespace source::services::GerenciamentoMetadados {

QVariantMap adicionar_metadados_ao_item(source::services::GerenciadorColunas* gc, QVariantMap item);

}  // namespace source::services::GerenciamentoMetadados
