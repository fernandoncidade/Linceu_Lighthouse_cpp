// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QList>
#include <QVariantList>

namespace source::services {
class DiretorioScanner;
}

namespace source::services::GerenciamentoDiretorioScanner {
void _process_batch(source::services::DiretorioScanner* self, const QList<QVariantList>& batch);
}
