// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#ifndef SOURCE_UI_GERENCIAMENTOTRADUTORMETADADOSQT_GTMQT_04_TRADUZIR_METADADOS_H
#define SOURCE_UI_GERENCIAMENTOTRADUTORMETADADOSQT_GTMQT_04_TRADUZIR_METADADOS_H

#include <QString>

namespace source::ui { class TradutorMetadadosQt; }

namespace source::ui::GerenciamentoTradutorMetadadosQt {
QString traduzir_metadados(source::ui::TradutorMetadadosQt* self, const QString& valor, const QString& campo);
}

#endif // SOURCE_UI_GERENCIAMENTOTRADUTORMETADADOSQT_GTMQT_04_TRADUZIR_METADADOS_H
