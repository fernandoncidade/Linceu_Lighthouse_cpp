# Mapeamento de Conformidade / Compliance Mapping — Linceu Lighthouse

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher o guia de conformidade em português</summary><br>

# Linceu Lighthouse — Mapeamento de Conformidade Regulatória

**Versão:** `2026.12.1.0`  
**Data:** `1 de dezembro de 2026`  
**Frameworks:** ISO/IEC 27001:2022 | NIST SP 800-53 | CIS Controls v8 | LGPD / GDPR | SOX  

---

## 1. Visão Geral de Conformidade

Normas internacionais de governança da informação, legislações de proteção de dados e frameworks de cibersegurança incentivam o **Monitoramento Contínuo de Integridade de Arquivos (FIM - File Integrity Monitoring)**, a manutenção de trilhas estruturadas de auditoria e o rastreamento de alterações, exclusões ou movimentações incomuns de dados sensíveis.

O **Linceu Lighthouse** atua como **ferramenta auxiliar de apoio operacional e auditoria técnica** sob arquitetura **100% Local-First**, garantindo que os registros locais e relatórios exportados permaneçam sob controle do operador na estação de trabalho.

---

## 2. Mapeamento dos Principais Frameworks

### 2.1. ISO/IEC 27001:2022
- **Controle A.8.15 — Registro de Logs (Logging):**
  - Exige a criação e proteção de registros de eventos de usuários, exceções e eventos de segurança.
  - *Atendimento pelo Linceu Lighthouse:* Registra o ciclo de vida integral dos arquivos (criação, modificação, renomeação, movimentação e exclusão) com histórico cronológico indelével e mais de 30 categorias de metadados antes e depois de cada ação.
- **Controle A.8.16 — Atividades de Monitoramento:**
  - Determina o monitoramento de redes, sistemas e aplicações contra comportamentos anômalos.
  - *Atendimento pelo Linceu Lighthouse:* 17 gráficos estatísticos nativos (como Mapas de Calor, Horários de Pico e Fluxos Sankey) permitem diagnosticar desvios de volume e acessos anormais fora do horário comercial.
- **Controle A.8.28 — Proteção de Código-Fonte:**
  - Exige a rastreabilidade estrita de diretórios de código e binários em ambientes de desenvolvimento e produção.

### 2.2. NIST SP 800-53 (Revisão 5)
- **SI-7 — Integridade de Software, Firmware e Informação (Software Integrity):**
  - "A organização emprega ferramentas de monitoramento de integridade para detectar alterações não autorizadas em arquivos críticos de sistema e dados organizacionais."
  - *Atendimento pelo Linceu Lighthouse:* O motor de linha de base criptográfica calcula assinaturas CNG SHA-256 de diretórios inteiros combinadas com análise determinística de entropia de Shannon em passagem única, sinalizando qualquer adulteração, substituição de DLLs, binário ofuscado/empacotado ou ataque de ransomware totalmente offline.
- **AU-2 & AU-3 — Conteúdo dos Registros de Auditoria:**
  - Registra a genealogia das operações (caminho anterior vs. caminho atual), tipos MIME reais inspecionados por Magic Numbers e carimbos de data/hora (criação, modificação e acesso) para pastas e arquivos filhos.
- **AU-9 — Proteção das Informações de Auditoria:**
  - A persistência local em SQLite3 com gravação assíncrona WAL garante que os logs de auditoria fiquem isolados contra interceptação de rede ou falhas em nuvem.

### 2.3. CIS Controls v8
- **Controle 8 — Gerenciamento de Logs de Auditoria:**
  - Coleta, análise e retenção de logs detalhados de atividades em estações e servidores.
- **Controle 10 — Recursos de Recuperação de Dados:**
  - O subsistema de **quarentena lógica** e recuperação do Linceu Lighthouse armazena snapshots binários de arquivos sinalizados no banco SQLite local (com proteção em repouso via **Windows DPAPI** para novos registros), sem apagar, bloquear ou sequestrar o arquivo original em disco, realizando conferência criptográfica SHA-256 antes de qualquer gravação na restauração.

