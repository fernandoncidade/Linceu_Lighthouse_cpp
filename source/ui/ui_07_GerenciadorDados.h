// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

class QObject;

namespace source::ui {

class GerenciadorDados {
public:
    explicit GerenciadorDados(QObject* interface_principal);

    void salvar_dados();
    void abrir_salvar_como();

private:
    QObject* interface_;
};

}  // namespace source::ui
