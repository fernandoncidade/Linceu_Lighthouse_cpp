// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariant>

class QObject;

namespace source::services::GerenciamentoEventoMovido {

void adicionar_evento(QObject* interfaceMonitor, const QVariant& evento);

}  // namespace source::services::GerenciamentoEventoMovido
