# SPDX-License-Identifier: AGPL-3.0-only
# Copyright (C) 2025-2026 Fernando Nillsson Cidade

find_package(Qt${QT_VERSION_MAJOR} ${LINCEU_QT_VERSION} REQUIRED COMPONENTS Test)

set(LINCEU_TEST_CLI_TARGET_FILE "")
if(BUILD_CLI AND TARGET linceu-lighthouse-cli)
    set(LINCEU_TEST_CLI_TARGET_FILE "$<TARGET_FILE:linceu-lighthouse-cli>")
endif()

set(LINCEU_TEST_TOOLCHAIN_LABEL "Unknown")
if(MSVC)
    set(LINCEU_TEST_TOOLCHAIN_LABEL "MSVC")
elseif(MINGW)
    set(LINCEU_TEST_TOOLCHAIN_LABEL "MinGW")
endif()

file(GENERATE
    OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/generated/$<CONFIG>/test_build_paths.h"
    CONTENT "// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#pragma once

#define LINCEU_TEST_SOURCE_ROOT \"${CMAKE_SOURCE_DIR}\"
#define LINCEU_TEST_BINARY_DIR \"${CMAKE_BINARY_DIR}\"
#define LINCEU_TEST_CLI_EXE \"${LINCEU_TEST_CLI_TARGET_FILE}\"
#define LINCEU_TEST_TOOLCHAIN_NAME \"${LINCEU_TEST_TOOLCHAIN_LABEL}\"
"
)

set(LINCEU_TEST_COMMON_INCLUDE_DIRS
    "${CMAKE_SOURCE_DIR}"
    "${CMAKE_SOURCE_DIR}/source"
    "${CMAKE_SOURCE_DIR}/source/security"
    "${CMAKE_SOURCE_DIR}/source/services"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoBaseEvento"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados"
    "${CMAKE_SOURCE_DIR}/source/data"
    "${CMAKE_SOURCE_DIR}/source/data/Charts"
    "${CMAKE_SOURCE_DIR}/source/tools"
    "${CMAKE_SOURCE_DIR}/source/ui"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoMenusUI"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt"
    "${CMAKE_SOURCE_DIR}/source/ui/Manual"
    "${CMAKE_SOURCE_DIR}/source/utils"
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_BINARY_DIR}/generated/$<CONFIG>"
)

function(linceu_apply_test_compiler_settings target_name)
    target_compile_features(${target_name} PRIVATE cxx_std_23)
    set_target_properties(${target_name} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
        CXX_SCAN_FOR_MODULES OFF
    )
    target_include_directories(${target_name} PUBLIC ${LINCEU_TEST_COMMON_INCLUDE_DIRS})

    if(MSVC)
        target_compile_options(${target_name} PRIVATE
            /Zc:__cplusplus
            /permissive-
            /utf-8
            /W3
        )
    elseif(MINGW)
        target_link_libraries(${target_name} PRIVATE stdc++exp)
        target_compile_options(${target_name} PRIVATE
            -finput-charset=UTF-8
            -fexec-charset=UTF-8
            -Wall
            -Wextra
        )
    endif()
endfunction()

# ---------------------------------------------------------------------------
# Biblioteca estatica 1: nucleo headless (utils + security + base eventos SQLite)
# ---------------------------------------------------------------------------
add_library(linceu_test_core_lib STATIC
    "${CMAKE_SOURCE_DIR}/source/utils/ApplicationPathUtils.cpp"
    "${CMAKE_SOURCE_DIR}/source/utils/CaminhoPersistenteUtils.cpp"
    "${CMAKE_SOURCE_DIR}/source/utils/LogManager.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/secore_01_postgres_utils.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/secore_02_SecurityManager.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/secore_03_evento_campos.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/secore_05_SecurityDbWriter.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/base_01_baseline_criptografico.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/agre_01_motor_regras.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/risk_01_score_risco.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/quar_01_quarentena.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/evid_01_exportacao_evidencia.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/exec_01_inteligencia_executaveis.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/mdir_01_multi_diretorio.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/sdiff_01_diff_conteudo.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/sess_01_correlacao_sessoes.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/attr_01_atribuicao_forense.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_10_ExtrairMetadadosExecutavel.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoBaseEvento/gbank_02_criar_banco_de_dados.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoBaseEvento/gbank_20_db_writer.cpp"
)

target_compile_definitions(linceu_test_core_lib PUBLIC LINCEU_CLI_HEADLESS)
target_link_libraries(linceu_test_core_lib PUBLIC
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Sql
    Qt${QT_VERSION_MAJOR}::Xml
)
if(WIN32)
    target_link_libraries(linceu_test_core_lib PUBLIC
        Shlwapi
        Shell32
        Advapi32
        wintrust
        version
        crypt32
    )
