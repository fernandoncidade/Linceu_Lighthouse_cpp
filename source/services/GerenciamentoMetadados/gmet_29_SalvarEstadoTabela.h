// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantMap>

class QObject;
namespace source::services { class GerenciadorColunas; }

namespace source::services::GerenciamentoMetadados {

QVariantMap salvar_estado_tabela(source::services::GerenciadorColunas* gc, QObject* tabela);

}  // namespace source::services::GerenciamentoMetadados
