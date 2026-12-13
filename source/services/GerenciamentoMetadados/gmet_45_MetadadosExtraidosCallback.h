// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariant>

namespace source::services { class GerenciadorColunas; }

namespace source::services::GerenciamentoMetadados {

void metadados_extraidos_callback(source::services::GerenciadorColunas* gc, const QVariant& futuro);

}  // namespace source::services::GerenciamentoMetadados
