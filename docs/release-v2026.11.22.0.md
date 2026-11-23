# Notas de Lançamento / Release Notes — v2026.11.22.0

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher as notas de versão em português</summary><br>

# Linceu Lighthouse — Release v2026.11.22.0

**Linceu Lighthouse v2026.11.22.0**

**Tag de Versão:** `v2026.11.22.0`  
**Data de Publicação:** 22 de novembro de 2026
**Autor:** Fernando Nillsson Cidade  
**Download Direto:** [Baixar Última Versão no GitHub](../releases/latest) | [Instalar via Microsoft Store](https://apps.microsoft.com/detail/9NN8Z5Z700TM)  

---

## 1. Artefatos de Instalação e Hashes Criptográficos

Valide a integridade do pacote baixado antes da execução utilizando o cmdlet nativo do PowerShell:

```powershell
Get-FileHash -Path ".\Linceu_Lighthouse-v2026.11.22.0-x64-Setup.exe" -Algorithm SHA256
```

| Nome do Artefato | Formato | Arquitetura Alvo | Descrição |
|---|---|:---:|---|
| `Linceu_Lighthouse-v2026.11.22.0-x64-Setup.exe` | Instalador Inno Setup | x64 (MSVC) | Instalador gráfico completo com integração ao shell do Windows e atalhos na Área de Trabalho. |
| `Linceu_Lighthouse-v2026.11.22.0-x64-Portable.zip` | Arquivo ZIP Portátil | x64 | Versão portátil autônoma sem necessidade de instalação ou privilégios de administrador. |
| `Source code (zip)` | Arquivo ZIP | Qualquer | Código-fonte completo em C++23 e Qt 6.12.0. |
| `Source code (tar.gz)` | Arquivo Tarball | Qualquer | Código-fonte completo em C++23 e Qt 6.12.0. |

---

## 2. Destaques da Versão 2026.11.22.0

Esta versão consolida a migração completa da cadeia de compilação para **C++23**, **Qt 6.12.0 (`msvc2022_64`)**, **Windows SDK `10.0.28000.0`** e **MSVC x64 (`14.52.37025` / `v145`)**, padroniza o suporte exclusivo em MSVC nativo com descontinuação do MinGW e aprimora o empacotamento autônomo de dependências e runtime:

- **Migração para Qt 6.12.0, Windows SDK 10.0.28000.0 e MSVC x64 (`14.52.37025` / `v145`):** Atualização completa da cadeia de compilação para **C++23**, **Qt 6.12.0 (`msvc2022_64`)**, **Visual Studio 18** (Community / Build Tools, MSVC toolset `14.52.37025`), **CMake `3.28...4.5`** e **Ninja Multi-Config (`1.13.2`)** em `CMakeLists.txt`, `mocks/CMakeLists.txt`, `CMakePresets.json`, `mocks/CMakePresets.json` e configurações `.vscode/`.
- **Padronização Exclusiva em MSVC x64 (Descontinuação de MinGW):** Remoção definitiva dos presets, kits, instalador (`Linceu_Lighthouse_mingw.iss`) e fluxos MinGW, unificando build, CLI (`linceu-lighthouse-cli.exe`), utilitários auxiliares e distribuição em MSVC x64 nativo.
- **Deploy Mínimo e Autônomo (Qt 6.12.0 + Runtime MSVC `v145`):** Aprimoramento do alvo `Linceu_Lighthouse_deploy` e do script `cmake/gerar_distribuicoes_limpas.ps1` com validação rigorosa das 12 DLLs Qt `6.12.0` necessárias ao binário, `opengl32sw.dll`, plugins essenciais (`platforms/qwindows`, `styles/qmodernwindowsstyle`, `sqldrivers/qsqlite`, `imageformats`), traduções `qtbase_*.qm` e `.qm` da aplicação, assets estritamente usados em runtime (sem módulos/plugins não utilizados de QML Controls, PDF, SVG, Lottie, VirtualKeyboard ou depuração) e das 6 DLLs obrigatórias do runtime MSVC `v145` (incluindo `msvcp140_atomic_wait.dll`, requerida por `std::jthread`/`std::stop_token` em C++23).
- **Compatibilidade Estrita C++23 no MSVC (`ObserverRegistry.h`):** Inclusão explícita de `source/services/ob_01_Observador.h` em `source/services/GerenciamentoObservador/ObserverRegistry.h`, garantindo resolução completa de `std::unique_ptr<Observador>` sob verificação estrita do compilador MSVC.
- **Migração dos Utilitários Auxiliares (`mocks/`):** Atualização de `find_VersionEditor` e `compile_translations` para Qt 6.12.0 + MSVC x64 (`build/build_mocks` e distribuição limpa em `mocks`), mantendo o fluxo automatizado de versões e traduções `.ts`/`.qm`.
- **Empacotamento e Manifesto Windows Atualizados:** Atualização de `repo/AppxManifest.xml` (`MaxVersionTested="10.0.28000.0"`), `repo/Linceu_Lighthouse.iss` e `repo/Linceu_Lighthouse_msvc.iss` para alinhamento integral com Windows 10/11, Qt 6.12.0 e runtime MSVC `v145`.

---

## 3. Requisitos de Sistema

- **Sistema Operacional:** Windows 11, Windows 10, Windows Server 2022 / 2019 (64-bit x64).
- **Processador:** Arquitetura x86-64 (Intel Core i3/i5/i7/i9 ou AMD Ryzen).
- **Memória RAM:** Mínimo de 256 MB (consumo típico em operação contínua < 120 MB).
- **Espaço em Disco:** ~100 MB livres para instalação, dependências Qt 6.12.0 / MSVC e banco SQLite local.

---

## 4. Instruções de Instalação e Atualização

### Atualização a partir de versões anteriores
Se você já utiliza uma versão anterior do Linceu Lighthouse, execute o novo instalador `Linceu_Lighthouse-v2026.11.22.0-x64-Setup.exe`. Todos os seus bancos de dados históricos, perfis e configurações em `%LOCALAPPDATA%\LinceuLighthouse` serão preservados integralmente.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the release notes in English</summary><br>

# Linceu Lighthouse — Release v2026.11.22.0

**Linceu Lighthouse v2026.11.22.0**

**Version Tag:** `v2026.11.22.0`  
**Publication Date:** November 22, 2026
**Author:** Fernando Nillsson Cidade  
**Direct Download:** [Download Latest GitHub Release](../releases/latest) | [Install via Microsoft Store](https://apps.microsoft.com/detail/9NN8Z5Z700TM)  

---

## 1. Installation Packages & Cryptographic Checksums

Verify package integrity prior to launch using native Windows PowerShell:

```powershell
Get-FileHash -Path ".\Linceu_Lighthouse-v2026.11.22.0-x64-Setup.exe" -Algorithm SHA256
```

| Package Name | Format | Target Arch | Description |
|---|---|:---:|---|
| `Linceu_Lighthouse-v2026.11.22.0-x64-Setup.exe` | Inno Setup Installer | x64 (MSVC) | Full graphical installer with Windows desktop shortcuts and shell integration. |
| `Linceu_Lighthouse-v2026.11.22.0-x64-Portable.zip` | Portable ZIP Archive | x64 | Standalone portable build; unpack and run without administrative rights. |
| `Source code (zip)` | ZIP Archive | Any | Full source code in C++23 and Qt 6.12.0. |
| `Source code (tar.gz)` | Tarball Archive | Any | Full source code in C++23 and Qt 6.12.0. |

---

## 2. Highlights in Release v2026.11.22.0

This release consolidates the complete toolchain migration to **C++23**, **Qt 6.12.0 (`msvc2022_64`)**, **Windows SDK `10.0.28000.0`**, and **MSVC x64 (`14.52.37025` / `v145`)**, standardizes exclusive native MSVC support while discontinuing MinGW, and enhances standalone dependency and runtime deployment:

- **Migration to Qt 6.12.0, Windows SDK 10.0.28000.0, and MSVC x64 (`14.52.37025` / `v145`):** Full build-system upgrade to **C++23**, **Qt 6.12.0 (`msvc2022_64`)**, **Visual Studio 18** (Community / Build Tools, MSVC toolset `14.52.37025`), **CMake `3.28...4.5`**, and **Ninja Multi-Config (`1.13.2`)** across `CMakeLists.txt`, `mocks/CMakeLists.txt`, `CMakePresets.json`, `mocks/CMakePresets.json`, and `.vscode/` configurations.
- **Exclusive MSVC x64 Standardization (MinGW Discontinued):** Definitive removal of MinGW presets, kits, installer (`Linceu_Lighthouse_mingw.iss`), and workflows, unifying application build, CLI (`linceu-lighthouse-cli.exe`), auxiliary utilities, and distribution on native MSVC x64.
- **Complete Minimal Standalone Deployment (Qt 6.12.0 + MSVC `v145` Runtime):** Enhanced `Linceu_Lighthouse_deploy` target and `cmake/gerar_distribuicoes_limpas.ps1` script with strict validation of the exact 12 required Qt `6.12.0` DLLs, `opengl32sw.dll`, essential plugins (`platforms/qwindows`, `styles/qmodernwindowsstyle`, `sqldrivers/qsqlite`, `imageformats`), `qtbase_*.qm` and app `.qm` translations, strictly required runtime assets/icons (without unused QML Controls, PDF, SVG, Lottie, VirtualKeyboard, or debug plugins), and the 6 required MSVC `v145` runtime DLLs (including `msvcp140_atomic_wait.dll`, required by C++23 `std::jthread`/`std::stop_token`).
- **Strict C++23 MSVC Compatibility (`ObserverRegistry.h`):** Explicit inclusion of `source/services/ob_01_Observador.h` in `source/services/GerenciamentoObservador/ObserverRegistry.h`, ensuring complete resolution of `std::unique_ptr<Observador>` under strict MSVC conformance checks.
- **Auxiliary Utilities Migration (`mocks/`):** Upgrade of `find_VersionEditor` and `compile_translations` to Qt 6.12.0 + MSVC x64 (`build/build_mocks` and clean distribution in `mocks`), preserving automated version synchronization and `.ts`/`.qm` translation workflows.
- **Updated Packaging & Windows Manifest:** Updated `repo/AppxManifest.xml` (`MaxVersionTested="10.0.28000.0"`), `repo/Linceu_Lighthouse.iss`, and `repo/Linceu_Lighthouse_msvc.iss` for full alignment with Windows 10/11, Qt 6.12.0, and the MSVC `v145` runtime.

---

## 3. System Requirements

- **Operating System:** Windows 11, Windows 10, Windows Server 2022 / 2019 (64-bit x64).
- **Processor:** x86-64 architecture (Intel Core i3/i5/i7/i9 or AMD Ryzen).
- **Memory (RAM):** 256 MB minimum (typical continuous memory usage < 120 MB).
- **Storage:** ~100 MB free disk space for installation, Qt 6.12.0 / MSVC dependencies, and local SQLite database.

---

## 4. Upgrade Instructions

### Upgrading from Previous Releases
If upgrading from an earlier version, simply execute the installer `Linceu_Lighthouse-v2026.11.22.0-x64-Setup.exe`. All existing SQLite event databases, baseline snapshots, and user preferences stored in `%LOCALAPPDATA%\LinceuLighthouse` are automatically preserved.

</details>
