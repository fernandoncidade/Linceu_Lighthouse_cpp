// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QVariant>

#include "ch_07_LgplChartModel.h"

namespace source::charts_lgpl {

class LegacyVariantChartAdapter {
public:
    static bool supports(const QString& kind);
    static ChartDataSet adapt(const QString& fallbackTitle, const QVariant& figure);
};

}  // namespace source::charts_lgpl
