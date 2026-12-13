// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::ui { class GerenciadorMenusUI; }

namespace source::ui::GerenciamentoMenusUI {
QString get_texto_traduzido_para_idioma(source::ui::GerenciadorMenusUI* self, const QString& chave, const QString& idioma);
}
