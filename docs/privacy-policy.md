# Política de Privacidade / Privacy Policy — Linceu Lighthouse

> **Versão / Version:** `2026.12.1.0`  
> **Última atualização / Last updated:** December 1, 2026  
> **URL canônica / Canonical URL:** [`docs/privacy-policy.md`](https://github.com/fernandoncidade/Linceu_Lighthouse_cpp/blob/main/docs/privacy-policy.md)

---

## 🇧🇷 Português (Brasil)

Esta Política de Privacidade descreve como o aplicativo desktop **Linceu Lighthouse** ("Software"), mantido por Fernando Nillsson Cidade, trata dados locais em seu computador Windows e esclarece os limites entre o processamento local offline, eventuais diagnósticos da plataforma Microsoft Store e responsabilidades em ambientes corporativos.

### 1. Arquitetura Local-First e Zero Telemetria Aplicativa

O Linceu Lighthouse foi projetado segundo o princípio de **Privacidade Local (*Local-First*)** e **Zero Telemetria Aplicativa**:

- Todo o monitoramento de eventos do sistema de arquivos, cálculo de hashes SHA-256, entropia, histórico em SQLite, relatórios, gráficos e cópias em quarentena lógica ocorre **exclusivamente no dispositivo local** do usuário.
- O código executável do Linceu Lighthouse **não realiza conexões de rede de saída**, não envia telemetria própria, não usa SDKs de rastreamento ou publicidade de terceiros e não transmite nomes de arquivos, caminhos ou conteúdo de arquivos ao desenvolvedor ou a terceiros.

### 2. Dados Processados e Armazenados Localmente

Durante a operação autorizada pelo usuário, o Software pode armazenar localmente (em `%LOCALAPPDATA%\LinceuLighthouse` ou diretório configurado pelo usuário):

1. **Dados de Monitoramento e Auditoria:** caminhos de arquivos e diretórios monitorados (que podem conter nomes de usuário do sistema operacional), metadados de eventos (`create`, `modify`, `delete`, `rename`), timestamps, tamanho e hashes criptográficos (SHA-256).
2. **Snapshots em Quarentena Lógica (`security_quarantine_blobs`):** quando o mecanismo de proteção lógica registra cópias de arquivos sinalizados no banco SQLite local, novos registros de blob são protegidos em repouso por usuário/máquina por meio da **Windows DPAPI** (`CryptProtectData` com entropia específica da aplicação). Registros legados gravados antes da introdução da DPAPI permanecem legíveis de forma compatível até remoção ou limpeza pelo usuário.
3. **Preferências e Consentimento Legal Local:** arquivos de configuração locais (como preferência de idioma em `language_config.json` e registro local de aceite dos termos em `legal_consent.json`) e logs técnicos locais para diagnóstico pessoal.

### 3. Distribuição via Microsoft Store e Dados da Plataforma (ADA § 9.b)

Embora o Software em si não possua telemetria nem envie relatórios de falha pela rede:

- Caso o usuário instale ou execute o pacote oficial distribuído pela **Microsoft Store** (`https://apps.microsoft.com/detail/9NN8Z5Z700TM`), o sistema operacional Windows e a plataforma Microsoft Store podem coletar e disponibilizar ao publicador dados agregados e anonimizados de **App Analytics** e **Error Reporting Data** (como contagens de instalação, região e dumps/estatísticas agregadas de falha do Windows Error Reporting), conforme as configurações de privacidade e diagnóstico definidas pelo próprio usuário no Windows e sua Conta Microsoft (*Microsoft Application Developer Agreement*, Seção 9.b).
- Compilações independentes geradas a partir do código-fonte aberto (GNU AGPLv3) fora da Microsoft Store não utilizam esse canal da loja.

### 4. Ambientes Corporativos e Delimitação do Controlador de Dados

Quando o Linceu Lighthouse é instalado, configurado ou operado por **empresas, empregadores ou administradores de TI** em estações de trabalho gerenciadas:

- **Controlador de Dados (LGPD Art. 5º, VI / GDPR Art. 4(7)):** a respectiva organização empregadora ou administradora do dispositivo é a única **Controladora** responsável pela definição de finalidade, base legal, transparência prévia perante colaboradores/titulares, retenção e descarte dos logs locais e relatórios exportados.
- O desenvolvedor do Linceu Lighthouse atua exclusivamente como autor/fornecedor do software local offline e **não atua como Controlador nem como Operador** sobre bancos SQLite, logs ou relatórios exportados pelo usuário ou por organizações terceiras.

### 5. Segurança, Compartilhamento e Exportações

- O Software não compartilha nem transfere dados para servidores externos. Qualquer compartilhamento ocorre apenas quando o próprio usuário decide **exportar manualmente** relatórios, pacotes ou logs (CSV, JSON, HTML, PDF, TXT) e transferi-los por conta própria.
- Recomenda-se proteger a conta de usuário do Windows, ativar criptografia de disco (como BitLocker) e revisar permissões de diretório ao lidar com bancos de dados ou exportações contendo caminhos sensíveis.

### 6. Controle e Direitos do Titular (LGPD Art. 18 / GDPR Arts. 15–22)

Como todos os registros operacionais permanecem exclusivamente sob seu controle local (ou sob governança do administrador em dispositivos corporativos), você pode a qualquer momento:

- Escolher quais pastas monitorar ou interromper o monitoramento;
- Consultar, filtrar, exportar ou limpar o histórico e a quarentena lógica diretamente pela interface gráfica ou CLI;
- Excluir manualmente a pasta de dados locais em `%LOCALAPPDATA%\LinceuLighthouse` e desinstalar o aplicativo;
- Em ambiente corporativo, exercer seus direitos diretamente perante o Controlador da sua organização;
- Para dúvidas sobre privacidade no pacote oficial ou no projeto aberto, contatar o desenvolvedor abaixo.

### 7. Privacidade de Crianças e Adolescentes

O Linceu Lighthouse é uma ferramenta técnica de auditoria e segurança de arquivos e não é direcionado a crianças menores de 13 anos (ou idade mínima aplicável pela legislação local), não coletando intencionalmente dados pessoais de menores.

### 8. Atualizações e Contato

Alterações relevantes desta Política serão refletidas na data e versão indicadas no topo deste documento e, quando aplicável, reapresentadas no fluxo de consentimento do Software.

- **Desenvolvedor / Mantenedor:** Fernando Nillsson Cidade
- **E-mail:** `linceu_lighthouse@outlook.com`
- **Repositório:** [fernandoncidade/Linceu_Lighthouse_cpp](https://github.com/fernandoncidade/Linceu_Lighthouse_cpp)

---

## 🇺🇸 English (United States)

This Privacy Policy explains how the **Linceu Lighthouse** desktop application ("Software"), maintained by Fernando Nillsson Cidade, processes data locally on your Windows computer and clarifies the boundary between offline local processing, optional Microsoft Store platform diagnostics, and organizational responsibilities.

### 1. Local-First Principle & Zero Application Telemetry

Linceu Lighthouse is built around **Local Privacy (Local-First)** and **Zero Application Telemetry**:

- All file system event monitoring, SHA-256 hashing, entropy analysis, local SQLite history, charts, report generation, and logical-quarantine snapshots run **exclusively on your local device**.
- The Linceu Lighthouse application binary **does not initiate outbound network connections**, does not include proprietary telemetry or third-party advertising/tracking SDKs, and does not transmit file names, directory paths, or file contents to the developer or any third party.

### 2. Data Processed and Stored Locally

During user-authorized operation, the Software may store the following data locally (under `%LOCALAPPDATA%\LinceuLighthouse` or a user-selected directory):

1. **Monitoring and Audit Data:** monitored file/folder paths (which may include operating system usernames), event metadata (`create`, `modify`, `delete`, `rename`), timestamps, file sizes, and cryptographic hashes (SHA-256).
2. **Logical-Quarantine Snapshots (`security_quarantine_blobs`):** when the logical protection workflow captures copies of flagged files in the local SQLite vault, newly written blob payloads are encrypted at rest on a per-user/per-machine basis using **Windows DPAPI** (`CryptProtectData` with application-specific entropy). Legacy blobs captured before DPAPI integration remain readable for backward compatibility until deleted or cleared by the user.
3. **Local Preferences & Legal Consent State:** local configuration and diagnostics files (such as language settings in `language_config.json`, local consent acknowledgment in `legal_consent.json`, and local troubleshooting logs).

### 3. Microsoft Store Distribution & Platform Telemetry (ADA § 9.b)

While the Software itself implements zero telemetry and sends no network crash reports:

- If you install or run the official build distributed via **Microsoft Store** (`https://apps.microsoft.com/detail/9NN8Z5Z700TM`), Windows and the Microsoft Store platform may collect and provide aggregated, anonymized **App Analytics** and **Error Reporting Data** (such as install counts and Windows Error Reporting crash aggregates) to the publisher, strictly governed by your Windows privacy/diagnostics settings and Microsoft Account preferences (*Microsoft Application Developer Agreement*, Section 9.b).
- Independent builds compiled from the open-source repository (GNU AGPLv3) outside the Microsoft Store do not participate in Store platform analytics.

### 4. Corporate Environments & Data Controller Delineation

When Linceu Lighthouse is deployed, configured, or operated by **employers, enterprises, or IT administrators** on managed workstations:

- **Data Controller (LGPD Art. 5 VI / GDPR Art. 4(7)):** the employing organization or device administrator is the sole **Data Controller** responsible for legal basis, employee/user notice, retention limits, and secure disposal of local SQLite databases and exported reports.
- The developer acts solely as author/provider of the offline desktop software and is **neither a Data Controller nor a Data Processor** for monitoring databases, quarantine blobs, or exported reports held on user or enterprise systems.

### 5. Security, Sharing & User-Initiated Exports

- The Software never transmits data externally. Data leaves your machine only when you explicitly **export** reports, charts, or logs (CSV, JSON, HTML, PDF, TXT) and share those files yourself.
- Users are advised to safeguard Windows account credentials, enable full-disk encryption (e.g., BitLocker), and restrict filesystem permissions for stored SQLite vaults and exports.

### 6. User Rights & Full Local Control (LGPD Art. 18 / GDPR Arts. 15–22)

Because operational data remains locally on your machine (or under your organization's IT governance on managed devices), you can at any time:

- Choose which directories to monitor, or start/stop monitoring;
- Inspect, filter, export, or purge local history and logical quarantine entries via the GUI or CLI;
- Delete `%LOCALAPPDATA%\LinceuLighthouse` manually and uninstall the Software;
- In managed corporate deployments, exercise your statutory data-subject rights directly with your organization's Data Controller;
- Contact the developer below for questions regarding the official package or open-source project.

### 7. Children's Privacy

Linceu Lighthouse is a technical file auditing and security utility not directed at children under 13 (or the equivalent minimum age under applicable law), and we do not knowingly collect personal information from minors.

### 8. Policy Updates & Contact

Material updates to this Privacy Policy will be reflected by the version and date at the top of this page and, where applicable, surfaced inside the Software's consent dialog.

- **Developer / Maintainer:** Fernando Nillsson Cidade
- **Email:** `linceu_lighthouse@outlook.com`
- **Repository:** [fernandoncidade/Linceu_Lighthouse_cpp](https://github.com/fernandoncidade/Linceu_Lighthouse_cpp)
