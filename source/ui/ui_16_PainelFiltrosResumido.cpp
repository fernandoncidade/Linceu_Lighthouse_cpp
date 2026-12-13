// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "ui_16_PainelFiltrosResumido.h"

#include <QAbstractItemModel>
#include <QApplication>
#include <QCheckBox>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFontMetrics>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QIcon>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPushButton>
#include <QTableView>
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>

#include "source/gui/ic_01_InterfaceMonitor.h"
#include "source/services/GerenciamentoTabela/gtab_47_EventTableModel.h"
#include "source/services/ob_10_GerenciadorTabela.h"
#include "source/tools/fil_01_Filtros.h"
#include "source/tools/fil_03_AdministradorFiltros.h"
#include "source/ui/GerenciamentoMenusUI/gmui_02_GerenciadorCores.h"
#include "source/ui/ui_12_LocalizadorQt.h"
#include "source/utils/CaminhoPersistenteUtils.h"
#include "source/utils/IconUtils.h"
#include "source/utils/LogManager.h"

namespace source::ui {

namespace {

constexpr auto kConfigFile = "filtros_resumido_config.json";
constexpr auto kConfigKeyExibir = "exibir_painel_filtros_resumido";

QString get_text(source::ui::LocalizadorQt* loc, const QString& key, const QString& fallback = QString()) {
    if (loc == nullptr) {
        return fallback;
    }
    const QString value = loc->get_text(key);
    return value.isEmpty() ? fallback : value;
}

class LabelClickFilter final : public QObject {
public:
    explicit LabelClickFilter(QCheckBox* checkbox, QObject* parent = nullptr)
        : QObject(parent), checkbox_(checkbox) {}

protected:
    bool eventFilter(QObject* obj, QEvent* event) override {
        if (event != nullptr && event->type() == QEvent::MouseButtonRelease) {
            auto* mouse_event = static_cast<QMouseEvent*>(event);
            if (mouse_event->button() == Qt::LeftButton && checkbox_ != nullptr) {
                checkbox_->toggle();
                return true;
            }
        }
        return QObject::eventFilter(obj, event);
    }

private:
    QPointer<QCheckBox> checkbox_;
};

QString normalizar_op_key(const QString& op) {
    if (op.startsWith(QLatin1String("op_"), Qt::CaseInsensitive)) {
        return op.toLower();
    }
    const QString lower = op.toLower();
    if (lower.contains(QLatin1String("adicion")) || lower.contains(QLatin1String("add")) ||
        lower.contains(QLatin1String("cria")) || lower.contains(QLatin1String("creat")) ||
        lower.contains(QLatin1String("hinzugefügt")) || lower.contains(QLatin1String("ajout"))) {
        return QStringLiteral("op_added");
    }
    if (lower.contains(QLatin1String("modif")) || lower.contains(QLatin1String("geändert"))) {
        return QStringLiteral("op_modified");
    }
    if (lower.contains(QLatin1String("delet")) || lower.contains(QLatin1String("exclu")) ||
        lower.contains(QLatin1String("gelöscht")) || lower.contains(QLatin1String("supprim")) ||
        lower.contains(QLatin1String("elimin"))) {
        return QStringLiteral("op_deleted");
    }
    if (lower.contains(QLatin1String("renom")) || lower.contains(QLatin1String("renam")) ||
        lower.contains(QLatin1String("umbenannt"))) {
        return QStringLiteral("op_renamed");
    }
    if (lower.contains(QLatin1String("movid")) || lower.contains(QLatin1String("move")) ||
        lower.contains(QLatin1String("verschoben")) || lower.contains(QLatin1String("déplacé")) ||
        lower.contains(QLatin1String("spostato"))) {
        return QStringLiteral("op_moved");
    }
    if (lower.contains(QLatin1String("scan")) || lower.contains(QLatin1String("escan")) ||
        lower.contains(QLatin1String("gescannt"))) {
        return QStringLiteral("op_scanned");
    }
    return QStringLiteral("op_scanned");
}

}  // namespace

QString PainelFiltrosResumido::caminho_arquivo_config() {
    return QDir(source::utils::obter_caminho_persistente()).filePath(QString::fromUtf8(kConfigFile));
}

bool PainelFiltrosResumido::carregar_config_exibir() {
    try {
        QFile file(caminho_arquivo_config());
        if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
            return true;  // padrão: visível
        }
        const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (!doc.isObject()) {
            return true;
        }
        const QJsonObject obj = doc.object();
        if (obj.contains(QString::fromUtf8(kConfigKeyExibir))) {
            return obj.value(QString::fromUtf8(kConfigKeyExibir)).toBool(true);
        }
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao carregar config painel filtros resumido", true);
    }
    return true;
}

