cmake_minimum_required(VERSION 3.28...4.5)
project(linceu_mocks LANGUAGES CXX)

if(WIN32 AND NOT MSVC AND NOT MINGW)
    message(FATAL_ERROR "Unsupported Windows compiler. Configure Linceu mocks with MSVC x64 or MinGW x64 and Qt 6.12.0.")
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_AUTOMOC ON)

set_property(GLOBAL APPEND PROPERTY JOB_POOLS linceu_mock_deploy_pool=1)

set(LINCEU_QT_VERSION "6.12.0" CACHE STRING "Target Qt6 version for Linceu mocks")
if(MINGW)
    set(LINCEU_MOCK_QT_COMPILER_DIR "mingw_64")
    set(LINCEU_MOCK_TOOLCHAIN_SUFFIX "mingw")
    set(LINCEU_MOCK_TOOLCHAIN_LABEL "MinGW")
elseif(MSVC)
    set(LINCEU_MOCK_QT_COMPILER_DIR "msvc2022_64")
    set(LINCEU_MOCK_TOOLCHAIN_SUFFIX "msvc")
    set(LINCEU_MOCK_TOOLCHAIN_LABEL "MSVC")
else()
    set(LINCEU_MOCK_QT_COMPILER_DIR "msvc2022_64")
    set(LINCEU_MOCK_TOOLCHAIN_SUFFIX "windows")
    set(LINCEU_MOCK_TOOLCHAIN_LABEL "Windows")
endif()

set(LINCEU_MOCK_QT_ROOT
    "C:/Qt/${LINCEU_QT_VERSION}/${LINCEU_MOCK_QT_COMPILER_DIR}"
    CACHE PATH "Qt 6.12.0 ${LINCEU_MOCK_TOOLCHAIN_LABEL} x64 root used to build the Linceu mocks")

if(DEFINED ENV{QTDIR} AND NOT "$ENV{QTDIR}" STREQUAL "")
    file(TO_CMAKE_PATH "$ENV{QTDIR}" LINCEU_ENV_QTDIR)
    if(EXISTS "${LINCEU_ENV_QTDIR}/lib/cmake/Qt6/Qt6Config.cmake")
        set(LINCEU_MOCK_QT_ROOT
            "${LINCEU_ENV_QTDIR}"
            CACHE PATH "Qt 6 ${LINCEU_MOCK_TOOLCHAIN_LABEL} x64 root used to build the Linceu mocks" FORCE)
    endif()
endif()

file(TO_CMAKE_PATH "${LINCEU_MOCK_QT_ROOT}" LINCEU_MOCK_QT_ROOT)
if(NOT EXISTS "${LINCEU_MOCK_QT_ROOT}/lib/cmake/Qt6/Qt6Config.cmake")
    file(GLOB LINCEU_QT6_CONFIGS "C:/Qt/*/${LINCEU_MOCK_QT_COMPILER_DIR}/lib/cmake/Qt6/Qt6Config.cmake")
    list(LENGTH LINCEU_QT6_CONFIGS LINCEU_QT6_CONFIGS_COUNT)
    if(LINCEU_QT6_CONFIGS_COUNT GREATER 0)
        list(SORT LINCEU_QT6_CONFIGS COMPARE NATURAL ORDER DESCENDING)
        list(GET LINCEU_QT6_CONFIGS 0 LINCEU_QT6_CONFIG)
        get_filename_component(LINCEU_QT6_CONFIG_DIR "${LINCEU_QT6_CONFIG}" DIRECTORY)
        get_filename_component(LINCEU_QT6_CMAKE_DIR "${LINCEU_QT6_CONFIG_DIR}" DIRECTORY)
        get_filename_component(LINCEU_MOCK_QT_ROOT "${LINCEU_QT6_CMAKE_DIR}/../.." ABSOLUTE)
        set(LINCEU_MOCK_QT_ROOT
            "${LINCEU_MOCK_QT_ROOT}"
            CACHE PATH "Qt 6 ${LINCEU_MOCK_TOOLCHAIN_LABEL} x64 root used to build the Linceu mocks" FORCE)
    endif()
endif()

if(NOT EXISTS "${LINCEU_MOCK_QT_ROOT}/lib/cmake/Qt6/Qt6Config.cmake")
    message(FATAL_ERROR
        "Qt6Config.cmake was not found. Set LINCEU_MOCK_QT_ROOT or QTDIR to your Qt 6.12.0 ${LINCEU_MOCK_TOOLCHAIN_LABEL} x64 installation.")
