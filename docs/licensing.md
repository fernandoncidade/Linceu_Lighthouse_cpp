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

**Versão:** `2026.11.22.0`  
**Data:** `22 de novembro de 2026`  
**Licença do Código-Fonte:** GNU Affero General Public License v3 (AGPLv3)  
**Autor e Detentor dos Direitos Autorais:** Fernando Nillsson Cidade  
**Edição Comercial Oficial:** [Instalar via Microsoft Store](https://apps.microsoft.com/detail/9NN8Z5Z700TM)  

---

## 1. Visão Geral do Modelo de Duplo Licenciamento

O **Linceu Lighthouse** adota um modelo aberto transparente de **Duplo Licenciamento (Dual-Licensing)** que concilia a liberdade e reciprocidade do ecossistema de software livre com a distribuição comercial na Microsoft Store:

| Componente | Licença | Usos Permitidos |
|---|---|---|
| **Código-Fonte (Repositório Completo)** | [GNU AGPLv3](../LICENSE) | Código Aberto Copyleft: Estudo, modificação, compilação e redistribuição gratuita sob a mesma licença GNU AGPLv3, com preservação de créditos de autoria. |
| **Documentação em `source/assets/`** | Autoria do Projeto (Uso Livre para Desenvolvedores) | Criada para a Microsoft Store; desenvolvedores possuem liberdade total para alterar, excluir, adicionar e adaptar em seus próprios forks e plataformas. |
| **Binários Compilados por Terceiros (via Código)** | GNU AGPLv3 | Livres para compilar, executar e redistribuir sob os termos da GNU AGPLv3, disponibilizando o código-fonte correspondente e mantendo os devidos créditos de autoria. |
| **Binário Oficial Compilado na Microsoft Store** | Licença Comercial do Autor (EULA) | Pacote comercial assinado digitalmente pelo autor. Concede isenção de obrigações copyleft para uso interno empresarial; vedada a revenda ou redistribuição comercial por terceiros. |
| **Bibliotecas de Terceiros (Qt 6, SQLite)** | LGPL v3 / Domínio Público | Cumprem integralmente os requisitos de atribuição de código aberto upstream. |

---

## 2. Direitos de Código Aberto (GNU AGPLv3)

Todo o código-fonte do Linceu Lighthouse — abrangendo o motor de observação em C++23 (`ReadDirectoryChangesW`), o subsistema de metadados, o banco de dados assíncrono em SQLite (`DatabaseWriter`), o motor gráfico de 17 visualizações em `source/data/Charts/`, as rotinas de segurança criptográfica (CNG SHA-256), os recursos de internacionalização em 6 idiomas e os scripts do CMake — está integralmente licenciado sob a **GNU Affero General Public License versão 3 (AGPLv3)**:

> **Declaração do Titular dos Direitos:**  
> Eu, **Fernando Nillsson Cidade**, na qualidade de único criador e detentor dos direitos autorais do projeto **Linceu Lighthouse**, autorizo expressamente qualquer pessoa ou organização a usar, estudar, auditar, copiar, modificar, compilar e redistribuir o código-fonte deste repositório, estritamente sob as condições da **GNU AGPLv3** ([LICENSE](../LICENSE)).  
> Qualquer versão modificada ou trabalho derivado deve obrigatoriamente manter os créditos da autoria original e disponibilizar o código-fonte correspondente sob os mesmos termos da licença GNU AGPLv3.

---

## 3. Documentação em `source/assets/` e Liberdade Total para Desenvolvedores

A documentação institucional e regulatória mantida no diretório `source/assets/` (abrangendo os módulos `ABOUT`, `CLC`, `COPYRIGHT`, `EULA`, `LICENSES`, `NOTICES`, `PRIVACY_POLICY` e `RELEASE`) possui status e finalidade específicos:

1. **Finalidade Original:** Estes documentos foram elaborados por Fernando Nillsson Cidade exclusivamente para viabilizar a publicação, conformidade regulatória e comercialização da aplicação oficial na **Microsoft Store** (cumprindo exigências contratuais de EULA, acessibilidade, privacidade e conformidade com diretrizes de marketplace corporativo).
2. **Autorização Expressa para Desenvolvedores:** O autor **autoriza expressamente e concede total liberdade** para que desenvolvedores, contribuidores e forks realizem quaisquer alterações, exclusões, adições ou modificações gerais nessa documentação e no código associado.
3. **Condição de Responsabilidade:** Os desenvolvedores são livres para adaptar ou remover esses textos em seus próprios forks e distribuições, desde que respeitem as diretrizes, normas e a legislação vigente de seus respectivos países e das plataformas em que decidirem publicar suas próprias compilações.

---

## 4. Diferenciação dos Binários Oficiais Compilados pelo Autor

Há uma distinção jurídica e operacional fundamental entre o **código-fonte comunitário** e o **binário comercial oficial compilado pelo autor**:

- **Liberdade Absoluta no Código-Fonte:** O código-fonte integral está aberto e disponível publicamente neste repositório. Qualquer pessoa é livre para inspecionar, auditar, compilar, modificar e criar executáveis próprios a partir do código sob os termos da GNU AGPLv3.
- **Edição Comercial Oficial (Microsoft Store):** O binário compilado, empacotado, assinado digitalmente e disponibilizado oficialmente pelo autor (**Fernando Nillsson Cidade**) na Microsoft Store:
  - Isenta o adquirente das obrigações recíprocas de disponibilização de código-fonte previstas na Seção 13 da GNU AGPLv3 para suas operações e modificações de uso interno corporativo;
  - **NÃO possui autorização** para ser comercializado, revendido ou redistribuído comercialmente por terceiros como se fosse produto deles;
  - **NÃO possui autorização** para ser submetido a engenharia reversa do pacote oficial assinado (prática inócua, visto que o código-fonte original completo já é disponibilizado publicamente pelo próprio autor neste repositório).
- **Compilação Própria Permitida:** Caso terceiros desejem distribuir uma solução baseada neste projeto, devem compilar seus próprios binários a partir do código-fonte aberto, gerando seus próprios pacotes e assumindo a responsabilidade legal por suas distribuições sob os termos da GNU AGPLv3, sem utilizar as chaves de assinatura oficial, marca ou pacotes prontos do autor.

---

## 5. Licenças de Terceiros e Higiene de Propriedade Intelectual

1. **Framework Qt (Qt 6.12.0):** Licenciado sob a **GNU LGPL v3**. O Linceu Lighthouse vincula dinamicamente as DLLs do Qt (`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, `Qt6Sql.dll`, `Qt6Xml.dll`, `Qt6Concurrent.dll`, `Qt6OpenGL.dll`, `Qt6OpenGLWidgets.dll`, `Qt6Quick.dll`, `Qt6Qml.dll`), permitindo substituição das bibliotecas conforme o item 4(d) da LGPL v3. Os avisos de terceiros encontram-se em `source/assets/LICENSES/` e `source/assets/NOTICES/`.
2. **SQLite3:** Dedicado formalmente ao **Domínio Público**.
3. **APIs Nativas do Windows:** Bibliotecas nativas do sistema operacional Windows (`kernel32`, `crypt32`, `wintrust`, `version`, `user32`, `shell32`).

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the licensing document in English</summary><br>

# Linceu Lighthouse — Licensing, Open Source Terms & Commercial Clarification

**Version:** `2026.11.22.0`  
**Date:** `November 22, 2026`  
**Source Code License:** GNU Affero General Public License v3 (AGPLv3)  
**Author & Copyright Owner:** Fernando Nillsson Cidade  
**Official Commercial Release:** [Install via Microsoft Store](https://apps.microsoft.com/detail/9NN8Z5Z700TM)  

---

## 1. Overview of the Dual-Licensing Model

**Linceu Lighthouse** adopts a transparent **Dual-Licensing Model** that balances open-source community freedom and reciprocity with commercial distribution on the Microsoft Store:

| Component | License | Permitted Uses |
|---|---|---|
| **Source Code (Full Repository)** | [GNU AGPLv3](../LICENSE) | Open Source Copyleft: Free to study, audit, modify, build, and redistribute under the exact same GNU AGPLv3 license with full author attribution. |
| **Documentation in `source/assets/`** | Project Authorship (Free Adaptation) | Created for Microsoft Store; developers have complete freedom to modify, delete, add, and adapt for their own forks and platforms. |
| **Self-compiled Binaries (from Source)** | GNU AGPLv3 | Free to compile, run, package, and redistribute under GNU AGPLv3 terms, providing corresponding source code and retaining original authorship credits. |
| **Official Compiled Binary (Microsoft Store)** | Author's Commercial License (EULA) | Author's digitally signed commercial release. Grants exemption from copyleft obligations for internal enterprise use; third-party commercial resale or redistribution is prohibited. |
| **Third-Party Libraries (Qt 6, SQLite)** | LGPL v3 / Public Domain | Complies with all upstream open source attribution requirements. |

---

## 2. Source Code Open Source Rights (GNU AGPLv3)

The complete source code of Linceu Lighthouse — including the C++23 observation core (`ReadDirectoryChangesW`), metadata extraction engine, asynchronous SQLite batch persistence (`DatabaseWriter`), the 17-chart visualization suite under `source/data/Charts/`, cryptographic security algorithms (CNG SHA-256), multi-language catalogs across 6 languages, and CMake presets — is fully licensed under the **GNU Affero General Public License version 3 (AGPLv3)**:

> **Author's Express Declaration:**  
> I, **Fernando Nillsson Cidade**, as the sole creator and copyright owner of the **Linceu Lighthouse** project, expressly authorize any person or organization to use, study, audit, copy, modify, compile, and redistribute the source code in this repository strictly under the terms of the **GNU AGPLv3** ([LICENSE](../LICENSE)).  
> Any modified version or derivative work must retain original authorship attribution and make its corresponding source code available under the exact same terms of the GNU AGPLv3 license.

---

## 3. Documentation in `source/assets/` and Total Developer Freedom

The institutional and regulatory documentation maintained under the `source/assets/` directory (encompassing `ABOUT`, `CLC`, `COPYRIGHT`, `EULA`, `LICENSES`, `NOTICES`, `PRIVACY_POLICY`, and `RELEASE`) carries a specific context:

1. **Original Purpose:** These documents were authored by Fernando Nillsson Cidade exclusively to enable the official certification, compliance, and commercial publishing of the application on the **Microsoft Store** (satisfying mandatory EULA, accessibility, and privacy requirements for enterprise app marketplaces).
2. **Express Developer Authorization:** The author **expressly authorizes and grants full freedom** to developers, contributors, and forks to make any changes, deletions, additions, or general modifications to this documentation and associated code.
3. **Compliance Requirement:** Developers are completely free to adapt or remove these assets in their own forks and custom builds, provided they respect the guidelines, standards, and legislation applicable in their respective countries and target distribution platforms.

---

## 4. Clarification on the Author's Official Pre-Compiled Binaries

There is a clear legal and operational distinction between the **open source code** and the **author's official compiled binaries**:

- **Absolute Freedom in Source Code:** The full source code is publicly accessible in this repository under the GNU AGPLv3. Anyone is free to audit, compile, modify, build custom executables, and distribute derived versions under the terms of the GNU AGPLv3.
- **Official Commercial Release (Microsoft Store):** The official binary compiled, packaged, digitally signed, and distributed directly by the author (**Fernando Nillsson Cidade**) on the Microsoft Store:
  - Grants purchasers an exemption from the reciprocal source code disclosure obligations of Section 13 of the GNU AGPLv3 for their internal operational use;
  - **May NOT** be commercially resold, redistributed for profit, or re-hosted by third parties as their own commercial product;
  - **May NOT** be subjected to reverse engineering of the signed store binary (which is entirely pointless anyway, since the author already provides the full, unabridged source code openly in this repository).
- **Custom Builds are Welcome:** Third parties wishing to distribute solutions derived from this project must compile their own binaries from the open source code, publish them under their own responsibility under the terms of the GNU AGPLv3, and provide their own branding and packaging without misusing the author's official signing identity, trademarks, or pre-packaged store releases.

---

## 5. Third-Party Licenses & IP Hygiene

1. **Qt Framework (Qt 6.12.0):**
   - Licensed under the **GNU LGPL v3**.
   - Linceu Lighthouse dynamically links against Qt shared libraries (`.dll`), allowing users to replace Qt libraries with newer or modified builds as required by LGPL v3 section 4(d).
   - Upstream notices and source code references are preserved in `source/assets/LICENSES/` and `source/assets/NOTICES/`.
2. **SQLite3:**
   - Dedicated in the **Public Domain**.
   - Used for local, offline historical persistence and audit storage.
3. **Windows System SDK:**
   - Standard Win32 system APIs (`kernel32`, `crypt32`, `wintrust`, `version`, `user32`, `shell32`) provided natively by Microsoft Windows.

</details>