void PainelFiltrosResumido::salvar_config_exibir(bool exibir) {
    try {
        const QString path = caminho_arquivo_config();
        QDir().mkpath(QFileInfo(path).absolutePath());

        QJsonObject obj;
        obj.insert(QString::fromUtf8(kConfigKeyExibir), exibir);

        QFile file(path);
        if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
            file.close();
        }
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao salvar config painel filtros resumido", true);
    }
}

PainelFiltrosResumido::PainelFiltrosResumido(source::gui::InterfaceMonitor* iface, QWidget* parent)
    : QWidget(parent), iface_(iface) {
    setObjectName(QStringLiteral("painel_filtros_resumido"));
    setup_ui();
    conectar_sinais();
    retraduzir();
    atualizar_cores();
    atualizar_contagens();
}

PainelFiltrosResumido::~PainelFiltrosResumido() = default;

void PainelFiltrosResumido::setup_ui() {
    auto* layout_principal = new QVBoxLayout(this);
    layout_principal->setContentsMargins(0, 0, 0, 0);
    layout_principal->setSpacing(0);

    source::ui::LocalizadorQt* loc = (iface_ != nullptr) ? iface_->loc : nullptr;
    grupo_filtros_ = new QGroupBox(get_text(loc, QStringLiteral("summary_filters"), QStringLiteral("Filtros Resumidos")), this);
    grupo_filtros_->setObjectName(QStringLiteral("grupo_filtros"));

    auto* layout_grupo = new QVBoxLayout(grupo_filtros_);
    layout_grupo->setContentsMargins(8, 12, 8, 8);
    layout_grupo->setSpacing(6);

    // Frame de cabeçalho
    auto* layout_header = new QHBoxLayout();
    layout_header->setContentsMargins(0, 0, 0, 0);
    layout_header->setSpacing(4);

    label_titulo_ = new QLabel(grupo_filtros_);
    QFont font_titulo = label_titulo_->font();
    font_titulo.setBold(true);
    label_titulo_->setFont(font_titulo);
    label_titulo_->hide();

    label_total_ = new QLabel(grupo_filtros_);
    QFont font_total = label_total_->font();
    font_total.setBold(true);
    label_total_->setFont(font_total);
    label_total_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    layout_header->addStretch(1);
    layout_header->addWidget(label_total_, 0);
    layout_grupo->addLayout(layout_header);

    // Linha divisória
    auto* linha1 = new QFrame(grupo_filtros_);
    linha1->setFrameShape(QFrame::HLine);
    linha1->setFrameShadow(QFrame::Sunken);
    layout_grupo->addWidget(linha1);

    // Campo de Busca Rápida
    label_busca_ = new QLabel(grupo_filtros_);
    QFont font_sub = label_busca_->font();
    font_sub.setBold(true);
    label_busca_->setFont(font_sub);
    layout_grupo->addWidget(label_busca_);

    campo_busca_ = new QLineEdit(grupo_filtros_);
    campo_busca_->setClearButtonEnabled(true);
    campo_busca_->setFixedHeight(24);
    layout_grupo->addWidget(campo_busca_);

    // Linha divisória
    auto* linha2 = new QFrame(grupo_filtros_);
    linha2->setFrameShape(QFrame::HLine);
    linha2->setFrameShadow(QFrame::Sunken);
    layout_grupo->addWidget(linha2);

    // Checkboxes das Operações
    label_operacoes_ = new QLabel(grupo_filtros_);
    label_operacoes_->setFont(font_sub);
    layout_grupo->addWidget(label_operacoes_);

    auto* grid_ops = new QGridLayout();
    grid_ops->setContentsMargins(0, 0, 0, 0);
    grid_ops->setHorizontalSpacing(6);
    grid_ops->setVerticalSpacing(3);

    const QStringList ops = {
        QStringLiteral("op_added"),
        QStringLiteral("op_modified"),
        QStringLiteral("op_deleted"),
        QStringLiteral("op_renamed"),
        QStringLiteral("op_moved"),
        QStringLiteral("op_scanned")
    };

    for (int i = 0; i < ops.size(); ++i) {
        const QString& op = ops[i];
        const int row = i / 2;
        const int col = i % 2;

        auto* container_op = new QWidget(grupo_filtros_);
        auto* layout_op = new QHBoxLayout(container_op);
        layout_op->setContentsMargins(0, 0, 0, 0);
        layout_op->setSpacing(4);

        auto* cb = new QCheckBox(container_op);
        cb->setChecked(true);
        cb->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

        auto* chip = new QWidget(container_op);
        chip->setFixedSize(14, 14);
        chip->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

        auto* lbl = new QLabel(op, container_op);
        lbl->setCursor(Qt::PointingHandCursor);
        lbl->installEventFilter(new LabelClickFilter(cb, container_op));

        layout_op->addWidget(cb);
        layout_op->addWidget(chip);
        layout_op->addWidget(lbl, 1);

        grid_ops->addWidget(container_op, row, col);

        OpWidgets w;
        w.checkbox = cb;
        w.chip_cor = chip;
        w.label_nome = lbl;
        widgets_operacoes_.insert(op, w);

        QObject::connect(cb, &QCheckBox::toggled, this, [this, op](bool checked) {
            on_operacao_toggled(op, checked);
        });
    }
    layout_grupo->addLayout(grid_ops);

    // Linha divisória
    auto* linha3 = new QFrame(grupo_filtros_);
    linha3->setFrameShape(QFrame::HLine);
    linha3->setFrameShadow(QFrame::Sunken);
    layout_grupo->addWidget(linha3);

    // Filtro por Extensões
    label_extensoes_ = new QLabel(grupo_filtros_);
    label_extensoes_->setFont(font_sub);
    layout_grupo->addWidget(label_extensoes_);

    campo_extensoes_ = new QLineEdit(grupo_filtros_);
    campo_extensoes_->setClearButtonEnabled(true);
    campo_extensoes_->setFixedHeight(24);
    layout_grupo->addWidget(campo_extensoes_);

    // Botões de Ação
    auto* layout_botoes = new QHBoxLayout();
    layout_botoes->setContentsMargins(0, 4, 0, 0);
    layout_botoes->setSpacing(6);

    btn_avancados_ = new QPushButton(grupo_filtros_);
    btn_avancados_->setIcon(QIcon(source::utils::get_icon_path(QStringLiteral("filtro.ico"))));
    btn_avancados_->setFixedHeight(26);

    btn_limpar_ = new QPushButton(grupo_filtros_);
    btn_limpar_->setIcon(QIcon(source::utils::get_icon_path(QStringLiteral("clear.ico"))));
    btn_limpar_->setFixedHeight(26);

    layout_botoes->addWidget(btn_avancados_, 1);
    layout_botoes->addWidget(btn_limpar_, 1);
    layout_grupo->addLayout(layout_botoes);

    layout_principal->addWidget(grupo_filtros_);

    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setMinimumWidth(0);
}

