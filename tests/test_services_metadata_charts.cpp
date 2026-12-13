// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include <QApplication>
#include <QColor>
#include <QDir>
#include <QFile>
#include <QSizeF>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include <QtTest>

#include <cmath>
#include <vector>

#include "common/test_helpers.h"
#include "source/data/Charts/ch_01_ChartLayoutEngine.h"
#include "source/data/Charts/ch_03_LegacyVariantChartAdapter.h"
#include "source/data/Charts/ch_07_LgplChartModel.h"
#include "source/services/GerenciamentoMetadados/gmet_01_ExtrairMetadados.h"
#include "source/services/GerenciamentoMetadados/gmet_02_ExtrairMetadadosCodigoFonte.h"
#include "source/services/GerenciamentoMetadados/gmet_03_ExtrairMetadadosImagem.h"
#include "source/services/GerenciamentoMetadados/gmet_04_ExtrairMetadadosAudio.h"
#include "source/services/GerenciamentoMetadados/gmet_09_ExtrairMetadadosBancoDados.h"
#include "source/services/GerenciamentoMetadados/gmet_12_ExtrairMetadadosCompactados.h"
#include "source/services/GerenciamentoMetadados/gmet_17_ExtrairMetadadosDadosEstruturados.h"
#include "source/services/GerenciamentoMetadados/gmet_19_GetTipoArquivo.h"
#include "source/services/GerenciamentoMetadados/gmet_21_GetFormataTamanho.h"

namespace {

bool scene_has_only_finite_vertices(const source::charts_lgpl::ChartScene& scene) {
    const auto all_finite = [](const QVector<source::charts_lgpl::ColoredVertex>& verts) {
        for (const auto& v : verts) {
            if (!std::isfinite(v.x) || !std::isfinite(v.y) ||
                !std::isfinite(v.r) || !std::isfinite(v.g) ||
                !std::isfinite(v.b) || !std::isfinite(v.a)) {
                return false;
            }
        }
        return true;
    };
    return all_finite(scene.fillVertices) &&
           all_finite(scene.lineVertices) &&
           all_finite(scene.foregroundFillVertices) &&
           all_finite(scene.foregroundLineVertices);
}

source::charts_lgpl::ChartDataSet make_sample_dataset(source::charts_lgpl::ChartKind kind) {
    using namespace source::charts_lgpl;
    ChartDataSet ds;
    ds.kind = kind;
    ds.title = QStringLiteral("Test Chart");
    ds.xLabel = QStringLiteral("X");
    ds.yLabel = QStringLiteral("Y");
    ds.categories = {QStringLiteral("Alpha"), QStringLiteral("Beta"), QStringLiteral("Gamma")};

    if (kind == ChartKind::Empty) {
        return ds;
    }
    if (kind == ChartKind::BoxPlot) {
        BoxEntry b1;
        b1.label = QStringLiteral("Group A");
        b1.color = QColor(QStringLiteral("#3366cc"));
        b1.sampleCount = 10;
        b1.minimum = 1.0;
        b1.q1 = 3.0;
        b1.median = 5.0;
        b1.q3 = 8.0;
        b1.maximum = 12.0;
        b1.outliers = {15.0};
        ds.boxes.append(b1);

        BoxEntry b2 = b1;
        b2.label = QStringLiteral("Group B");
        b2.minimum = 2.0;
        b2.q1 = 4.0;
        b2.median = 6.0;
        b2.q3 = 9.0;
        b2.maximum = 11.0;
        b2.outliers.clear();
        ds.boxes.append(b2);
        return ds;
    }

    ChartSeries s;
    s.name = QStringLiteral("Series 1");
    s.color = QColor(QStringLiteral("#2277bb"));
    for (int i = 0; i < ds.categories.size(); ++i) {
        ChartPoint pt;
        pt.x = static_cast<double>(i + 1) * 1000.0;
        pt.y = static_cast<double>(i + 1) * 25.0;
        pt.y2 = 50.0 + static_cast<double>(i) * 15.0;
        pt.label = ds.categories.at(i);
        pt.tooltip = QStringLiteral("Tip %1").arg(i);
        pt.color = QColor(QStringLiteral("#2277bb")).lighter(100 + i * 15);
        s.points.append(pt);
    }
    ds.series.append(s);

    if (kind == ChartKind::ComboBarsLine) {
        ChartSeries line;
        line.name = QStringLiteral("Cumulative %");
        line.role = QStringLiteral("line");
        line.color = QColor(QStringLiteral("#cc3311"));
        line.points = s.points;
        ds.series.append(line);
    }
    return ds;
}

}  // namespace

