// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::ui { class GerenciadorMenusUI; }
class QMenu;

namespace source::ui::GerenciamentoMenusUI {
void configurar_menu_configuracoes(source::ui::GerenciadorMenusUI* self, QMenu* menu_configuracoes = nullptr);
}