endif()
linceu_apply_test_compiler_settings(linceu_test_core_lib)

# ---------------------------------------------------------------------------
# Biblioteca estatica 2: i18n, EULA clickwrap, Sobre, Manual e helpers UI
# ---------------------------------------------------------------------------
add_library(linceu_test_i18n_ui_lib STATIC
    "${CMAKE_SOURCE_DIR}/source/ui/ui_12_LocalizadorQt.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_01_inicializar_tradutor_metadados.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_02_criar_mapa_compatibilidade.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_03_carregar_tradutor.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_04_set_idioma.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_05_get_text.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_06_get_fallback_text.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_07_tr.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_08_salvar_preferencia_idioma.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_09_carregar_preferencia_idioma.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_10_get_idiomas_disponiveis.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_11_traduzir_tipo_operacao.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_12_traduzir_metadados.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_13_traduzir_tipo_operacao_fallback.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoLocalizadorQt/glqt_14_criar_arquivos_traducao.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/ui_13_TradutorMetadadosQt.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_01_verificar_idioma_cache.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_02_traduzir_tipo_operacao.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_03_obter_chave_traducao_reversa.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_04_traduzir_metadados.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_05_traduzir_tipo_arquivo.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_06_traduzir_atributos.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_07_traduzir_autor.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_08_traduzir_protegido.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoTradutorMetadadosQt/gtmqt_09_traduzir_dimensoes.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/ui_14_OpcoesSobre.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/ui_15_Manual.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/Manual/common_Manual.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/Manual/DOC_DE_DE.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/Manual/DOC_EN_US.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/Manual/DOC_ES_ES.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/Manual/DOC_FR_FR.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/Manual/DOC_IT_IT.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/Manual/DOC_PT_BR.cpp"
    "${CMAKE_SOURCE_DIR}/source/ui/GerenciamentoMenusUI/gmui_28_EulaConsentDialog.cpp"
    "${CMAKE_SOURCE_DIR}/source/security/secore_04_traduzir_strings_ui.cpp"
)

target_link_libraries(linceu_test_i18n_ui_lib PUBLIC
    linceu_test_core_lib
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
)
linceu_apply_test_compiler_settings(linceu_test_i18n_ui_lib)

# ---------------------------------------------------------------------------
# Biblioteca estatica 3: extratores de metadados e motor de graficos LGPL
# ---------------------------------------------------------------------------
add_library(linceu_test_metadata_charts_lib STATIC
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_01_ExtrairMetadados.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_02_ExtrairMetadadosCodigoFonte.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_03_ExtrairMetadadosImagem.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_04_ExtrairMetadadosAudio.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_05_ExtrairMetadadosVideo.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_06_ExtrairMetadadosDocumento.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_07_ExtrairMetadadosPlanilha.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_08_ExtrairMetadadosApresentacao.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_09_ExtrairMetadadosBancoDados.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_11_ExtrairMetadadosTemporario.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_12_ExtrairMetadadosCompactados.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_13_ExtrairMetadadosBackup.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_14_ExtrairMetadadosLog.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_15_ExtrairMetadadosConfig.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_16_ExtrairMetadadosOlefile.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_17_ExtrairMetadadosDadosEstruturados.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_19_GetTipoArquivo.cpp"
    "${CMAKE_SOURCE_DIR}/source/services/GerenciamentoMetadados/gmet_21_GetFormataTamanho.cpp"
    "${CMAKE_SOURCE_DIR}/source/data/Charts/ch_01_ChartLayoutEngine.cpp"
    "${CMAKE_SOURCE_DIR}/source/data/Charts/ch_03_LegacyVariantChartAdapter.cpp"
)

target_link_libraries(linceu_test_metadata_charts_lib PUBLIC
    linceu_test_i18n_ui_lib
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
    Qt${QT_VERSION_MAJOR}::Xml
)
linceu_apply_test_compiler_settings(linceu_test_metadata_charts_lib)

# ---------------------------------------------------------------------------
# Preparacao de ambiente de runtime CTest (Qt + MinGW/MSVC DLLs + offscreen)
# ---------------------------------------------------------------------------
set(LINCEU_TEST_ENV_MODS)
if(WIN32)
    if(LINCEU_QT_BIN_DIR AND EXISTS "${LINCEU_QT_BIN_DIR}")
        list(APPEND LINCEU_TEST_ENV_MODS "PATH=path_list_prepend:${LINCEU_QT_BIN_DIR}")
    endif()
    if(MINGW AND CMAKE_CXX_COMPILER)
        get_filename_component(LINCEU_TEST_MINGW_BIN "${CMAKE_CXX_COMPILER}" DIRECTORY)
        if(EXISTS "${LINCEU_TEST_MINGW_BIN}")
            list(APPEND LINCEU_TEST_ENV_MODS "PATH=path_list_prepend:${LINCEU_TEST_MINGW_BIN}")
        endif()
    endif()
    if(LINCEU_QT_INSTALL_ROOT AND EXISTS "${LINCEU_QT_INSTALL_ROOT}/plugins")
        list(APPEND LINCEU_TEST_ENV_MODS "QT_PLUGIN_PATH=set:${LINCEU_QT_INSTALL_ROOT}/plugins")
    endif()
    list(APPEND LINCEU_TEST_ENV_MODS
        "QT_QPA_PLATFORM=set:offscreen"
        "QT_LOGGING_RULES=set:qt.qpa.*=false"
    )
