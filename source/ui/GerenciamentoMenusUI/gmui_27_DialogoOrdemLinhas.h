// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QDialog>
#include "source/services/GerenciamentoTabela/gtab_48_ConfiguracaoOrdemLinhas.h"

class QRadioButton;
class QButtonGroup;
class QGroupBox;
class QPushButton;

namespace source::ui::GerenciamentoMenusUI {

class DialogoOrdemLinhas : public QDialog {
    Q_OBJECT
public:
    explicit DialogoOrdemLinhas(QWidget* parent = nullptr, QObject* interface_obj = nullptr);
    ~DialogoOrdemLinhas() override = default;

private slots:
    void salvar_e_aplicar();
    void restaurar_padroes();
    void inverter_linhas_atuais();

private:
    void carregar_estado_atual();

    QObject* interface_obj_;
    QRadioButton* rb_scan_topo_;
    QRadioButton* rb_scan_fim_;
    QRadioButton* rb_mon_topo_;
    QRadioButton* rb_mon_fim_;
    QButtonGroup* grupo_scan_;
    QButtonGroup* grupo_mon_;
    QPushButton* btn_inverter_;
    QPushButton* btn_restaurar_;
    QPushButton* btn_salvar_;
    QPushButton* btn_cancelar_;
};

}  // namespace source::ui::GerenciamentoMenusUI

