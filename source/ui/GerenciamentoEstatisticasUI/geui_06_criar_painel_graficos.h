// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::ui { class GerenciadorEstatisticasUI; }
class QWidget;

namespace source::ui::GerenciamentoEstatisticasUI {
QWidget* criar_painel_graficos(source::ui::GerenciadorEstatisticasUI* self);
}
