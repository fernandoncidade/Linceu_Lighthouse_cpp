// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gmui_27_DialogoOrdemLinhas.h"

#include <QAction>
#include <QButtonGroup>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QMetaObject>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>

#include "source/utils/LogManager.h"

namespace {
QString gt(QObject* loc, const QString& key, const QString& fallback = QString()) {
    QString t = fallback;
    if (loc) {
        QString translated;
        if (QMetaObject::invokeMethod(loc, "get_text", Q_RETURN_ARG(QString, translated), Q_ARG(QString, key)) &&
            !translated.isEmpty() && translated != key) {
            t = translated;
        }
    }
    return t;
}
}  // namespace

namespace source::ui::GerenciamentoMenusUI {

DialogoOrdemLinhas::DialogoOrdemLinhas(QWidget* parent, QObject* interface_obj)
    : QDialog(parent),
      interface_obj_(interface_obj),
      rb_scan_topo_(nullptr),
      rb_scan_fim_(nullptr),
      rb_mon_topo_(nullptr),
      rb_mon_fim_(nullptr),
      grupo_scan_(nullptr),
      grupo_mon_(nullptr),
      btn_inverter_(nullptr),
      btn_restaurar_(nullptr),
      btn_salvar_(nullptr),
      btn_cancelar_(nullptr) {
    QObject* loc = interface_obj_ != nullptr ? interface_obj_->property("loc").value<QObject*>() : nullptr;

    setWindowTitle(gt(loc, QStringLiteral("row_order_dialog_title"), QStringLiteral("Ordem de Relato das Linhas")));
    setMinimumWidth(520);

    auto* layout_principal = new QVBoxLayout(this);
    layout_principal->setSpacing(14);
    layout_principal->setContentsMargins(18, 18, 18, 18);

    // Titulo e descricao informativa
    auto* lbl_titulo = new QLabel(
        QStringLiteral("<b>%1</b>").arg(gt(loc, QStringLiteral("row_order_config_title"), QStringLiteral("Configuração da Ordem de Linhas na Tabela"))),
        this);
    lbl_titulo->setStyleSheet(QStringLiteral("font-size: 14px;"));
    auto* lbl_descricao = new QLabel(
        gt(loc, QStringLiteral("row_order_config_desc"),
           QStringLiteral("Escolha a posição em que as novas linhas devem ser adicionadas na tabela de dados:\n"
                          "• <b>Topo:</b> A nova linha é adicionada na primeira posição, empurrando as anteriores para baixo.\n"
                          "• <b>Fim:</b> A nova linha é anexada no final, após a última linha existente.")),
        this);
    lbl_descricao->setWordWrap(true);
    lbl_descricao->setStyleSheet(QStringLiteral("color: #666; font-size: 11px;"));

    layout_principal->addWidget(lbl_titulo);
    layout_principal->addWidget(lbl_descricao);

    // Grupo Escaneamento
    auto* gb_scan = new QGroupBox(
        gt(loc, QStringLiteral("row_order_scan_group"), QStringLiteral("Escaneamento de Diretórios (Scan)")),
        this);
    auto* layout_scan = new QVBoxLayout(gb_scan);
    layout_scan->setSpacing(8);

    rb_scan_topo_ = new QRadioButton(
        gt(loc, QStringLiteral("order_scan_top"),
           QStringLiteral("Adicionar no Topo (Primeira posição, empurrando as anteriores para baixo) [Recomendado]")),
        gb_scan);
    rb_scan_fim_ = new QRadioButton(
        gt(loc, QStringLiteral("order_scan_bottom"),
           QStringLiteral("Adicionar no Fim (Após a última linha da tabela)")),
        gb_scan);

    grupo_scan_ = new QButtonGroup(this);
    grupo_scan_->addButton(rb_scan_topo_, 0);
    grupo_scan_->addButton(rb_scan_fim_, 1);

    layout_scan->addWidget(rb_scan_topo_);
    layout_scan->addWidget(rb_scan_fim_);
    layout_principal->addWidget(gb_scan);

    // Grupo Monitoramento
    auto* gb_mon = new QGroupBox(
        gt(loc, QStringLiteral("row_order_mon_group"), QStringLiteral("Monitoramento em Tempo Real (FileSystem Events)")),
        this);
    auto* layout_mon = new QVBoxLayout(gb_mon);
    layout_mon->setSpacing(8);

    rb_mon_topo_ = new QRadioButton(
        gt(loc, QStringLiteral("order_mon_top"),
           QStringLiteral("Adicionar no Topo (Primeira posição, empurrando as anteriores para baixo) [Recomendado]")),
        gb_mon);
    rb_mon_fim_ = new QRadioButton(
        gt(loc, QStringLiteral("order_mon_bottom"),
           QStringLiteral("Adicionar no Fim (Após a última linha da tabela)")),
        gb_mon);

    grupo_mon_ = new QButtonGroup(this);
    grupo_mon_->addButton(rb_mon_topo_, 0);
    grupo_mon_->addButton(rb_mon_fim_, 1);

    layout_mon->addWidget(rb_mon_topo_);
    layout_mon->addWidget(rb_mon_fim_);
    layout_principal->addWidget(gb_mon);

    // Secao Acoes Rapidas (Inverter Linhas)
    auto* layout_rapidas = new QHBoxLayout();
    btn_inverter_ = new QPushButton(
        gt(loc, QStringLiteral("invert_current_rows"), QStringLiteral("Inverter Linhas Atuais da Tabela")),
        this);
    btn_inverter_->setToolTip(
        gt(loc, QStringLiteral("invert_current_rows_tooltip"),
           QStringLiteral("Inverte imediatamente a ordem de todas as linhas carregadas na tabela atual.")));
    connect(btn_inverter_, &QPushButton::clicked, this, &DialogoOrdemLinhas::inverter_linhas_atuais);
    layout_rapidas->addWidget(btn_inverter_);
    layout_rapidas->addStretch();
    layout_principal->addLayout(layout_rapidas);

    // Botoes Padrao (Restaurar, Salvar, Cancelar)
    auto* layout_botoes = new QHBoxLayout();
    btn_restaurar_ = new QPushButton(
        gt(loc, QStringLiteral("restore_defaults"), QStringLiteral("Restaurar Padrões")),
        this);
    btn_salvar_ = new QPushButton(
        gt(loc, QStringLiteral("save_and_apply"), QStringLiteral("Salvar e Aplicar")),
        this);
    btn_salvar_->setDefault(true);
    btn_cancelar_ = new QPushButton(
        gt(loc, QStringLiteral("cancel"), QStringLiteral("Cancelar")),
        this);

    connect(btn_restaurar_, &QPushButton::clicked, this, &DialogoOrdemLinhas::restaurar_padroes);
    connect(btn_salvar_, &QPushButton::clicked, this, &DialogoOrdemLinhas::salvar_e_aplicar);
    connect(btn_cancelar_, &QPushButton::clicked, this, &QDialog::reject);

    layout_botoes->addWidget(btn_restaurar_);
    layout_botoes->addStretch();
    layout_botoes->addWidget(btn_cancelar_);
    layout_botoes->addWidget(btn_salvar_);
    layout_principal->addLayout(layout_botoes);

    carregar_estado_atual();
}

void DialogoOrdemLinhas::carregar_estado_atual() {
    using namespace source::services::GerenciamentoTabela;
    const ConfiguracaoOrdemLinhas cfg = carregar_configuracao_ordem_linhas();

    if (cfg.escaneamento == OrdemRelatoLinhas::Topo) {
        rb_scan_topo_->setChecked(true);
    } else {
        rb_scan_fim_->setChecked(true);
    }

    if (cfg.monitoramento == OrdemRelatoLinhas::Topo) {
        rb_mon_topo_->setChecked(true);
    } else {
        rb_mon_fim_->setChecked(true);
    }
}

void DialogoOrdemLinhas::restaurar_padroes() {
    rb_scan_topo_->setChecked(true);
    rb_mon_topo_->setChecked(true);
}

void DialogoOrdemLinhas::inverter_linhas_atuais() {
    if (interface_obj_ != nullptr) {
        QMetaObject::invokeMethod(interface_obj_, "inverter_linhas_tabela");
        QObject* loc = interface_obj_->property("loc").value<QObject*>();
        QMessageBox::information(
            this,
            gt(loc, QStringLiteral("rows_inverted_title"), QStringLiteral("Ordem Invertida")),
            gt(loc, QStringLiteral("rows_inverted_msg"), QStringLiteral("A ordem das linhas da tabela foi invertida com sucesso.")));
    }
}

void DialogoOrdemLinhas::salvar_e_aplicar() {
    using namespace source::services::GerenciamentoTabela;

    ConfiguracaoOrdemLinhas cfg;
    cfg.escaneamento = rb_scan_topo_->isChecked() ? OrdemRelatoLinhas::Topo : OrdemRelatoLinhas::Fim;
    cfg.monitoramento = rb_mon_topo_->isChecked() ? OrdemRelatoLinhas::Topo : OrdemRelatoLinhas::Fim;

    salvar_configuracao_ordem_linhas(cfg);

    if (interface_obj_ != nullptr) {
        QMetaObject::invokeMethod(interface_obj_,
                                 "aplicar_ordem_linhas",
                                 Q_ARG(int, static_cast<int>(cfg.escaneamento)),
                                 Q_ARG(int, static_cast<int>(cfg.monitoramento)));

        // Sincroniza acoes do menu se estiverem registradas nas propriedades
        if (auto* acao_scan_topo = qobject_cast<QAction*>(interface_obj_->property("_acao_ordem_scan_topo").value<QObject*>())) {
            acao_scan_topo->setChecked(cfg.escaneamento == OrdemRelatoLinhas::Topo);
        }
        if (auto* acao_scan_fim = qobject_cast<QAction*>(interface_obj_->property("_acao_ordem_scan_fim").value<QObject*>())) {
            acao_scan_fim->setChecked(cfg.escaneamento == OrdemRelatoLinhas::Fim);
        }
        if (auto* acao_mon_topo = qobject_cast<QAction*>(interface_obj_->property("_acao_ordem_mon_topo").value<QObject*>())) {
            acao_mon_topo->setChecked(cfg.monitoramento == OrdemRelatoLinhas::Topo);
        }
        if (auto* acao_mon_fim = qobject_cast<QAction*>(interface_obj_->property("_acao_ordem_mon_fim").value<QObject*>())) {
            acao_mon_fim->setChecked(cfg.monitoramento == OrdemRelatoLinhas::Fim);
        }
    }

    accept();
}

}  // namespace source::ui::GerenciamentoMenusUI