void PainelFiltrosResumido::conectar_sinais() {
    debounce_timer_ = new QTimer(this);
    debounce_timer_->setSingleShot(true);
    debounce_timer_->setInterval(50);
    QObject::connect(debounce_timer_, &QTimer::timeout, this, &PainelFiltrosResumido::atualizar_contagens);

    QObject::connect(campo_busca_, &QLineEdit::textChanged, this, &PainelFiltrosResumido::on_busca_text_changed);
    QObject::connect(campo_extensoes_, &QLineEdit::textChanged, this, &PainelFiltrosResumido::on_extensao_text_changed);
    QObject::connect(btn_avancados_, &QPushButton::clicked, this, &PainelFiltrosResumido::on_abrir_filtros_avancados);
    QObject::connect(btn_limpar_, &QPushButton::clicked, this, &PainelFiltrosResumido::on_limpar_filtros);

    if (iface_ != nullptr) {
        if (iface_->loc != nullptr) {
            QObject::connect(iface_->loc, &source::ui::LocalizadorQt::idioma_alterado, this, [this](const QString&) {
                retraduzir();
                atualizar_contagens();
            });
        }

        if (iface_->painel_filtros != nullptr) {
            QObject::connect(iface_->painel_filtros, &source::tools::Filtros::filtroAplicado, this,
                             &PainelFiltrosResumido::sincronizar_com_filtros);
        }

        if (iface_->gerenciador_tabela != nullptr) {
            QObject::connect(iface_->gerenciador_tabela, &source::services::GerenciadorTabela::cores_processadas,
                             this, &PainelFiltrosResumido::atualizar_cores);
        }

        auto conectar_modelo = [this](QAbstractItemModel* model) {
            if (model == nullptr) return;
            QObject::connect(model, &QAbstractItemModel::rowsInserted, this, [this](const QModelIndex&, int, int) {
                agendar_atualizacao_contagens();
            });
            QObject::connect(model, &QAbstractItemModel::modelReset, this, [this]() {
                agendar_atualizacao_contagens();
            });
            QObject::connect(model, &QAbstractItemModel::rowsRemoved, this, [this](const QModelIndex&, int, int) {
                agendar_atualizacao_contagens();
            });
        };

        if (auto* view = qobject_cast<QTableView*>(iface_->tabela_dados)) {
            conectar_modelo(view->model());
        } else if (auto* tabela = qobject_cast<QTableWidget*>(iface_->tabela_dados)) {
            conectar_modelo(tabela->model());
        }
    }
}