endif()

list(PREPEND CMAKE_PREFIX_PATH "${LINCEU_MOCK_QT_ROOT}/lib/cmake")
set(QT_DIR "${LINCEU_MOCK_QT_ROOT}/lib/cmake/Qt6" CACHE PATH "Qt6 package directory" FORCE)
set(Qt6_DIR "${LINCEU_MOCK_QT_ROOT}/lib/cmake/Qt6" CACHE PATH "Qt6 package directory" FORCE)

find_package(Qt6 ${LINCEU_QT_VERSION} REQUIRED COMPONENTS Core Gui Widgets)

set(LINCEU_MOCK_QT_CORE_DLL "")
foreach(LINCEU_QT_PROP IN ITEMS IMPORTED_LOCATION_RELEASE IMPORTED_LOCATION_RELWITHDEBINFO IMPORTED_LOCATION_DEBUG IMPORTED_LOCATION)
    get_target_property(LINCEU_QT_LOC Qt6::Core "${LINCEU_QT_PROP}")
    if(LINCEU_QT_LOC AND NOT LINCEU_QT_LOC STREQUAL "LINCEU_QT_LOC-NOTFOUND")
        set(LINCEU_MOCK_QT_CORE_DLL "${LINCEU_QT_LOC}")
        break()
    endif()
endforeach()
if(LINCEU_MOCK_QT_CORE_DLL)
    message(STATUS "Linceu mocks (${LINCEU_MOCK_TOOLCHAIN_LABEL}) Qt ${Qt6_VERSION} Core DLL: ${LINCEU_MOCK_QT_CORE_DLL}")
endif()

set(LINCEU_MOCK_REQUIRED_MSVC_RUNTIME_DLL_NAMES
    msvcp140.dll
    msvcp140_1.dll
    msvcp140_2.dll
    vcruntime140.dll
    vcruntime140_1.dll)
set(LINCEU_MOCK_UNUSED_MSVC_RUNTIME_DLL_NAMES
    concrt140.dll
    msvcp140_atomic_wait.dll
    msvcp140_codecvt_ids.dll
    vccorlib140.dll
    vcruntime140_threads.dll)
set(LINCEU_MOCK_REQUIRED_MINGW_RUNTIME_DLL_NAMES
    libgcc_s_seh-1.dll
    libstdc++-6.dll
    libwinpthread-1.dll)
set(LINCEU_MOCK_UNUSED_MINGW_RUNTIME_DLL_NAMES
    libatomic-1.dll)
set(LINCEU_MOCK_MSVC_RUNTIME_DLLS "")
set(LINCEU_MOCK_MINGW_RUNTIME_DLLS "")

