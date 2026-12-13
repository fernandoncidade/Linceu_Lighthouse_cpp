# Licenciamento e Esclarecimento Comercial / Licensing & Commercial Model — Linceu Lighthouse

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher o documento de licenciamento em português</summary><br>

# Linceu Lighthouse — Licenciamento, Termos de Código Aberto e Esclarecimento Comercial

**Versão:** `2026.12.1.0`  
**Data:** `1 de dezembro de 2026`  
**Licença do Código-Fonte:** GNU Affero General Public License v3 (AGPLv3)  
**Autor e Detentor dos Direitos Autorais:** Fernando Nillsson Cidade  
**Edição Comercial Oficial:** [Instalar via Microsoft Store](https://apps.microsoft.com/detail/9NN8Z5Z700TM)  

---

## 1. Visão Geral do Modelo de Duplo Licenciamento

O **Linceu Lighthouse** adota um modelo aberto transparente de **Duplo Licenciamento (Dual-Licensing)** que concilia a liberdade e reciprocidade do ecossistema de software livre com a distribuição comercial na Microsoft Store:

| Componente | Licença | Usos Permitidos |
|---|---|---|
| **Código-Fonte (Repositório Completo)** | [GNU AGPLv3](../LICENSE) | Código Aberto Copyleft: Estudo, modificação, compilação e redistribuição gratuita sob a mesma licença GNU AGPLv3, com preservação de créditos de autoria. |
| **Documentação e Ativos em `source/assets/`** | Direitos Autorais do Projeto (com exceção da pasta `LICENSES/`) | Os textos institucionais e regulatórios oficiais (`EULA`, `CLC`, `PRIVACY_POLICY`, `COPYRIGHT`, `ABOUT`, `NOTICES`, `RELEASE`) são reservados prospectivamente no pacote oficial; desenvolvedores em forks devem substituí-los ou adaptá-los para suas próprias marcas e plataformas (LGPLv3 / AGPLv3 § 7(e)). |
| **Binários Compilados por Terceiros (via Código)** | GNU AGPLv3 | Livres para compilar, executar e redistribuir sob os termos da GNU AGPLv3, disponibilizando o código-fonte correspondente e mantendo os devidos créditos de autoria. |
| **Binário Oficial Compilado na Microsoft Store** | Licença Comercial do Autor (EULA) | Pacote comercial assinado digitalmente pelo autor. Concede isenção de obrigações copyleft para uso interno empresarial; vedada a revenda ou redistribuição comercial por terceiros, ressalvada a exceção da GNU LGPL v3 § 4 sobre as DLLs do Qt. |
| **Bibliotecas de Terceiros (Qt 6, SQLite)** | LGPL v3 / Domínio Público | Cumprem integralmente os requisitos de atribuição de código aberto upstream. |

---

## 2. Direitos de Código Aberto (GNU AGPLv3)

Todo o código-fonte do Linceu Lighthouse — abrangendo o motor de observação em C++23 (`ReadDirectoryChangesW`), o subsistema de metadados, o banco de dados assíncrono em SQLite (`DatabaseWriter`), o motor gráfico de 17 visualizações em `source/data/Charts/`, as rotinas de segurança criptográfica (CNG SHA-256), os recursos de internacionalização em 6 idiomas e os scripts do CMake — está integralmente licenciado sob a **GNU Affero General Public License versão 3 (AGPLv3)**:

> **Declaração do Titular dos Direitos:**  
> Eu, **Fernando Nillsson Cidade**, na qualidade de único criador e detentor dos direitos autorais do projeto **Linceu Lighthouse**, autorizo expressamente qualquer pessoa ou organização a usar, estudar, auditar, copiar, modificar, compilar e redistribuir o código-fonte deste repositório, estritamente sob as condições da **GNU AGPLv3** ([LICENSE](../LICENSE)).  
> Qualquer versão modificada ou trabalho derivado deve obrigatoriamente manter os créditos da autoria original e disponibilizar o código-fonte correspondente sob os mesmos termos da licença GNU AGPLv3.

---

## 3. Documentação Institucional em `source/assets/` e Reserva em Forks

Os arquivos de documentação institucional e regulatória em `source/assets/` (`ABOUT`, `CLC`, `COPYRIGHT`, `EULA`, `NOTICES`, `PRIVACY_POLICY` e `RELEASE`, excluídos os textos de licenças de código aberto em `source/assets/LICENSES/`) possuem regime específico:

1. **Finalidade Oficial:** Esses documentos integram o pacote oficial distribuído por Fernando Nillsson Cidade na **Microsoft Store** (junto à [Política de Privacidade canônica](privacy-policy.md)), atendendo às políticas do marketplace e ao EULA comercial.
2. **Reserva de Identidade e Ativos Oficiais (AGPLv3 § 7(e)):** O código-fonte permanece integralmente livre sob GNU AGPLv3, porém forks e distribuições independentes de terceiros **devem substituir ou remover** os textos institucionais oficiais, sinais distintivos em uso ("Linceu Lighthouse") e identidades de pacote oficiais (conforme `source/assets/COPYRIGHT/`), assumindo sua própria identidade e documentação legal.
3. **Execução sem Ativos Institucionais:** Caso um fork remova os documentos em `source/assets/`, a própria interface gráfica exibe avisos neutros de substituição em 6 idiomas, mantendo a compilação e o funcionamento operacional íntegros.

---

## 4. Diferenciação dos Binários Oficiais Compilados pelo Autor

Há uma distinção jurídica e operacional fundamental entre o **código-fonte comunitário** e o **binário comercial oficial compilado pelo autor**:

- **Liberdade Absoluta no Código-Fonte:** O código-fonte integral está aberto e disponível publicamente neste repositório. Qualquer pessoa é livre para inspecionar, auditar, compilar, modificar e criar executáveis próprios a partir do código sob os termos da GNU AGPLv3.
- **Edição Comercial Oficial (Microsoft Store):** O binário compilado, empacotado, assinado digitalmente e disponibilizado oficialmente pelo autor (**Fernando Nillsson Cidade**) na Microsoft Store:
  - Isenta o adquirente das obrigações recíprocas de disponibilização de código-fonte previstas na Seção 13 da GNU AGPLv3 para suas operações e modificações de uso interno corporativo;
  - **NÃO possui autorização** para ser comercializado, revendido ou redistribuído comercialmente por terceiros como se fosse produto deles;
  - **Proibição de Redistribuição Comercial e Ressalva da GNU LGPL v3 § 4:** É vedada a redistribuição comercial não autorizada do pacote oficial assinado, bem como a engenharia reversa com finalidade de contornar termos comerciais ou violar assinaturas digitais, **exceto na estrita medida permitida pela Seção 4 da GNU LGPL v3** (modificação e depuração exclusiva para substituição ou vinculação com bibliotecas compartilhadas Qt compatíveis, por meio de desempacotamento MSIX em pasta local ou compilação a partir do código aberto).
  - **Compilação Própria Permitida:** Caso terceiros desejem distribuir uma solução baseada neste projeto, devem compilar seus próprios binários a partir do código-fonte aberto, gerando seus próprios pacotes e assumindo a responsabilidade legal por suas distribuições sob os termos da GNU AGPLv3, sem utilizar as chaves de assinatura oficial, marca ou pacotes prontos do autor.

Consulte também a [Política de Privacidade](privacy-policy.md) para detalhes sobre processamento local, Windows DPAPI na quarentena lógica e diagnósticos opcionais da Microsoft Store.

---

## 5. Licenças de Terceiros e Higiene de Propriedade Intelectual

1. **Framework Qt (Qt 6.12.0):** Licenciado sob a **GNU LGPL v3**. O Linceu Lighthouse vincula dinamicamente as DLLs do Qt (`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, `Qt6Sql.dll`, `Qt6Xml.dll`, `Qt6Concurrent.dll`, `Qt6OpenGL.dll`, `Qt6OpenGLWidgets.dll`, `Qt6Quick.dll`, `Qt6Qml.dll`), permitindo substituição das bibliotecas conforme a **Seção 4 (Combined Works)** da LGPL v3 (inclusive mediante desempacotamento local do MSIX ou recompilação pelo código aberto). Os avisos de terceiros encontram-se em `source/assets/LICENSES/` e `source/assets/NOTICES/`.
2. **SQLite3:** Dedicado formalmente ao **Domínio Público**.
3. **APIs Nativas do Windows:** Bibliotecas nativas do sistema operacional Windows (`kernel32`, `crypt32`, `wintrust`, `version`, `user32`, `shell32`).

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the licensing document in English</summary><br>

# Linceu Lighthouse — Licensing, Open Source Terms & Commercial Clarification

**Version:** `2026.12.1.0`  
**Date:** `December 1, 2026`  
**Source Code License:** GNU Affero General Public License v3 (AGPLv3)  
**Author & Copyright Owner:** Fernando Nillsson Cidade  
**Official Commercial Release:** [Install via Microsoft Store](https://apps.microsoft.com/detail/9NN8Z5Z700TM)  

---

## 1. Overview of the Dual-Licensing Model

**Linceu Lighthouse** adopts a transparent **Dual-Licensing Model** that balances open-source community freedom and reciprocity with commercial distribution on the Microsoft Store:

| Component | License | Permitted Uses |
|---|---|---|
| **Source Code (Full Repository)** | [GNU AGPLv3](../LICENSE) | Open Source Copyleft: Free to study, audit, modify, build, and redistribute under the exact same GNU AGPLv3 license with full author attribution. |
| **Documentation & Assets in `source/assets/`** | Project Copyright (excluding `LICENSES/`) | Official institutional and regulatory texts (`EULA`, `CLC`, `PRIVACY_POLICY`, `COPYRIGHT`, `ABOUT`, `NOTICES`, `RELEASE`) are reserved prospectively in the official package; third-party forks must replace or adapt them for their own branding and platforms (LGPLv3 / AGPLv3 § 7(e)). |
| **Self-compiled Binaries (from Source)** | GNU AGPLv3 | Free to compile, run, package, and redistribute under GNU AGPLv3 terms, providing corresponding source code and retaining original authorship credits. |
| **Official Compiled Binary (Microsoft Store)** | Author's Commercial License (EULA) | Author's digitally signed commercial release. Grants exemption from copyleft obligations for internal enterprise use; third-party commercial resale is prohibited, subject to the GNU LGPL v3 § 4 library-replacement exception for Qt DLLs. |
| **Third-Party Libraries (Qt 6, SQLite)** | LGPL v3 / Public Domain | Complies with all upstream open source attribution requirements. |

---

## 2. Source Code Open Source Rights (GNU AGPLv3)

The complete source code of Linceu Lighthouse — including the C++23 observation core (`ReadDirectoryChangesW`), metadata extraction engine, asynchronous SQLite batch persistence (`DatabaseWriter`), the 17-chart visualization suite under `source/data/Charts/`, cryptographic security algorithms (CNG SHA-256), multi-language catalogs across 6 languages, and CMake presets — is fully licensed under the **GNU Affero General Public License version 3 (AGPLv3)**:

> **Author's Express Declaration:**  
> I, **Fernando Nillsson Cidade**, as the sole creator and copyright owner of the **Linceu Lighthouse** project, expressly authorize any person or organization to use, study, audit, copy, modify, compile, and redistribute the source code in this repository strictly under the terms of the **GNU AGPLv3** ([LICENSE](../LICENSE)).  
> Any modified version or derivative work must retain original authorship attribution and make its corresponding source code available under the exact same terms of the GNU AGPLv3 license.

---

## 3. Institutional Documentation in `source/assets/` & Fork Requirements

Institutional and regulatory texts stored under `source/assets/` (`ABOUT`, `CLC`, `COPYRIGHT`, `EULA`, `NOTICES`, `PRIVACY_POLICY`, and `RELEASE`, excluding open-source third-party license texts under `source/assets/LICENSES/`) carry specific status:

1. **Official Package Purpose:** These texts support the official release distributed by Fernando Nillsson Cidade on the **Microsoft Store** (alongside the [canonical Privacy Policy](privacy-policy.md)), fulfilling commercial EULA and marketplace requirements.
2. **Fork Separation & Distinct Sign Protection (AGPLv3 § 7(e)):** While all source code remains freely licensed under GNU AGPLv3, third-party forks or redistributions **must replace or remove** official institutional texts, distinctive signs in use ("Linceu Lighthouse"), and Store package identities (per `source/assets/COPYRIGHT/`), providing their own branding and legal notices.
3. **Graceful Fork Behavior:** If a fork removes the reserved institutional files under `source/assets/`, the GUI automatically renders neutral fork placeholders in all 6 languages so builds and dialogs continue working cleanly.

---

## 4. Clarification on the Author's Official Pre-Compiled Binaries

There is a clear legal and operational distinction between the **open source code** and the **author's official compiled binaries**:

- **Absolute Freedom in Source Code:** The full source code is publicly accessible in this repository under the GNU AGPLv3. Anyone is free to audit, compile, modify, build custom executables, and distribute derived versions under the terms of the GNU AGPLv3.
- **Official Commercial Release (Microsoft Store):** The official binary compiled, packaged, digitally signed, and distributed directly by the author (**Fernando Nillsson Cidade**) on the Microsoft Store:
  - Grants purchasers an exemption from the reciprocal source code disclosure obligations of Section 13 of the GNU AGPLv3 for their internal operational use;
  - **May NOT** be commercially resold, redistributed for profit, or re-hosted by third parties as their own commercial product;
  - **Commercial Restrictions & GNU LGPL v3 § 4 Exception:** Unauthorized commercial resale or tampering with official signed packages is prohibited, **except strictly to the extent permitted under GNU LGPL v3 Section 4** (allowing end users to unpack the MSIX archive to a local writable directory or rebuild from open source solely to modify, debug, or replace the dynamically linked Qt 6.12.x shared libraries with compatible versions).
- **Custom Builds are Welcome:** Third parties wishing to distribute solutions derived from this project must compile their own binaries from the open source code, publish them under their own responsibility under the terms of the GNU AGPLv3, and provide their own branding and packaging without misusing the author's official signing identity, trademarks, or pre-packaged store releases.

See also the [Privacy Policy](privacy-policy.md) for local processing details, Windows DPAPI rest protection on newly captured logical-quarantine blobs, and optional Microsoft Store platform diagnostics.

---

## 5. Third-Party Licenses & IP Hygiene

1. **Qt Framework (Qt 6.12.0):**
   - Licensed under the **GNU LGPL v3**.
   - Linceu Lighthouse dynamically links against Qt shared libraries (`.dll`), allowing end users to replace Qt libraries with compatible builds under **LGPL v3 Section 4 (Combined Works)** (including unpacking the MSIX archive to a writable directory or rebuilding from open source).
   - Upstream notices and source code references are preserved in `source/assets/LICENSES/` and `source/assets/NOTICES/`.
2. **SQLite3:**
   - Dedicated in the **Public Domain**.
   - Used for local, offline historical persistence and audit storage.
3. **Windows System SDK:**
   - Standard Win32 system APIs (`kernel32`, `crypt32`, `wintrust`, `version`, `user32`, `shell32`) provided natively by Microsoft Windows.

</details>
