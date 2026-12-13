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

void set_colunas_colorir_em_massa(source::services::GerenciadorTabela* self, const QSet<QString>& novas_colunas);

}  // namespace source::services::GerenciamentoTabela
