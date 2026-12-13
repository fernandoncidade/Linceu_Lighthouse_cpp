// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::services {
class EventoModificado;
}

namespace source::services::GerenciamentoEventoModificado {

bool is_arquivo_codigo_grande(source::services::EventoModificado* self, const QString& caminho);

}  // namespace source::services::GerenciamentoEventoModificado
