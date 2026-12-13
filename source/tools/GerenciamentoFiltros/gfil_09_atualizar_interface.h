// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::tools { class Filtros; }

namespace source::tools::GerenciamentoFiltros {
void atualizar_interface(source::tools::Filtros* self, const QString& idioma = QString());
}
