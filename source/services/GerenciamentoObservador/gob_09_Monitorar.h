// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

namespace source::services { class Observador; }

namespace source::services::GerenciamentoObservador {

void monitorar(source::services::Observador* self);
void close_handle_dir_safely(source::services::Observador* self);

}  // namespace source::services::GerenciamentoObservador
