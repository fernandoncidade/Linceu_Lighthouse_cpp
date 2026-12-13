// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantMap>

namespace source::ui { class LocalizadorQt; }

namespace source::services::GerenciamentoMetadados {

QString get_atributos_arquivo(const QVariantMap& item, source::ui::LocalizadorQt* loc);

}  // namespace source::services::GerenciamentoMetadados
