// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

class QObject;

namespace source::ui {

class GerenciadorLimpeza {
public:
    explicit GerenciadorLimpeza(QObject* interface_principal);

    void limpar_dados();

private:
    QObject* interface_;
};

}  // namespace source::ui
