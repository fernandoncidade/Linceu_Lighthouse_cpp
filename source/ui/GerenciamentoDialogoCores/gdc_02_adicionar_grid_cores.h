// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QStringList>

class QGridLayout;

namespace source::ui {
class DialogoPaletaCores;
}

namespace source::ui::GerenciamentoDialogoCores {

void adicionar_grid_cores(source::ui::DialogoPaletaCores* self, QGridLayout* grid_layout,
                          const QStringList& lista_cores, int colunas);

}  // namespace source::ui::GerenciamentoDialogoCores
