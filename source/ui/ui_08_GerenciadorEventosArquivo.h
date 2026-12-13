// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariant>

class QObject;

namespace source::ui {

class GerenciadorEventosArquivo {
public:
    explicit GerenciadorEventosArquivo(QObject* interface_principal);

    QVariant verificar_movimentacao(const QVariant& evento);
    void adicionar_evento(const QVariant& evento);
    void limpar_eventos();

private:
    QObject* interface_;
};

}  // namespace source::ui
