// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#ifndef SOURCE_UI_GERENCIAMENTOTRADUTORMETADADOSQT_GTMQT_03_OBTER_CHAVE_TRADUCAO_REVERSA_H
#define SOURCE_UI_GERENCIAMENTOTRADUTORMETADADOSQT_GTMQT_03_OBTER_CHAVE_TRADUCAO_REVERSA_H

#include <QString>

namespace source::ui { class TradutorMetadadosQt; }

namespace source::ui::GerenciamentoTradutorMetadadosQt {
QString obter_chave_traducao_reversa(source::ui::TradutorMetadadosQt* self, const QString& valor);
}

#endif // SOURCE_UI_GERENCIAMENTOTRADUTORMETADADOSQT_GTMQT_03_OBTER_CHAVE_TRADUCAO_REVERSA_H
