// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

class QThread;

namespace source::ui {
class GerenciadorBotoes;
}

namespace source::ui::GerenciamentoBotoes {

bool is_thread_valid_and_running(QThread* thread);
void alternar_analise_diretorio(source::ui::GerenciadorBotoes* self);

}  // namespace source::ui::GerenciamentoBotoes