class TestServicesMetadataCharts : public QObject {
    Q_OBJECT

private slots:
    void test_size_formatting_boundaries();
    void test_file_type_classification_variants();
    void test_real_fixture_metadata_extraction();
    void test_metadata_spoofed_corrupt_and_zero_byte_fuzzing();
    void test_chart_layout_engine_all_chart_kinds();
    void test_chart_layout_engine_degenerate_zero_div_and_hit_testing();
    void test_legacy_variant_chart_adapter();
};

void TestServicesMetadataCharts::test_size_formatting_boundaries() {
    using namespace source::services::GerenciamentoMetadados;
    QCOMPARE(formata_tamanho(-10.0), QStringLiteral("0 B"));
    QCOMPARE(formata_tamanho(0.0), QStringLiteral("0 B"));
    QCOMPARE(formata_tamanho(512.0), QStringLiteral("512 B"));
    QCOMPARE(formata_tamanho(1024.0), QStringLiteral("1.00 KB"));
    QCOMPARE(formata_tamanho(1024.0 * 1024.0), QStringLiteral("1.00 MB"));
    QCOMPARE(formata_tamanho(1024.0 * 1024.0 * 1024.0), QStringLiteral("1.00 GB"));
    QCOMPARE(formata_tamanho(1024.0 * 1024.0 * 1024.0 * 1024.0), QStringLiteral("1.00 TB"));
    QCOMPARE(get_formata_tamanho(2048.0), QStringLiteral("2.00 KB"));
}

void TestServicesMetadataCharts::test_file_type_classification_variants() {
    using namespace source::services::GerenciamentoMetadados;
    QCOMPARE(extensao_tipo_preferencial(QStringLiteral("shortcut.LNK")), QStringLiteral("lnk"));
    QCOMPARE(extensao_tipo_preferencial(QStringLiteral("events.DB-WAL")), QStringLiteral("db-wal"));
    QCOMPARE(extensao_tipo_preferencial(QStringLiteral("events.DB-SHM")), QStringLiteral("db-shm"));
    QCOMPARE(extensao_tipo_preferencial(QStringLiteral("photo.JPG")), QString());

    QCOMPARE(identificar_tipo_arquivo(QStringLiteral("C:/temp/photo.JPG"), nullptr),
             QStringLiteral("file_image"));
    QCOMPARE(identificar_tipo_arquivo(QStringLiteral("C:/temp/archive.tar.gz"), nullptr),
             QStringLiteral("file_compressed"));
    QCOMPARE(identificar_tipo_arquivo(QStringLiteral("C:/temp/main.cpp"), nullptr),
             QStringLiteral("file_source_code"));
    QCOMPARE(identificar_tipo_arquivo(QStringLiteral("C:/temp/app.exe"), nullptr),
             QStringLiteral("file_executable"));
    QCOMPARE(identificar_tipo_arquivo(QStringLiteral("C:/temp/scratch.tmp"), nullptr),
             QStringLiteral("tmp"));

    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    const QString png_path = sandbox.write_file(QStringLiteral("types/pic.png"), linceu::test::make_minimal_png());
    const QString noext_path = sandbox.write_file(QStringLiteral("types/Makefile"), QByteArray("all:\n\techo ok\n"));

    QCOMPARE(identificar_tipo_arquivo(png_path, nullptr), QStringLiteral("file_image"));
    QCOMPARE(identificar_tipo_arquivo(noext_path, nullptr), QStringLiteral("file_unknown"));
    QCOMPARE(identificar_tipo_arquivo(QString(), nullptr), QStringLiteral("file_unknown"));
}

