// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::ui { class GerenciadorEstatisticasUI; }
class QMessageBox;

namespace source::ui::GerenciamentoEstatisticasUI {
void traduzir_botoes_detalhes(source::ui::GerenciadorEstatisticasUI* self, QMessageBox* msg);
}
