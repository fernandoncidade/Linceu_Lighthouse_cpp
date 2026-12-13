// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QObject>

namespace source::ui {
class GerenciadorBotoes;
}

namespace source::ui::GerenciamentoBotoes {

void pausar_monitoramento_ou_escaneamento(source::ui::GerenciadorBotoes* self);

}  // namespace source::ui::GerenciamentoBotoes