void PainelFiltrosResumido::agendar_atualizacao_contagens() {
    if (debounce_timer_ != nullptr && !debounce_timer_->isActive()) {
        debounce_timer_->start();
    }
}

void PainelFiltrosResumido::retraduzir() {
    source::ui::LocalizadorQt* loc = (iface_ != nullptr) ? iface_->loc : nullptr;

    if (grupo_filtros_ != nullptr) {
        grupo_filtros_->setTitle(get_text(loc, QStringLiteral("summary_filters"), QStringLiteral("Filtros Resumidos")));
    }
    if (label_titulo_ != nullptr) {
        label_titulo_->setText(get_text(loc, QStringLiteral("event_filters"), QStringLiteral("Filtros de Eventos")));
    }
    if (label_busca_ != nullptr) {
        label_busca_->setText(get_text(loc, QStringLiteral("quick_search"), QStringLiteral("Busca Rápida:")));
    }
    if (campo_busca_ != nullptr) {
        campo_busca_->setPlaceholderText(
            get_text(loc, QStringLiteral("search_placeholder"), QStringLiteral("Buscar...")));
    }
    if (label_operacoes_ != nullptr) {
        label_operacoes_->setText(get_text(loc, QStringLiteral("operations"), QStringLiteral("Operações:")));
    }
    if (label_extensoes_ != nullptr) {
        label_extensoes_->setText(get_text(loc, QStringLiteral("extensions"), QStringLiteral("Extensões:")));
    }
    if (campo_extensoes_ != nullptr) {
        campo_extensoes_->setPlaceholderText(
            get_text(loc, QStringLiteral("extensions_hint"), QStringLiteral("ex: txt, log, doc")));
    }
    if (btn_avancados_ != nullptr) {
        btn_avancados_->setText(
            get_text(loc, QStringLiteral("advanced_filters"), QStringLiteral("Filtros Avançados")));
    }
    if (btn_limpar_ != nullptr) {
        QString texto_limpar = get_text(loc, QStringLiteral("clear_filters"), QStringLiteral("Limpar Filtros"));
        texto_limpar = texto_limpar.remove(':').trimmed();
        btn_limpar_->setText(texto_limpar);
    }

    const int nova_largura = calcular_largura_minima_conteudo();
    if (nova_largura != ultima_largura_calculada_) {
        ultima_largura_calculada_ = nova_largura;
        if (iface_ != nullptr) {
            iface_->reajustar_layout_tabela();
        }
    }
}