void TestServicesMetadataCharts::test_real_fixture_metadata_extraction() {
    using namespace source::services::GerenciamentoMetadados;
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    // 1) PNG 1x1 real
    const QString png_path = sandbox.write_file(QStringLiteral("fixtures/img1.png"), linceu::test::make_minimal_png());
    const QVariantMap img_meta = extrair_metadados_imagem(png_path, nullptr);
    QCOMPARE(img_meta.value(QStringLiteral("dimensoes")).toString(), QStringLiteral("1x1"));
    const auto generic_png = extrair_metadados(png_path, nullptr);
    QVERIFY(generic_png.second.value(QStringLiteral("tamanho")).toLongLong() > 0);
    QVERIFY(generic_png.second.value(QStringLiteral("mime")).toString().contains(QStringLiteral("png")));

    // 2) BMP 2x2 real
    const QString bmp_path = sandbox.write_file(QStringLiteral("fixtures/img2.bmp"), linceu::test::make_minimal_bmp());
    const QVariantMap bmp_meta = extrair_metadados_imagem(bmp_path, nullptr);
    QCOMPARE(bmp_meta.value(QStringLiteral("dimensoes")).toString(), QStringLiteral("2x2"));

    // 3) WAV real
    const QString wav_path = sandbox.write_file(QStringLiteral("fixtures/tone.wav"), linceu::test::make_minimal_wav());
    const QVariantMap wav_meta = extrair_metadados_audio(wav_path, nullptr);
    QVERIFY(!wav_meta.isEmpty());

    // 4) ZIP real
    const QString zip_path = sandbox.write_file(
        QStringLiteral("fixtures/pack.zip"),
        linceu::test::make_minimal_zip("hello.txt", QByteArray("Hello Linceu Lighthouse Archive")));
    const QVariantMap zip_meta = extrair_metadados_compactados(zip_path, nullptr);
    QCOMPARE(zip_meta.value(QStringLiteral("arquivos")).toInt(), 1);
    QCOMPARE(zip_meta.value(QStringLiteral("unzipped_b")).toLongLong(), 31);

    // 5) SQLite DB real em modo somente leitura
    const QString sqlite_path = QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("fixtures/sample.sqlite"));
    {
        QDir().mkpath(QFileInfo(sqlite_path).absolutePath());
        const QString conn = QStringLiteral("gmet_fixture_db");
        {
            QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), conn);
            db.setDatabaseName(sqlite_path);
            QVERIFY(db.open());
            QSqlQuery q(db);
            QVERIFY(q.exec(QStringLiteral("CREATE TABLE alpha (id INTEGER PRIMARY KEY, name TEXT)")));
            QVERIFY(q.exec(QStringLiteral("CREATE TABLE beta (id INTEGER PRIMARY KEY)")));
            QVERIFY(q.exec(QStringLiteral("INSERT INTO alpha (name) VALUES ('row1')")));
            db.close();
        }
        QSqlDatabase::removeDatabase(conn);
    }
    const QVariantMap db_meta = extrair_metadados_banco_dados(sqlite_path, nullptr);
    QCOMPARE(db_meta.value(QStringLiteral("tabelas")).toInt(), 2);
    QVERIFY(db_meta.value(QStringLiteral("nomes_tabelas")).toString().contains(QStringLiteral("alpha")));

    // 6) Codigo fonte C++
    const QString cpp_path = sandbox.write_file(
        QStringLiteral("fixtures/hello.cpp"),
        QByteArray("#include <iostream>\nint main() {\n    return 0;\n}\n"));
    const QVariantMap code_meta = extrair_metadados_codigo_fonte(cpp_path, nullptr);
    QVERIFY(!code_meta.isEmpty());

    // 7) Dados estruturados (texto e binario)
    const QString json_path = sandbox.write_file(QStringLiteral("fixtures/data.json"), QByteArray("{\"k\":1}\n"));
    const QVariantMap json_meta = extrair_metadados_dados_estruturados(json_path, nullptr);
    QVERIFY(!json_meta.value(QStringLiteral("tamanho")).toString().isEmpty());
}

