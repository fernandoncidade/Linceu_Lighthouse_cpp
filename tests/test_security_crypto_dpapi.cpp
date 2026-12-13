// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>
#include <QtTest>

#include "common/test_helpers.h"
#include "source/security/agre_01_motor_regras.h"
#include "source/security/attr_01_atribuicao_forense.h"
#include "source/security/base_01_baseline_criptografico.h"
#include "source/security/evid_01_exportacao_evidencia.h"
#include "source/security/exec_01_inteligencia_executaveis.h"
#include "source/security/quar_01_quarentena.h"
#include "source/security/risk_01_score_risco.h"
#include "source/security/sdiff_01_diff_conteudo.h"
#include "source/security/secore_01_postgres_utils.h"
#include "source/security/secore_05_SecurityDbWriter.h"
#include "source/security/sess_01_correlacao_sessoes.h"
#include "source/services/GerenciamentoMetadados/gmet_10_ExtrairMetadadosExecutavel.h"

class TestSecurityCryptoDpapi : public QObject {
    Q_OBJECT

private slots:
    void cleanup();
    void test_nist_sha256_vectors_and_expected_errors();
    void test_baseline_crypto_large_payload_entropy();
    void test_dpapi_quarantine_protect_unprotect_roundtrip();
    void test_dpapi_quarantine_tamper_and_legacy_compatibility();
    void test_motor_regras_and_explosion_window();
    void test_score_risco_bounds_and_entropy_signal();
    void test_diff_conteudo_text_and_edge_cases();
    void test_executable_intelligence_and_malformed_pe_fuzzing();
    void test_attribution_sessions_and_evidence_export();
};

void TestSecurityCryptoDpapi::cleanup() {
    source::security::SecurityDbWriter::instance().wait_until_idle(2000);
    source::security::SecurityDbWriter::instance().stop();
    source::security::pg::close_all_local_cache_connections();
}

void TestSecurityCryptoDpapi::test_nist_sha256_vectors_and_expected_errors() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    // Vetor 1: string vazia (FIPS 180-4 / NIST)
    const QString empty_path = sandbox.write_file(QStringLiteral("vectors/empty.bin"), QByteArray());
    const auto empty_res = source::security::BaselineCriptografico::analyze_file_crypto(empty_path);
    QVERIFY(empty_res.has_value());
    QCOMPARE(empty_res->sha256,
             QStringLiteral("e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"));
    QCOMPARE(empty_res->shannon_entropy, 0.0);
    QVERIFY(!empty_res->high_entropy);

    // Vetor 2: "abc"
    const QString abc_path = sandbox.write_file(QStringLiteral("vectors/abc.txt"), QByteArray("abc"));
    const auto abc_sha = source::security::BaselineCriptografico::compute_sha256_expected(abc_path);
    QVERIFY(abc_sha.has_value());
    QCOMPARE(*abc_sha,
             QStringLiteral("ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));

    // Vetor 3: "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq" (2 blocos SHA-256)
    const QByteArray vec3("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq");
    const QString vec3_path = sandbox.write_file(QStringLiteral("vectors/two_blocks.txt"), vec3);
    const auto vec3_sha = source::security::BaselineCriptografico::compute_sha256_expected(vec3_path);
    QVERIFY(vec3_sha.has_value());
    QCOMPARE(*vec3_sha,
             QStringLiteral("248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"));

    // Arquivo inexistente -> std::unexpected sem lancar excecao
    const auto missing = source::security::BaselineCriptografico::analyze_file_crypto(
        QDir(sandbox.local_app_data_root()).filePath(QStringLiteral("nao_existe.bin")));
    QVERIFY(!missing.has_value());
    QVERIFY(!missing.error().isEmpty());
}

void TestSecurityCryptoDpapi::test_baseline_crypto_large_payload_entropy() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    // Payload deterministico pseudoaleatorio de 256 KB
    const QByteArray payload = linceu::test::make_deterministic_high_entropy_bytes(256 * 1024);
    const QString bin_path = sandbox.write_file(QStringLiteral("entropy/packed.bin"), payload);
    const QString expected_sha = QString::fromLatin1(
        QCryptographicHash::hash(payload, QCryptographicHash::Sha256).toHex());

    const auto res = source::security::BaselineCriptografico::analyze_file_crypto(bin_path);
    QVERIFY(res.has_value());
    QCOMPARE(res->sha256, expected_sha);
    QVERIFY(res->shannon_entropy > 7.9);
    QVERIFY(res->high_entropy);
}