int PainelFiltrosResumido::calcular_largura_minima_conteudo() const {
    int max_linha = 0;

    // 1. Título do QGroupBox
    if (grupo_filtros_ != nullptr) {
        const int title_w = QFontMetrics(grupo_filtros_->font()).horizontalAdvance(grupo_filtros_->title()) + 24;
        max_linha = qMax(max_linha, title_w);
    }

    // 2. Linha de total
    if (label_total_ != nullptr && !label_total_->isHidden() && !label_total_->text().isEmpty()) {
        const int total_w = QFontMetrics(label_total_->font()).horizontalAdvance(label_total_->text()) + 8;
        max_linha = qMax(max_linha, total_w);
    }

    // 3. Rótulo de busca rápida
    if (label_busca_ != nullptr && !label_busca_->isHidden() && !label_busca_->text().isEmpty()) {
        const int busca_lbl_w = QFontMetrics(label_busca_->font()).horizontalAdvance(label_busca_->text());
        max_linha = qMax(max_linha, busca_lbl_w);
    }

    // 4. Campo de busca
    if (campo_busca_ != nullptr) {
        const QString txt = campo_busca_->text().isEmpty() ? campo_busca_->placeholderText() : campo_busca_->text();
        const int busca_w = QFontMetrics(campo_busca_->font()).horizontalAdvance(txt) + 32;
        max_linha = qMax(max_linha, busca_w);
    }

    // 5. Rótulo de operações
    if (label_operacoes_ != nullptr && !label_operacoes_->isHidden() && !label_operacoes_->text().isEmpty()) {
        const int ops_lbl_w = QFontMetrics(label_operacoes_->font()).horizontalAdvance(label_operacoes_->text());
        max_linha = qMax(max_linha, ops_lbl_w);
    }

    // 6. Grade de operações (2 colunas, 3 linhas)
    const QStringList col0_ops = {
        QStringLiteral("op_added"),
        QStringLiteral("op_deleted"),
        QStringLiteral("op_moved")
    };
    const QStringList col1_ops = {
        QStringLiteral("op_modified"),
        QStringLiteral("op_renamed"),
        QStringLiteral("op_scanned")
    };

    auto calc_item_w = [this](const QString& op_key) -> int {
        auto it = widgets_operacoes_.find(op_key);
        if (it == widgets_operacoes_.end()) return 0;
        int cb_w = 18;
        if (it.value().checkbox != nullptr) {
            cb_w = qMax(cb_w, it.value().checkbox->sizeHint().width());
        }
        const int chip_w = 14;
        int lbl_w = 0;
        if (it.value().label_nome != nullptr && !it.value().label_nome->text().isEmpty()) {
            lbl_w = QFontMetrics(it.value().label_nome->font()).horizontalAdvance(it.value().label_nome->text());
        }
        return cb_w + 4 + chip_w + 4 + lbl_w + 4;
    };

    int col0_max = 0;
    for (const auto& op : col0_ops) {
        col0_max = qMax(col0_max, calc_item_w(op));
    }
    int col1_max = 0;
    for (const auto& op : col1_ops) {
        col1_max = qMax(col1_max, calc_item_w(op));
    }
    const int grid_w = col0_max + 6 + col1_max;
    max_linha = qMax(max_linha, grid_w);

    // 7. Rótulo de extensões
    if (label_extensoes_ != nullptr && !label_extensoes_->isHidden() && !label_extensoes_->text().isEmpty()) {
        const int ext_lbl_w = QFontMetrics(label_extensoes_->font()).horizontalAdvance(label_extensoes_->text());
        max_linha = qMax(max_linha, ext_lbl_w);
    }

    // 8. Campo de extensões
    if (campo_extensoes_ != nullptr) {
        const QString txt = campo_extensoes_->text().isEmpty() ? campo_extensoes_->placeholderText() : campo_extensoes_->text();
        const int ext_w = QFontMetrics(campo_extensoes_->font()).horizontalAdvance(txt) + 32;
        max_linha = qMax(max_linha, ext_w);
    }

    // 9. Botões de ação (Filtros Avançados e Limpar Filtros)
    if (btn_avancados_ != nullptr && btn_limpar_ != nullptr) {
        int w1 = btn_avancados_->sizeHint().width();
        const int w1_fm = QFontMetrics(btn_avancados_->font()).horizontalAdvance(btn_avancados_->text()) + 32;
        w1 = qMax(w1, w1_fm);

        int w2 = btn_limpar_->sizeHint().width();
        const int w2_fm = QFontMetrics(btn_limpar_->font()).horizontalAdvance(btn_limpar_->text()) + 32;
        w2 = qMax(w2, w2_fm);

        const int botoes_w = w1 + 6 + w2;
        max_linha = qMax(max_linha, botoes_w);
    }

    return max_linha + 20;
}

