// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gadmfil_02_aplicar_filtros.h"

#include <algorithm>
#include <functional>
#include <ranges>

#include <QAbstractItemModel>
#include <QApplication>
#include <QCheckBox>
#include <QDate>
#include <QDateTime>
#include <QDateTimeEdit>
#include <QHash>
#include <QHeaderView>
#include <QLineEdit>
#include <QStringView>
#include <QTableView>
#include <QTableWidget>

#include "source/gui/ic_01_InterfaceMonitor.h"
#include "source/services/GerenciamentoTabela/gtab_47_EventTableModel.h"
#include "source/services/ob_09_GerenciadorColunas.h"
#include "source/tools/GerenciamentoAdministradorFiltros/gadmfil_00_operacao_utils.h"
#include "source/tools/fil_01_Filtros.h"
#include "source/tools/fil_03_AdministradorFiltros.h"
#include "source/ui/ui_12_LocalizadorQt.h"
#include "source/utils/LogManager.h"

namespace {
namespace filtros_detail = source::tools::GerenciamentoAdministradorFiltros::detail;

QString item_text(QTableWidget* tabela, int row, int col) {
    if (!tabela || col < 0) return QString();
    auto* item = tabela->item(row, col);
    return item ? item->text() : QString();
}

QDateTime parse_data_evento(const QString& texto) {
    const QString s = texto.trimmed();
    if (s.isEmpty()) return {};

    QDateTime dt = QDateTime::fromString(s, QStringLiteral("yyyy-MM-dd HH:mm:ss"));
    if (!dt.isValid()) dt = QDateTime::fromString(s, QStringLiteral("dd/MM/yyyy HH:mm:ss"));
    if (!dt.isValid()) {
        const qsizetype sp = s.indexOf(u' ');
        const QStringView first = (sp > 0) ? QStringView(s).sliced(0, sp) : QStringView(s);
        dt = QDateTime::fromString(first.toString(), QStringLiteral("yyyy-MM-dd"));
    }
    return dt;
}

QString extrair_extensao_lower(const QString& nome) {
    const qsizetype dot = nome.lastIndexOf(u'.');
    if (dot < 0 || dot + 1 >= nome.size()) {
        return {};
    }
    return nome.mid(dot + 1).toLower();
}

QStringList preparar_extensoes_ordenadas(QLineEdit* campo_ext) {
    QStringList extensoes;
    if (!campo_ext) {
        return extensoes;
    }
    for (const QString& raw : campo_ext->text().split(QLatin1Char(','))) {
        const QString ext = raw.trimmed().toLower();
        if (!ext.isEmpty()) {
            extensoes.append(ext);
        }
    }
    std::ranges::sort(extensoes);
    const auto [dup_first, dup_last] = std::ranges::unique(extensoes);
    extensoes.erase(dup_first, dup_last);
    return extensoes;
}

bool checkbox_checked(source::tools::Filtros* parent, const QString& objectName) {
    if (!parent) return false;
    auto* cb = parent->findChild<QCheckBox*>(objectName);
    return cb && cb->isChecked();
}

bool operacao_cb_checked(source::tools::Filtros* parent, const QString& op_key) {
    if (!parent) return true;
    auto* cb = filtros_detail::checkbox_operacao(parent, op_key);
    if (cb != nullptr) {
        return cb->isChecked();
    }
    auto* cb_child = parent->findChild<QCheckBox*>(op_key);
    if (cb_child != nullptr) {
        return cb_child->isChecked();
    }
    return true;
}

QString model_text(QAbstractItemModel* model, int row, int col) {
    if (model == nullptr || row < 0 || col < 0 || row >= model->rowCount() ||
        col >= model->columnCount()) {
        return {};
    }
    return model->index(row, col).data(Qt::DisplayRole).toString();
}

void popular_indices_por_cabecalho(QAbstractItemModel* model, QHash<QString, int>& indices) {
    if (model == nullptr) {
        return;
    }

    for (int col = 0; col < model->columnCount(); ++col) {
        const QString h = model->headerData(col, Qt::Horizontal, Qt::DisplayRole).toString().toLower();
        if (h.contains(QStringLiteral("operação")) || h.contains(QStringLiteral("operacao")) ||
            h.contains(QStringLiteral("event")) || h.contains(QStringLiteral("operation"))) {
            indices[QStringLiteral("tipo_operacao")] = col;
        } else if (h.contains(QStringLiteral("nome")) || h.contains(QStringLiteral("name"))) {
            indices[QStringLiteral("nome")] = col;
        } else if (h.contains(QStringLiteral("anterior")) || h.contains(QStringLiteral("previous"))) {
            indices[QStringLiteral("dir_anterior")] = col;
        } else if (h.contains(QStringLiteral("atual")) || h.contains(QStringLiteral("current"))) {
            indices[QStringLiteral("dir_atual")] = col;
        } else if (h.contains(QStringLiteral("modif"))) {
            indices[QStringLiteral("data_modificacao")] = col;
        } else if (h.contains(QStringLiteral("cria")) || h.contains(QStringLiteral("creat"))) {
            indices[QStringLiteral("data_criacao")] = col;
        }
    }
}

void popular_indices_por_cabecalho(QTableWidget* tabela, QHash<QString, int>& indices) {
    if (tabela == nullptr) {
        return;
    }

    for (int col = 0; col < tabela->columnCount(); ++col) {
        const QString h =
            tabela->horizontalHeaderItem(col) ? tabela->horizontalHeaderItem(col)->text().toLower()
                                              : QString();
        if (h.contains(QStringLiteral("operação")) || h.contains(QStringLiteral("operacao")) ||
            h.contains(QStringLiteral("event")) || h.contains(QStringLiteral("operation"))) {
            indices[QStringLiteral("tipo_operacao")] = col;
        } else if (h.contains(QStringLiteral("nome")) || h.contains(QStringLiteral("name"))) {
            indices[QStringLiteral("nome")] = col;
        } else if (h.contains(QStringLiteral("anterior")) || h.contains(QStringLiteral("previous"))) {
            indices[QStringLiteral("dir_anterior")] = col;
        } else if (h.contains(QStringLiteral("atual")) || h.contains(QStringLiteral("current"))) {
            indices[QStringLiteral("dir_atual")] = col;
        } else if (h.contains(QStringLiteral("modif"))) {
            indices[QStringLiteral("data_modificacao")] = col;
        } else if (h.contains(QStringLiteral("cria")) || h.contains(QStringLiteral("creat"))) {
            indices[QStringLiteral("data_criacao")] = col;
        }
    }
}

void garantir_indices_padrao(QHash<QString, int>& indices) {
    if (!indices.contains(QStringLiteral("tipo_operacao"))) indices[QStringLiteral("tipo_operacao")] = 0;
    if (!indices.contains(QStringLiteral("nome"))) indices[QStringLiteral("nome")] = 1;
    if (!indices.contains(QStringLiteral("dir_anterior"))) indices[QStringLiteral("dir_anterior")] = 2;
    if (!indices.contains(QStringLiteral("dir_atual"))) indices[QStringLiteral("dir_atual")] = 3;
}

QHash<QString, int> indices_tabela_widget(QTableWidget* tabela,
                                          source::services::GerenciadorColunas* gerenciador_colunas) {
    QHash<QString, int> indices;
    if (gerenciador_colunas != nullptr && !gerenciador_colunas->COLUNAS_DISPONIVEIS.isEmpty()) {
        QList<QPair<QString, QVariantMap>> colunas_visiveis;
        colunas_visiveis.reserve(gerenciador_colunas->COLUNAS_DISPONIVEIS.size());
        for (auto it = gerenciador_colunas->COLUNAS_DISPONIVEIS.constBegin();
             it != gerenciador_colunas->COLUNAS_DISPONIVEIS.constEnd(); ++it) {
            if (it.value().value("visivel").toBool()) {
                colunas_visiveis.append({it.key(), it.value()});
            }
        }

        std::ranges::sort(colunas_visiveis,
                          [](const QPair<QString, QVariantMap>& a, const QPair<QString, QVariantMap>& b) {
                              return a.second.value("ordem").toInt() < b.second.value("ordem").toInt();
                          });

        int idx = 0;
        for (const auto& col : colunas_visiveis) {
            indices[col.first] = idx;
            idx += 1;
        }
    } else {
        popular_indices_por_cabecalho(tabela, indices);
    }

    garantir_indices_padrao(indices);
    return indices;
}

QHash<QString, int> indices_tabela_view(QTableView* view) {
    QHash<QString, int> indices;
    auto* model = view != nullptr ? view->model() : nullptr;
    if (auto* event_model =
            qobject_cast<source::services::GerenciamentoTabela::EventTableModel*>(model)) {
        const QStringList keys = {
            QStringLiteral("tipo_operacao"),
            QStringLiteral("nome"),
            QStringLiteral("dir_anterior"),
            QStringLiteral("dir_atual"),
            QStringLiteral("data_modificacao"),
            QStringLiteral("data_criacao"),
        };
        for (const QString& key : keys) {
            const int index = event_model->column_index_for_key(key);
            if (index >= 0) {
                indices[key] = index;
            }
        }
    } else {
        popular_indices_por_cabecalho(model, indices);
    }

    garantir_indices_padrao(indices);
    return indices;
}

void aplicar_filtros_event_model(source::tools::AdministradorFiltros* self,
                                source::tools::Filtros* parent,
                                source::services::GerenciamentoTabela::EventTableModel* event_model,
                                QTableView* view) {
    if (!self || !parent || !event_model || !view) return;

    auto* campo_busca = parent->findChild<QLineEdit*>(QStringLiteral("campo_busca"));
    auto* campo_ext = parent->findChild<QLineEdit*>(QStringLiteral("campo_extensao"));
    auto* data_inicial = parent->findChild<QDateTimeEdit*>(QStringLiteral("data_inicial"));
    auto* data_final = parent->findChild<QDateTimeEdit*>(QStringLiteral("data_final"));

    const QString texto_busca = campo_busca ? campo_busca->text().trimmed() : QString();
    const bool tem_busca = !texto_busca.isEmpty();

    const QStringList extensoes = preparar_extensoes_ordenadas(campo_ext);
    const bool tem_ext = !extensoes.isEmpty();

    const QDateTime dt_ini = data_inicial ? data_inicial->dateTime() : QDateTime::fromSecsSinceEpoch(0);
    const QDateTime dt_fim = data_final ? data_final->dateTime() : QDateTime::currentDateTime();

    const bool allow_moved = operacao_cb_checked(parent, QStringLiteral("op_moved"));
    const bool allow_renamed = operacao_cb_checked(parent, QStringLiteral("op_renamed"));
    const bool allow_added = operacao_cb_checked(parent, QStringLiteral("op_added"));
    const bool allow_deleted = operacao_cb_checked(parent, QStringLiteral("op_deleted"));
    const bool allow_modified = operacao_cb_checked(parent, QStringLiteral("op_modified"));
    const bool allow_scanned = operacao_cb_checked(parent, QStringLiteral("op_scanned"));
    const bool todas_ops_permitidas = allow_moved && allow_renamed && allow_added &&
                                      allow_deleted && allow_modified && allow_scanned;

    const bool ign_moved = checkbox_checked(parent, QStringLiteral("ignorar_mover"));
    const bool ign_renamed = checkbox_checked(parent, QStringLiteral("ignorar_renomeados"));
    const bool ign_added = checkbox_checked(parent, QStringLiteral("ignorar_adicionados"));
    const bool ign_deleted = checkbox_checked(parent, QStringLiteral("ignorar_excluidos"));
    const bool ign_modified = checkbox_checked(parent, QStringLiteral("ignorar_data_modificados"));
    const bool ign_scanned = checkbox_checked(parent, QStringLiteral("ignorar_escaneados"));

    auto& cont_orig = self->contadores_originais_ref();
    auto& cont_filt = self->contadores_ref();

    auto* loc = parent->localizador();
    const int row_count = event_model->rowCount();

    for (int row = 0; row < row_count; ++row) {
        const QVariantMap& row_data = event_model->event_at(row);

        QString chave = row_data.value(QStringLiteral("tipo_operacao")).toString().trimmed();
        if (!chave.startsWith(QLatin1String("op_"), Qt::CaseInsensitive)) {
            QString resolvida = event_model->resolver_chave_operacao(chave);
            if (resolvida.isEmpty()) {
                resolvida = filtros_detail::resolver_chave_operacao(loc, chave);
            }
            chave = resolvida;
        } else {
            chave = chave.toLower();
        }
        if (chave.isEmpty()) {
            chave = QStringLiteral("op_scanned");
        }

        if (!chave.isEmpty() && cont_orig.contains(chave)) {
            cont_orig[chave] += 1;
        }

        bool mostrar = true;

        if (!todas_ops_permitidas) {
            if (chave == QLatin1String("op_added") && !allow_added) mostrar = false;
            else if (chave == QLatin1String("op_modified") && !allow_modified) mostrar = false;
            else if (chave == QLatin1String("op_deleted") && !allow_deleted) mostrar = false;
            else if (chave == QLatin1String("op_renamed") && !allow_renamed) mostrar = false;
            else if (chave == QLatin1String("op_moved") && !allow_moved) mostrar = false;
            else if (chave == QLatin1String("op_scanned") && !allow_scanned) mostrar = false;
        }

        if (mostrar && tem_busca) {
            const QString nome = row_data.value(QStringLiteral("nome")).toString();
            const QString dir_ant = row_data.value(QStringLiteral("dir_anterior")).toString();
            const QString dir_at = row_data.value(QStringLiteral("dir_atual")).toString();
            if (!QStringView(nome).contains(texto_busca, Qt::CaseInsensitive) &&
                !QStringView(dir_ant).contains(texto_busca, Qt::CaseInsensitive) &&
                !QStringView(dir_at).contains(texto_busca, Qt::CaseInsensitive)) {
                mostrar = false;
            }
        }

        if (mostrar && tem_ext) {
            const QString nome = row_data.value(QStringLiteral("nome")).toString();
            const QString ext = extrair_extensao_lower(nome);
            if (!std::ranges::binary_search(extensoes, ext)) {
                mostrar = false;
            }
        }

        if (mostrar) {
            bool ignorar_data = false;
            if (chave == QLatin1String("op_moved")) ignorar_data = ign_moved;
            else if (chave == QLatin1String("op_renamed")) ignorar_data = ign_renamed;
            else if (chave == QLatin1String("op_added")) ignorar_data = ign_added;
            else if (chave == QLatin1String("op_deleted")) ignorar_data = ign_deleted;
            else if (chave == QLatin1String("op_modified")) ignorar_data = ign_modified;
            else if (chave == QLatin1String("op_scanned")) ignorar_data = ign_scanned;

            if (!ignorar_data) {
                QString data_texto = row_data.value(QStringLiteral("data_modificacao")).toString();
                if (data_texto.trimmed().isEmpty()) {
                    data_texto = row_data.value(QStringLiteral("data_criacao")).toString();
                }
                if (!data_texto.trimmed().isEmpty()) {
                    const QDateTime data_evento = parse_data_evento(data_texto);
                    if (data_evento.isValid() && (data_evento < dt_ini || data_evento > dt_fim)) {
                        mostrar = false;
                    }
                }
            }
        }

        if (mostrar && !chave.isEmpty() && cont_filt.contains(chave)) {
            cont_filt[chave] += 1;
        }

        const bool deve_esconder = !mostrar;
        if (view->isRowHidden(row) != deve_esconder) {
            view->setRowHidden(row, deve_esconder);
        }
    }
}

void aplicar_filtros_linhas(source::tools::AdministradorFiltros* self,
                            source::tools::Filtros* parent,
                            int row_count,
                            const QHash<QString, int>& indices,
                            const std::function<QString(int, int)>& text_at,
                            const std::function<void(int, bool)>& set_hidden) {
    if (self == nullptr || parent == nullptr || row_count <= 0 || !text_at || !set_hidden) {
        return;
    }

    auto* campo_busca = parent->findChild<QLineEdit*>(QStringLiteral("campo_busca"));
    auto* campo_ext = parent->findChild<QLineEdit*>(QStringLiteral("campo_extensao"));
    auto* data_inicial = parent->findChild<QDateTimeEdit*>(QStringLiteral("data_inicial"));
    auto* data_final = parent->findChild<QDateTimeEdit*>(QStringLiteral("data_final"));

    const QString texto_busca = campo_busca ? campo_busca->text().trimmed() : QString();
    const bool tem_busca = !texto_busca.isEmpty();

    const QStringList extensoes = preparar_extensoes_ordenadas(campo_ext);
    const bool tem_ext = !extensoes.isEmpty();

    const QDateTime dt_ini = data_inicial ? data_inicial->dateTime() : QDateTime::fromSecsSinceEpoch(0);
    const QDateTime dt_fim = data_final ? data_final->dateTime() : QDateTime::currentDateTime();

    const bool allow_moved = operacao_cb_checked(parent, QStringLiteral("op_moved"));
    const bool allow_renamed = operacao_cb_checked(parent, QStringLiteral("op_renamed"));
    const bool allow_added = operacao_cb_checked(parent, QStringLiteral("op_added"));
    const bool allow_deleted = operacao_cb_checked(parent, QStringLiteral("op_deleted"));
    const bool allow_modified = operacao_cb_checked(parent, QStringLiteral("op_modified"));
    const bool allow_scanned = operacao_cb_checked(parent, QStringLiteral("op_scanned"));
    const bool todas_ops_permitidas = allow_moved && allow_renamed && allow_added &&
                                      allow_deleted && allow_modified && allow_scanned;

    const bool ign_moved = checkbox_checked(parent, QStringLiteral("ignorar_mover"));
    const bool ign_renamed = checkbox_checked(parent, QStringLiteral("ignorar_renomeados"));
    const bool ign_added = checkbox_checked(parent, QStringLiteral("ignorar_adicionados"));
    const bool ign_deleted = checkbox_checked(parent, QStringLiteral("ignorar_excluidos"));
    const bool ign_modified = checkbox_checked(parent, QStringLiteral("ignorar_data_modificados"));
    const bool ign_scanned = checkbox_checked(parent, QStringLiteral("ignorar_escaneados"));

    auto text_by_key = [&](int row, const QString& key, int fallback_col = -1) {
        return text_at(row, indices.value(key, fallback_col));
    };

    auto* loc = parent->localizador();
    auto& cont_orig = self->contadores_originais_ref();
    auto& cont_filt = self->contadores_ref();

    for (int row = 0; row < row_count; ++row) {
        const QString tipo_op = text_by_key(row, QStringLiteral("tipo_operacao"), 0);
        const QString chave = filtros_detail::resolver_chave_operacao(loc, tipo_op);
        if (!chave.isEmpty() && cont_orig.contains(chave)) {
            cont_orig[chave] += 1;
        }

        bool mostrar = true;

        if (!todas_ops_permitidas) {
            if (chave == QLatin1String("op_added") && !allow_added) mostrar = false;
            else if (chave == QLatin1String("op_modified") && !allow_modified) mostrar = false;
            else if (chave == QLatin1String("op_deleted") && !allow_deleted) mostrar = false;
            else if (chave == QLatin1String("op_renamed") && !allow_renamed) mostrar = false;
            else if (chave == QLatin1String("op_moved") && !allow_moved) mostrar = false;
            else if (chave == QLatin1String("op_scanned") && !allow_scanned) mostrar = false;
            else if (!tipo_op.isEmpty() && !filtros_detail::operacao_permitida(parent, tipo_op)) mostrar = false;
        }

        if (mostrar && tem_busca) {
            bool encontrado = false;
            for (const QString& campo : {QStringLiteral("nome"), QStringLiteral("dir_anterior"), QStringLiteral("dir_atual")}) {
                const QString txt = text_by_key(row, campo);
                if (!txt.isEmpty() && QStringView(txt).contains(texto_busca, Qt::CaseInsensitive)) {
                    encontrado = true;
                    break;
                }
            }
            if (!encontrado) mostrar = false;
        }

        if (mostrar && tem_ext) {
            const QString nome = text_by_key(row, QStringLiteral("nome"), 1);
            const QString ext = extrair_extensao_lower(nome);
            if (!std::ranges::binary_search(extensoes, ext)) mostrar = false;
        }

        if (mostrar) {
            bool ignorar_data = false;
            if (chave == QLatin1String("op_moved")) ignorar_data = ign_moved;
            else if (chave == QLatin1String("op_renamed")) ignorar_data = ign_renamed;
            else if (chave == QLatin1String("op_added")) ignorar_data = ign_added;
            else if (chave == QLatin1String("op_deleted")) ignorar_data = ign_deleted;
            else if (chave == QLatin1String("op_modified")) ignorar_data = ign_modified;
            else if (chave == QLatin1String("op_scanned")) ignorar_data = ign_scanned;

            if (!ignorar_data) {
                QString data_texto = text_by_key(row, QStringLiteral("data_modificacao"));
                if (data_texto.trimmed().isEmpty()) {
                    data_texto = text_by_key(row, QStringLiteral("data_criacao"));
                }

                if (!data_texto.trimmed().isEmpty()) {
                    const QDateTime data_evento = parse_data_evento(data_texto);
                    if (data_evento.isValid() && (data_evento < dt_ini || data_evento > dt_fim)) {
                        mostrar = false;
                    }
                }
            }
        }

        if (mostrar && !chave.isEmpty() && cont_filt.contains(chave)) {
            cont_filt[chave] += 1;
        }

        set_hidden(row, !mostrar);
    }
}
}

