// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QColor>
#include <QPoint>
#include <QSet>
#include <QString>
#include <QVariant>

namespace source::services { class GerenciadorTabela; }

namespace source::services::GerenciamentoTabela {

QVariantMap processar_cores_em_background(source::services::GerenciadorTabela* self, const QVariant& dados);

}  // namespace source::services::GerenciamentoTabela