void TestServicesMetadataCharts::test_metadata_spoofed_corrupt_and_zero_byte_fuzzing() {
    using namespace source::services::GerenciamentoMetadados;
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    // Extensoes falsificadas e arquivos de 0 bytes ou ruido aleatorio nao podem quebrar nenhum extrator
    const QByteArray garbage = linceu::test::make_deterministic_high_entropy_bytes(512);
    const QStringList fuzz_names = {
        QStringLiteral("empty.png"), QStringLiteral("empty.bmp"), QStringLiteral("empty.wav"),
        QStringLiteral("empty.zip"), QStringLiteral("empty.sqlite"), QStringLiteral("empty.cpp"),
        QStringLiteral("empty.json"), QStringLiteral("spoof_png.txt"), QStringLiteral("spoof_pe.jpg"),
        QStringLiteral("corrupt.png"), QStringLiteral("corrupt.bmp"), QStringLiteral("corrupt.wav"),
        QStringLiteral("corrupt.zip"), QStringLiteral("corrupt.sqlite")
    };

    for (const QString& name : fuzz_names) {
        QByteArray content;
        if (name.startsWith(QStringLiteral("spoof_png"))) content = linceu::test::make_minimal_png();
        else if (name.startsWith(QStringLiteral("spoof_pe"))) content = linceu::test::make_minimal_pe64();
        else if (name.startsWith(QStringLiteral("corrupt"))) content = garbage;

        const QString full = sandbox.write_file(QStringLiteral("fuzz/%1").arg(name), content);
        (void)extrair_metadados(full, nullptr);
        (void)extrair_metadados_imagem(full, nullptr);
        (void)extrair_metadados_audio(full, nullptr);
        (void)extrair_metadados_banco_dados(full, nullptr);
        (void)extrair_metadados_compactados(full, nullptr);
        (void)extrair_metadados_codigo_fonte(full, nullptr);
        (void)extrair_metadados_dados_estruturados(full, nullptr);
    }

    // Caminho inexistente
    const QString missing = QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("missing_file.png"));
    QVERIFY(extrair_metadados(missing, nullptr).second.isEmpty());
    QVERIFY(extrair_metadados_imagem(missing, nullptr).isEmpty());
    QVERIFY(extrair_metadados_banco_dados(missing, nullptr).isEmpty());
}

void TestServicesMetadataCharts::test_chart_layout_engine_all_chart_kinds() {
    using namespace source::charts_lgpl;
    const QList<ChartKind> kinds = {
        ChartKind::Empty,
        ChartKind::Pie,
        ChartKind::Bars,
        ChartKind::Histogram,
        ChartKind::Pareto,
        ChartKind::ComboBarsLine,
        ChartKind::Timeline,
        ChartKind::TemporalScatter,
        ChartKind::Scatter,
        ChartKind::DotPlot,
        ChartKind::Radar,
        ChartKind::BoxPlot
    };

    ChartViewState state;
    state.animationT = 1.0;

    for (const ChartKind kind : kinds) {
        const ChartDataSet ds = make_sample_dataset(kind);
        const ChartScene scene = ChartLayoutEngine::build(ds, QSizeF(800.0, 480.0), state);
        QVERIFY(scene_has_only_finite_vertices(scene));
        if (kind != ChartKind::Empty) {
            QVERIFY(!scene.picks.isEmpty());
            QVERIFY(!scene.labels.isEmpty());
            QVERIFY(!scene.fillVertices.isEmpty() || !scene.lineVertices.isEmpty() ||
                    !scene.foregroundFillVertices.isEmpty() || !scene.foregroundLineVertices.isEmpty());
        }
    }
}