if(MSVC)
    set(LINCEU_MOCK_MSVC_REDIST_ROOTS "")
    if(DEFINED ENV{VCToolsRedistDir} AND NOT "$ENV{VCToolsRedistDir}" STREQUAL "")
        file(TO_CMAKE_PATH "$ENV{VCToolsRedistDir}" LINCEU_MOCK_VCTOOLS_REDIST_DIR)
        string(REGEX REPLACE "/+$" "" LINCEU_MOCK_VCTOOLS_REDIST_DIR "${LINCEU_MOCK_VCTOOLS_REDIST_DIR}")
        list(APPEND LINCEU_MOCK_MSVC_REDIST_ROOTS "${LINCEU_MOCK_VCTOOLS_REDIST_DIR}")
    endif()
    if(DEFINED ENV{VCINSTALLDIR} AND NOT "$ENV{VCINSTALLDIR}" STREQUAL "")
        file(TO_CMAKE_PATH "$ENV{VCINSTALLDIR}" LINCEU_MOCK_VCINSTALL_DIR)
        string(REGEX REPLACE "/+$" "" LINCEU_MOCK_VCINSTALL_DIR "${LINCEU_MOCK_VCINSTALL_DIR}")
        list(APPEND LINCEU_MOCK_MSVC_REDIST_ROOTS "${LINCEU_MOCK_VCINSTALL_DIR}/Redist/MSVC")
    endif()
    list(APPEND LINCEU_MOCK_MSVC_REDIST_ROOTS
        "C:/Program Files/Microsoft Visual Studio/18/Community/VC/Redist/MSVC"
        "C:/Program Files (x86)/Microsoft Visual Studio/18/BuildTools/VC/Redist/MSVC")
    list(REMOVE_DUPLICATES LINCEU_MOCK_MSVC_REDIST_ROOTS)

    foreach(LINCEU_MOCK_REDIST_ROOT IN LISTS LINCEU_MOCK_MSVC_REDIST_ROOTS)
        if(NOT EXISTS "${LINCEU_MOCK_REDIST_ROOT}")
            continue()
        endif()

        file(GLOB LINCEU_MOCK_CRT_DIRS LIST_DIRECTORIES true CONFIGURE_DEPENDS
            "${LINCEU_MOCK_REDIST_ROOT}/x64/Microsoft.VC*.CRT"
            "${LINCEU_MOCK_REDIST_ROOT}/*/x64/Microsoft.VC*.CRT")
        if(LINCEU_MOCK_CRT_DIRS)
            list(SORT LINCEU_MOCK_CRT_DIRS COMPARE NATURAL ORDER DESCENDING)
            list(GET LINCEU_MOCK_CRT_DIRS 0 LINCEU_MOCK_SELECTED_CRT_DIR)
            file(GLOB LINCEU_MOCK_CRT_DLLS CONFIGURE_DEPENDS "${LINCEU_MOCK_SELECTED_CRT_DIR}/*.dll")
            foreach(LINCEU_MOCK_CRT_DLL IN LISTS LINCEU_MOCK_CRT_DLLS)
                get_filename_component(LINCEU_MOCK_CRT_DLL_NAME "${LINCEU_MOCK_CRT_DLL}" NAME)
                string(TOLOWER "${LINCEU_MOCK_CRT_DLL_NAME}" LINCEU_MOCK_CRT_DLL_LOWER)
                if(LINCEU_MOCK_CRT_DLL_LOWER IN_LIST LINCEU_MOCK_REQUIRED_MSVC_RUNTIME_DLL_NAMES)
                    list(APPEND LINCEU_MOCK_MSVC_RUNTIME_DLLS "${LINCEU_MOCK_CRT_DLL}")
                endif()
            endforeach()
            if(LINCEU_MOCK_MSVC_RUNTIME_DLLS)
                break()
            endif()
        endif()
    endforeach()

    list(REMOVE_DUPLICATES LINCEU_MOCK_MSVC_RUNTIME_DLLS)
    list(SORT LINCEU_MOCK_MSVC_RUNTIME_DLLS)