void TestSecurityCryptoDpapi::test_dpapi_quarantine_protect_unprotect_roundtrip() {
    const QByteArray secret_plain("LINCEU_SENSITIVE_QUARANTINE_PAYLOAD_\x00\x01\x02_END", 44);
    QVERIFY(!source::security::is_quarantine_blob_protected(secret_plain));

    const auto protected_res = source::security::protect_quarantine_blob(secret_plain);
    QVERIFY2(protected_res.has_value(), qPrintable(protected_res.error_or(QString())));
    const QByteArray& cipher = *protected_res;

    QVERIFY(source::security::is_quarantine_blob_protected(cipher));
    QVERIFY(cipher.startsWith(QByteArrayView("LNQDPAPI1")));
    QVERIFY(cipher != secret_plain);
    // Segredo em claro nao deve aparecer diretamente no cifrado DPAPI
    QVERIFY(!cipher.contains("LINCEU_SENSITIVE_QUARANTINE_PAYLOAD"));

    // Idempotencia: chamar protect novamente em blob ja protegido nao duplica prefixo
    const auto double_protected = source::security::protect_quarantine_blob(cipher);
    QVERIFY(double_protected.has_value());
    QCOMPARE(*double_protected, cipher);

    // Round-trip completo
    const auto plain_res = source::security::unprotect_quarantine_blob(cipher);
    QVERIFY2(plain_res.has_value(), qPrintable(plain_res.error_or(QString())));
    QCOMPARE(*plain_res, secret_plain);

    // Payload grande binario (256 KB)
    const QByteArray big_plain = linceu::test::make_deterministic_high_entropy_bytes(256 * 1024);
    const auto big_enc = source::security::protect_quarantine_blob(big_plain);
    QVERIFY(big_enc.has_value());
    const auto big_dec = source::security::unprotect_quarantine_blob(*big_enc);
    QVERIFY(big_dec.has_value());
    QCOMPARE(*big_dec, big_plain);
}

void TestSecurityCryptoDpapi::test_dpapi_quarantine_tamper_and_legacy_compatibility() {
    // Entrada vazia eh rejeitada
    QVERIFY(!source::security::protect_quarantine_blob(QByteArray()).has_value());
    QVERIFY(!source::security::unprotect_quarantine_blob(QByteArray()).has_value());

    // Tampering de ciphertext DPAPI (inversao de 1 bit) deve falhar na autenticacao Windows DPAPI
    const QByteArray plain("authentic quarantine content 12345");
    const auto enc = source::security::protect_quarantine_blob(plain);
    QVERIFY(enc.has_value());

    QByteArray tampered = *enc;
    const qsizetype target_idx = tampered.size() - 5;
    tampered[target_idx] = static_cast<char>(tampered[target_idx] ^ 0x5Au);
    const auto tamper_res = source::security::unprotect_quarantine_blob(tampered);
    QVERIFY(!tamper_res.has_value());
    QVERIFY(!tamper_res.error().isEmpty());

    // Cabecalho LNQDPAPI1 com payload corrompido curto deve falhar
    const QByteArray malformed_header("LNQDPAPI1\x01\x02\x03\x04", 13);
    QVERIFY(source::security::is_quarantine_blob_protected(malformed_header));
    QVERIFY(!source::security::unprotect_quarantine_blob(malformed_header).has_value());

    // Compatibilidade com blobs legados sem criptografia DPAPI (sem prefixo LNQDPAPI1)
    const QByteArray legacy_blob("LEGACY_UNPROTECTED_BINARY_SNAPSHOT");
    QVERIFY(!source::security::is_quarantine_blob_protected(legacy_blob));
    const auto legacy_res = source::security::unprotect_quarantine_blob(legacy_blob);
    QVERIFY(legacy_res.has_value());
    QCOMPARE(*legacy_res, legacy_blob);
}

