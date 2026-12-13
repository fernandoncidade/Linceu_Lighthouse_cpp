// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

class QMenu;

namespace source::ui {
class GerenciadorMenusUI;
}

namespace source::security::ui {

void criar_submenu_seguranca(source::ui::GerenciadorMenusUI* self, QMenu* menu_configuracoes);

}  // namespace source::security::ui