elseif(MINGW)
    set(LINCEU_MOCK_MINGW_BIN_CANDIDATES "")
    if(CMAKE_CXX_COMPILER)
        get_filename_component(LINCEU_MOCK_CXX_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
        list(APPEND LINCEU_MOCK_MINGW_BIN_CANDIDATES "${LINCEU_MOCK_CXX_BIN_DIR}")
    endif()
    list(APPEND LINCEU_MOCK_MINGW_BIN_CANDIDATES
        "C:/Qt/Tools/mingw1510_64/bin"
        "${LINCEU_MOCK_QT_ROOT}/bin")
    list(REMOVE_DUPLICATES LINCEU_MOCK_MINGW_BIN_CANDIDATES)

    foreach(LINCEU_MOCK_MINGW_BIN_DIR IN LISTS LINCEU_MOCK_MINGW_BIN_CANDIDATES)
        if(NOT EXISTS "${LINCEU_MOCK_MINGW_BIN_DIR}")
            continue()
        endif()

        set(LINCEU_MOCK_FOUND_MINGW_DLLS "")
        foreach(LINCEU_MOCK_MINGW_DLL_NAME IN LISTS LINCEU_MOCK_REQUIRED_MINGW_RUNTIME_DLL_NAMES)
            set(LINCEU_MOCK_MINGW_DLL_PATH "${LINCEU_MOCK_MINGW_BIN_DIR}/${LINCEU_MOCK_MINGW_DLL_NAME}")
            if(EXISTS "${LINCEU_MOCK_MINGW_DLL_PATH}")
                list(APPEND LINCEU_MOCK_FOUND_MINGW_DLLS "${LINCEU_MOCK_MINGW_DLL_PATH}")
            endif()
        endforeach()
        list(LENGTH LINCEU_MOCK_FOUND_MINGW_DLLS LINCEU_MOCK_FOUND_MINGW_COUNT)
        list(LENGTH LINCEU_MOCK_REQUIRED_MINGW_RUNTIME_DLL_NAMES LINCEU_MOCK_REQ_MINGW_COUNT)
        if(LINCEU_MOCK_FOUND_MINGW_COUNT EQUAL LINCEU_MOCK_REQ_MINGW_COUNT)
            set(LINCEU_MOCK_MINGW_RUNTIME_DLLS ${LINCEU_MOCK_FOUND_MINGW_DLLS})
            break()
        endif()
    endforeach()
endif()

get_filename_component(LINCEU_MOCK_PROJECT_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)

set(LINCEU_MOCK_OUTPUT_DIR
    "${LINCEU_MOCK_PROJECT_ROOT}/build/build_mocks_${LINCEU_MOCK_TOOLCHAIN_SUFFIX}"
    CACHE PATH "Output directory used to generate Linceu mock executables and runtime dependencies")

set(LINCEU_MOCK_DISTRIBUTION_DIR
    "D:/MISCELANEAS/VSCode/LinceuLighthouse/mocks_${LINCEU_MOCK_TOOLCHAIN_SUFFIX}"
    CACHE PATH "External directory used to distribute Linceu mock executables and runtime dependencies")

file(TO_CMAKE_PATH "${LINCEU_MOCK_OUTPUT_DIR}" LINCEU_MOCK_OUTPUT_DIR)
file(MAKE_DIRECTORY "${LINCEU_MOCK_OUTPUT_DIR}")
message(STATUS "Linceu mocks (${LINCEU_MOCK_TOOLCHAIN_LABEL}) build directory: ${LINCEU_MOCK_OUTPUT_DIR}")

if(LINCEU_MOCK_DISTRIBUTION_DIR)
    file(TO_CMAKE_PATH "${LINCEU_MOCK_DISTRIBUTION_DIR}" LINCEU_MOCK_DISTRIBUTION_DIR)
    file(MAKE_DIRECTORY "${LINCEU_MOCK_DISTRIBUTION_DIR}")
    message(STATUS "Linceu mocks (${LINCEU_MOCK_TOOLCHAIN_LABEL}) external distribution directory: ${LINCEU_MOCK_DISTRIBUTION_DIR}")
endif()

function(linceu_configure_mock_target target_name)
    target_include_directories(${target_name} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}")

    target_compile_definitions(${target_name} PRIVATE
        LINCEU_PROJECT_ROOT_PATH="${LINCEU_MOCK_PROJECT_ROOT}")

    target_compile_features(${target_name} PRIVATE cxx_std_23)
    set_target_properties(${target_name} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
        CXX_SCAN_FOR_MODULES OFF
        JOB_POOL_LINK linceu_mock_deploy_pool
        RUNTIME_OUTPUT_DIRECTORY "${LINCEU_MOCK_OUTPUT_DIR}")

    if(MSVC)
        target_compile_options(${target_name} PRIVATE
            /Zc:__cplusplus
            /permissive-
            /utf-8
            $<$<CONFIG:Release>:/Ox /Gw /Zc:inline>
            $<$<CONFIG:RelWithDebInfo>:/Ox /Gw /Zc:inline>)
    elseif(MINGW)
        target_compile_options(${target_name} PRIVATE
            -finput-charset=UTF-8
            -fexec-charset=UTF-8
            $<$<CONFIG:Release>:-O3 -ffunction-sections -fdata-sections>
            $<$<CONFIG:RelWithDebInfo>:-O2 -ffunction-sections -fdata-sections>
            $<$<CONFIG:MinSizeRel>:-Os -ffunction-sections -fdata-sections>)
        target_link_options(${target_name} PRIVATE
            $<$<CONFIG:Release>:-Wl,--gc-sections -Wl,--strip-all>
            $<$<CONFIG:MinSizeRel>:-Wl,--gc-sections -Wl,--strip-all>)
        if(CMAKE_STRIP AND (CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "MinSizeRel"))
            add_custom_command(TARGET ${target_name} POST_BUILD
                COMMAND "${CMAKE_STRIP}" --strip-unneeded "$<TARGET_FILE:${target_name}>"
                COMMENT "Stripping MinGW symbols from $<TARGET_FILE_NAME:${target_name}>"
                VERBATIM)
        endif()
    endif()

    foreach(LINCEU_CFG IN ITEMS Debug Release RelWithDebInfo MinSizeRel)
        string(TOUPPER "${LINCEU_CFG}" LINCEU_CFG_UPPER)
        set_target_properties(${target_name} PROPERTIES
            "RUNTIME_OUTPUT_DIRECTORY_${LINCEU_CFG_UPPER}" "${LINCEU_MOCK_OUTPUT_DIR}/${LINCEU_CFG}")
    endforeach()
endfunction()

function(linceu_enable_qt_deploy target_name)
    if(NOT WIN32)
        return()
    endif()

    set(LINCEU_MOCK_WINDEPLOYQT "${LINCEU_MOCK_QT_ROOT}/bin/windeployqt.exe")
    if(NOT EXISTS "${LINCEU_MOCK_WINDEPLOYQT}" AND TARGET Qt6::windeployqt)
        set(LINCEU_MOCK_WINDEPLOYQT "$<TARGET_FILE:Qt6::windeployqt>")
    elseif(NOT EXISTS "${LINCEU_MOCK_WINDEPLOYQT}")
        message(WARNING "windeployqt.exe nao encontrado em ${LINCEU_MOCK_WINDEPLOYQT}; o executavel pode nao rodar fora do ambiente configurado.")
        return()
    endif()

    set(LINCEU_MOCK_UNUSED_QT_DLL_NAMES
        d3dcompiler_47.dll
        dxcompiler.dll
        dxil.dll
        opengl32sw.dll
        Qt6Network.dll
        Qt6Networkd.dll
        Qt6Pdf.dll
        Qt6Pdfd.dll
        Qt6Svg.dll
        Qt6Svgd.dll
        vc_redist.x64.exe
        vc_redist.arm64.exe
        vc_redist.x86.exe)

    set(LINCEU_MOCK_UNUSED_PLUGIN_DIRS
        generic
        iconengines
        networkinformation
        platforminputcontexts
        qmltooling
        tls
        vectorimageformats
        translations)

    set(LINCEU_MOCK_REMOVE_TARGET_FILES "")
    foreach(LINCEU_UNUSED_DLL IN LISTS LINCEU_MOCK_UNUSED_QT_DLL_NAMES)
        list(APPEND LINCEU_MOCK_REMOVE_TARGET_FILES "$<TARGET_FILE_DIR:${target_name}>/${LINCEU_UNUSED_DLL}")
    endforeach()

    if(MSVC)
        foreach(LINCEU_UNUSED_DLL IN LISTS LINCEU_MOCK_UNUSED_MSVC_RUNTIME_DLL_NAMES LINCEU_MOCK_REQUIRED_MINGW_RUNTIME_DLL_NAMES LINCEU_MOCK_UNUSED_MINGW_RUNTIME_DLL_NAMES)
            list(APPEND LINCEU_MOCK_REMOVE_TARGET_FILES "$<TARGET_FILE_DIR:${target_name}>/${LINCEU_UNUSED_DLL}")
        endforeach()
    elseif(MINGW)
        foreach(LINCEU_UNUSED_DLL IN LISTS LINCEU_MOCK_REQUIRED_MSVC_RUNTIME_DLL_NAMES LINCEU_MOCK_UNUSED_MSVC_RUNTIME_DLL_NAMES LINCEU_MOCK_UNUSED_MINGW_RUNTIME_DLL_NAMES)
            list(APPEND LINCEU_MOCK_REMOVE_TARGET_FILES "$<TARGET_FILE_DIR:${target_name}>/${LINCEU_UNUSED_DLL}")
        endforeach()
    endif()

    set(LINCEU_MOCK_REMOVE_TARGET_DIRS "")
    foreach(LINCEU_UNUSED_DIR IN LISTS LINCEU_MOCK_UNUSED_PLUGIN_DIRS)
        list(APPEND LINCEU_MOCK_REMOVE_TARGET_DIRS "$<TARGET_FILE_DIR:${target_name}>/${LINCEU_UNUSED_DIR}")
    endforeach()

    set(LINCEU_MOCK_UNUSED_IMAGEFORMATS_TARGET
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qgif.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qgifd.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qicns.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qicnsd.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qjpeg.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qjpegd.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qpdf.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qpdfd.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qsvg.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qsvgd.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qtga.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qtgad.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qtiff.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qtiffd.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qwbmp.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qwbmpd.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qwebp.dll"
        "$<TARGET_FILE_DIR:${target_name}>/imageformats/qwebpd.dll")

    set(LINCEU_MOCK_COPY_TARGET_CRT_CMD "")
    if(MSVC AND LINCEU_MOCK_MSVC_RUNTIME_DLLS)
        set(LINCEU_MOCK_COPY_TARGET_CRT_CMD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                ${LINCEU_MOCK_MSVC_RUNTIME_DLLS}
                "$<TARGET_FILE_DIR:${target_name}>")
    elseif(MINGW AND LINCEU_MOCK_MINGW_RUNTIME_DLLS)
        set(LINCEU_MOCK_COPY_TARGET_CRT_CMD
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                ${LINCEU_MOCK_MINGW_RUNTIME_DLLS}
                "$<TARGET_FILE_DIR:${target_name}>")
    endif()

    set(LINCEU_MOCK_WINDEPLOYQT_ARGS
        --no-compiler-runtime
        --no-translations
        --no-opengl-sw
        --no-system-d3d-compiler
        --no-system-dxc-compiler
        --no-quick-import
        --no-svg
        --no-pdf
        --no-network
        --skip-plugin-types generic,iconengines,networkinformation,platforminputcontexts,qmltooling,tls,vectorimageformats
        --exclude-plugins qgif,qicns,qjpeg,qpdf,qsvg,qtga,qtiff,qwbmp,qwebp
        "$<IF:$<CONFIG:Debug>,--debug,--release>")

    add_custom_command(TARGET ${target_name} POST_BUILD
        COMMAND "${LINCEU_MOCK_WINDEPLOYQT}"
            --dir "$<TARGET_FILE_DIR:${target_name}>"
            ${LINCEU_MOCK_WINDEPLOYQT_ARGS}
            "$<TARGET_FILE:${target_name}>"
        COMMAND "${CMAKE_COMMAND}" -E rm -f ${LINCEU_MOCK_REMOVE_TARGET_FILES} ${LINCEU_MOCK_UNUSED_IMAGEFORMATS_TARGET}
        COMMAND "${CMAKE_COMMAND}" -E rm -rf ${LINCEU_MOCK_REMOVE_TARGET_DIRS}
        ${LINCEU_MOCK_COPY_TARGET_CRT_CMD}
        COMMENT "Deploying minimal Qt ${LINCEU_QT_VERSION} ${LINCEU_MOCK_TOOLCHAIN_LABEL} runtime for ${target_name} in build directory"
        COMMAND_EXPAND_LISTS
        VERBATIM)

    if(LINCEU_MOCK_DISTRIBUTION_DIR)
        set(LINCEU_MOCK_REMOVE_DIST_FILES "")
        foreach(LINCEU_UNUSED_DLL IN LISTS LINCEU_MOCK_UNUSED_QT_DLL_NAMES)
            list(APPEND LINCEU_MOCK_REMOVE_DIST_FILES "${LINCEU_MOCK_DISTRIBUTION_DIR}/${LINCEU_UNUSED_DLL}")
        endforeach()

        if(MSVC)
            foreach(LINCEU_UNUSED_DLL IN LISTS LINCEU_MOCK_UNUSED_MSVC_RUNTIME_DLL_NAMES LINCEU_MOCK_REQUIRED_MINGW_RUNTIME_DLL_NAMES LINCEU_MOCK_UNUSED_MINGW_RUNTIME_DLL_NAMES)
                list(APPEND LINCEU_MOCK_REMOVE_DIST_FILES "${LINCEU_MOCK_DISTRIBUTION_DIR}/${LINCEU_UNUSED_DLL}")
            endforeach()
        elseif(MINGW)
            foreach(LINCEU_UNUSED_DLL IN LISTS LINCEU_MOCK_REQUIRED_MSVC_RUNTIME_DLL_NAMES LINCEU_MOCK_UNUSED_MSVC_RUNTIME_DLL_NAMES LINCEU_MOCK_UNUSED_MINGW_RUNTIME_DLL_NAMES)
                list(APPEND LINCEU_MOCK_REMOVE_DIST_FILES "${LINCEU_MOCK_DISTRIBUTION_DIR}/${LINCEU_UNUSED_DLL}")
            endforeach()
        endif()

        set(LINCEU_MOCK_REMOVE_DIST_DIRS "")
        foreach(LINCEU_UNUSED_DIR IN LISTS LINCEU_MOCK_UNUSED_PLUGIN_DIRS)
            list(APPEND LINCEU_MOCK_REMOVE_DIST_DIRS "${LINCEU_MOCK_DISTRIBUTION_DIR}/${LINCEU_UNUSED_DIR}")
        endforeach()

        set(LINCEU_MOCK_UNUSED_IMAGEFORMATS_DIST
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qgif.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qgifd.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qicns.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qicnsd.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qjpeg.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qjpegd.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qpdf.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qpdfd.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qsvg.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qsvgd.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qtga.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qtgad.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qtiff.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qtiffd.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qwbmp.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qwbmpd.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qwebp.dll"
            "${LINCEU_MOCK_DISTRIBUTION_DIR}/imageformats/qwebpd.dll")

        set(LINCEU_MOCK_COPY_DIST_CRT_CMD "")
        if(MSVC AND LINCEU_MOCK_MSVC_RUNTIME_DLLS)
            set(LINCEU_MOCK_COPY_DIST_CRT_CMD
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                    ${LINCEU_MOCK_MSVC_RUNTIME_DLLS}
                    "${LINCEU_MOCK_DISTRIBUTION_DIR}")
        elseif(MINGW AND LINCEU_MOCK_MINGW_RUNTIME_DLLS)
            set(LINCEU_MOCK_COPY_DIST_CRT_CMD
                COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                    ${LINCEU_MOCK_MINGW_RUNTIME_DLLS}
                    "${LINCEU_MOCK_DISTRIBUTION_DIR}")
        endif()

        add_custom_command(TARGET ${target_name} POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${LINCEU_MOCK_DISTRIBUTION_DIR}"
            COMMAND "${CMAKE_COMMAND}" -E copy_if_different
                "$<TARGET_FILE:${target_name}>"
                "${LINCEU_MOCK_DISTRIBUTION_DIR}/$<TARGET_FILE_NAME:${target_name}>"
            COMMAND "${LINCEU_MOCK_WINDEPLOYQT}"
                --dir "${LINCEU_MOCK_DISTRIBUTION_DIR}"
                ${LINCEU_MOCK_WINDEPLOYQT_ARGS}
                "${LINCEU_MOCK_DISTRIBUTION_DIR}/$<TARGET_FILE_NAME:${target_name}>"
            COMMAND "${CMAKE_COMMAND}" -E rm -f ${LINCEU_MOCK_REMOVE_DIST_FILES} ${LINCEU_MOCK_UNUSED_IMAGEFORMATS_DIST}
            COMMAND "${CMAKE_COMMAND}" -E rm -rf ${LINCEU_MOCK_REMOVE_DIST_DIRS}
            ${LINCEU_MOCK_COPY_DIST_CRT_CMD}
            COMMENT "Deploying ${target_name} and minimal Qt ${LINCEU_QT_VERSION} ${LINCEU_MOCK_TOOLCHAIN_LABEL} runtime to external distribution: ${LINCEU_MOCK_DISTRIBUTION_DIR}"
            COMMAND_EXPAND_LISTS
            VERBATIM)
    endif()
endfunction()

if(WIN32)
    add_executable(find_VersionEditor WIN32
        find_VersionEditor.cpp
        find_VersionEditor.h)
else()
    add_executable(find_VersionEditor
        find_VersionEditor.cpp
        find_VersionEditor.h)
endif()

target_link_libraries(find_VersionEditor PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets)

linceu_configure_mock_target(find_VersionEditor)
linceu_enable_qt_deploy(find_VersionEditor)

if(WIN32)
    add_executable(compile_translations WIN32
        compile_translations.cpp
        compile_translations.h)
else()
    add_executable(compile_translations
        compile_translations.cpp
        compile_translations.h)
endif()

target_link_libraries(compile_translations PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets)

target_compile_definitions(compile_translations PRIVATE
    LINCEU_MOCK_QT_ROOT_PATH="${LINCEU_MOCK_QT_ROOT}")

linceu_configure_mock_target(compile_translations)
linceu_enable_qt_deploy(compile_translations)
