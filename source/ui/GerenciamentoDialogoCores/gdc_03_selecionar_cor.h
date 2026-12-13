// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::ui {
class DialogoPaletaCores;
}

namespace source::ui::GerenciamentoDialogoCores {

void selecionar_cor(source::ui::DialogoPaletaCores* self, const QString& cor_hex);

}  // namespace source::ui::GerenciamentoDialogoCores
