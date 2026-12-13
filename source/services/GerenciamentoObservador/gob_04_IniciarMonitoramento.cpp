// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gob_04_IniciarMonitoramento.h"

#include <QMetaObject>
#include <stop_token>
#include <thread>

#include "source/services/ob_01_Observador.h"
#include "source/ui/ui_12_LocalizadorQt.h"
#include "source/utils/LogManager.h"

namespace source::services::GerenciamentoObservador {

void iniciar_monitoramento(source::services::Observador* self) {
    try {
        if (!self) return;

        self->thread = std::make_unique<std::jthread>([self](std::stop_token) { self->monitorar(); });
        self->thread_buffer = std::make_unique<std::jthread>([self](std::stop_token st) {
            std::stop_callback wake(st, [self]() { self->cv_buffer.notify_all(); });
            self->processar_buffer_eventos();
        });

        if (self->interface) {
            // A tabela ja recebe os eventos do scan em streaming.
            // Evite reler tudo do banco aqui para nao travar a GUI na transicao 99%->100%.
            QMetaObject::invokeMethod(self->interface, "atualizar_status", Qt::QueuedConnection);

            self->interface->setProperty("_resultado_chave", QVariant());
            QObject* rotulo = self->interface->property("rotulo_resultado").value<QObject*>();
            if (rotulo && self->loc) {
                QMetaObject::invokeMethod(rotulo, "setText", Qt::QueuedConnection, Q_ARG(QString, self->loc->get_text("monitoring_started")));
            }
        }
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao iniciar monitoramento", true);
    }
}

}  // namespace source::services::GerenciamentoObservador
