// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "gmet_02_ExtrairMetadadosCodigoFonte.h"

#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>

#include "gmet_21_GetFormataTamanho.h"
#include "source/utils/LogManager.h"

namespace source::services::GerenciamentoMetadados {

QVariantMap extrair_metadados_codigo_fonte(const QString& caminho, source::ui::LocalizadorQt* loc) {
    Q_UNUSED(loc)
    QVariantMap metadados;
    try {
        QFileInfo fi(caminho);
        if (!fi.exists()) return metadados;

        int total = 0;
        int codigo = 0;
        int comentarios = 0;
        int vazias = 0;

        QFile f(caminho);
        if (f.open(QIODevice::ReadOnly)) {
            const QByteArray content = f.read(2 * 1024 * 1024);
            const char* data = content.constData();
            const int size = content.size();

            int line_start = 0;
            for (int i = 0; i <= size; ++i) {
                if (i == size || data[i] == '\n') {
                    if (i > line_start || i < size) {
                        ++total;
                        int s = line_start;
                        while (s < i && static_cast<unsigned char>(data[s]) <= 32) ++s;
                        if (s >= i) {
                            ++vazias;
                        } else if (data[s] == '#' ||
                                   (s + 1 < i && data[s] == '/' && (data[s + 1] == '/' || data[s + 1] == '*')) ||
                                   data[s] == '*') {
                            ++comentarios;
                        } else {
                            ++codigo;
                        }
                    }
                    line_start = i + 1;
                }
            }
        }

        metadados.insert("total_linhas", total);
        metadados.insert("linhas_codigo", codigo);
        metadados.insert("linhas_comentario", comentarios);
        metadados.insert("linhas_vazias", vazias);
        metadados.insert("tamanho", get_formata_tamanho(fi.size()));
        metadados.insert("data_criacao", fi.birthTime().toString("yyyy-MM-dd HH:mm:ss"));
        metadados.insert("data_modificacao", fi.lastModified().toString("yyyy-MM-dd HH:mm:ss"));
        metadados.insert("data_acesso", fi.lastRead().toString("yyyy-MM-dd HH:mm:ss"));
    } catch (...) {
        source::utils::LogManager::get_logger().error("Erro ao extrair metadados do código fonte", true);
    }
    return metadados;
}

}  // namespace source::services::GerenciamentoMetadados
