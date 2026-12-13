// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::services {
class BaseEvento;
}

namespace source::services::GerenciamentoBaseEvento {
void criar_banco_de_dados(source::services::BaseEvento* self);
void criar_banco_de_dados_path(const QString& db_path);
}
