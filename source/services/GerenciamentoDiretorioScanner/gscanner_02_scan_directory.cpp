// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gscanner_02_scan_directory.h"

#include <algorithm>
#include <atomic>
#include <functional>
#include <vector>

#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFileInfo>
#include <QMutex>
#include <QMutexLocker>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QThread>
#include <QThreadPool>

#include "source/security/secore_02_SecurityManager.h"
#include "source/security/secui_00_helpers.h"
#include "source/services/ob_01_Observador.h"
#include "source/services/ob_02_BaseEvento.h"
#include "source/services/ob_03_DiretorioScanner.h"
#include "source/services/ob_09_GerenciadorColunas.h"
#include "source/ui/ui_12_LocalizadorQt.h"
#include "source/utils/LogManager.h"

namespace {

struct ScanItem {
    QString nome;
    QString caminho;
    bool is_dir = false;
};

QString conn_name(const QString& db) {
    return QStringLiteral("scanner_snapshot_%1").arg(reinterpret_cast<quintptr>(db.constData()));
}

bool should_abort(source::services::DiretorioScanner* self) {
    return !self || QThread::currentThread()->isInterruptionRequested() ||
           (self->observador && self->observador->desligando);
}

bool wait_if_paused(source::services::DiretorioScanner* self) {
    while (self && !self->pause_event_set.load()) {
        if (should_abort(self)) return false;
        QThread::msleep(50);
    }
    return !should_abort(self);
}

int scan_registration_parallelism() {
    bool ok = false;
    const int configured = qEnvironmentVariableIntValue("LINCEU_SCAN_SECURITY_THREADS", &ok);
    if (ok) {
        return std::clamp(configured, 1, 16);
    }

    const int ideal = QThread::idealThreadCount();
    if (ideal <= 2) {
        return 2;
    }
    return std::clamp(ideal - 1, 2, 8);
}

QVariantMap build_evento_scan(source::services::DiretorioScanner* self, const QString& nome, const QString& caminho,
                              const QString& tipo, const QVariantMap& m) {
    Q_UNUSED(self);
    QVariantMap ev = m;
    ev.insert(QStringLiteral("tipo_operacao"), QStringLiteral("op_scanned"));
    ev.insert(QStringLiteral("nome"), nome);
    ev.insert(QStringLiteral("dir_anterior"), QString());
    ev.insert(QStringLiteral("dir_atual"), caminho);
    ev.insert(QStringLiteral("tipo"), tipo);
    if (!ev.contains(QStringLiteral("size_b"))) {
        ev.insert(QStringLiteral("size_b"), QString());
    }
    return ev;
}

QVariantMap prepare_scan_event(source::services::DiretorioScanner* self,
                               const QString& nome,
                               const QString& caminho,
                               bool is_dir,
                               const QString& folder_type_text) {
    const QString tipo = is_dir ? folder_type_text : self->get_file_type(caminho);
    QVariantMap item{{QStringLiteral("nome"), nome}, {QStringLiteral("dir_atual"), caminho}};

    QVariantMap metadados;
    if (!caminho.isEmpty() && self && self->gerenciador_colunas) {
        if (auto* gc = qobject_cast<source::services::GerenciadorColunas*>(self->gerenciador_colunas)) {
            metadados = gc->get_metadados(item);
        }
    }

    return build_evento_scan(self, nome, caminho, tipo, metadados);
}

}  // namespace

