// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantList>

namespace source::ui { class GerenciadorEstatisticasUI; }

namespace source::ui::GerenciamentoEstatisticasUI {
void atualizar_textos_checkboxes(source::ui::GerenciadorEstatisticasUI* self, const QVariantList& graficos = QVariantList());
}
