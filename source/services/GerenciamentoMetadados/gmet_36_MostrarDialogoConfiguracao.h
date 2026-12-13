// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QPoint>

namespace source::services { class GerenciadorColunas; }

namespace source::services::GerenciamentoMetadados {

void mostrar_dialogo_configuracao(source::services::GerenciadorColunas* gc, const QPoint& pos = QPoint());

}  // namespace source::services::GerenciamentoMetadados
