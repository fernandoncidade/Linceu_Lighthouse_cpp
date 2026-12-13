// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariant>

namespace source::services {
class BaseEvento;
}

namespace source::services::GerenciamentoBaseEvento {
void set_callback(source::services::BaseEvento* self, const QVariant& callback);
}
