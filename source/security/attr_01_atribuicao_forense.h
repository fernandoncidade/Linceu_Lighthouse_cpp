// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariantMap>

namespace source::security {

class AtribuicaoForense {
public:
    QVariantMap attribute(const QVariantMap& evento, const QVariantMap& contexto) const;
};

}  // namespace source::security