void TestSecurityCryptoDpapi::test_motor_regras_and_explosion_window() {
    source::security::MotorRegras motor;
    motor.clear_runtime_cache();

    QVariantMap ctx;
    ctx.insert(QStringLiteral("monitor_profile_id"), QStringLiteral("prof_rules_test"));

    // 1) Evento benigno
    QVariantMap benign;
    benign.insert(QStringLiteral("nome"), QStringLiteral("notes.txt"));
    benign.insert(QStringLiteral("dir_atual"), QStringLiteral("C:/Users/Test/Documents/notes.txt"));
    benign.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Adicionado"));
    benign.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 10:00:00.000"));
    const QVariantMap benign_out = motor.evaluate(benign, ctx);
    QCOMPARE(benign_out.value(QStringLiteral("alerta_nivel")).toString(), QStringLiteral("none"));
    QVERIFY(benign_out.value(QStringLiteral("alerta_resumo")).toString().isEmpty());

    // 2) Executavel sem assinatura em pasta sensivel (Startup) com alta entropia
    QVariantMap evil;
    evil.insert(QStringLiteral("nome"), QStringLiteral("payload.ps1"));
    evil.insert(QStringLiteral("dir_atual"),
                QStringLiteral("C:/Users/Test/AppData/Roaming/Microsoft/Windows/Start Menu/Programs/Startup/payload.ps1"));
    evil.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Adicionado"));
    evil.insert(QStringLiteral("signature_state"), QStringLiteral("Não"));
    evil.insert(QStringLiteral("script_risk"), QStringLiteral("high"));
    evil.insert(QStringLiteral("integrity_flags"),
                QStringLiteral("hash_changed_without_mtime; high_entropy_binary"));
    evil.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 10:05:00.000"));

    const QVariantMap evil_out = motor.evaluate(evil, ctx);
    QCOMPARE(evil_out.value(QStringLiteral("alerta_nivel")).toString(), QStringLiteral("high"));
    const QJsonArray rules_arr =
        QJsonDocument::fromJson(evil_out.value(QStringLiteral("alerta_regras")).toString().toUtf8()).array();
    QVERIFY(rules_arr.size() >= 4);
    QVERIFY(evil_out.value(QStringLiteral("alerta_resumo")).toString().contains(
        QStringLiteral("binario_novo_em_pasta_sensivel")));

    // 3) Janela deslizante de explosao de exclusoes (100 exclusoes dentro de 60s)
    QVariantMap del_evt;
    del_evt.insert(QStringLiteral("nome"), QStringLiteral("victim.txt"));
    del_evt.insert(QStringLiteral("dir_atual"), QStringLiteral("C:/Data/victim.txt"));
    del_evt.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Excluido"));
    for (int i = 0; i < 99; ++i) {
        del_evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 11:00:05.000"));
        const QVariantMap step_out = motor.evaluate(del_evt, ctx);
        QVERIFY(!step_out.value(QStringLiteral("alerta_regras")).toString().contains(
            QStringLiteral("explosao_exclusoes_em_1_minuto")));
    }
    del_evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 11:00:10.000"));
    const QVariantMap burst_out = motor.evaluate(del_evt, ctx);
    QVERIFY(burst_out.value(QStringLiteral("alerta_regras")).toString().contains(
        QStringLiteral("explosao_exclusoes_em_1_minuto")));
    motor.clear_runtime_cache();
}

void TestSecurityCryptoDpapi::test_score_risco_bounds_and_entropy_signal() {
    source::security::ScoreRisco scorer;

    // Evento minimo benigno dentro do horario comercial
    QVariantMap base_evt;
    base_evt.insert(QStringLiteral("nome"), QStringLiteral("doc.txt"));
    base_evt.insert(QStringLiteral("dir_atual"), QStringLiteral("C:/Docs/doc.txt"));
    base_evt.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Escaneado"));
    base_evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 14:00:00.000"));
    const QVariantMap low_res = scorer.score(base_evt, {});
    QCOMPARE(low_res.value(QStringLiteral("risk_score")).toInt(), 0);
    QCOMPARE(low_res.value(QStringLiteral("risk_level")).toString(), QStringLiteral("low"));

    // Verifica contribuicao +15 da entropia de Shannon
    QVariantMap ent_evt = base_evt;
    ent_evt.insert(QStringLiteral("integrity_flags"), QStringLiteral("high_entropy_binary"));
    const QVariantMap ent_res = scorer.score(ent_evt, {});
    QCOMPARE(ent_res.value(QStringLiteral("risk_score")).toInt(), 15);
    QVERIFY(ent_res.value(QStringLiteral("risk_reasons")).toString().contains(
        QStringLiteral("alta_entropia_shannon")));

    // Satura em 100 mesmo com todos os sinais criticos ativos
    QVariantMap max_evt;
    max_evt.insert(QStringLiteral("nome"), QStringLiteral("ransom.exe"));
    max_evt.insert(QStringLiteral("dir_atual"), QStringLiteral("C:/Windows/System32/Startup/ransom.exe"));
    max_evt.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Excluido"));
    max_evt.insert(QStringLiteral("alerta_resumo"), QStringLiteral("multiplas_regras"));
    max_evt.insert(QStringLiteral("signature_state"), QStringLiteral("Não"));
    max_evt.insert(QStringLiteral("integrity_flags"),
                   QStringLiteral("hash_changed_without_mtime; high_entropy_binary"));
    max_evt.insert(QStringLiteral("script_risk"), QStringLiteral("high"));
    max_evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 03:00:00.000"));
    const QVariantMap max_res = scorer.score(max_evt, {});
    QCOMPARE(max_res.value(QStringLiteral("risk_score")).toInt(), 100);
    QCOMPARE(max_res.value(QStringLiteral("risk_level")).toString(), QStringLiteral("critical"));
}

