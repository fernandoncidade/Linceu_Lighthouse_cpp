// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::gui { class InterfaceMonitor; }

namespace source::gui {

class GerenciadorMensagens {
public:
    static void atualizar_rotulos(InterfaceMonitor* interface_monitor);
    static void notificar_erro(InterfaceMonitor* interface_monitor, const QString& mensagem);
    static void notificar_sucesso(InterfaceMonitor* interface_monitor, const QString& mensagem);
};

}  // namespace source::gui
