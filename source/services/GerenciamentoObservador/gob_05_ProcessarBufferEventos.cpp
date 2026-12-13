// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gob_05_ProcessarBufferEventos.h"

#include <thread>

#include "source/services/ob_01_Observador.h"
#include "source/utils/LogManager.h"

namespace source::services::GerenciamentoObservador {
namespace {
constexpr int kMaxEventosPorCiclo = 512;
}

void processar_buffer_eventos(source::services::Observador* self) {
    while (self && self->ativo) {
        try {
            if (!self->pause_event_set) {
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
                continue;
            }

            std::deque<QVariantMap> eventos_para_processar;
            {
                std::unique_lock<std::mutex> lock(self->evento_lock);
                self->cv_buffer.wait_for(lock, std::chrono::milliseconds(100), [self]() {
                    return !self->ativo || !self->pause_event_set || !self->buffer_eventos.empty();
                });

                if (!self->ativo) {
                    break;
                }

                while (!self->buffer_eventos.empty() &&
                       static_cast<int>(eventos_para_processar.size()) < kMaxEventosPorCiclo) {
                    eventos_para_processar.push_back(std::move(self->buffer_eventos.front()));
                    self->buffer_eventos.pop_front();
                }
            }

            if (eventos_para_processar.empty()) {
                continue;
            }

            for (std::size_t idx = 0; idx < eventos_para_processar.size(); ++idx) {
                if (!self->pause_event_set || self->pausado || !self->ativo) {
                    std::lock_guard<std::mutex> lock(self->evento_lock);
                    for (std::size_t rev = eventos_para_processar.size(); rev > idx; --rev) {
                        self->buffer_eventos.push_front(std::move(eventos_para_processar[rev - 1]));
                    }
                    break;
                }
                try {
                    self->_processar_evento_interno(eventos_para_processar[idx]);
                } catch (...) {
                    source::utils::LogManager::get_logger().error("Erro ao processar evento do buffer", true);
                }
            }
        } catch (...) {
            source::utils::LogManager::get_logger().error("Erro crítico ao processar buffer de eventos", true);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    }
}

}  // namespace source::services::GerenciamentoObservador