void PainelFiltrosResumido::atualizar_cores() {
    QHash<QString, QColor> cores_padrao = {
        {QStringLiteral("op_added"), QColor(0, 0, 255)},
        {QStringLiteral("op_modified"), QColor(255, 98, 0)},
        {QStringLiteral("op_deleted"), QColor(255, 0, 0)},
        {QStringLiteral("op_renamed"), QColor(0, 255, 0)},
        {QStringLiteral("op_moved"), QColor(255, 0, 255)},
        {QStringLiteral("op_scanned"), QColor(128, 128, 128)},
    };

    auto* gc = (iface_ != nullptr)
                   ? qobject_cast<source::ui::GerenciamentoMenusUI::GerenciadorCores*>(
                         iface_->property("gerenciador_cores").value<QObject*>())
                   : nullptr;

    for (auto it = widgets_operacoes_.begin(); it != widgets_operacoes_.end(); ++it) {
        QColor cor = cores_padrao.value(it.key(), QColor(128, 128, 128));
        if (gc != nullptr) {
            const QColor custom(gc->obter_cor_hex(it.key()));
            if (custom.isValid()) {
                cor = custom;
            }
        }
        if (it.value().chip_cor != nullptr) {
            it.value().chip_cor->setStyleSheet(
                QStringLiteral("background-color: %1; border-radius: 3px;").arg(cor.name()));
        }
    }
}

bool PainelFiltrosResumido::filtros_estao_ativos() const {
    if (campo_busca_ != nullptr && !campo_busca_->text().trimmed().isEmpty()) {
        return true;
    }
    if (campo_extensoes_ != nullptr && !campo_extensoes_->text().trimmed().isEmpty()) {
        return true;
    }
    for (auto it = widgets_operacoes_.constBegin(); it != widgets_operacoes_.constEnd(); ++it) {
        if (it.value().checkbox != nullptr && !it.value().checkbox->isChecked()) {
            return true;
        }
    }
    if (iface_ != nullptr && iface_->painel_filtros != nullptr) {
        auto* parent = iface_->painel_filtros;
        if (auto* b = parent->findChild<QLineEdit*>(QStringLiteral("campo_busca"))) {
            if (!b->text().trimmed().isEmpty()) return true;
        }
        if (auto* e = parent->findChild<QLineEdit*>(QStringLiteral("campo_extensao"))) {
            if (!e->text().trimmed().isEmpty()) return true;
        }
        const QVariantMap map = parent->property("checkboxes_operacao").toMap();
        for (auto it = map.constBegin(); it != map.constEnd(); ++it) {
            if (auto* cb = qobject_cast<QCheckBox*>(it.value().value<QObject*>())) {
                if (!cb->isChecked()) return true;
            }
        }
    }
    return false;
}

