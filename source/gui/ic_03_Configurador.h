// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::gui { class InterfaceMonitor; }

namespace source::gui {

class Configurador {
public:
    static void setup_ui(InterfaceMonitor* interface_monitor);
    static void setup_menu_bar(InterfaceMonitor* interface_monitor);
    static void reajustar_layout_tabela(InterfaceMonitor* interface_monitor);
};

}  // namespace source::gui
