// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantHash>
#include <QVariantList>

namespace source::ui { class GerenciadorEstatisticasUI; }

namespace source::ui::GerenciamentoEstatisticasUI {
QVariantHash criar_mapeamento_funcoes(source::ui::GerenciadorEstatisticasUI* self, const QVariantList& graficos_atualizados = QVariantList());
}
