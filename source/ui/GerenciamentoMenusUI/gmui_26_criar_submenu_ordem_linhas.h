#pragma once

namespace source::ui { class GerenciadorMenusUI; }
class QMenu;

namespace source::ui::GerenciamentoMenusUI {
void criar_submenu_ordem_linhas(source::ui::GerenciadorMenusUI* self, QMenu* menu_configuracoes = nullptr);
}

