// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::services {
class BaseEvento;
}

namespace source::services::GerenciamentoBaseEvento {
void limpar_registros(source::services::BaseEvento* self);
}
