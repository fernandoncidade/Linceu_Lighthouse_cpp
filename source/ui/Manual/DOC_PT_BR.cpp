// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "DOC_PT_BR.h"

namespace source::ui::manual {

std::vector<ManualSection> doc_pt_br() {
    const QString dataDir = data_dir();
    return {
        {
            QStringLiteral("novos-recursos-funcionalidades"),
            QStringLiteral("Novos recursos e funcionalidades"),
            {
                QStringLiteral("A versão 2026.11.18.0 adiciona detecção automática de entropia anômala de Shannon para identificar arquivos possivelmente criptografados, empacotados ou ofuscados na Central de alertas e no cálculo de risco, além de enriquecer o utilitário CLI com entropia no comando 'metadata' e estatísticas de tamanho de arquivo no comando 'scan', com classificação, ordenação, filtros e parada responsiva ainda mais rápidos."),
                QStringLiteral("A versão 2026.11.2.0 traz uma evolução profunda no desempenho de processamento, tornando o escaneamento e o monitoramento mais de 30 vezes mais rápidos, além de introduzir o Painel de Filtros Resumido integrado à janela principal, personalização da ordem de inserção das linhas e redimensionamento visual inteligente com zero espaços vazios."),
                QStringLiteral("A versão 2026.10.21.0 introduziu o utilitário de console dedicado (linceu-lighthouse-cli), novos parâmetros de linha de comando para a aplicação gráfica, otimização de ativos visuais em alta definição e formalização inicial do licenciamento (atualmente código aberto sob GNU AGPLv3-only)."),
                QStringLiteral("As instruções abaixo guiam o uso dos novos recursos de forma segura, prática e eficiente no dia a dia."),
            },
            {
                QStringLiteral("Detecção automática de entropia anômala de Shannon (≥ 7,25 bits/byte): sinaliza executáveis, scripts e arquivos monitorados de texto ou código com alta aleatoriedade na Central de alertas e adiciona +15 pontos ao score de risco."),
                QStringLiteral("Relatórios CLI enriquecidos: 'metadata' exibe entropia de Shannon (texto, JSON e CSV) e 'scan' exibe estatísticas de distribuição de tamanho de arquivo (média, desvio padrão, mínimo, máximo e assimetria em JSON)."),
                QStringLiteral("Desempenho extremo de escaneamento e monitoramento: aceleração superior a 30x com carregamento em lote de alta eficiência."),
                QStringLiteral("Painel de Filtros Resumido: acesso rápido a busca instantânea, contadores dinâmicos de eventos por operação, filtro por extensões e atalhos na tela principal."),
                QStringLiteral("Configuração de Exibição de Filtros: ative ou desative o painel de filtros resumido em Configurações > Filtros > Exibir Painel de Filtros Resumido."),
                QStringLiteral("Configuração da Ordem das Linhas: defina em Configurações > Ordem das Linhas se novos itens entram no topo ou no fim da tabela para scan e monitoramento."),
                QStringLiteral("Redimensionamento Dinâmico Inteligente: largura calculada em tempo real com base no comprimento real dos textos, mantendo a tabela perfeitamente justa."),
                QStringLiteral("Botão de Alternância Adaptativo: rótulos contextuais automáticos ('Recolher/Expandir Painel de Controle' ou 'Recolher/Expandir Painel de Ações')."),
                QStringLiteral("Mensagens Informativas com Restauração Automática: avisos de limpeza no topo da tabela desaparecem suavemente após 5 segundos, restaurando o status anterior."),
                QStringLiteral("Utilitário CLI autônomo (linceu-lighthouse-cli.exe): execução pelo terminal para scan, monitoramento, metadados PE, baseline e quarentena."),
                QStringLiteral("Quarentena e restauração inteligente com seleção de pasta de destino e validação criptográfica SHA-256."),
                QStringLiteral("Central de alertas com triagem por níveis objetivos de risco e correlação determinística de regras violadas."),
            },
            {
                {
                    QStringLiteral("Como usar a detecção de entropia de Shannon e as novas métricas da CLI"),
                    {
                        QStringLiteral("Na interface gráfica, o motor de segurança calcula o hash SHA-256 e a entropia de Shannon em passagem única; arquivos executáveis, scripts ou textos/códigos monitorados com entropia ≥ 7,25 bits/byte (e pelo menos 256 bytes) disparam a regra entropia_anomala_payload (+15 pontos no risco: alta_entropia_shannon)."),
                        QStringLiteral("Abra Configurações > Segurança > Central de alertas para priorizar arquivos sinalizados com alta entropia, que podem indicar binários empacotados, cargas ofuscadas ou cifragem suspeita."),
                        QStringLiteral("No terminal, execute linceu-lighthouse-cli.exe metadata \"C:\\Caminho\\arquivo.exe\" (ou --format json / csv) para conferir os bits/byte, percentual normalizado, bytes distintos e o indicador high_entropy."),
                        QStringLiteral("Execute linceu-lighthouse-cli.exe scan \"C:\\MeusDados\" (ou com --format json) para visualizar média, desvio padrão, mínimo e máximo de tamanho dos arquivos analisados (além de assimetria em JSON)."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como utilizar o Painel de Filtros Resumido"),
                    {
                        QStringLiteral("Na lateral esquerda da tela principal, logo acima do painel de botões, utilize o campo Busca Rápida para filtrar itens instantaneamente pelo nome ou caminho."),
                        QStringLiteral("Acompanhe nos rótulos de operações a contagem dinâmica de itens adicionados, modificados, excluídos, renomeados, movidos e escaneados."),
                        QStringLiteral("Marque ou desmarque qualquer caixa de operação para filtrar imediatamente a visualização da tabela sem perda de dados."),
                        QStringLiteral("Digite extensões no campo correspondente (ex: txt, log, doc) para restringir os arquivos exibidos."),
                        QStringLiteral("Use Filtros Avançados para abrir o diálogo completo de filtros ou Limpar Filtros para redefinir as condições rápidas."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como configurar a Ordem das Linhas na Tabela"),
                    {
                        QStringLiteral("Acesse o menu Configurações > Ordem das Linhas."),
                        QStringLiteral("Para o Escaneamento, selecione se deseja que novos arquivos apareçam no topo (mais recente primeiro) ou no fim (mais recente por último)."),
                        QStringLiteral("Para o Monitoramento em tempo real, configure de forma independente a ordem de adição desejada."),
                        QStringLiteral("As preferências são salvas automaticamente e persistem para as próximas sessões do aplicativo."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como alternar e recolher os painéis laterais"),
                    {
                        QStringLiteral("Clique no botão vertical rotacionado na lateral esquerda para recolher os painéis e maximizar a visualização da tabela."),
                        QStringLiteral("Quando o Painel de Filtros Resumido estiver ativo, o botão exibe 'Recolher/Expandir Painel de Controle'."),
                        QStringLiteral("Quando apenas o Painel de Ações estiver visível, o botão adapta-se para 'Recolher/Expandir Painel de Ações'."),
                        QStringLiteral("O redimensionamento ocorre de maneira suave e alinhada, mantendo o aproveitamento total do espaço da tela sem vãos vazios."),
                    },
                    {}
                },
                {
                    QStringLiteral("Fluxo recomendado para monitoramento contínuo"),
                    {
                        QStringLiteral("1) Adicione os diretórios desejados e execute um scan inicial completo."),
                        QStringLiteral("2) Confirme o preenchimento da tabela e o status da interface."),
                        QStringLiteral("3) Ative o monitoramento contínuo para capturar eventos novos em tempo real."),
                        QStringLiteral("4) Use filtros para reduzir ruído e acelerar auditorias."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como usar pausa, retomada e parada com segurança"),
                    {
                        QStringLiteral("Durante operações extensas, pause o monitoramento para revisão intermediária de resultados."),
                        QStringLiteral("Retome somente após validar os dados exibidos, mantendo controle sobre a janela de análise."),
                        QStringLiteral("Para encerrar, interrompa monitoramento e escaneamento de forma explícita e aguarde a atualização final de status."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como utilizar as Sessões em Tempo Real Assíncronas"),
                    {
                        QStringLiteral("Acesse Configurações > Segurança > Sessões em tempo real."),
                        QStringLiteral("O histórico é carregado em segundo plano, mantendo a interface perfeitamente responsiva mesmo com milhares de eventos."),
                        QStringLiteral("Acompanhe o indicador de carregamento e confira a tabela com data de atualização, rótulo amigável da sessão, total de eventos, resumo de diretórios e identificador único."),
                        QStringLiteral("Passe o cursor sobre os diretórios para visualizar a lista completa de pastas monitoradas quando houver múltiplos caminhos."),
                        QStringLiteral("Clique em Atualizar sempre que desejar carregar novos blocos de eventos sem fechar o diálogo."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como utilizar a Quarentena e Restauração Inteligente"),
                    {
                        QStringLiteral("Acesse Configurações > Segurança > Quarentena e restauração."),
                        QStringLiteral("Navegue entre as abas Quarentena (snapshots lógicos capturados em SQLite com DPAPI, sem apagar ou bloquear o arquivo original) e Versões monitoradas (histórico de linha de base criptográfica)."),
                        QStringLiteral("A atualização da tabela é diferencial: linhas adicionadas não redefinem sua seleção atual nem a posição de rolagem."),
                        QStringLiteral("Selecione um item e use Abrir pasta selecionada para localizar o caminho original no Explorador de Arquivos."),
                        QStringLiteral("Clique em Restaurar cópia selecionada (ou Restaurar versão monitorada) para escolher uma pasta segura de destino e recuperar o arquivo com verificação de integridade."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("utilitario-linha-comando-cli"),
            QStringLiteral("Utilitário de Linha de Comando (CLI) e Automação"),
            {
                QStringLiteral("O 'linceu-lighthouse-cli.exe' é o utilitário de console dedicado da aplicação, desenvolvido para operar diretamente em terminais como PowerShell, Prompt de Comando (CMD), agendamentos do Windows (Task Scheduler) e rotinas automatizadas sem depender de interface visual."),
                QStringLiteral("Tanto a aplicação gráfica (Linceu_Lighthouse.exe) quanto o utilitário CLI operam 100% de forma local, compartilhando a mesma infraestrutura criptográfica, motor determinístico de regras de segurança e o banco de dados SQLite persistente em %LOCALAPPDATA%/LinceuLighthouse/monitoramento.db."),
            },
            {
                QStringLiteral("Sintaxe básica da CLI: linceu-lighthouse-cli.exe <comando> [opções]"),
                QStringLiteral("Comandos suportados: scan, monitor, metadata, baseline, alerts, quarantine e sessions."),
                QStringLiteral("Opções globais: --format <text|json|csv>, --depth <n>, --risks-only, --duration <segundos>, --no-banner, --help e --version."),
                QStringLiteral("Parâmetros na interface gráfica: Linceu_Lighthouse.exe [caminho], --dir <caminho>, --profile <nome>, --scan-only e --export <formato> <arquivo>."),
                QStringLiteral("Otimização gráfica: interface acelerada e leve graças à exclusão de ícones de baixa resolução, mantendo gráficos em alta definição (High-DPI)."),
                QStringLiteral("Licenciamento GNU AGPLv3-only (código aberto): liberdade para estudar, modificar e redistribuir o código-fonte sob GNU AGPLv3 (com pacotes oficiais da loja regidos por EULA próprio)."),
            },
            {
                {
                    QStringLiteral("Como executar varreduras pelo terminal (scan)"),
                    {
                        QStringLiteral("O comando 'scan' cataloga e analisa arquivos no diretório alvo, calculando hashes SHA-256, estatísticas de distribuição de tamanho (média, desvio padrão, mínimo, máximo e assimetria em JSON) e pontuação de risco."),
                        QStringLiteral("Varredura simples: linceu-lighthouse-cli.exe scan \"C:\\MeusDados\""),
                        QStringLiteral("Varredura com profundidade limitada e saída JSON: linceu-lighthouse-cli.exe scan \"C:\\MeusDados\" --depth 2 --format json"),
                        QStringLiteral("Varredura filtrada apenas para itens com risco: linceu-lighthouse-cli.exe scan \"C:\\MeusDados\" --risks-only"),
                    },
                    {}
                },
                {
                    QStringLiteral("Como monitorar eventos em tempo real no console (monitor)"),
                    {
                        QStringLiteral("O comando 'monitor' vigia alterações no sistema de arquivos em tempo real utilizando as APIs nativas do Windows."),
                        QStringLiteral("Monitoramento contínuo: linceu-lighthouse-cli.exe monitor \"C:\\inetpub\\wwwroot\""),
                        QStringLiteral("Monitoramento com tempo limite (ex: 1 hora): linceu-lighthouse-cli.exe monitor \"D:\\Pastas\" --duration 3600"),
                        QStringLiteral("Pressione Ctrl+C a qualquer momento para encerrar a sessão de forma segura."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como inspecionar metadados e assinaturas PE (metadata)"),
                    {
                        QStringLiteral("O comando 'metadata' extrai informações técnicas profundas de arquivos executáveis (arquitetura, seções, carimbo de data/hora e certificados Authenticode), além da entropia de Shannon (bits/byte, percentual, bytes distintos e indicador de alta entropia em texto, JSON e CSV)."),
                        QStringLiteral("Exemplo: linceu-lighthouse-cli.exe metadata \"C:\\Windows\\notepad.exe\""),
                    },
                    {}
                },
                {
                    QStringLiteral("Como auditar integridade e desvios de linha de base (baseline)"),
                    {
                        QStringLiteral("O comando 'baseline' detecta desvios (drift) comparando o estado atual dos arquivos com a linha de base gravada no SQLite."),
                        QStringLiteral("Auditar desvios: linceu-lighthouse-cli.exe baseline \"C:\\Configuracoes\""),
                        QStringLiteral("Atualizar ou registrar linha de base: linceu-lighthouse-cli.exe baseline \"C:\\Configuracoes\" --update"),
                    },
                    {}
                },
                {
                    QStringLiteral("Como gerenciar alertas, incidentes e quarentena (alerts e quarantine)"),
                    {
                        QStringLiteral("Consultar histórico de alertas de segurança: linceu-lighthouse-cli.exe alerts --format json"),
                        QStringLiteral("Listar snapshots registrados na quarentena lógica: linceu-lighthouse-cli.exe quarantine list"),
                        QStringLiteral("Restaurar snapshot da quarentena lógica com validação criptográfica SHA-256: linceu-lighthouse-cli.exe quarantine restore <id> \"C:\\PastaDestino\""),
                    },
                    {}
                },
                {
                    QStringLiteral("Parâmetros úteis na aplicação gráfica (Linceu_Lighthouse.exe)"),
                    {
                        QStringLiteral("Abertura com diretório pré-selecionado: Linceu_Lighthouse.exe \"D:\\Projetos\""),
                        QStringLiteral("Carregamento direto de perfil: Linceu_Lighthouse.exe --profile \"AuditoriaGeral\""),
                        QStringLiteral("Execução silenciosa de scan e exportação imediata: Linceu_Lighthouse.exe --dir \"C:\\Dados\" --scan-only --export xlsx relatorio.xlsx"),
                        QStringLiteral("Controle de aceleração de vídeo dos gráficos com a variável de ambiente LINCEU_OPENGL_MODE (auto, desktop, angle, software)."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("abrir-arquivos-mime-datas-pastas"),
            QStringLiteral("Abertura de arquivos, MIME e datas de pastas"),
            {
                QStringLiteral("A tabela agora ajuda a abrir os itens reportados mesmo quando eles não são arquivos de texto. Ao usar Abrir ou duplo clique em uma linha de arquivo, o aplicativo tenta usar o aplicativo padrão do Windows e pode oferecer outras opções compatíveis."),
                QStringLiteral("A coluna MIME exibe o tipo real de conteúdo em linguagem legível no idioma atual, mantendo o identificador original entre parênteses para auditoria. As colunas Data de Criação, Data de Modificação e Data de Acesso também são preenchidas para pastas, subpastas e diretórios filhos durante a varredura."),
            },
            {
                QStringLiteral("Use Abrir ou duplo clique para abrir documentos, imagens, vídeos, planilhas, executáveis, arquivos compactados e outros tipos reconhecidos pelo sistema."),
                QStringLiteral("Quando o Windows informar mais de uma opção, escolha o aplicativo desejado na janela de seleção."),
                QStringLiteral("Ative a coluna MIME para conferir a categoria e o subtipo de conteúdo detectado."),
                QStringLiteral("Ative as três colunas de data para auditar quando pastas e arquivos foram criados, modificados ou acessados."),
            },
            {
                {
                    QStringLiteral("Como abrir qualquer tipo de arquivo"),
                    {
                        QStringLiteral("1) Selecione uma linha que represente um arquivo existente."),
                        QStringLiteral("2) Dê duplo clique ou use a ação Abrir."),
                        QStringLiteral("3) Se aparecer uma janela de escolha, selecione o aplicativo desejado e confirme."),
                        QStringLiteral("4) Se o item for uma pasta, use a ação de abrir pasta para navegar até o local no Explorador de Arquivos."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como interpretar a coluna MIME"),
                    {
                        QStringLiteral("A primeira parte mostra a família do conteúdo, como Texto, Imagem, Vídeo, Áudio ou Aplicativo."),
                        QStringLiteral("A segunda parte mostra o subtipo em linguagem simples, como PDF, PNG, ZIP ou Texto simples."),
                        QStringLiteral("O texto entre parênteses preserva o identificador original, por exemplo text/plain ou application/pdf."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como conferir datas em pastas e subpastas"),
                    {
                        QStringLiteral("1) Abra o menu de colunas e habilite Data de Criação, Data de Modificação e Data de Acesso."),
                        QStringLiteral("2) Execute uma nova varredura no diretório escolhido."),
                        QStringLiteral("3) Ordene ou filtre a tabela para revisar pastas filhas e diretórios mais profundos."),
                        QStringLiteral("4) Use essas datas para comparar alterações recentes com eventos registrados."),
                    },
                    {}
                },
                {
                    QStringLiteral("Se um arquivo não abrir"),
                    {
                        QStringLiteral("Confirme se o caminho ainda existe e se você possui permissão de leitura."),
                        QStringLiteral("Verifique se há um aplicativo associado ao tipo de arquivo no Windows."),
                        QStringLiteral("Quando necessário, escolha manualmente outro aplicativo compatível na janela de seleção."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("operacao-em-grandes-volumes"),
            QStringLiteral("Operação em grandes volumes"),
            {
                QStringLiteral("Quando há muitos arquivos e eventos em sequência, a recomendação é operar por ciclos curtos: capturar, revisar, filtrar e exportar."),
            },
            {
                QStringLiteral("Ordene por data/evento para priorizar alterações mais recentes."),
                QStringLiteral("Aplique filtros por tipo e diretório antes de executar ações de exportação."),
                QStringLiteral("Use pausa estratégica para evitar revisão em fluxo contínuo sem ponto de controle."),
            },
            {
                {
                    QStringLiteral("Troca de idioma durante uso intenso"),
                    {
                        QStringLiteral("A troca de idioma pode ser feita com o monitoramento ativo, mas é recomendável pausar durante validações visuais críticas."),
                        QStringLiteral("Após alterar o idioma, confirme textos em menu, cabeçalhos da tabela, ajuda e estatísticas."),
                    },
                    {}
                },
                {
                    QStringLiteral("Validação rápida de estabilidade"),
                    {
                        QStringLiteral("Confira se eventos recentes continuam aparecendo após retomar o monitoramento."),
                        QStringLiteral("Verifique se os rótulos de status e barra de progresso mudam corretamente entre estados."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("recursos-complementares-uso"),
            QStringLiteral("Recursos complementares de uso"),
            {
                QStringLiteral("Esta versão inclui recursos adicionais voltados à operação diária: popup de segurança configurável, classificação refinada de eventos e abertura de estatísticas com validação de consistência."),
            },
            {
                QStringLiteral("Popup de segurança com controle de limite mínimo, máximo de linhas e intervalo entre alertas."),
                QStringLiteral("Separação mais clara entre eventos Renomeado e Movido para auditoria."),
                QStringLiteral("Fluxo de estatísticas com maior consistência quando há gravações pendentes."),
            },
            {
                {
                    QStringLiteral("Como configurar o popup de segurança"),
                    {
                        QStringLiteral("Abra o menu Segurança e acesse a configuração de popup/notificações."),
                        QStringLiteral("Defina o limite mínimo para disparo do alerta."),
                        QStringLiteral("Ajuste o máximo de linhas por popup para controlar a densidade visual."),
                        QStringLiteral("Configure o intervalo entre alertas e salve as preferências."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como interpretar Renomeado x Movido"),
                    {
                        QStringLiteral("Renomeado: mesmo diretório, alteração apenas no nome."),
                        QStringLiteral("Movido: mudança de diretório, com ou sem mudança de nome."),
                        QStringLiteral("Em revisões, filtre por Evento e confira origem/destino no painel de detalhes."),
                    },
                    {}
                },
                {
                    QStringLiteral("Como abrir estatísticas com dados estáveis"),
                    {
                        QStringLiteral("Conclua operações pesadas ou use pausa antes de abrir a janela de estatísticas."),
                        QStringLiteral("Ao abrir, valide se não há pendências de processamento no status."),
                        QStringLiteral("Se houver divergência pontual, feche e abra novamente após estabilização."),
                    },
                    {}
                },
                {
                    QStringLiteral("Modo gráfico avançado (opcional)"),
                    {
                        QStringLiteral("Em cenários de incompatibilidade gráfica, defina a variável LINCEU_OPENGL_MODE antes de iniciar o aplicativo."),
                        QStringLiteral("Valores aceitos: auto, desktop, angle e software."),
                        QStringLiteral("Use software apenas para diagnóstico, pois pode reduzir desempenho."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("fluxo-operacional-menus-atualizados"),
            QStringLiteral("Fluxo operacional dos menus atualizados"),
            {
                QStringLiteral("Os menus Arquivo, Configurações e Opções foram ampliados para cobrir o ciclo completo de trabalho: escolher diretórios, iniciar ou pausar análise, preparar a tabela, configurar estatísticas, exportar dados e consultar recursos de segurança."),
            },
            {
                QStringLiteral("Use Arquivo > Selecionar Diretório ou Ctrl+Shift+O para escolher a pasta principal antes do scan."),
                QStringLiteral("Use Arquivo > Iniciar/Parar ou Ctrl+R para iniciar ou interromper a análise, e Arquivo > Pausar ou Ctrl+P para criar um ponto de revisão sem perder o estado atual."),
                QStringLiteral("Use Configurações > Filtros, Colunas e Colunas coloridas antes de exportar ou abrir estatísticas, porque esses ajustes ajudam a reduzir ruído e destacar campos importantes."),
                QStringLiteral("Use Opções > Manual sempre que precisar reabrir estas instruções durante a operação, sem reiniciar o aplicativo."),
            },
            {
                {
                    QStringLiteral("Sequência recomendada"),
                    {
                        QStringLiteral("1. Selecione um diretório e execute o scan inicial."),
                        QStringLiteral("2. Ajuste filtros, colunas e cores para deixar visíveis apenas os dados necessários."),
                        QStringLiteral("3. Abra Configurações > Estatísticas > Plotar Gráficos e escolha os gráficos úteis para a auditoria."),
                        QStringLiteral("4. Abra Arquivo > Estatísticas ou pressione Ctrl+G para gerar a análise visual."),
                        QStringLiteral("5. Exporte resultados somente depois de confirmar que a tabela e os gráficos mostram o recorte correto."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("uso-menu-estatisticas-plotar-graficos"),
            QStringLiteral("Como usar Configurações > Estatísticas > Plotar Gráficos"),
            {
                QStringLiteral("Esse submenu controla quais gráficos serão gerados na janela de estatísticas. Os itens marcados são salvos em statistics_charts_config.json no diretório persistente do aplicativo e passam a ser usados nas próximas aberturas da janela."),
            },
            {
                QStringLiteral("Marque apenas os gráficos que deseja gerar para reduzir tempo de processamento e deixar a janela mais objetiva."),
                QStringLiteral("Desmarque gráficos pesados ou desnecessários quando estiver analisando muitos eventos."),
                QStringLiteral("Depois de alterar a seleção, abra Arquivo > Estatísticas ou use Ctrl+G para gerar a janela com o conjunto escolhido."),
            },
            {
                {
                    QStringLiteral("Quando usar cada grupo de gráfico"),
                    {
                        QStringLiteral("Use Pizza, Barras, Pareto e Distribuições para comparar volumes por tipo, tamanho ou operação."),
                        QStringLiteral("Use Timeline, Operações por dia, Semana/Hora e Heatmap para investigar concentração temporal de eventos."),
                        QStringLiteral("Use Sankey, Evento por Diretório e Tipo por Diretório para descobrir fluxos entre operação, tipo de arquivo e pasta monitorada."),
                        QStringLiteral("Use Árvore de Diretórios para localizar quais níveis de pasta concentram mais atividade."),
                        QStringLiteral("Use Scatter, Radar e Dotplot quando precisar comparar padrões de tamanho, frequência e distribuição de operações."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("uso-janela-estatisticas"),
            QStringLiteral("Como operar a janela de Estatísticas"),
            {
                QStringLiteral("A janela de estatísticas lê o banco de monitoramento e apresenta os gráficos selecionados. Abra-a somente depois de existir dados na tabela; em scans muito pesados, aguarde o status estabilizar antes de atualizar os gráficos."),
            },
            {
                QStringLiteral("Use o painel Selecionar gráficos para mostrar ou ocultar gráficos na sessão atual sem alterar necessariamente a análise já carregada."),
                QStringLiteral("Use Selecionar todos para reativar todos os gráficos disponíveis na janela."),
                QStringLiteral("Use Salvar selecionados para exportar somente os gráficos marcados em PNG."),
                QStringLiteral("Use Salvar todos para exportar todos os gráficos gerados para uma pasta com data e hora no nome."),
                QStringLiteral("Use Atualizar depois de novos eventos, após mudar filtros relevantes ou após alterar a seleção no menu de gráficos."),
                QStringLiteral("Oculte o painel de seleção quando precisar de mais espaço para comparar abas e detalhes visuais."),
            },
            {}
        },
        {
            QStringLiteral("uso-menu-seguranca"),
            QStringLiteral("Como usar Configurações > Segurança"),
            {
                QStringLiteral("O submenu Segurança reúne recursos de auditoria, acompanhamento de sessões em tempo real, quarentena, restauração, baselines criptográficos e pacotes de evidência. Use-o após configurar os diretórios e preferencialmente após um scan inicial."),
            },
            {},
            {
                {
                    QStringLiteral("Perfis e multi-diretório"),
                    {
                        QStringLiteral("Abra Configurações > Segurança > Perfis e multi-diretório para gerenciar o perfil ativo."),
                        QStringLiteral("Use Adicionar diretório para incluir outra pasta no mesmo perfil e Remover selecionado para retirar a pasta destacada."),
                        QStringLiteral("Edite Nome do perfil e clique Salvar perfil para identificar melhor o conjunto de pastas monitoradas."),
                        QStringLiteral("Clique Atualizar para recarregar o resumo de diretório principal, total de diretórios e perfil atual."),
                    },
                    {}
                },
                {
                    QStringLiteral("Central de alertas em tempo real"),
                    {
                        QStringLiteral("Abra Configurações > Segurança > Central de alertas para revisar ocorrências classificadas por nível de risco: Baixo, Médio, Alto e Crítico."),
                        QStringLiteral("Consulte o resumo do alerta, regras acionadas (incluindo entropia anômala para arquivos possivelmente empacotados, ofuscados ou criptografados, que soma +15 pontos ao score de risco), caminho, nome do arquivo, sessão envolvida e identificador de evidência."),
                        QStringLiteral("Priorize a investigação de alertas críticos ou altos antes de revisar eventos operacionais comuns na tabela principal."),
                        QStringLiteral("Clique em Atualizar para consultar novos alertas detectados sem interromper o monitoramento em andamento."),
                    },
                    {}
                },
                {
                    QStringLiteral("Sessões em tempo real assíncronas"),
                    {
                        QStringLiteral("Abra Configurações > Segurança > Sessões em tempo real para acompanhar blocos de atividade do sistema de arquivos."),
                        QStringLiteral("O carregamento ocorre em segundo plano, evitando travamentos ou congelamentos visuais mesmo em bancos com grandes volumes históricos."),
                        QStringLiteral("Confira a data de atualização, rótulo amigável da sessão, total de eventos registrados, resumo de diretórios e identificador único."),
                        QStringLiteral("Passe o mouse sobre os diretórios para visualizar o caminho completo ou múltiplos caminhos monitorados na mesma sessão."),
                        QStringLiteral("Use Atualizar para carregar novas sessões incrementais enquanto o monitoramento estiver ativo."),
                    },
                    {}
                },
                {
                    QStringLiteral("Quarentena e restauração inteligente"),
                    {
                        QStringLiteral("Abra Configurações > Segurança > Quarentena e restauração para consultar as abas Quarentena e Versões monitoradas."),
                        QStringLiteral("As tabelas utilizam sincronização diferencial sem tremulação: sua seleção, rolagem e ordenação permanecem estáveis durante as atualizações automáticas."),
                        QStringLiteral("Na aba Quarentena, selecione um snapshot registrado em quarentena lógica e use Abrir pasta selecionada para visualizar o caminho original no Explorador de Arquivos."),
                        QStringLiteral("Clique em Restaurar cópia selecionada para abrir o diálogo de escolha de destino: restaure no caminho original ou selecione uma pasta segura de teste."),
                        QStringLiteral("Na aba Versões monitoradas, selecione uma versão histórica da linha de base criptográfica e use Restaurar versão monitorada para recuperá-la."),
                        QStringLiteral("O sistema valida a integridade dos dados e exibe notificação imediata de sucesso após a restauração."),
                    },
                    {}
                },
                {
                    QStringLiteral("Pacote de evidência e auditoria"),
                    {
                        QStringLiteral("Abra Configurações > Segurança > Pacote de evidência para exportar um conjunto auditável de relatórios."),
                        QStringLiteral("Escolha a pasta de destino, clique em Exportar agora e examine os relatórios gerados com linha de base criptográfica e metadados estruturados."),
                        QStringLiteral("Use Limpar banco de segurança exclusivamente após salvar evidências e confirmar que o histórico antigo não será mais necessário."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("uso-notificacoes-exportacao"),
            QStringLiteral("Como usar notificações e opções de exportação"),
            {
                QStringLiteral("As notificações de segurança e as opções de exportação ajudam a controlar volume de informação, frequência de avisos e formato dos dados salvos."),
            },
            {
                QStringLiteral("Abra Configurações > Segurança > Notificações para ativar resumos de segurança no rodapé/barra de status ou configurar pop-ups por tipo."),
                QStringLiteral("Em Pop-ups de alertas, sessões ou quarentena, use Ativar este pop-up para ligar/desligar o aviso, Disparar ao atingir para definir o limite mínimo, Máximo de linhas no resumo para controlar o tamanho e Cooldown entre pop-ups para evitar avisos repetidos."),
                QStringLiteral("Abra Configurações > Opções de exportação para decidir se o arquivo salvo deve respeitar colunas ativas, filtros ativos ou somente os dados selecionados."),
                QStringLiteral("Use Redefinir opções de exportação quando quiser voltar ao comportamento padrão antes de gerar CSV, TXT, JSON, XML, DB, XLSX ou pacote de evidência."),
            },
            {}
        },
        {
            QStringLiteral("visao-geral"),
            QStringLiteral("Visão Geral"),
            {
            QStringLiteral("Linceu Lighthouse permite inspecionar, monitorar e analisar arquivos e pastas em múltiplas localizações do seu computador. Apresenta uma lista central com informações e ações para organizar, filtrar, gerar estatísticas e extrair metadados."),
        },
            {},
            {}
        },
        {
            QStringLiteral("tela-principal"),
            QStringLiteral("Tela Principal — Elementos"),
            {},
            {
            QStringLiteral("𝐁𝐚𝐫𝐫𝐚 𝐝𝐞 𝐟𝐞𝐫𝐫𝐚𝐦𝐞𝐧𝐭𝐚𝐬: Acesso rápido a: Adicionar Diretório, Iniciar Scan, Parar, Atualizar e Preferências."),
            QStringLiteral("𝐒𝐞𝐥𝐞çã𝐨 𝐝𝐞 𝐝𝐢𝐫𝐞𝐭ó𝐫𝐢𝐨𝐬: Área para adicionar, remover ou alternar pastas monitoradas."),
            QStringLiteral("𝐓𝐚𝐛𝐞𝐥𝐚 𝐝𝐞 𝐢𝐭𝐞𝐧𝐬: Lista central com colunas (Nome, Tipo, Tamanho, Data, Evento) e suporte a ordenação/filtragem."),
            QStringLiteral("𝐏𝐚𝐢𝐧𝐞𝐥 𝐝𝐞 𝐝𝐞𝐭𝐚𝐥𝐡𝐞𝐬: Exibe metadados e ações rápidas para o item selecionado."),
            QStringLiteral("𝐌𝐞𝐧𝐬𝐚𝐠𝐞𝐧𝐬 𝐞 𝐩𝐫𝐨𝐠𝐫𝐞𝐬𝐬𝐨: Mostra notificações, logs de operação e barras de progresso."),
            QStringLiteral("𝐄𝐬𝐭𝐚𝐭í𝐬𝐭𝐢𝐜𝐚𝐬: Área para gráficos e relatórios gerados a partir dos dados coletados."),
        },
            {}
        },
        {
            QStringLiteral("como-comecar"),
            QStringLiteral("Como Começar"),
            {},
            {
            QStringLiteral("Abra o aplicativo pelo atalho ou executável."),
            QStringLiteral("Clique em 𝐀𝐝𝐢𝐜𝐢𝐨𝐧𝐚𝐫 𝐃𝐢𝐫𝐞𝐭ó𝐫𝐢𝐨 e escolha a pasta a ser monitorada."),
            QStringLiteral("Execute um scan inicial com 𝐈𝐧𝐢𝐜𝐢𝐚𝐫/𝐒𝐜𝐚𝐧."),
            QStringLiteral("Aguarde; os itens serão listados com os metadados disponíveis."),
            QStringLiteral("Ative 𝐌𝐨𝐧𝐢𝐭𝐨𝐫𝐚𝐦𝐞𝐧𝐭𝐨 𝐜𝐨𝐧𝐭í𝐧𝐮𝐨 para atualizações automáticas."),
        },
            {}
        },
        {
            QStringLiteral("modos-operacao"),
            QStringLiteral("Modos de Operação"),
            {},
            {
            QStringLiteral("𝐒𝐜𝐚𝐧 Ú𝐧𝐢𝐜𝐨: Verificação imediata da pasta selecionada."),
            QStringLiteral("𝐌𝐨𝐧𝐢𝐭𝐨𝐫𝐚𝐦𝐞𝐧𝐭𝐨 𝐜𝐨𝐧𝐭í𝐧𝐮𝐨: Observação em tempo real de alterações e atualização automática da tabela."),
            QStringLiteral("𝐏𝐫𝐨𝐜𝐞𝐬𝐬𝐚𝐦𝐞𝐧𝐭𝐨 𝐞𝐦 𝐥𝐨𝐭𝐞: Extração de metadados ou ações para múltiplos arquivos simultaneamente."),
        },
            {}
        },
        {
            QStringLiteral("entendendo-tabela"),
            QStringLiteral("Entendendo a Tabela de Itens"),
            {
            QStringLiteral("Cada coluna representa uma propriedade do item. Use ordenação, filtragem e seleção para localizar e analisar itens rapidamente."),
        },
            {
            QStringLiteral("𝐍𝐨𝐦𝐞: Nome do arquivo ou pasta; duplo clique abre o item."),
            QStringLiteral("𝐓𝐢𝐩𝐨: Tipo detectado (imagem, vídeo, documento, pasta)."),
            QStringLiteral("𝐓𝐚𝐦𝐚𝐧𝐡𝐨: Exibido em unidades legíveis (KB/MB/GB)."),
            QStringLiteral("𝐃𝐚𝐭𝐚: Data da última modificação ou evento registrado."),
            QStringLiteral("𝐄𝐯𝐞𝐧𝐭𝐨: Indica ações detectadas (criado, modificado, movido, excluído)."),
        },
            {}
        },
        {
            QStringLiteral("painel-detalhes"),
            QStringLiteral("Painel de Detalhes e Metadados"),
            {
            QStringLiteral("Quando um item é selecionado, o painel lateral mostra metadados relevantes e ações rápidas (abrir pasta, copiar caminho, atualizar metadados)."),
        },
            {
            QStringLiteral("𝐂𝐚𝐦𝐢𝐧𝐡𝐨 𝐜𝐨𝐦𝐩𝐥𝐞𝐭𝐨: Local do arquivo no disco."),
            QStringLiteral("𝐀𝐮𝐭𝐨𝐫 / 𝐂𝐫𝐢𝐚𝐝𝐨𝐫: Se presente nos metadados."),
            QStringLiteral("𝐃𝐢𝐦𝐞𝐧𝐬õ𝐞𝐬: Para imagens (largura × altura)."),
            QStringLiteral("𝐃𝐮𝐫𝐚çã𝐨: Para áudio/vídeo."),
            QStringLiteral("𝐓𝐚𝐱𝐚 𝐝𝐞 𝐛𝐢𝐭𝐬: Para mídias, quando disponível."),
            QStringLiteral("𝐏𝐞𝐫𝐦𝐢𝐬𝐬õ𝐞𝐬: Indica proteção contra alterações."),
        },
            {}
        },
        {
            QStringLiteral("acoes-sobre-arquivos"),
            QStringLiteral("Ações sobre Arquivos"),
            {},
            {
            QStringLiteral("𝐀𝐛𝐫𝐢𝐫: Abra com o aplicativo padrão (duplo clique ou botão)."),
            QStringLiteral("𝐂𝐨𝐩𝐢𝐚𝐫 / 𝐌𝐨𝐯𝐞𝐫: Use copiar/colar ou arrastar para mover arquivos entre pastas."),
            QStringLiteral("𝐑𝐞𝐧𝐨𝐦𝐞𝐚𝐫 / 𝐄𝐱𝐜𝐥𝐮𝐢𝐫: Acesse via menu de contexto; confirmações são solicitadas para ações permanentes."),
            QStringLiteral("𝐑𝐞𝐬𝐭𝐚𝐮𝐫𝐚𝐫: Quando disponível, recupere exclusões recentes pela função de restauração."),
            QStringLiteral("𝐏𝐫𝐨𝐩𝐫𝐢𝐞𝐝𝐚𝐝𝐞𝐬: Visualize metadados completos e histórico de eventos do arquivo."),
        },
            {}
        },
        {
            QStringLiteral("pesquisa-filtros"),
            QStringLiteral("Pesquisa e Filtros"),
            {},
            {
            QStringLiteral("𝐏𝐞𝐬𝐪𝐮𝐢𝐬𝐚: Use a caixa de busca para localizar itens por nome ou termo."),
            QStringLiteral("𝐅𝐢𝐥𝐭𝐫𝐨𝐬: Aplique filtros por tipo, tamanho, data ou evento para reduzir resultados."),
            QStringLiteral("𝐂𝐨𝐦𝐛𝐢𝐧𝐚𝐫 𝐟𝐢𝐥𝐭𝐫𝐨𝐬: Combine filtros para refinar a seleção."),
        },
            {}
        },
        {
            QStringLiteral("salvando-restaurando"),
            QStringLiteral("Salvar e Restaurar Visualização"),
            {},
            {
            QStringLiteral("𝐒𝐚𝐥𝐯𝐚𝐫 𝐞𝐬𝐭𝐚𝐝𝐨: Armazene a configuração atual de colunas e filtros como perfil."),
            QStringLiteral("𝐑𝐞𝐬𝐭𝐚𝐮𝐫𝐚𝐫: Carregue um perfil para recuperar layout e filtros salvos."),
        },
            {}
        },
        {
            QStringLiteral("processamento-lote"),
            QStringLiteral("Processamento em Lote"),
            {
            QStringLiteral("Selecione vários itens para extrair metadados ou executar ações em massa. O progresso é exibido e a operação pode ser pausada ou cancelada."),
        },
            {
            QStringLiteral("𝐈𝐧𝐢𝐜𝐢𝐚𝐫 𝐞𝐱𝐭𝐫𝐚çã𝐨: Selecione itens e escolha 'Extrair Metadados em Lote'."),
            QStringLiteral("𝐌𝐨𝐧𝐢𝐭𝐨𝐫𝐚𝐫 𝐩𝐫𝐨𝐠𝐫𝐞𝐬𝐬𝐨: Acompanhe pela barra de progresso e pelo painel de mensagens."),
            QStringLiteral("𝐂𝐚𝐧𝐜𝐞𝐥𝐚𝐫/𝐏𝐚𝐮𝐬𝐚𝐫: Use os controles de processo para interromper ou pausar a operação."),
        },
            {}
        },
        {
            QStringLiteral("relatorios-estatisticas"),
            QStringLiteral("Relatórios e Estatísticas"),
            {
            QStringLiteral("A seção de estatísticas gera gráficos sobre tipos de arquivo, uso de disco e eventos. Exporte imagens ou CSV para análise externa."),
        },
            {
            QStringLiteral("𝐆𝐞𝐫𝐚𝐫 𝐠𝐫á𝐟𝐢𝐜𝐨𝐬: Selecione métricas para visualizar distribuições e tendências."),
            QStringLiteral("𝐄𝐱𝐩𝐨𝐫𝐭𝐚𝐫: Salve gráficos como imagens ou exporte dados em CSV."),
        },
            {}
        },
        {
            QStringLiteral("monitoramento-eventos"),
            QStringLiteral("Monitoramento de Eventos"),
            {},
            {
            QStringLiteral("𝐓𝐢𝐩𝐨𝐬 𝐝𝐞 𝐞𝐯𝐞𝐧𝐭𝐨: Criação, modificação, remoção e movimentação."),
            QStringLiteral("𝐕𝐢𝐬𝐮𝐚𝐥𝐢𝐳𝐚çã𝐨 𝐞𝐦 𝐭𝐞𝐦𝐩𝐨 𝐫𝐞𝐚𝐥: Eventos recentes são destacados para análise imediata."),
            QStringLiteral("𝐍𝐨𝐭𝐢𝐟𝐢𝐜𝐚çõ𝐞𝐬: Configure alertas visuais ou sonoros nas Preferências."),
        },
            {}
        },
        {
            QStringLiteral("preferencias-configuracoes"),
            QStringLiteral("Preferências"),
            {
            QStringLiteral("No painel de Preferências ajuste idioma, comportamento de scan, notificações e atualizações. Revise essas opções ao configurar o aplicativo."),
        },
            {
            QStringLiteral("𝐈𝐝𝐢𝐨𝐦𝐚: Escolha o idioma da interface."),
            QStringLiteral("𝐒𝐜𝐚𝐧: Configure periodicidade, profundidade e exclusões."),
            QStringLiteral("𝐍𝐨𝐭𝐢𝐟𝐢𝐜𝐚çõ𝐞𝐬: Ative ou desative alertas."),
            QStringLiteral("𝐀𝐭𝐮𝐚𝐥𝐢𝐳𝐚çõ𝐞𝐬: Defina verificação automática ou manual."),
        },
            {}
        },
        {
            QStringLiteral("problemas-comuns"),
            QStringLiteral("Problemas Comuns e Soluções"),
            {},
            {
            QStringLiteral("𝐒𝐜𝐚𝐧 𝐭𝐫𝐚𝐯𝐚𝐝𝐨 𝐨𝐮 𝐞𝐫𝐫𝐨: Aguarde; se persistir, reinicie o scan ou o aplicativo."),
            QStringLiteral("𝐈𝐭𝐞𝐧𝐬 𝐚𝐮𝐬𝐞𝐧𝐭𝐞𝐬: Verifique se a pasta foi adicionada corretamente e as permissões de leitura."),
            QStringLiteral("𝐅𝐚𝐥𝐡𝐚 𝐚𝐨 𝐚𝐛𝐫𝐢𝐫: Confirme que existe um aplicativo associado ao tipo de arquivo."),
            QStringLiteral("𝐌𝐞𝐭𝐚𝐝𝐚𝐝𝐨𝐬 𝐟𝐚𝐥𝐭𝐚𝐧𝐝𝐨: Nem todos os arquivos têm metadados; use 'Atualizar metadados' ou processamento em lote."),
        },
            {}
        },
        {
            QStringLiteral("atalhos-uteis"),
            QStringLiteral("Atalhos"),
            {},
            shortcut_lines(QStringLiteral("pt_BR")),
            {}
        },
        {
            QStringLiteral("boas-praticas"),
            QStringLiteral("Boas Práticas"),
            {},
            {
            QStringLiteral("Faça um scan inicial em uma pasta pequena antes de operações maiores."),
            QStringLiteral("Salve estados e configurações antes de processos em lote."),
            QStringLiteral("Use filtros para focar apenas nos itens relevantes."),
        },
            {}
        },
        {
            QStringLiteral("logs-e-diagnostico"),
            QStringLiteral("Logs e diagnóstico"),
            {},
            {
            QStringLiteral("Os logs de execução podem ajudar a diagnosticar problemas; verifique o arquivo de log gerado pela aplicação em: ") + dataDir,
        },
            {}
        },
        {
            QStringLiteral("faq"),
            QStringLiteral("Perguntas frequentes (FAQ)"),
            {},
            {},
            {
        {
            QStringLiteral("Onde meus dados são salvos?"),
            {
            QStringLiteral("As tarefas e arquivos de configuração são armazenados no diretório: ") + dataDir,
            QStringLiteral("Consulte esse diretório para localizar arquivos de persistência e logs."),
        },
            {}
        },
    }
        },
        {
            QStringLiteral("suporte"),
            QStringLiteral("Como obter ajuda e suporte"),
            {},
            {
            QStringLiteral("Consulte a seção 'Sobre' dentro do aplicativo para informações oficiais e notas de versão."),
            QStringLiteral("Para problemas mais complexos, gere logs e envie-os ao suporte. Os arquivos de log estão em: ") + dataDir,
            QStringLiteral("Envie os arquivos de log e uma descrição detalhada do problema para o email de suporte: linceu_lighthouse@outlook.com."),
        },
            {}
        },
    };
}

}  // namespace source::ui::manual
