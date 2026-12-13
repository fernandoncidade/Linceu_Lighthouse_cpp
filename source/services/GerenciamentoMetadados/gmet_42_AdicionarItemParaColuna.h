// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>
#include <QVariantMap>

namespace source::services { class GerenciadorColunas; }

namespace source::services::GerenciamentoMetadados {

void adicionar_item_para_coluna(source::services::GerenciadorColunas* gc, const QString& coluna_key, const QVariantMap& item);

}  // namespace source::services::GerenciamentoMetadados