namespace source::services::GerenciamentoDiretorioScanner {

void scan_directory(source::services::DiretorioScanner* self, const QString& directory) {
    try {
        if (!self) return;

        // Limpa tabela snapshot no SQLite antes de iniciar nova varredura
        const QString connName = conn_name(self->db_path);
        {
            QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", connName);
            db.setDatabaseName(self->db_path);
            if (db.open()) {
                QSqlQuery q(db);
                q.exec("DELETE FROM snapshot");
                db.close();
            }
        }
        QSqlDatabase::removeDatabase(connName);

        // Fase 1: Coleta rápida de arquivos e diretórios em uma única passada (sem ordenação)
        std::vector<ScanItem> items;
        items.reserve(65536);

        QDirIterator it(directory,
                        QDir::NoDotAndDotDot | QDir::Files | QDir::Dirs | QDir::Hidden | QDir::System,
                        QDirIterator::Subdirectories);

        while (it.hasNext()) {
            if (should_abort(self)) {
                return;
            }
            it.next();
            const QFileInfo fi = it.fileInfo();
            if (fi.isSymLink()) {
                continue;
            }
#if QT_VERSION >= QT_VERSION_CHECK(6, 2, 0)
            if (fi.isJunction()) {
                continue;
            }
#endif
            items.push_back({fi.fileName(), fi.absoluteFilePath(), fi.isDir()});
        }

        const int total = static_cast<int>(items.size());
        self->total_arquivos = total;
        self->contador_processados = 0;
        self->ultimo_progresso = 0.0;
        self->ultimo_update_ui_ms = 0;
        emit self->progresso_atualizado(0, 0, total);

        if (total == 0 || should_abort(self)) {
            emit self->progresso_atualizado(100, 0, 0);
            emit self->scan_finalizado();
            return;
        }

        // Fase 2: Paralelismo real de processamento de metadados e persistência (2 a 8 threads)
        const int num_workers = scan_registration_parallelism();
        QThreadPool worker_pool;
        worker_pool.setMaxThreadCount(num_workers);
        worker_pool.setExpiryTimeout(-1);

        std::atomic<size_t> next_index{0};
        std::atomic<int> contador_concluido{0};
        std::atomic<qint64> last_ui_update_ms{QDateTime::currentMSecsSinceEpoch()};
        std::atomic<bool> interrupted{false};
        QMutex progress_lock;

        auto* evento_base = (self->observador != nullptr) ? self->observador->evento_base.get() : nullptr;
        auto* loc = (self->observador != nullptr) ? self->observador->loc : nullptr;
        const QString folder_type_text = loc ? loc->get_text(QStringLiteral("folder")) : QStringLiteral("folder");
        constexpr std::size_t kWorkChunkSize = 16;

        for (int w = 0; w < num_workers; ++w) {
            worker_pool.start([&, folder_type_text]() {
                while (!interrupted.load(std::memory_order_relaxed) && !should_abort(self)) {
                    const std::size_t chunk_start = next_index.fetch_add(kWorkChunkSize, std::memory_order_relaxed);
                    if (chunk_start >= items.size()) {
                        break;
                    }
                    const std::size_t chunk_end = std::min(chunk_start + kWorkChunkSize, items.size());

                    int processed_in_chunk = 0;
                    for (std::size_t idx = chunk_start; idx < chunk_end; ++idx) {
                        if (interrupted.load(std::memory_order_relaxed) || should_abort(self)) {
                            interrupted.store(true, std::memory_order_relaxed);
                            break;
                        }
                        if (!wait_if_paused(self)) {
                            interrupted.store(true, std::memory_order_relaxed);
                            break;
                        }

                        const ScanItem& item = items[idx];
                        const QVariantMap evento =
                            prepare_scan_event(self, item.nome, item.caminho, item.is_dir, folder_type_text);

                        try {
                            if (evento_base != nullptr && !should_abort(self)) {
                                evento_base->registrar_evento_no_banco(evento);
                            }
                        } catch (...) {
                            source::utils::LogManager::get_logger().error(
                                QStringLiteral("Erro ao registrar evento de scan em paralelo"), true);
                        }
                        ++processed_in_chunk;
                    }

                    if (processed_in_chunk <= 0) {
                        continue;
                    }

                    const int finished =
                        contador_concluido.fetch_add(processed_in_chunk, std::memory_order_relaxed) + processed_in_chunk;
                    const qint64 now_ms = QDateTime::currentMSecsSinceEpoch();
                    qint64 prev_ms = last_ui_update_ms.load(std::memory_order_relaxed);
                    if ((now_ms - prev_ms) >= 30 || finished == total) {
                        if (last_ui_update_ms.compare_exchange_strong(prev_ms, now_ms)) {
                            QMutexLocker locker(&progress_lock);
                            self->contador_processados = finished;
                            const int pct = total > 0 ? static_cast<int>((finished * 100.0) / total) : 100;
                            emit self->progresso_atualizado(pct, finished, total);
                        }
                    }
                }
            });
        }

        worker_pool.waitForDone();

        if (interrupted.load() || should_abort(self)) {
            return;
        }

        self->contador_processados = total;
        self->ultimo_progresso = 100.0;
        emit self->progresso_atualizado(100, total, total);
        emit self->scan_finalizado();
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro no scan_directory", true);
        throw;
    }
}

}  // namespace source::services::GerenciamentoDiretorioScanner
