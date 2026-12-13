// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::services { class Observador; }

namespace source::services::GerenciamentoObservador {

void handle_scan_error(source::services::Observador* self, const QString& error_msg);

}  // namespace source::services::GerenciamentoObservador