endif()

function(linceu_register_qt_test target_name source_file)
    add_executable(${target_name}
        "${source_file}"
        "common/test_helpers.h"
    )
    linceu_apply_test_compiler_settings(${target_name})
    target_link_libraries(${target_name} PRIVATE
        ${ARGN}
        Qt${QT_VERSION_MAJOR}::Test
    )
    add_test(NAME ${target_name} COMMAND $<TARGET_FILE:${target_name}>)
    set_tests_properties(${target_name} PROPERTIES TIMEOUT 180)
    if(LINCEU_TEST_ENV_MODS)
        set_tests_properties(${target_name} PROPERTIES ENVIRONMENT_MODIFICATION "${LINCEU_TEST_ENV_MODS}")
    endif()
endfunction()

linceu_register_qt_test(test_core_algorithms_cxx23
    test_core_algorithms_cxx23.cpp
    linceu_test_core_lib
)

linceu_register_qt_test(test_security_crypto_dpapi
    test_security_crypto_dpapi.cpp
    linceu_test_core_lib
)

linceu_register_qt_test(test_persistence_concurrency
    test_persistence_concurrency.cpp
    linceu_test_core_lib
    Qt${QT_VERSION_MAJOR}::Sql
)

linceu_register_qt_test(test_services_metadata_charts
    test_services_metadata_charts.cpp
    linceu_test_metadata_charts_lib
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Sql
)

linceu_register_qt_test(test_ui_i18n_consent_headless
    test_ui_i18n_consent_headless.cpp
    linceu_test_i18n_ui_lib
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
)

set(LINCEU_TEST_UI_ASSET_COMMANDS
    COMMAND "${CMAKE_COMMAND}" -E rm -rf "$<TARGET_FILE_DIR:test_ui_i18n_consent_headless>/locale"
    COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:test_ui_i18n_consent_headless>/locale"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different
        ${LINCEU_APP_TRANSLATION_FILES}
        "$<TARGET_FILE_DIR:test_ui_i18n_consent_headless>/locale"
    COMMAND "${CMAKE_COMMAND}" -E rm -rf "$<TARGET_FILE_DIR:test_ui_i18n_consent_headless>/assets"
)
foreach(LINCEU_DOC_DIR IN LISTS LINCEU_RUNTIME_ASSET_DOC_DIRS)
    list(APPEND LINCEU_TEST_UI_ASSET_COMMANDS
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${CMAKE_SOURCE_DIR}/source/assets/${LINCEU_DOC_DIR}"
            "$<TARGET_FILE_DIR:test_ui_i18n_consent_headless>/assets/${LINCEU_DOC_DIR}"
    )
endforeach()
add_custom_command(TARGET test_ui_i18n_consent_headless POST_BUILD
    ${LINCEU_TEST_UI_ASSET_COMMANDS}
    COMMENT "Copying translations and legal assets for test_ui_i18n_consent_headless"
    COMMAND_EXPAND_LISTS
    VERBATIM
)

linceu_register_qt_test(test_cli_e2e_security
    test_cli_e2e_security.cpp
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Sql
)
if(BUILD_CLI AND TARGET linceu-lighthouse-cli)
    add_dependencies(test_cli_e2e_security linceu-lighthouse-cli)
endif()

linceu_register_qt_test(test_repo_integrity_compliance
    test_repo_integrity_compliance.cpp
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Xml
)

linceu_register_qt_test(test_performance_benchmarks
    test_performance_benchmarks.cpp
    linceu_test_core_lib
    Qt${QT_VERSION_MAJOR}::Sql
)

set(LINCEU_ALL_TEST_TARGETS
    test_core_algorithms_cxx23
    test_security_crypto_dpapi
    test_persistence_concurrency
    test_services_metadata_charts
    test_ui_i18n_consent_headless
    test_cli_e2e_security
    test_repo_integrity_compliance
    test_performance_benchmarks
)

add_custom_target(linceu_all_tests
    DEPENDS ${LINCEU_ALL_TEST_TARGETS}
)
if(BUILD_CLI AND TARGET linceu-lighthouse-cli)
    add_dependencies(linceu_all_tests linceu-lighthouse-cli)
endif()