void PainelFiltrosResumido::registrar_eventos(const QVariantList& eventos) {
    if (eventos.isEmpty()) {
        return;
    }
    total_geral_ += eventos.size();
    for (const auto& item : eventos) {
        const QVariantMap mapa = item.toMap();
        const QString tipo = mapa.value(QStringLiteral("tipo_operacao")).toString();
        const QString op = normalizar_op_key(tipo);
        contagens_totais_[op]++;
    }
    agendar_atualizacao_contagens();
}

void PainelFiltrosResumido::resetar_contagens() {
    contagens_totais_.clear();
    total_geral_ = 0;
    atualizar_contagens();
}

void PainelFiltrosResumido::recalcular_contagens_totais(const QVariantList& eventos) {
    contagens_totais_.clear();
    total_geral_ = eventos.size();
    for (const auto& item : eventos) {
        const QVariantMap mapa = item.toMap();
        const QString tipo = mapa.value(QStringLiteral("tipo_operacao")).toString();
        const QString op = normalizar_op_key(tipo);
        contagens_totais_[op]++;
    }
    agendar_atualizacao_contagens();
}

void PainelFiltrosResumido::atualizar_contagens() {
    if (iface_ == nullptr) return;

    source::ui::LocalizadorQt* loc = iface_->loc;
    QHash<QString, int> contadores;
    int total_eventos = 0;

    const bool filtrando = filtros_estao_ativos();
    if (filtrando && iface_->painel_filtros != nullptr &&
        iface_->painel_filtros->administrador_filtros_obj() != nullptr) {
        contadores = iface_->painel_filtros->administrador_filtros_obj()->contadores_ref();
        for (int val : contadores) {
            total_eventos += val;
        }
    } else {
        if (total_geral_ > 0 || !contagens_totais_.isEmpty()) {
            contadores = contagens_totais_;
            total_eventos = total_geral_;
        } else {
            // Se contagens_totais_ ainda não foi populado, tenta obter a partir do EventTableModel
            auto* view = qobject_cast<QTableView*>(iface_->tabela_dados);
            if (view != nullptr) {
                if (auto* model = qobject_cast<source::services::GerenciamentoTabela::EventTableModel*>(view->model())) {
                    const int total = model->total_events();
                    total_geral_ = total;
                    for (int r = 0; r < total; ++r) {
                        const QVariantMap ev = model->event_at(r);
                        const QString tipo = ev.value(QStringLiteral("tipo_operacao")).toString();
                        contagens_totais_[normalizar_op_key(tipo)]++;
                    }
                    contadores = contagens_totais_;
                    total_eventos = total_geral_;
                }
            }
        }
    }

    for (auto it = widgets_operacoes_.begin(); it != widgets_operacoes_.end(); ++it) {
        const QString& op_key = it.key();
        const int count = contadores.value(op_key, 0);
        const QString op_name = get_text(loc, op_key, op_key);
        if (it.value().label_nome != nullptr) {
            it.value().label_nome->setText(QStringLiteral("%1 (%2)").arg(op_name).arg(count));
        }
    }

    if (label_total_ != nullptr) {
        const QString total_format = get_text(loc, QStringLiteral("total_events"), QStringLiteral("Total: %1"));
        label_total_->setText(total_format.arg(total_eventos));
    }

    const int nova_largura = calcular_largura_minima_conteudo();
    if (nova_largura != ultima_largura_calculada_) {
        ultima_largura_calculada_ = nova_largura;
        if (iface_ != nullptr) {
            iface_->reajustar_layout_tabela();
        }
    }
}