void TestSecurityCryptoDpapi::test_diff_conteudo_text_and_edge_cases() {
    source::security::DiffConteudo diff;

    // Unchanged
    QVariantMap unchanged;
    unchanged.insert(QStringLiteral("baseline_status"), QStringLiteral("unchanged"));
    QCOMPARE(diff.summarize(unchanged, {}).value(QStringLiteral("diff_resumo")).toString(),
             QStringLiteral("sem_alteracao_textual"));

    // Inline text modification: 1 removida, 2 adicionadas
    QVariantMap modified;
    modified.insert(QStringLiteral("baseline_status"), QStringLiteral("changed"));
    modified.insert(QStringLiteral("_baseline_snapshot_prev_text"), QStringLiteral("line1\nold_line\nline3"));
    modified.insert(QStringLiteral("_baseline_snapshot_current_text"), QStringLiteral("line1\nnew_a\nnew_b\nline3"));
    QCOMPARE(diff.summarize(modified, {}).value(QStringLiteral("diff_resumo")).toString(),
             QStringLiteral("security_diff_lines_changed|2|1"));

    // Arquivos ausentes
    const QVariantMap empty_res = diff.summarize({}, {});
    QVERIFY(empty_res.isEmpty());
}

void TestSecurityCryptoDpapi::test_executable_intelligence_and_malformed_pe_fuzzing() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    // 1) PE64 sintetico bem-formado (nao assinado)
    const QString pe_path = sandbox.write_file(QStringLiteral("bin/sample.exe"), linceu::test::make_minimal_pe64());
    const QVariantMap pe_meta = source::services::GerenciamentoMetadados::extrair_metadados_executavel(pe_path);
    QCOMPARE(pe_meta.value(QStringLiteral("formato_binario")).toString(), QStringLiteral("PE"));
    QCOMPARE(pe_meta.value(QStringLiteral("assinado")).toString(), QStringLiteral("Não"));
    QCOMPARE(pe_meta.value(QStringLiteral("executavel_generico")).toBool(), false);
    QVERIFY(!source::services::GerenciamentoMetadados::verificar_assinatura_executavel(pe_path));

    // InteligenciaExecutaveis classifica script e executavel corretamente
    source::security::InteligenciaExecutaveis intel;
    QVariantMap pe_evt;
    pe_evt.insert(QStringLiteral("dir_atual"), pe_path);
    const QVariantMap pe_intel = intel.analyze(pe_evt, {});
    QCOMPARE(pe_intel.value(QStringLiteral("signature_state")).toString(), QStringLiteral("Não"));
    QCOMPARE(pe_intel.value(QStringLiteral("script_risk")).toString(), QStringLiteral("high"));

    // 2) Binario real assinado do sistema Windows (cmd.exe / notepad.exe) se disponivel
    const QString win_cmd = QStringLiteral("C:/Windows/System32/cmd.exe");
    if (QFileInfo::exists(win_cmd)) {
        const QVariantMap cmd_meta =
            source::services::GerenciamentoMetadados::extrair_metadados_executavel(win_cmd);
        QCOMPARE(cmd_meta.value(QStringLiteral("formato_binario")).toString(), QStringLiteral("PE"));
    }

    // 3) Fuzzing / entradas PE malformadas ou truncadas — zero crashes ou leituras fora dos limites
    const QList<QByteArray> fuzz_cases = {
        QByteArray(),                                     // 0 bytes
        QByteArray("MZ"),                                 // DOS truncado (2 bytes)
        QByteArray(64, 'M'),                              // falso MZ sem header valido
        []() {                                            // e_lfanew absurdo (0x7FFFFFFF)
            QByteArray bad(128, '\x00');
            bad[0] = 'M';
            bad[1] = 'Z';
            bad[0x3C] = static_cast<char>(0xFF);
            bad[0x3D] = static_cast<char>(0xFF);
            bad[0x3E] = static_cast<char>(0xFF);
            bad[0x3F] = static_cast<char>(0x7F);
            return bad;
        }(),
        []() {                                            // PE signature invalida
            QByteArray bad(256, '\x00');
            bad[0] = 'M';
            bad[1] = 'Z';
            bad[0x3C] = 0x40;
            bad[0x40] = 'X';
            bad[0x41] = 'Y';
            return bad;
        }(),
        linceu::test::make_deterministic_high_entropy_bytes(512),  // ruido puro como .exe
    };

    for (int i = 0; i < fuzz_cases.size(); ++i) {
        const QString fpath = sandbox.write_file(QStringLiteral("fuzz/bad_%1.exe").arg(i), fuzz_cases.at(i));
        QVERIFY(!source::services::GerenciamentoMetadados::verificar_assinatura_executavel(fpath));
        const QVariantMap fmeta = source::services::GerenciamentoMetadados::extrair_metadados_executavel(fpath);
        Q_UNUSED(fmeta)
    }
}

