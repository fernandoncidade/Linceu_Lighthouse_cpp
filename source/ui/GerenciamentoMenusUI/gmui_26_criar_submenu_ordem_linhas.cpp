// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gmui_26_criar_submenu_ordem_linhas.h"

#include <QAction>
#include <QActionGroup>
#include <QMenu>
#include <QMetaObject>
#include <QVariant>
#include <QWidget>

#include "gmui_01_MenuPersistente.h"
#include "gmui_27_DialogoOrdemLinhas.h"
#include "source/services/GerenciamentoTabela/gtab_48_ConfiguracaoOrdemLinhas.h"
#include "source/ui/ui_03_GerenciadorMenusUI.h"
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

void criar_submenu_ordem_linhas(source::ui::GerenciadorMenusUI* self, QMenu* menu_configuracoes) {
    try {
        if (!self || !menu_configuracoes || !self->interface_obj()) {
            return;
        }

        QObject* iface = self->interface_obj();
        auto* parent_widget = qobject_cast<QWidget*>(iface);
        auto* submenu_ordem = new MenuPersistente(
            gt(self->loc_obj(), QStringLiteral("table_row_order"), QStringLiteral("Ordem das Linhas da Tabela")),
            parent_widget);
        menu_configuracoes->addMenu(submenu_ordem);

        using namespace source::services::GerenciamentoTabela;
        ConfiguracaoOrdemLinhas cfg = carregar_configuracao_ordem_linhas();

        // 1. Submenu Escaneamento
        auto* submenu_scan = new MenuPersistente(
            gt(self->loc_obj(), QStringLiteral("order_scanning"), QStringLiteral("Escaneamento de Diretórios")),
            parent_widget);
        submenu_ordem->addMenu(submenu_scan);

        auto* grupo_scan = new QActionGroup(iface);
        grupo_scan->setExclusive(true);

        auto* acao_scan_topo = new QAction(
            gt(self->loc_obj(), QStringLiteral("order_scan_top"), QStringLiteral("Adicionar no Topo (Primeira linha) [Padrão]")),
            iface);
        acao_scan_topo->setCheckable(true);
        acao_scan_topo->setChecked(cfg.escaneamento == OrdemRelatoLinhas::Topo);
        grupo_scan->addAction(acao_scan_topo);
        submenu_scan->addAction(acao_scan_topo);

        auto* acao_scan_fim = new QAction(
            gt(self->loc_obj(), QStringLiteral("order_scan_bottom"), QStringLiteral("Adicionar no Fim (Após a última linha)")),
            iface);
        acao_scan_fim->setCheckable(true);
        acao_scan_fim->setChecked(cfg.escaneamento == OrdemRelatoLinhas::Fim);
        grupo_scan->addAction(acao_scan_fim);
        submenu_scan->addAction(acao_scan_fim);

        auto atualizar_ordem = [iface, acao_scan_topo, acao_scan_fim]() {
            ConfiguracaoOrdemLinhas nova_cfg = carregar_configuracao_ordem_linhas();
            nova_cfg.escaneamento = acao_scan_topo->isChecked() ? OrdemRelatoLinhas::Topo : OrdemRelatoLinhas::Fim;
            salvar_configuracao_ordem_linhas(nova_cfg);
            QMetaObject::invokeMethod(iface,
                                     "aplicar_ordem_linhas",
                                     Q_ARG(int, static_cast<int>(nova_cfg.escaneamento)),
                                     Q_ARG(int, static_cast<int>(nova_cfg.monitoramento)));
        };

        QObject::connect(acao_scan_topo, &QAction::triggered, iface, atualizar_ordem);
        QObject::connect(acao_scan_fim, &QAction::triggered, iface, atualizar_ordem);

        // 2. Submenu Monitoramento
        auto* submenu_mon = new MenuPersistente(
            gt(self->loc_obj(), QStringLiteral("order_monitoring"), QStringLiteral("Monitoramento em Tempo Real")),
            parent_widget);
        submenu_ordem->addMenu(submenu_mon);

        auto* grupo_mon = new QActionGroup(iface);
        grupo_mon->setExclusive(true);

        auto* acao_mon_topo = new QAction(
            gt(self->loc_obj(), QStringLiteral("order_mon_top"), QStringLiteral("Adicionar no Topo (Primeira linha) [Padrão]")),
            iface);
        acao_mon_topo->setCheckable(true);
        acao_mon_topo->setChecked(cfg.monitoramento == OrdemRelatoLinhas::Topo);
        grupo_mon->addAction(acao_mon_topo);
        submenu_mon->addAction(acao_mon_topo);

        auto* acao_mon_fim = new QAction(
            gt(self->loc_obj(), QStringLiteral("order_mon_bottom"), QStringLiteral("Adicionar no Fim (Após a última linha)")),
            iface);
        acao_mon_fim->setCheckable(true);
        acao_mon_fim->setChecked(cfg.monitoramento == OrdemRelatoLinhas::Fim);
        grupo_mon->addAction(acao_mon_fim);
        submenu_mon->addAction(acao_mon_fim);

        auto atualizar_ordem_mon = [iface, acao_mon_topo, acao_mon_fim]() {
            ConfiguracaoOrdemLinhas nova_cfg = carregar_configuracao_ordem_linhas();
            nova_cfg.monitoramento = acao_mon_topo->isChecked() ? OrdemRelatoLinhas::Topo : OrdemRelatoLinhas::Fim;
            salvar_configuracao_ordem_linhas(nova_cfg);
            QMetaObject::invokeMethod(iface,
                                     "aplicar_ordem_linhas",
                                     Q_ARG(int, static_cast<int>(nova_cfg.escaneamento)),
                                     Q_ARG(int, static_cast<int>(nova_cfg.monitoramento)));
        };

        QObject::connect(acao_mon_topo, &QAction::triggered, iface, atualizar_ordem_mon);
        QObject::connect(acao_mon_fim, &QAction::triggered, iface, atualizar_ordem_mon);

        // Armazena referencias de acoes para sincronizacao com o dialogo modal
        iface->setProperty("_acao_ordem_scan_topo", QVariant::fromValue(static_cast<QObject*>(acao_scan_topo)));
        iface->setProperty("_acao_ordem_scan_fim", QVariant::fromValue(static_cast<QObject*>(acao_scan_fim)));
        iface->setProperty("_acao_ordem_mon_topo", QVariant::fromValue(static_cast<QObject*>(acao_mon_topo)));
        iface->setProperty("_acao_ordem_mon_fim", QVariant::fromValue(static_cast<QObject*>(acao_mon_fim)));

        // 3. Separador e Inverter Linhas Atuais
        submenu_ordem->addSeparator();

        auto* acao_inverter = new QAction(
            gt(self->loc_obj(), QStringLiteral("invert_current_rows"), QStringLiteral("Inverter Linhas Atuais da Tabela")),
            iface);
        QObject::connect(acao_inverter, &QAction::triggered, iface, [iface]() {
            QMetaObject::invokeMethod(iface, "inverter_linhas_tabela");
        });
        submenu_ordem->addAction(acao_inverter);

        // 4. Separador e Dialogo Avancado
        submenu_ordem->addSeparator();

        auto* acao_dialogo = new QAction(
            gt(self->loc_obj(), QStringLiteral("configure_row_order"), QStringLiteral("Configurar Ordem das Linhas...")),
            iface);
        QObject::connect(acao_dialogo, &QAction::triggered, iface, [iface]() {
            QMetaObject::invokeMethod(iface, "abrir_dialogo_ordem_linhas");
        });
        submenu_ordem->addAction(acao_dialogo);

    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao criar submenu de ordem das linhas", true);
    }
}

}  // namespace source::ui::GerenciamentoMenusUI

