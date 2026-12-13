// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QPushButton>

namespace source::ui::GerenciamentoEstatisticasUI {

class BotaoRotacionado : public QPushButton {
public:
    explicit BotaoRotacionado(const QString& texto, QWidget* parent = nullptr);
    void setText(const QString& texto);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void calcular_tamanho();
};

}
