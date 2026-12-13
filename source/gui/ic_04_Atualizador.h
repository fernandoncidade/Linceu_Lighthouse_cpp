// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::gui { class InterfaceMonitor; }

namespace source::gui {

class Atualizador {
public:
    static void atualizar_interface(InterfaceMonitor* interface_monitor);
    static void atualizar_status(InterfaceMonitor* interface_monitor);
    static void abrir_janela_filtros(InterfaceMonitor* interface_monitor);
};

}  // namespace source::gui