void TestSecurityCryptoDpapi::test_attribution_sessions_and_evidence_export() {
    linceu::test::ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString doc_path = sandbox.write_file(QStringLiteral("case/artifact.txt"), QByteArray("evidence"));

    source::security::AtribuicaoForense attr;
    QVariantMap attr_evt;
    attr_evt.insert(QStringLiteral("dir_atual"), doc_path);
    const QVariantMap attr_out = attr.attribute(attr_evt, {});
    QVERIFY(!attr_out.value(QStringLiteral("actor_user")).toString().isEmpty());

    source::security::CorrelacaoSessoes sess;
    sess.clear_runtime_cache();
    QVariantMap ctx;
    ctx.insert(QStringLiteral("monitor_profile_id"), QStringLiteral("prof_sess_01"));
    ctx.insert(QStringLiteral("monitor_profile_name"), QStringLiteral("TestProfile"));
    QVariantMap s_evt = attr_evt;
    s_evt.insert(QStringLiteral("nome"), QStringLiteral("artifact.txt"));
    s_evt.insert(QStringLiteral("tipo_operacao"), QStringLiteral("Adicionado"));
    s_evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 12:00:00.000"));
    const QVariantMap s1 = sess.correlate(s_evt, ctx);
    QVERIFY(s1.value(QStringLiteral("session_id")).toString().startsWith(QStringLiteral("session_")));

    // Mesmo burst temporal continua na mesma sessao
    s_evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 12:00:30.000"));
    const QVariantMap s2 = sess.correlate(s_evt, ctx);
    QCOMPARE(s2.value(QStringLiteral("session_id")).toString(),
             s1.value(QStringLiteral("session_id")).toString());

    // Salto > 120s gera nova sessao
    s_evt.insert(QStringLiteral("timestamp"), QStringLiteral("2026-12-12 12:05:00.000"));
    const QVariantMap s3 = sess.correlate(s_evt, ctx);
    QVERIFY(s3.value(QStringLiteral("session_id")).toString() !=
            s1.value(QStringLiteral("session_id")).toString());
    sess.clear_runtime_cache();

    // Exportacao de pacote forense + manifest + checksums
    source::security::ExportacaoEvidencia exporter(sandbox.make_subdir(QStringLiteral("sec_root")));
    QVariantList events_list;
    events_list.append(s_evt);
    const QString export_dest = sandbox.make_subdir(QStringLiteral("exported"));
    const QString pkg_dir = exporter.export_package(events_list, ctx, export_dest);
    QVERIFY(!pkg_dir.isEmpty());
    QVERIFY(QFileInfo::exists(QDir(pkg_dir).filePath(QStringLiteral("events.json"))));
    QVERIFY(QFileInfo::exists(QDir(pkg_dir).filePath(QStringLiteral("manifest.json"))));
    QVERIFY(QFileInfo::exists(QDir(pkg_dir).filePath(QStringLiteral("chain_of_custody.txt"))));
    QVERIFY(QFileInfo::exists(QDir(pkg_dir).filePath(QStringLiteral("checksums.txt"))));

    QFile manifest_f(QDir(pkg_dir).filePath(QStringLiteral("manifest.json")));
    QVERIFY(manifest_f.open(QIODevice::ReadOnly));
    const QJsonDocument manifest_doc = QJsonDocument::fromJson(manifest_f.readAll());
    QVERIFY(manifest_doc.isObject());
    QCOMPARE(manifest_doc.object().value(QStringLiteral("total_events")).toInt(), 1);
    QCOMPARE(manifest_doc.object().value(QStringLiteral("events_sha256")).toString().size(), 64);
}

QTEST_MAIN(TestSecurityCryptoDpapi)
#include "test_security_crypto_dpapi.moc"
