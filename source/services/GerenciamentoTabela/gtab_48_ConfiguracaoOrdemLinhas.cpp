// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gtab_48_ConfiguracaoOrdemLinhas.h"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

#include "source/utils/CaminhoPersistenteUtils.h"
#include "source/utils/LogManager.h"

namespace source::services::GerenciamentoTabela {

namespace {
constexpr auto kConfigFile = "ordem_linhas_config.json";
constexpr auto kKeyScan = "ordem_escaneamento";
constexpr auto kKeyMon = "ordem_monitoramento";

QString caminho_arquivo_config() {
    return QDir(source::utils::obter_caminho_persistente()).filePath(QString::fromUtf8(kConfigFile));
}
}  // namespace

QString ordem_relato_para_string(OrdemRelatoLinhas ordem) {
    switch (ordem) {
        case OrdemRelatoLinhas::Topo:
            return QStringLiteral("topo");
        case OrdemRelatoLinhas::Fim:
            return QStringLiteral("fim");
    }
    return QStringLiteral("topo");
}

OrdemRelatoLinhas string_para_ordem_relato(const QString& str, OrdemRelatoLinhas padrao) {
    const QString lower = str.trimmed().toLower();
    if (lower == QStringLiteral("topo") || lower == QStringLiteral("top") || lower == QStringLiteral("inicio")) {
        return OrdemRelatoLinhas::Topo;
    }
    if (lower == QStringLiteral("fim") || lower == QStringLiteral("bottom") || lower == QStringLiteral("final")) {
        return OrdemRelatoLinhas::Fim;
    }
    return padrao;
}

ConfiguracaoOrdemLinhas carregar_configuracao_ordem_linhas() {
    ConfiguracaoOrdemLinhas cfg;
    try {
        QFile file(caminho_arquivo_config());
        if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
            return cfg;
        }

        const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        if (!doc.isObject()) {
            return cfg;
        }

        const QJsonObject obj = doc.object();
        if (obj.contains(QString::fromUtf8(kKeyScan))) {
            cfg.escaneamento = string_para_ordem_relato(obj.value(QString::fromUtf8(kKeyScan)).toString(), OrdemRelatoLinhas::Topo);
        }
        if (obj.contains(QString::fromUtf8(kKeyMon))) {
            cfg.monitoramento = string_para_ordem_relato(obj.value(QString::fromUtf8(kKeyMon)).toString(), OrdemRelatoLinhas::Topo);
        }
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao carregar configuracao de ordem das linhas", true);
    }
    return cfg;
}

bool salvar_configuracao_ordem_linhas(const ConfiguracaoOrdemLinhas& cfg) {
    try {
        const QString path = caminho_arquivo_config();
        QDir().mkpath(QFileInfo(path).absolutePath());

        QJsonObject obj;
        obj.insert(QString::fromUtf8(kKeyScan), ordem_relato_para_string(cfg.escaneamento));
        obj.insert(QString::fromUtf8(kKeyMon), ordem_relato_para_string(cfg.monitoramento));

        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            source::utils::LogManager::get_logger().warning("Nao foi possivel abrir arquivo para salvar ordem das linhas");
            return false;
        }

        file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
        file.close();
        return true;
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao salvar configuracao de ordem das linhas", true);
        return false;
    }
}

}  // namespace source::services::GerenciamentoTabela