### 2.4. LGPD (Lei nº 13.709/2018) & GDPR (Regulamento UE 2016/679)
- **LGPD Art. 46 / GDPR Artigo 32 — Segurança do Tratamento:**
  - Exige medidas técnicas capazes de proteger dados pessoais contra destruição acidental ou ilícita, perda, alteração ou vazamento.
  - *Atendimento pelo Linceu Lighthouse:* Detecta movimentações suspeitas em lote de pastas corporativas contendo dados pessoais (RH, Folha de Pagamento, Prontuários, Bases de Clientes), prevenindo e evidenciando incidentes de vazamento interno (*insider threats*).
  - *Privacidade Soberana:* Por operar em modelo 100% Local-First e sem IA em nuvem, a utilização do Linceu Lighthouse nunca gera transferência internacional de dados ou exposição a terceiros.

---

## 3. Entregáveis Técnicos para Perícia e Auditoria

O Linceu Lighthouse gera relatórios técnicos e pacotes probatórios estruturados:
1. **Planilhas Estruturadas em Excel (.xlsx):** Relatórios completos com formatação executiva, metadados detalhados e totalização de eventos por tipo e diretório.
2. **Formato JSON / XML Estruturado:** Ideal para ingestão e correlação em plataformas SIEM corporativas (Splunk, Microsoft Sentinel, Elastic, Graylog).
3. **Planilhas CSV Padronizadas (UTF-8 BOM):** Prontas para abertura direta no Microsoft Excel, LibreOffice Calc e Power BI sem corrupção de acentuação.
4. **Base Relacional SQLite (.db):** Banco de dados local estruturado para consultas técnicas, auditoria interna e preservação auxiliar de registros operacionais durante o período analisado (sem garantia de imutabilidade física WORM ou certificação pericial judicial automática).

## 4. Escopo Auxiliar e Limitações Legais/Periciais

- **Uso Corporativo e Controlador de Dados:** Quando utilizado por organizações ou administradores de TI em dispositivos gerenciados, a respectiva organização atua como única **Controladora de Dados** (LGPD Art. 5º, VI / GDPR Art. 4(7)), sendo responsável pela base legal, transparência perante colaboradores, retenção e descarte dos bancos locais e relatórios.
- **Limitação Forense e de Segurança:** O Linceu Lighthouse não é antivírus, EDR nem suite de perícia judicial certificada (CPP Arts. 158-A a 158-F / ISO/IEC 27037). Os logs SQLite, timestamps do sistema e pacotes exportados fornecem subsídio técnico auxiliar e não constituem prova pericial autônoma ou cadeia de custódia oficial imutável sem validação técnica especializada externa.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the compliance guide in English</summary><br>

# Linceu Lighthouse — Regulatory Compliance Mapping

**Version:** `2026.12.1.0`  
**Date:** `December 1, 2026`  
**Frameworks:** ISO/IEC 27001:2022 | NIST SP 800-53 | CIS Controls v8 | GDPR / LGPD | SOX  

---

## 1. Compliance Overview

International cybersecurity standards, privacy frameworks, and data-protection regulations encourage continuous **File Integrity Monitoring (FIM)**, structured audit logging, and operational tracking of unexpected modifications, deletions, or movements of sensitive organizational assets.

**Linceu Lighthouse** serves as an **auxiliary operational support and technical auditing utility** built on a **Local-First** architecture, keeping local monitoring logs and exported reports under the operator's direct control on the host machine.

---

## 2. Framework Mappings

### 2.1. ISO/IEC 27001:2022
- **Control A.8.15 — Logging:**
  - Mandates recording of event logs covering system activities, exceptions, and security events.
  - *Linceu Lighthouse implementation:* Captures full file lifecycle trajectories (creation, modification, renaming, cross-folder movement, and deletion) enriched with 30+ attribute dimensions and timestamps before and after each event.
