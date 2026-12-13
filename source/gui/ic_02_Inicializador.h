// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::gui { class InterfaceMonitor; }

namespace source::gui {

class Inicializador {
public:
    static void inicializar_componentes(InterfaceMonitor* interface_monitor);
    static void inicializar_gerenciadores(InterfaceMonitor* interface_monitor);
    static void inicializar_atributos(InterfaceMonitor* interface_monitor);
};

}  // namespace source::gui