void PainelFiltrosResumido::sincronizar_com_filtros() {
    if (bloqueando_sincronizacao_ || iface_ == nullptr || iface_->painel_filtros == nullptr) {
        atualizar_contagens();
        return;
    }

    bloqueando_sincronizacao_ = true;

    if (auto* busca = iface_->painel_filtros->findChild<QLineEdit*>(QStringLiteral("campo_busca"))) {
        if (campo_busca_ != nullptr && campo_busca_->text() != busca->text()) {
            campo_busca_->setText(busca->text());
        }
    }

    if (auto* ext = iface_->painel_filtros->findChild<QLineEdit*>(QStringLiteral("campo_extensao"))) {
        if (campo_extensoes_ != nullptr && campo_extensoes_->text() != ext->text()) {
            campo_extensoes_->setText(ext->text());
        }
    }

    const QVariantMap map = iface_->painel_filtros->property("checkboxes_operacao").toMap();
    for (auto it = widgets_operacoes_.begin(); it != widgets_operacoes_.end(); ++it) {
        if (map.contains(it.key())) {
            if (auto* cb = qobject_cast<QCheckBox*>(map.value(it.key()).value<QObject*>())) {
                if (it.value().checkbox != nullptr && it.value().checkbox->isChecked() != cb->isChecked()) {
                    it.value().checkbox->setChecked(cb->isChecked());
                }
            }
        }
    }

    bloqueando_sincronizacao_ = false;
    atualizar_contagens();
}

void PainelFiltrosResumido::on_busca_text_changed(const QString& texto) {
    if (bloqueando_sincronizacao_ || iface_ == nullptr || iface_->painel_filtros == nullptr) {
        return;
    }

    bloqueando_sincronizacao_ = true;
    if (auto* busca = iface_->painel_filtros->findChild<QLineEdit*>(QStringLiteral("campo_busca"))) {
        busca->setText(texto);
    } else if (iface_->painel_filtros->administrador_filtros_obj() != nullptr) {
        iface_->painel_filtros->administrador_filtros_obj()->aplicar_filtros();
    }
    bloqueando_sincronizacao_ = false;
}

void PainelFiltrosResumido::on_extensao_text_changed(const QString& texto) {
    if (bloqueando_sincronizacao_ || iface_ == nullptr || iface_->painel_filtros == nullptr) {
        return;
    }

    bloqueando_sincronizacao_ = true;
    if (auto* ext = iface_->painel_filtros->findChild<QLineEdit*>(QStringLiteral("campo_extensao"))) {
        ext->setText(texto);
    } else if (iface_->painel_filtros->administrador_filtros_obj() != nullptr) {
        iface_->painel_filtros->administrador_filtros_obj()->aplicar_filtros();
    }
    bloqueando_sincronizacao_ = false;
}

void PainelFiltrosResumido::on_operacao_toggled(const QString& op, bool checked) {
    if (bloqueando_sincronizacao_ || iface_ == nullptr || iface_->painel_filtros == nullptr) {
        return;
    }

    bloqueando_sincronizacao_ = true;
    const QVariantMap map = iface_->painel_filtros->property("checkboxes_operacao").toMap();
    if (map.contains(op)) {
        if (auto* cb = qobject_cast<QCheckBox*>(map.value(op).value<QObject*>())) {
            cb->setChecked(checked);
        }
    }
    if (iface_->painel_filtros->administrador_filtros_obj() != nullptr) {
        iface_->painel_filtros->administrador_filtros_obj()->aplicar_filtros();
    }
    bloqueando_sincronizacao_ = false;
}

void PainelFiltrosResumido::on_abrir_filtros_avancados() {
    if (iface_ != nullptr) {
        iface_->abrir_janela_filtros();
    }
}

void PainelFiltrosResumido::on_limpar_filtros() {
    if (iface_ == nullptr) {
        return;
    }

    bloqueando_sincronizacao_ = true;
    if (campo_busca_ != nullptr) campo_busca_->clear();
    if (campo_extensoes_ != nullptr) campo_extensoes_->clear();
    for (auto& w : widgets_operacoes_) {
        if (w.checkbox != nullptr) w.checkbox->setChecked(true);
    }
    bloqueando_sincronizacao_ = false;

    if (iface_->painel_filtros != nullptr) {
        iface_->painel_filtros->limpar_filtros();
    }
    atualizar_contagens();
}

}  // namespace source::ui

