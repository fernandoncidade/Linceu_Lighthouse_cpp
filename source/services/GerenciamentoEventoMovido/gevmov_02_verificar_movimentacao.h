// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariant>
#include <QVariantMap>

class QObject;

namespace source::services::GerenciamentoEventoMovido {

QString normalizar_caminho(const QString& caminho);
QVariant verificar_movimentacao(QObject* interfaceMonitor, const QVariant& evento);

}  // namespace source::services::GerenciamentoEventoMovido
