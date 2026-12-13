// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::ui {
class LocalizadorQt;
}

namespace source::ui::GerenciamentoLocalizadorQt {
QString traduzir_tipo_operacao(source::ui::LocalizadorQt* self, const QString& valor, const QString& idioma_origem);
}
