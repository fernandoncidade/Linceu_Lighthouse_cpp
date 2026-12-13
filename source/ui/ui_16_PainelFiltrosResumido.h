// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QColor>
#include <QHash>
#include <QPointer>
#include <QVariantList>
#include <QWidget>

class QCheckBox;
class QGroupBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QTimer;

namespace source::gui {
class InterfaceMonitor;
}

namespace source::ui {

class PainelFiltrosResumido : public QWidget {
    Q_OBJECT

public:
    explicit PainelFiltrosResumido(source::gui::InterfaceMonitor* iface, QWidget* parent = nullptr);
    ~PainelFiltrosResumido() override;

    void retraduzir();
    void atualizar_contagens();
    void sincronizar_com_filtros();
    void registrar_eventos(const QVariantList& eventos);
    void resetar_contagens();
    void recalcular_contagens_totais(const QVariantList& eventos);
    int calcular_largura_minima_conteudo() const;

    static bool carregar_config_exibir();
    static void salvar_config_exibir(bool exibir);
    static QString caminho_arquivo_config();

public slots:
    void atualizar_cores();

private slots:
    void on_busca_text_changed(const QString& texto);
    void on_extensao_text_changed(const QString& texto);
    void on_operacao_toggled(const QString& op, bool checked);
    void on_abrir_filtros_avancados();
    void on_limpar_filtros();

private:
    void setup_ui();
    void conectar_sinais();
    void agendar_atualizacao_contagens();

    bool filtros_estao_ativos() const;

    source::gui::InterfaceMonitor* iface_;
    bool bloqueando_sincronizacao_ = false;
    QTimer* debounce_timer_ = nullptr;

    QHash<QString, int> contagens_totais_;
    int total_geral_ = 0;
    int ultima_largura_calculada_ = 0;

    QGroupBox* grupo_filtros_ = nullptr;
    QLabel* label_titulo_ = nullptr;
    QLabel* label_total_ = nullptr;

    QLabel* label_busca_ = nullptr;
    QLineEdit* campo_busca_ = nullptr;

    QLabel* label_operacoes_ = nullptr;
    struct OpWidgets {
        QCheckBox* checkbox = nullptr;
        QWidget* chip_cor = nullptr;
        QLabel* label_nome = nullptr;
    };
    QHash<QString, OpWidgets> widgets_operacoes_;

    QLabel* label_extensoes_ = nullptr;
    QLineEdit* campo_extensoes_ = nullptr;

    QPushButton* btn_avancados_ = nullptr;
    QPushButton* btn_limpar_ = nullptr;
};

}  // namespace source::ui