namespace source::tools::GerenciamentoAdministradorFiltros {

void aplicar_filtros(source::tools::AdministradorFiltros* self) {
    try {
        if (!self || !self->parent_obj()) return;
        auto* parent = self->parent_obj();

        self->salvar_estado_checkboxes();

        for (auto it = self->contadores_ref().begin(); it != self->contadores_ref().end(); ++it) it.value() = 0;
        for (auto it = self->contadores_originais_ref().begin(); it != self->contadores_originais_ref().end(); ++it) it.value() = 0;

        source::services::GerenciadorColunas* gerenciador_colunas = nullptr;
        for (QWidget* widget : QApplication::topLevelWidgets()) {
            if (auto* monitor = qobject_cast<source::gui::InterfaceMonitor*>(widget);
                monitor != nullptr && monitor->gerenciador_colunas != nullptr) {
                gerenciador_colunas = monitor->gerenciador_colunas;
                break;
            }
        }

        if (auto* tabela = qobject_cast<QTableWidget*>(parent->tabela_dados())) {
            tabela->setUpdatesEnabled(false);
            const QHash<QString, int> indices = indices_tabela_widget(tabela, gerenciador_colunas);
            aplicar_filtros_linhas(
                self,
                parent,
                tabela->rowCount(),
                indices,
                [tabela](int row, int col) { return item_text(tabela, row, col); },
                [tabela](int row, bool hidden) {
                    if (tabela->isRowHidden(row) != hidden) {
                        tabela->setRowHidden(row, hidden);
                    }
                });
            tabela->setUpdatesEnabled(true);
            if (tabela->viewport() != nullptr) {
                tabela->viewport()->update();
            }
        } else if (auto* view = qobject_cast<QTableView*>(parent->tabela_dados())) {
            QAbstractItemModel* model = view->model();
            if (model == nullptr) {
                return;
            }

            view->setUpdatesEnabled(false);
            if (view->verticalHeader() != nullptr) {
                view->verticalHeader()->setUpdatesEnabled(false);
            }

            if (auto* event_model = qobject_cast<source::services::GerenciamentoTabela::EventTableModel*>(model)) {
                aplicar_filtros_event_model(self, parent, event_model, view);
            } else {
                const QHash<QString, int> indices = indices_tabela_view(view);
                aplicar_filtros_linhas(
                    self,
                    parent,
                    model->rowCount(),
                    indices,
                    [model](int row, int col) { return model_text(model, row, col); },
                    [view](int row, bool hidden) {
                        if (view->isRowHidden(row) != hidden) {
                            view->setRowHidden(row, hidden);
                        }
                    });
            }

            if (view->verticalHeader() != nullptr) {
                view->verticalHeader()->setUpdatesEnabled(true);
            }
            view->setUpdatesEnabled(true);
            if (view->viewport() != nullptr) {
                view->viewport()->update();
            }
        } else {
            return;
        }

        self->sincronizar_menu_principal_com_filtros();
        emit parent->filtroAplicado();
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao aplicar filtros", true);
        if (self && self->parent_obj()) {
            if (auto* tabela = qobject_cast<QTableWidget*>(self->parent_obj()->tabela_dados())) {
                for (int row = 0; row < tabela->rowCount(); ++row) tabela->setRowHidden(row, false);
            } else if (auto* view = qobject_cast<QTableView*>(self->parent_obj()->tabela_dados())) {
                const int total = view->model() != nullptr ? view->model()->rowCount() : 0;
                for (int row = 0; row < total; ++row) view->setRowHidden(row, false);
            }
        }
    }
}

}  // namespace source::tools::GerenciamentoAdministradorFiltros
