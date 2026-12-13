// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

class QObject;

namespace source::services::GerenciamentoEventoMovido {

void processar_exclusoes_pendentes(QObject* interfaceMonitor);

}  // namespace source::services::GerenciamentoEventoMovido