void TestServicesMetadataCharts::test_chart_layout_engine_degenerate_zero_div_and_hit_testing() {
    using namespace source::charts_lgpl;

    // 1) Dataset com todos valores zero (seguranca contra divisao por zero)
    ChartDataSet zero_bars;
    zero_bars.kind = ChartKind::Bars;
    zero_bars.title = QStringLiteral("Zero Bars");
    ChartSeries zs;
    zs.name = QStringLiteral("Z");
    zs.points.append({0.0, 0.0, 0.0, QStringLiteral("Zero"), QStringLiteral("Zero"), Qt::blue, {}});
    zero_bars.series.append(zs);
    ChartViewState state;

    const ChartScene zero_scene = ChartLayoutEngine::build(zero_bars, QSizeF(640.0, 400.0), state);
    QVERIFY(scene_has_only_finite_vertices(zero_scene));

    // 2) Viewports degenerados (0x0 e 10x10) e animacao t = 0.0 / 0.5
    const ChartDataSet valid_pie = make_sample_dataset(ChartKind::Pie);
    for (const double anim : {0.0, 0.5, 1.0}) {
        state.animationT = anim;
        QVERIFY(scene_has_only_finite_vertices(ChartLayoutEngine::build(valid_pie, QSizeF(0.0, 0.0), state)));
        QVERIFY(scene_has_only_finite_vertices(ChartLayoutEngine::build(valid_pie, QSizeF(10.0, 10.0), state)));
    }

    // 3) Hit-testing em PickItem gerado
    state.animationT = 1.0;
    const ChartScene bar_scene = ChartLayoutEngine::build(make_sample_dataset(ChartKind::Bars), QSizeF(800.0, 480.0), state);
    bool found_data_pick = false;
    for (const PickItem& p : bar_scene.picks) {
        if (p.role == PickRole::Data && p.bounds.isValid()) {
            QVERIFY(p.contains(p.bounds.center()));
            QVERIFY(!p.contains(QPointF(-5000.0, -5000.0)));
            found_data_pick = true;
            break;
        }
    }
    QVERIFY(found_data_pick);
}

void TestServicesMetadataCharts::test_legacy_variant_chart_adapter() {
    using namespace source::charts_lgpl;
    QVERIFY(LegacyVariantChartAdapter::supports(QStringLiteral("pizza")));
    QVERIFY(LegacyVariantChartAdapter::supports(QStringLiteral("barras")));
    QVERIFY(LegacyVariantChartAdapter::supports(QStringLiteral("boxplot_single")));
    QVERIFY(!LegacyVariantChartAdapter::supports(QStringLiteral("unknown_chart_type")));

    // Conversao de mapa legado de pizza -> ChartDataSet
    QVariantMap pie_fig;
    pie_fig.insert(QStringLiteral("kind"), QStringLiteral("pizza"));
    pie_fig.insert(QStringLiteral("title"), QStringLiteral("Eventos por Tipo"));
    pie_fig.insert(QStringLiteral("labels"), QVariantList{QStringLiteral("Adicionado"), QStringLiteral("Modificado")});
    pie_fig.insert(QStringLiteral("values"), QVariantList{12, 8});
    const ChartDataSet pie_ds = LegacyVariantChartAdapter::adapt(QStringLiteral("Fallback"), pie_fig);
    QCOMPARE(pie_ds.kind, ChartKind::Pie);
    QCOMPARE(pie_ds.title, QStringLiteral("Eventos por Tipo"));
    QCOMPARE(pie_ds.series.size(), 1);
    QCOMPARE(pie_ds.series.first().points.size(), 2);

    // Entrada desconhecida ou vazia degrada para ChartKind::Empty sem falhar
    const ChartDataSet unknown_ds = LegacyVariantChartAdapter::adapt(
        QStringLiteral("Fallback"), QVariantMap{{QStringLiteral("kind"), QStringLiteral("invalid")}});
    QCOMPARE(unknown_ds.kind, ChartKind::Empty);
}

int main(int argc, char* argv[]) {
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }
    linceu::test::ScopedLocalAppData pre_app_sandbox;
    QApplication app(argc, argv);
    TestServicesMetadataCharts tc;
    return QTest::qExec(&tc, argc, argv);
}

#include "test_services_metadata_charts.moc"
