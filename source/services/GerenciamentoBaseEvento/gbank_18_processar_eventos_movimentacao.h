// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <functional>

#include <QList>
#include <QVariantMap>

namespace source::services {
class BaseEvento;
}

namespace source::services::GerenciamentoBaseEvento {
void processar_eventos_movimentacao(source::services::BaseEvento* self, const QList<QVariantMap>& eventos_movidos, const std::function<void()>& callback = {});
}
