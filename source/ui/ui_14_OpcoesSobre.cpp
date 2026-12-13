// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "ui_14_OpcoesSobre.h"

#include <QCoreApplication>

#include "source/utils/ApplicationPathUtils.h"
#include "source/utils/LogManager.h"

namespace source::ui::OpcoesSobre {

QString SITE_LICENSES = QStringLiteral(
    "https://www.gnu.org/licenses/agpl-3.0.html.en\n"
    "https://www.gnu.org/licenses/gpl-3.0.html.en\n"
    "https://www.gnu.org/licenses/lgpl-3.0.html.en\n"
    "https://opensource.org/licenses/BSD-2-Clause\n"
    "https://opensource.org/licenses/BSD-3-Clause\n"
    "https://www.apache.org/licenses/LICENSE-2.0\n"
    "https://opensource.org/licenses/MIT\n"
    "https://www.sqlite.org/copyright.html\n");

QString GNU_AGPL_V3_LICENSE_PATH =
    QStringLiteral("source/assets/LICENSES/GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt");
QString GNU_AGPL_V3_LICENSE_TEXT;

QString GNU_LGPL_V3_LICENSE_PATH =
    QStringLiteral("source/assets/LICENSES/GNU LESSER GENERAL PUBLIC LICENSE Version 3.txt");
QString GNU_LGPL_V3_LICENSE_TEXT;

QString LICENSE_TEXT_PT_BR;
QString LICENSE_TEXT_EN_US;
QString LICENSE_TEXT_ES_ES;
QString LICENSE_TEXT_FR_FR;
QString LICENSE_TEXT_IT_IT;
QString LICENSE_TEXT_DE_DE;

QString NOTICE_TEXT_PT_BR;
QString NOTICE_TEXT_EN_US;
QString NOTICE_TEXT_ES_ES;
QString NOTICE_TEXT_FR_FR;
QString NOTICE_TEXT_IT_IT;
QString NOTICE_TEXT_DE_DE;

QString ABOUT_TEXT_PT_BR;
QString ABOUT_TEXT_EN_US;
QString ABOUT_TEXT_ES_ES;
QString ABOUT_TEXT_FR_FR;
QString ABOUT_TEXT_IT_IT;
QString ABOUT_TEXT_DE_DE;

QString PRIVACY_POLICY_PT_BR;
QString PRIVACY_POLICY_EN_US;
QString PRIVACY_POLICY_ES_ES;
QString PRIVACY_POLICY_FR_FR;
QString PRIVACY_POLICY_IT_IT;
QString PRIVACY_POLICY_DE_DE;

QString HISTORY_APP_PT_BR;
QString HISTORY_APP_EN_US;
QString HISTORY_APP_ES_ES;
QString HISTORY_APP_FR_FR;
QString HISTORY_APP_IT_IT;
QString HISTORY_APP_DE_DE;

QString RELEASE_NOTES_PT_BR;
QString RELEASE_NOTES_EN_US;
QString RELEASE_NOTES_ES_ES;
QString RELEASE_NOTES_FR_FR;
QString RELEASE_NOTES_IT_IT;
QString RELEASE_NOTES_DE_DE;

void carregar_conteudos() {
    try {
        GNU_AGPL_V3_LICENSE_TEXT =
            source::utils::load_text_file("GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt", "LICENSES")
                .value_or(QString());
        GNU_LGPL_V3_LICENSE_TEXT =
            source::utils::load_text_file("GNU LESSER GENERAL PUBLIC LICENSE Version 3.txt", "LICENSES")
                .value_or(QString());

        LICENSE_TEXT_PT_BR = source::utils::load_text_file("EULA_pt_BR - Linceu Lighthouse.txt", "EULA").value_or(QString());
        LICENSE_TEXT_EN_US = source::utils::load_text_file("EULA_en_US - Linceu Lighthouse.txt", "EULA").value_or(QString());
        LICENSE_TEXT_ES_ES = source::utils::load_text_file("EULA_es_ES - Linceu Lighthouse.txt", "EULA").value_or(QString());
        LICENSE_TEXT_FR_FR = source::utils::load_text_file("EULA_fr_FR - Linceu Lighthouse.txt", "EULA").value_or(QString());
        LICENSE_TEXT_IT_IT = source::utils::load_text_file("EULA_it_IT - Linceu Lighthouse.txt", "EULA").value_or(QString());
        LICENSE_TEXT_DE_DE = source::utils::load_text_file("EULA_de_DE - Linceu Lighthouse.txt", "EULA").value_or(QString());

        NOTICE_TEXT_PT_BR = source::utils::load_text_file("NOTICE_pt_BR.txt", "NOTICES").value_or(QString());
        NOTICE_TEXT_EN_US = source::utils::load_text_file("NOTICE_en_US.txt", "NOTICES").value_or(QString());
        NOTICE_TEXT_ES_ES = source::utils::load_text_file("NOTICE_es_ES.txt", "NOTICES").value_or(QString());
        NOTICE_TEXT_FR_FR = source::utils::load_text_file("NOTICE_fr_FR.txt", "NOTICES").value_or(QString());
        NOTICE_TEXT_IT_IT = source::utils::load_text_file("NOTICE_it_IT.txt", "NOTICES").value_or(QString());
        NOTICE_TEXT_DE_DE = source::utils::load_text_file("NOTICE_de_DE.txt", "NOTICES").value_or(QString());

        ABOUT_TEXT_PT_BR = source::utils::load_text_file("ABOUT_pt_BR.txt", "ABOUT").value_or(QString());
        ABOUT_TEXT_EN_US = source::utils::load_text_file("ABOUT_en_US.txt", "ABOUT").value_or(QString());
        ABOUT_TEXT_ES_ES = source::utils::load_text_file("ABOUT_es_ES.txt", "ABOUT").value_or(QString());
        ABOUT_TEXT_FR_FR = source::utils::load_text_file("ABOUT_fr_FR.txt", "ABOUT").value_or(QString());
        ABOUT_TEXT_IT_IT = source::utils::load_text_file("ABOUT_it_IT.txt", "ABOUT").value_or(QString());
        ABOUT_TEXT_DE_DE = source::utils::load_text_file("ABOUT_de_DE.txt", "ABOUT").value_or(QString());

        PRIVACY_POLICY_PT_BR = source::utils::load_text_file("Privacy_Policy_pt_BR.txt", "PRIVACY_POLICY").value_or(QString());
        PRIVACY_POLICY_EN_US = source::utils::load_text_file("Privacy_Policy_en_US.txt", "PRIVACY_POLICY").value_or(QString());
        PRIVACY_POLICY_ES_ES = source::utils::load_text_file("Privacy_Policy_es_ES.txt", "PRIVACY_POLICY").value_or(QString());
        PRIVACY_POLICY_FR_FR = source::utils::load_text_file("Privacy_Policy_fr_FR.txt", "PRIVACY_POLICY").value_or(QString());
        PRIVACY_POLICY_IT_IT = source::utils::load_text_file("Privacy_Policy_it_IT.txt", "PRIVACY_POLICY").value_or(QString());
        PRIVACY_POLICY_DE_DE = source::utils::load_text_file("Privacy_Policy_de_DE.txt", "PRIVACY_POLICY").value_or(QString());

        HISTORY_APP_PT_BR = source::utils::load_text_file("History_APP_pt_BR.txt", "ABOUT").value_or(QString());
        HISTORY_APP_EN_US = source::utils::load_text_file("History_APP_en_US.txt", "ABOUT").value_or(QString());
        HISTORY_APP_ES_ES = source::utils::load_text_file("History_APP_es_ES.txt", "ABOUT").value_or(QString());
        HISTORY_APP_FR_FR = source::utils::load_text_file("History_APP_fr_FR.txt", "ABOUT").value_or(QString());
        HISTORY_APP_IT_IT = source::utils::load_text_file("History_APP_it_IT.txt", "ABOUT").value_or(QString());
        HISTORY_APP_DE_DE = source::utils::load_text_file("History_APP_de_DE.txt", "ABOUT").value_or(QString());

        RELEASE_NOTES_PT_BR = source::utils::load_text_file("RELEASE NOTES_pt_BR.txt", "RELEASE").value_or(QString());
        RELEASE_NOTES_EN_US = source::utils::load_text_file("RELEASE NOTES_en_US.txt", "RELEASE").value_or(QString());
        RELEASE_NOTES_ES_ES = source::utils::load_text_file("RELEASE NOTES_es_ES.txt", "RELEASE").value_or(QString());
        RELEASE_NOTES_FR_FR = source::utils::load_text_file("RELEASE NOTES_fr_FR.txt", "RELEASE").value_or(QString());
        RELEASE_NOTES_IT_IT = source::utils::load_text_file("RELEASE NOTES_it_IT.txt", "RELEASE").value_or(QString());
        RELEASE_NOTES_DE_DE = source::utils::load_text_file("RELEASE NOTES_de_DE.txt", "RELEASE").value_or(QString());
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao carregar arquivos de licença", true);
    }
}

bool has_official_legal_assets() {
    return !LICENSE_TEXT_PT_BR.trimmed().isEmpty() || !LICENSE_TEXT_EN_US.trimmed().isEmpty() ||
           !PRIVACY_POLICY_PT_BR.trimmed().isEmpty() || !PRIVACY_POLICY_EN_US.trimmed().isEmpty();
}

QString build_fork_neutral_placeholder(const QString& section, const QString& idioma) {
    const QString sec = section.trimmed().toLower();
    const char* key = (sec == QStringLiteral("eula"))      ? "fork_placeholder_eula"
                    : (sec == QStringLiteral("privacy"))   ? "fork_placeholder_privacy"
                                                           : "fork_placeholder_generic";
    const QString translated = QCoreApplication::translate("LinceuLighthouse", key);
    if (!translated.isEmpty() && translated != QString::fromUtf8(key)) {
        return translated;
    }

    if (idioma == QStringLiteral("pt_BR")) {
        if (sec == QStringLiteral("eula")) {
            return QStringLiteral(
                "Compilação Independente (GNU AGPLv3-only)\n\n"
                "Os documentos comerciais oficiais distribuídos pela Microsoft Store foram removidos ou omitidos "
                "nesta compilação.\n"
                "Este executável deriva do código-fonte aberto do projeto sob os termos da GNU Affero General "
                "Public License v3 (AGPL-3.0-only).\n"
                "Quem compila e distribui versões derivadas é integralmente responsável por fornecer seus próprios "
                "termos de uso, avisos legais e conformidade aplicável, sem utilizar os sinais distintivos oficiais.\n\n"
                "Escopo técnico: utilitário local-first auxiliar de monitoramento e auditoria de arquivos (não é antivírus, "
                "EDR nem perícia forense judicial certificada).");
        }
        if (sec == QStringLiteral("privacy")) {
            return QStringLiteral(
                "Aviso de Privacidade para Compilação Independente\n\n"
                "Os documentos institucionais oficiais da Microsoft Store não acompanham esta compilação.\n"
                "Por padrão no código aberto, o aplicativo opera localmente sem telemetria aplicativa própria; "
                "contudo, o responsável por esta compilação ou distribuição derivada é integralmente responsável "
                "por publicar sua própria Política de Privacidade e informar os titulares sobre o tratamento de dados.");
        }
        return QStringLiteral(
            "Documento institucional oficial não incluído nesta compilação independente.\n"
            "Código-fonte aberto licenciado sob GNU AGPLv3-only (AGPL-3.0-only); bibliotecas Qt vinculadas "
            "dinamicamente conforme GNU LGPLv3.");
    }
    if (idioma == QStringLiteral("es_ES")) {
        if (sec == QStringLiteral("eula")) {
            return QStringLiteral(
                "Compilación Independiente (GNU AGPLv3-only)\n\n"
                "Los documentos comerciales oficiales de Microsoft Store se han omitido en esta compilación.\n"
                "Este binario procede del código fuente abierto bajo GNU Affero General Public License v3 (AGPL-3.0-only).\n"
                "El mantenedor o distribuidor de esta compilación derivada es el único responsable de sus propios "
                "términos legales y cumplimiento normativo.\n\n"
                "Alcance técnico: herramienta auxiliar local-first de auditoría de archivos (no es antivirus, EDR ni "
                "pericia forense judicial certificada).");
        }
        if (sec == QStringLiteral("privacy")) {
            return QStringLiteral(
                "Aviso de Privacidad para Compilación Independiente\n\n"
                "La política institucional oficial no está incluida en esta compilación derivada.\n"
                "En el código base original, el procesamiento es local sin telemetría propia; el distribuidor "
                "independiente debe proporcionar su propia Política de Privacidad.");
        }
        return QStringLiteral(
            "Documento institucional oficial no incluido en esta compilación independiente.\n"
            "Código fuente abierto licenciado bajo GNU AGPLv3-only; bibliotecas Qt enlazadas bajo GNU LGPLv3.");
    }
    if (idioma == QStringLiteral("fr_FR")) {
        if (sec == QStringLiteral("eula")) {
            return QStringLiteral(
                "Compilation Indépendante (GNU AGPLv3-only)\n\n"
                "Les documents commerciaux officiels du Microsoft Store ne sont pas inclus dans cette compilation.\n"
                "Cet exécutable est issu du code source ouvert sous licence GNU Affero General Public License v3 "
                "(AGPL-3.0-only).\n"
                "Le responsable de cette version dérivée assume l'entière responsabilité de ses propres conditions "
                "d'utilisation et de sa conformité réglementaire.\n\n"
                "Portée technique : outil auxiliaire local-first d'audit de fichiers (ni antivirus/EDR ni expertise "
                "médico-légale certifiée).");
        }
        if (sec == QStringLiteral("privacy")) {
            return QStringLiteral(
                "Avis de Confidentialité pour Compilation Indépendante\n\n"
                "La politique officielle du Microsoft Store n'est pas fournie avec cette compilation dérivée.\n"
                "Le code source d'origine opère localement sans télémétrie applicative ; le distributeur indépendant "
                "doit fournir sa propre Politique de Confidentialité.");
        }
        return QStringLiteral(
            "Document institutionnel officiel non inclus dans cette compilation indépendante.\n"
            "Code source sous licence GNU AGPLv3-only ; bibliothèques Qt liées dynamiquement sous GNU LGPLv3.");
    }
    if (idioma == QStringLiteral("it_IT")) {
        if (sec == QStringLiteral("eula")) {
            return QStringLiteral(
                "Compilazione Indipendente (GNU AGPLv3-only)\n\n"
                "I documenti commerciali ufficiali del Microsoft Store sono stati omessi in questa build.\n"
                "Questo eseguibile deriva dal codice sorgente aperto rilasciato sotto GNU Affero General Public "
                "License v3 (AGPL-3.0-only).\n"
                "Chi compila o distribuisce questa versione derivata è pienamente responsabile dei propri termini "
                "d'uso e della conformità normativa.\n\n"
                "Ambito tecnico: strumento ausiliario locale per l'audit dei file (non è un antivirus, EDR né una suite "
                "forense giudiziaria certificata).");
        }
        if (sec == QStringLiteral("privacy")) {
            return QStringLiteral(
                "Informativa sulla Privacy per Compilazione Indipendente\n\n"
                "L'informativa ufficiale del Microsoft Store non è inclusa in questa build derivata.\n"
                "Il codice aperto opera localmente senza telemetria applicativa; il distributore indipendente è tenuto "
                "a fornire la propria Informativa sulla Privacy.");
        }
        return QStringLiteral(
            "Documento istituzionale ufficiale non incluso in questa compilazione indipendente.\n"
            "Codice sorgente aperto sotto GNU AGPLv3-only; librerie Qt collegate dinamicamente sotto GNU LGPLv3.");
    }
    if (idioma == QStringLiteral("de_DE")) {
        if (sec == QStringLiteral("eula")) {
            return QStringLiteral(
                "Unabhängiger Build (GNU AGPLv3-only)\n\n"
                "Die offiziellen kommerziellen Microsoft-Store-Dokumente sind in diesem Build nicht enthalten.\n"
                "Diese Anwendung basiert auf dem offenen Quellcode unter der GNU Affero General Public License v3 "
                "(AGPL-3.0-only).\n"
                "Der Ersteller oder Verbreiter dieses abgeleiteten Builds trägt die volle Verantwortung für eigene "
                "Nutzungsbedingungen und rechtliche Konformität.\n\n"
                "Technischer Umfang: lokales Hilfswerkzeug zur Dateiüberwachung (kein Antivirus, kein EDR und kein "
                "zertifiziertes forensisches Gutachten-Werkzeug).");
        }
        if (sec == QStringLiteral("privacy")) {
            return QStringLiteral(
                "Datenschutzhinweis für Unabhängige Builds\n\n"
                "Die offizielle Datenschutzrichtlinie des Microsoft Store ist in diesem abgeleiteten Build nicht enthalten.\n"
                "Der offene Quellcode arbeitet lokal ohne Anwendungstelemetrie; der unabhängige Herausgeber muss seine "
                "eigene Datenschutzerklärung bereitstellen.");
        }
        return QStringLiteral(
            "Offizielles institutionelles Dokument in diesem unabhängigen Build nicht enthalten.\n"
            "Quellcode unter GNU AGPLv3-only; Qt-Bibliotheken dynamisch unter GNU LGPLv3 eingebunden.");
    }

    if (sec == QStringLiteral("eula")) {
        return QStringLiteral(
            "Independent Community Build (GNU AGPLv3-only)\n\n"
            "The official Microsoft Store institutional agreements were omitted or removed in this build.\n"
            "This binary derives from open-source code licensed under the GNU Affero General Public License v3 "
            "(AGPL-3.0-only).\n"
            "Whoever builds or redistributes this derivative version is solely responsible for supplying their own "
            "legal terms, notices, and regulatory compliance without reusing official brand assets.\n\n"
            "Technical scope: local-first auxiliary file monitoring and audit utility (not an antivirus/EDR or "
            "certified judicial-forensics suite).");
    }
    if (sec == QStringLiteral("privacy")) {
        return QStringLiteral(
            "Privacy Notice for Independent Build\n\n"
            "Official Microsoft Store privacy documents are not bundled in this derivative build.\n"
            "By design, the upstream codebase processes files locally with zero application telemetry; however, the "
            "distributor of this build is solely responsible for issuing its own Privacy Policy.");
    }
    return QStringLiteral(
        "Official institutional document not bundled in this independent build.\n"
        "Source code is licensed under GNU AGPLv3-only; Qt libraries are dynamically linked under GNU LGPLv3.");
}

}  // namespace source::ui::OpcoesSobre
