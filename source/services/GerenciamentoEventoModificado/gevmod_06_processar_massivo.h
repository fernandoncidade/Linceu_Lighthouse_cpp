// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::services {
class EventoModificado;
}

namespace source::services::GerenciamentoEventoModificado {

bool processar_massivo(source::services::EventoModificado* self, const QString& nome_arquivo, const QString& caminho_completo, double tempo_atual);

}  // namespace source::services::GerenciamentoEventoModificado
