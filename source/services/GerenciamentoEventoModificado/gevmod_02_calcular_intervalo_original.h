// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::services {
class EventoModificado;
}

namespace source::services::GerenciamentoEventoModificado {

double calcular_intervalo_original(source::services::EventoModificado* self, const QString& caminho_completo);

}  // namespace source::services::GerenciamentoEventoModificado
