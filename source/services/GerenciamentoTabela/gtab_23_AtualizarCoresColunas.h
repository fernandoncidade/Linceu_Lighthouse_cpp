// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QColor>
#include <QPoint>
#include <QSet>
#include <QString>
#include <QVariant>

namespace source::services { class GerenciadorTabela; }

namespace source::services::GerenciamentoTabela {

void atualizar_cores_colunas(source::services::GerenciadorTabela* self,
                             bool aplicar_em_massa,
                             const QSet<QString>& colunas_afetadas = {});

}  // namespace source::services::GerenciamentoTabela
