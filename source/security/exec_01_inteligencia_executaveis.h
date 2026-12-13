// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantMap>

namespace source::security {

class InteligenciaExecutaveis {
public:
    QVariantMap analyze(const QVariantMap& evento, const QVariantMap& contexto) const;
};

}  // namespace source::security
