// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::services::GerenciamentoTabela {

enum class OrdemRelatoLinhas {
    Topo = 0,  // Adicionar no topo (primeira linha, empurrando as anteriores para baixo)
    Fim  = 1   // Adicionar no fim (após a última linha)
};

struct ConfiguracaoOrdemLinhas {
    OrdemRelatoLinhas escaneamento = OrdemRelatoLinhas::Topo;
    OrdemRelatoLinhas monitoramento = OrdemRelatoLinhas::Topo;
};

QString ordem_relato_para_string(OrdemRelatoLinhas ordem);
OrdemRelatoLinhas string_para_ordem_relato(const QString& str, OrdemRelatoLinhas padrao = OrdemRelatoLinhas::Topo);

ConfiguracaoOrdemLinhas carregar_configuracao_ordem_linhas();
bool salvar_configuracao_ordem_linhas(const ConfiguracaoOrdemLinhas& cfg);

}  // namespace source::services::GerenciamentoTabela