- **Control A.8.16 — Monitoring Activities:**
  - Requires monitoring systems for abnormal behavior or potential security incidents.
  - *Linceu Lighthouse implementation:* 17 native deterministic chart generators (such as Hourly Activity Heatmaps and Sankey Directory-to-Type Flows) highlight volume anomalies and off-hours modifications.
- **Control A.8.28 — Secure Coding & Source Code Protection:**
  - Requires continuous monitoring of code repository folders against unapproved changes or accidental deletions.

### 2.2. NIST SP 800-53 (Revision 5)
- **SI-7 — Software, Firmware, and Information Integrity:**
  - "The organization employs integrity verification tools to detect unauthorized changes to software, firmware, and organizational information."
  - *Linceu Lighthouse implementation:* Cryptographic baseline engine computes SHA-256 signatures via Windows CNG (`crypt32`) paired with deterministic single-pass Shannon entropy analysis offline, immediately identifying modified binaries, packed/obfuscated payloads, ransomware encryption runs, and unauthorized drift.
- **AU-2 & AU-3 — Event Logging & Content of Audit Records:**
  - Logs complete operational genealogies (previous vs. current paths), true MIME types inspected via file header magic numbers, and folder-level timestamp hierarchies.
- **AU-9 — Protection of Audit Information:**
  - Local embedded SQLite3 persistence in WAL mode ensures audit trails remain immune to network eavesdropping, transmission interception, or cloud downtime.

### 2.3. CIS Controls v8
- **Control 8 — Audit Log Management:**
  - Collection, review, and retention of detailed event logs across monitored server and desktop endpoints.
- **Control 10 — Data Recovery Capabilities:**
  - The built-in **logical quarantine** and recovery subsystem captures binary snapshots of flagged files inside the local SQLite vault (encrypted at rest via **Windows DPAPI** for newly stored blobs) without deleting or blocking the original on-disk file, while enforcing cryptographic SHA-256 validation prior to writing restored copies to disk.

### 2.4. GDPR (EU 2016/679) & LGPD (Brazilian Law 13.709/2018)
- **GDPR Article 32 / LGPD Art. 46 — Security of Processing:**
  - Requires technical and organizational measures to safeguard personal data against unauthorized disclosure, alteration, or accidental destruction.
  - *Linceu Lighthouse implementation:* Detects mass folder moves and anomalous file deletions across corporate repositories holding Personally Identifiable Information (HR, Legal, Medical, Accounting), facilitating early detection of insider threats.
  - *Sovereign Privacy Guarantee:* Operating 100% locally with zero external AI models ensures no international data transfers or third-party cloud exposures occur during audits.

---

## 3. Executive & Auxiliary Audit Deliverables

Linceu Lighthouse produces standardized compliance evidence packages:
1. **Executive Microsoft Excel Spreadsheets (.xlsx):** Detailed workbooks featuring executive summaries, event distribution metrics, and chronological logs.
2. **Structured JSON / XML:** Ready for direct ingestion into enterprise SIEM and SOAR platforms (Splunk, Microsoft Sentinel, Elastic, Graylog).
3. **Structured CSV (UTF-8 BOM):** Optimized for pivot tables and analytics in Microsoft Excel and Power BI without character encoding issues.
4. **Relational SQLite Database (.db):** Standalone, queryable local database supporting technical reviews, internal audits, and structured history preservation (not hardware/WORM immutable storage and not a certified judicial chain of custody).

## 4. Auxiliary Scope & Legal/Forensic Disclaimer

- **Corporate Deployment & Data Controller Boundary:** When deployed or operated by employers or IT administrators on managed devices, that organization is the sole **Data Controller** (LGPD Art. 5 VI / GDPR Art. 4(7)) responsible for lawful basis, employee notice, retention limits, and disposal of local SQLite vaults and exports.
- **Forensic & Security Boundary:** Linceu Lighthouse is neither an antivirus/EDR solution nor a certified legal forensics suite (such as statutory judicial chain-of-custody tooling or ISO/IEC 27037 evidence acquisition hardware). Local SQLite logs and exported reports provide auxiliary technical evidence that requires independent validation before legal or disciplinary reliance.

</details>
