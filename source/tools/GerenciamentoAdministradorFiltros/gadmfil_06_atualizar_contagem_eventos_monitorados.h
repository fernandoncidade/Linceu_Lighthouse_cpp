// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::tools {
class AdministradorFiltros;
}

namespace source::tools::GerenciamentoAdministradorFiltros {

QString atualizar_contagem_eventos_monitorados(source::tools::AdministradorFiltros* self);

}
