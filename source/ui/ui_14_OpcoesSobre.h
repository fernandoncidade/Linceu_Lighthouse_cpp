// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace source::ui::OpcoesSobre {

extern QString SITE_LICENSES;
extern QString GNU_AGPL_V3_LICENSE_PATH;
extern QString GNU_AGPL_V3_LICENSE_TEXT;
extern QString GNU_LGPL_V3_LICENSE_PATH;
extern QString GNU_LGPL_V3_LICENSE_TEXT;

extern QString LICENSE_TEXT_PT_BR;
extern QString LICENSE_TEXT_EN_US;
extern QString LICENSE_TEXT_ES_ES;
extern QString LICENSE_TEXT_FR_FR;
extern QString LICENSE_TEXT_IT_IT;
extern QString LICENSE_TEXT_DE_DE;

extern QString NOTICE_TEXT_PT_BR;
extern QString NOTICE_TEXT_EN_US;
extern QString NOTICE_TEXT_ES_ES;
extern QString NOTICE_TEXT_FR_FR;
extern QString NOTICE_TEXT_IT_IT;
extern QString NOTICE_TEXT_DE_DE;

extern QString ABOUT_TEXT_PT_BR;
extern QString ABOUT_TEXT_EN_US;
extern QString ABOUT_TEXT_ES_ES;
extern QString ABOUT_TEXT_FR_FR;
extern QString ABOUT_TEXT_IT_IT;
extern QString ABOUT_TEXT_DE_DE;

extern QString PRIVACY_POLICY_PT_BR;
extern QString PRIVACY_POLICY_EN_US;
extern QString PRIVACY_POLICY_ES_ES;
extern QString PRIVACY_POLICY_FR_FR;
extern QString PRIVACY_POLICY_IT_IT;
extern QString PRIVACY_POLICY_DE_DE;

extern QString HISTORY_APP_PT_BR;
extern QString HISTORY_APP_EN_US;
extern QString HISTORY_APP_ES_ES;
extern QString HISTORY_APP_FR_FR;
extern QString HISTORY_APP_IT_IT;
extern QString HISTORY_APP_DE_DE;

extern QString RELEASE_NOTES_PT_BR;
extern QString RELEASE_NOTES_EN_US;
extern QString RELEASE_NOTES_ES_ES;
extern QString RELEASE_NOTES_FR_FR;
extern QString RELEASE_NOTES_IT_IT;
extern QString RELEASE_NOTES_DE_DE;

void carregar_conteudos();
[[nodiscard]] bool has_official_legal_assets();
[[nodiscard]] QString build_fork_neutral_placeholder(const QString& section, const QString& idioma);

}  // namespace source::ui::OpcoesSobre
