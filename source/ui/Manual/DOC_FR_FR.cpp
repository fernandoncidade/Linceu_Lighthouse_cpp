// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "DOC_FR_FR.h"

namespace source::ui::manual {

std::vector<ManualSection> doc_fr_fr() {
    const QString dataDir = data_dir();
    return {
        {
            QStringLiteral("nouvelles-fonctionnalites"),
            QStringLiteral("Nouvelles fonctionnalités"),
            {
                QStringLiteral("La version 2026.11.18.0 ajoute la détection automatique d'entropie anormale de Shannon pour signaler les fichiers potentiellement chiffrés, empaquetés ou obfusqués dans le Centre d'alertes et le score de risque, enrichit l'outil CLI avec l'entropie dans 'metadata' et les statistiques de taille dans 'scan', tout en accélérant la classification, le tri, les filtres et l'arrêt coopératif."),
                QStringLiteral("La version 2026.11.2.0 apporte une avancée majeure en performances de traitement, rendant l'analyse et la surveillance en temps réel plus de 30 fois plus rapides, tout en intégrant le Panneau de Filtres Résumé dans la fenêtre principale, la personnalisation de l'ordre d'insertion des lignes et un redimensionnement dynamique fluide sans espaces vides."),
                QStringLiteral("La version 2026.12.1.0 a introduit l'outil console autonome (linceu-lighthouse-cli), de nouveaux paramètres en ligne de commande pour l'application graphique, l'optimisation des ressources visuelles pour les écrans haute définition et la formalisation initiale de la licence (code source désormais publié sous GNU AGPLv3-only)."),
                QStringLiteral("Les instructions ci-dessous vous guident pour exploiter ces nouvelles fonctionnalités de façon sûre, prévisible et efficace au quotidien."),
            },
            {
                QStringLiteral("Détection automatique d'entropie anormale de Shannon (≥ 7,25 bits/octet) : signale les exécutables, scripts et fichiers texte ou code source surveillés à fort caractère aléatoire dans le Centre d'alertes et ajoute +15 points au score de risque."),
                QStringLiteral("Rapports CLI enrichis : 'metadata' affiche l'entropie de Shannon (texte, JSON et CSV) et 'scan' calcule les statistiques de distribution de taille des fichiers (moyenne, écart-type, min, max et asymétrie en JSON)."),
                QStringLiteral("Vitesse extrême d'analyse et de surveillance : accélération supérieure à 30x avec chargement par lots haute performance et écritures optimisées en base de données locale."),
                QStringLiteral("Panneau de Filtres Résumé : recherche instantanée, compteurs dynamiques d'événements par opération, filtre par extensions et raccourcis sur la fenêtre principale."),
                QStringLiteral("Contrôle d'Affichage des Filtres : activez ou désactivez le panneau résumé dans Paramètres > Filtres > Afficher le Panneau de Filtres Résumé."),
                QStringLiteral("Configuration de l'Ordre des Lignes : choisissez dans Paramètres > Ordre des Lignes si les nouveaux éléments apparaissent en haut ou en bas lors de l'analyse et de la surveillance."),
                QStringLiteral("Redimensionnement Dynamique Intelligent : largeur calculée en temps réel selon la longueur exacte des textes, maintenant le tableau parfaitement calé sans espaces superflus."),
                QStringLiteral("Bouton de Bascule Adaptatif : libellés contextuels automatiques ('Réduire/Développer le Panneau de Contrôle' ou 'Réduire/Développer le Panneau d'Actions')."),
                QStringLiteral("Messages d'Information à Disparition Automatique : les avis de nettoyage en haut du tableau s'estompent après 5 secondes, rétablissant le statut antérieur."),
                QStringLiteral("Utilitaire CLI autonome (linceu-lighthouse-cli.exe) : exécution en ligne de commande pour scan, surveillance temps réel, métadonnées PE, baseline et quarantaine."),
                QStringLiteral("Quarantaine et restauration intelligente avec sélecteur de dossier cible et contrôle cryptographique SHA-256."),
                QStringLiteral("Centre d'alertes avec tri par niveaux objectifs de risque et évaluation déterministe des règles."),
            },
            {
                {
                    QStringLiteral("Comment utiliser la détection d'entropie de Shannon et les nouvelles métriques CLI"),
                    {
                        QStringLiteral("Dans l'interface graphique, le moteur de sécurité calcule SHA-256 et l'entropie de Shannon en une seule passe ; les exécutables, scripts ou fichiers texte/code surveillés avec une entropie ≥ 7,25 bits/octet (et au moins 256 octets) déclenchent la règle entropia_anomala_payload (+15 points de risque : alta_entropia_shannon)."),
                        QStringLiteral("Ouvrez Configuration > Sécurité > Centre d'alertes pour prioriser les fichiers signalés pour forte entropie, pouvant révéler des binaires empaquetés, des charges obfusquées ou un chiffrement suspect."),
                        QStringLiteral("Dans le terminal, exécutez linceu-lighthouse-cli.exe metadata \"C:\\Chemin\\fichier.exe\" (ou --format json / csv) pour consulter les bits/octet, le pourcentage normalisé, les octets distincts et l'indicateur high_entropy."),
                        QStringLiteral("Exécutez linceu-lighthouse-cli.exe scan \"C:\\MesDonnees\" (ou avec --format json) pour consulter la moyenne, l'écart-type, le minimum et le maximum de taille des fichiers analysés (ainsi que l'asymétrie en JSON)."),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment utiliser le Panneau de Filtres Résumé"),
                    {
                        QStringLiteral("Sur le côté gauche de la fenêtre principale, juste au-dessus des boutons d'actions, utilisez le champ Recherche Rapide pour filtrer instantanément par nom ou chemin."),
                        QStringLiteral("Suivez dans les libellés d'opérations le décompte en direct des fichiers ajoutés, modifiés, supprimés, renommés, déplacés et analysés."),
                        QStringLiteral("Cochez ou décochez les cases d'opération pour filtrer immédiatement l'affichage du tableau sans perte de données."),
                        QStringLiteral("Saisissez des extensions dans le champ correspondant (ex : txt, log, doc) pour restreindre la liste des fichiers affichés."),
                        QStringLiteral("Utilisez Filtres Avancés pour ouvrir la boîte de dialogue complète ou Effacer les Filtres pour réinitialiser les filtres rapides."),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment configurer l'Ordre des Lignes dans le Tableau"),
                    {
                        QStringLiteral("Accédez au menu Paramètres > Ordre des Lignes."),
                        QStringLiteral("Pour l'Analyse (scan), choisissez si les nouveaux fichiers doivent apparaître en haut (plus récent en premier) ou en bas (plus récent en dernier)."),
                        QStringLiteral("Pour la Surveillance en temps réel, configurez indépendamment l'ordre d'insertion souhaité."),
                        QStringLiteral("Les préférences sont enregistrées automatiquement et conservées pour les sessions futures."),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment basculer et replier les panneaux latéraux"),
                    {
                        QStringLiteral("Cliquez sur le bouton vertical orienté sur le bord gauche pour replier les panneaux latéraux et agrandir l'espace du tableau."),
                        QStringLiteral("Lorsque le Panneau de Filtres Résumé est actif, le bouton affiche 'Réduire/Développer le Panneau de Contrôle'."),
                        QStringLiteral("Lorsque seul le Panneau d'Actions est visible, le bouton s'adapte en 'Réduire/Développer le Panneau d'Actions'."),
                        QStringLiteral("Le redimensionnement s'opère de façon harmonieuse et ajustée, optimisant l'affichage sans zones vides inutiles."),
                    },
                    {}
                },
                {
                    QStringLiteral("Flux recommandé pour la surveillance continue"),
                    {
                        QStringLiteral("1) Ajoutez les répertoires cibles et lancez une analyse initiale complète."),
                        QStringLiteral("2) Vérifiez que le tableau est alimenté et que l'état de l'interface est correct."),
                        QStringLiteral("3) Activez la surveillance continue pour capturer les nouveaux événements en temps réel."),
                        QStringLiteral("4) Utilisez des filtres pour réduire le bruit et accélérer les audits."),
                    },
                    {}
                },
                {
                    QStringLiteral("Utilisation sûre de pause, reprise et arrêt"),
                    {
                        QStringLiteral("Pendant les opérations longues, mettez en pause pour effectuer une revue intermédiaire."),
                        QStringLiteral("Reprenez uniquement après validation du jeu de données visible."),
                        QStringLiteral("Avant de fermer, arrêtez explicitement la surveillance/l'analyse et attendez la mise à jour finale d'état."),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment utiliser les Sessions en Temps Réel Asynchrones"),
                    {
                        QStringLiteral("Ouvrez Configuration > Sécurité > Sessions en temps réel."),
                        QStringLiteral("L'historique se charge en arrière-plan via un thread de travail dédié, maintenant l'interface parfaitement fluide même avec des milliers d'événements."),
                        QStringLiteral("Consultez les colonnes : Mis à jour le, Étiquette de session, Total d'événements, Répertoires surveillés et Identifiant de preuve."),
                        QStringLiteral("Survolez la colonne des répertoires pour afficher la liste complète des chemins lorsque la session comprend plusieurs dossiers."),
                        QStringLiteral("Cliquez sur Actualiser à tout moment pour interroger de nouveaux blocs d'événements sans fermer le dialogue."),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment utiliser la Quarantaine et Restauration Intelligente"),
                    {
                        QStringLiteral("Ouvrez Configuration > Sécurité > Quarantaine et restauration."),
                        QStringLiteral("Basculez entre les onglets Quarantaine (instantanés logiques dans SQLite avec DPAPI, sans supprimer ni bloquer le fichier d'origine) et Versions surveillées (instantanés de référence cryptographique)."),
                        QStringLiteral("La mise à jour du tableau est différentielle : l'arrivée de nouveaux éléments ne réinitialise ni votre sélection active ni votre défilement."),
                        QStringLiteral("Sélectionnez un fichier et utilisez Ouvrir le dossier sélectionné pour localiser son emplacement d'origine dans l'Explorateur Windows."),
                        QStringLiteral("Cliquez sur Restaurer la copie sélectionnée (ou Restaurer la version surveillée) pour choisir un dossier de destination sûr et récupérer le fichier vérifié avec validation d'intégrité."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("utilitaire-ligne-commande-cli"),
            QStringLiteral("Utilitaire de Ligne de Commande (CLI) et Automatisation"),
            {
                QStringLiteral("L'exécutable 'linceu-lighthouse-cli.exe' est l'outil console dédié de l'application, conçu pour fonctionner directement dans PowerShell, l'Invite de commandes (CMD), le Planificateur de tâches Windows (Task Scheduler) et les pipelines d'automatisation sans nécessiter d'interface graphique."),
                QStringLiteral("L'application de bureau (Linceu_Lighthouse.exe) et l'utilitaire CLI fonctionnent tous deux intégralement en local, partageant la même infrastructure cryptographique, le même moteur de règles de sécurité et la base SQLite locale située dans %LOCALAPPDATA%/LinceuLighthouse/monitoramento.db."),
            },
            {
                QStringLiteral("Syntaxe générale de la CLI : linceu-lighthouse-cli.exe <commande> [options]"),
                QStringLiteral("Commandes supportées : scan, monitor, metadata, baseline, alerts, quarantine et sessions."),
                QStringLiteral("Options globales : --format <text|json|csv>, --depth <n>, --risks-only, --duration <secondes>, --no-banner, --help et --version."),
                QStringLiteral("Paramètres de l'application graphique : Linceu_Lighthouse.exe [chemin], --dir <chemin>, --profile <nom>, --scan-only et --export <format> <fichier>."),
                QStringLiteral("Optimisation graphique : interface réactive et légère par suppression des icônes basse définition au profit de graphiques haute définition (High-DPI)."),
                QStringLiteral("Licence GNU AGPLv3-only (code ouvert) : liberté d'étudier, modifier et redistribuer le code source sous GNU AGPLv3 (les paquets officiels du Store restant régis par leur CLUF commercial)."),
            },
            {
                {
                    QStringLiteral("Comment lancer des scans depuis le terminal (scan)"),
                    {
                        QStringLiteral("La commande 'scan' catalogue et inspecte les fichiers dans le dossier cible, calculant les empreintes SHA-256, les statistiques de taille des fichiers (moyenne, écart-type, min, max et asymétrie en JSON) et le score de risque sans ouvrir de fenêtre."),
                        QStringLiteral("Scan simple : linceu-lighthouse-cli.exe scan \"C:\\MesDonnees\""),
                        QStringLiteral("Scan avec profondeur limitée et sortie JSON : linceu-lighthouse-cli.exe scan \"C:\\MesDonnees\" --depth 2 --format json"),
                        QStringLiteral("Scan ciblant uniquement les éléments à risque : linceu-lighthouse-cli.exe scan \"C:\\MesDonnees\" --risks-only"),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment surveiller en temps réel dans la console (monitor)"),
                    {
                        QStringLiteral("La commande 'monitor' observe les modifications du système de fichiers en continu via les API natives de Windows."),
                        QStringLiteral("Surveillance continue : linceu-lighthouse-cli.exe monitor \"C:\\inetpub\\wwwroot\""),
                        QStringLiteral("Surveillance avec durée programmée (ex. 1 heure) : linceu-lighthouse-cli.exe monitor \"D:\\Donnees\" --duration 3600"),
                        QStringLiteral("Appuyez sur Ctrl+C à tout moment pour clore la session en toute sécurité."),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment inspecter les métadonnées et signatures PE (metadata)"),
                    {
                        QStringLiteral("La commande 'metadata' extrait les détails techniques approfondis des exécutables (architecture, sections, horodatages et signatures Authenticode), ainsi que l'entropie de Shannon (bits/octet, pourcentage, octets distincts et indicateur de forte entropie en texte, JSON et CSV)."),
                        QStringLiteral("Exemple : linceu-lighthouse-cli.exe metadata \"C:\\Windows\\notepad.exe\""),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment auditer les dérives de référence (baseline)"),
                    {
                        QStringLiteral("La commande 'baseline' détecte les écarts (drift) en comparant l'état réel sur le disque à l'état cryptographique consigné dans SQLite."),
                        QStringLiteral("Auditer les dérives : linceu-lighthouse-cli.exe baseline \"C:\\Configurations\""),
                        QStringLiteral("Créer ou mettre à jour la ligne de base : linceu-lighthouse-cli.exe baseline \"C:\\Configurations\" --update"),
                    },
                    {}
                },
                {
                    QStringLiteral("Comment gérer alertes et quarantaine en console (alerts et quarantine)"),
                    {
                        QStringLiteral("Consulter l'historique des alertes de sécurité : linceu-lighthouse-cli.exe alerts --format json"),
                        QStringLiteral("Lister les instantanés en quarantaine logique : linceu-lighthouse-cli.exe quarantine list"),
                        QStringLiteral("Restaurer un instantané de quarantaine logique avec contrôle SHA-256 : linceu-lighthouse-cli.exe quarantine restore <id> \"C:\\DestinationSure\""),
                    },
                    {}
                },
                {
                    QStringLiteral("Paramètres utiles pour l'application graphique (Linceu_Lighthouse.exe)"),
                    {
                        QStringLiteral("Ouverture directe sur un dossier : Linceu_Lighthouse.exe \"D:\\Projets\""),
                        QStringLiteral("Chargement immédiat d'un profil : Linceu_Lighthouse.exe --profile \"AuditWeb\""),
                        QStringLiteral("Exécution de scan silencieux et export instantané : Linceu_Lighthouse.exe --dir \"C:\\Donnees\" --scan-only --export xlsx rapport.xlsx"),
                        QStringLiteral("Gestion de l'accélération graphique OpenGL via la variable LINCEU_OPENGL_MODE (auto, desktop, angle, software)."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("ouvrir-fichiers-mime-dates-dossiers"),
            QStringLiteral("Ouverture des fichiers, MIME et dates des dossiers"),
            {
                QStringLiteral("Le tableau peut désormais aider à ouvrir les éléments signalés même lorsqu'il ne s'agit pas de fichiers texte. Avec Ouvrir ou un double-clic sur une ligne de fichier, l'application essaie l'application par défaut de Windows et peut proposer d'autres choix compatibles."),
                QStringLiteral("La colonne MIME affiche le type réel du contenu dans une forme lisible selon la langue actuelle, tout en conservant l'identifiant original entre parenthèses pour l'audit. Les colonnes Date de création, Date de modification et Date d'accès sont également renseignées pour les dossiers, sous-dossiers et répertoires enfants pendant l'analyse."),
            },
            {
                QStringLiteral("Utilisez Ouvrir ou le double-clic pour ouvrir documents, images, vidéos, feuilles de calcul, exécutables, archives et autres types reconnus par le système."),
                QStringLiteral("Lorsque Windows indique plusieurs options, choisissez l'application souhaitée dans la fenêtre de sélection."),
                QStringLiteral("Activez la colonne MIME pour vérifier la famille et le sous-type de contenu détectés."),
                QStringLiteral("Activez les trois colonnes de date pour auditer la création, la modification et l'accès aux dossiers et fichiers."),
            },
            {
                {
                    QStringLiteral("Ouvrir tout type de fichier"),
                    {
                        QStringLiteral("1) Sélectionnez une ligne représentant un fichier existant."),
                        QStringLiteral("2) Double-cliquez dessus ou utilisez l'action Ouvrir."),
                        QStringLiteral("3) Si une fenêtre de choix apparaît, sélectionnez l'application souhaitée et confirmez."),
                        QStringLiteral("4) Si l'élément est un dossier, utilisez l'action d'ouverture de dossier pour y accéder dans l'Explorateur de fichiers."),
                    },
                    {}
                },
                {
                    QStringLiteral("Lire la colonne MIME"),
                    {
                        QStringLiteral("La première partie indique la famille du contenu, comme Texte, Image, Vidéo, Audio ou Application."),
                        QStringLiteral("La deuxième partie indique le sous-type en langage simple, comme PDF, PNG, ZIP ou Texte brut."),
                        QStringLiteral("Le texte entre parenthèses conserve l'identifiant original, par exemple text/plain ou application/pdf."),
                    },
                    {}
                },
                {
                    QStringLiteral("Vérifier les dates des dossiers et sous-dossiers"),
                    {
                        QStringLiteral("1) Ouvrez le menu des colonnes et activez Date de création, Date de modification et Date d'accès."),
                        QStringLiteral("2) Lancez une nouvelle analyse sur le répertoire choisi."),
                        QStringLiteral("3) Triez ou filtrez le tableau pour examiner les dossiers enfants et les répertoires plus profonds."),
                        QStringLiteral("4) Utilisez ces dates pour comparer les changements récents aux événements enregistrés."),
                    },
                    {}
                },
                {
                    QStringLiteral("Si un fichier ne s'ouvre pas"),
                    {
                        QStringLiteral("Vérifiez que le chemin existe toujours et que vous disposez du droit de lecture."),
                        QStringLiteral("Vérifiez qu'une application est associée à ce type de fichier dans Windows."),
                        QStringLiteral("Si nécessaire, choisissez manuellement une autre application compatible dans la fenêtre de sélection."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("operation-grand-volume"),
            QStringLiteral("Exploitation en grand volume"),
            {
                QStringLiteral("Quand de nombreux fichiers changent en séquence, travaillez par cycles courts : capturer, vérifier, filtrer et exporter."),
            },
            {
                QStringLiteral("Triez par date/événement pour prioriser les changements récents."),
                QStringLiteral("Appliquez des filtres par type/répertoire avant l'export."),
                QStringLiteral("Utilisez des pauses stratégiques pour créer des points de contrôle clairs."),
            },
            {
                {
                    QStringLiteral("Changement de langue en activité intense"),
                    {
                        QStringLiteral("Le changement de langue est possible en surveillance active, mais une pause est recommandée lors de validations visuelles critiques."),
                        QStringLiteral("Après changement, vérifiez les textes des menus, en-têtes du tableau, aide et statistiques."),
                    },
                    {}
                },
                {
                    QStringLiteral("Validation rapide de stabilité"),
                    {
                        QStringLiteral("Vérifiez que de nouveaux événements apparaissent toujours après reprise de la surveillance."),
                        QStringLiteral("Confirmez que les libellés d'état et de progression changent correctement selon les états."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("ressources-complementaires-usage"),
            QStringLiteral("Ressources d'usage complémentaires"),
            {
                QStringLiteral("Cette version ajoute aussi des ressources pratiques pour l'usage quotidien : popup de sécurité configurable, classification d'événements affinée et ouverture des statistiques avec contrôle de cohérence."),
            },
            {
                QStringLiteral("Contrôles du popup de sécurité : seuil minimal, nombre maximal de lignes et intervalle entre alertes."),
                QStringLiteral("Séparation plus claire entre événements Renommé et Déplacé pour l'audit."),
                QStringLiteral("Flux statistiques plus cohérent lorsque des écritures sont encore en attente."),
            },
            {
                {
                    QStringLiteral("Configurer le popup de sécurité"),
                    {
                        QStringLiteral("Ouvrez le menu Sécurité puis la configuration du popup/des notifications."),
                        QStringLiteral("Définissez le seuil minimal de déclenchement des alertes."),
                        QStringLiteral("Réglez le nombre maximal de lignes affichées par popup."),
                        QStringLiteral("Configurez l'intervalle entre alertes puis enregistrez les préférences."),
                    },
                    {}
                },
                {
                    QStringLiteral("Interpréter Renommé vs Déplacé"),
                    {
                        QStringLiteral("Renommé : même répertoire, seul le nom change."),
                        QStringLiteral("Déplacé : changement de répertoire, avec ou sans changement de nom."),
                        QStringLiteral("Pour l'audit, filtrez par Événement et vérifiez les chemins source/destination dans le panneau de détails."),
                    },
                    {}
                },
                {
                    QStringLiteral("Ouvrir les statistiques avec des données stables"),
                    {
                        QStringLiteral("Terminez les opérations lourdes ou mettez en pause avant d'ouvrir les statistiques."),
                        QStringLiteral("Après ouverture, vérifiez l'absence d'états de traitement en attente."),
                        QStringLiteral("En cas d'écart ponctuel, fermez puis rouvrez après stabilisation du traitement."),
                    },
                    {}
                },
                {
                    QStringLiteral("Mode de rendu avancé (optionnel)"),
                    {
                        QStringLiteral("En cas de problème de compatibilité graphique, définissez LINCEU_OPENGL_MODE avant le lancement."),
                        QStringLiteral("Valeurs acceptées : auto, desktop, angle et software."),
                        QStringLiteral("Utilisez software uniquement pour le diagnostic, car les performances peuvent diminuer."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("flux-operationnel-menus-actualises"),
            QStringLiteral("Flux opérationnel des menus actualisés"),
            {
                QStringLiteral("Les menus Fichier, Configuration et Options couvrent désormais le cycle complet : choisir les répertoires, démarrer ou suspendre l'analyse, préparer le tableau, configurer les statistiques, exporter les données et consulter la sécurité."),
            },
            {
                QStringLiteral("Utilisez Fichier > Sélectionner un répertoire ou Ctrl+Shift+O avant l'analyse initiale."),
                QStringLiteral("Utilisez Fichier > Démarrer/Arrêter ou Ctrl+R pour contrôler l'analyse, et Fichier > Pause ou Ctrl+P pour créer un point de revue sans effacer l'état courant."),
                QStringLiteral("Utilisez Configuration > Filtres, Colonnes et Colonnes colorées avant l'export ou les statistiques afin de ne garder que les données pertinentes."),
                QStringLiteral("Utilisez Options > Manuel pour rouvrir ces instructions sans redémarrer l'application."),
            },
            {
                {
                    QStringLiteral("Séquence recommandée"),
                    {
                        QStringLiteral("1. Sélectionnez un répertoire et lancez l'analyse initiale."),
                        QStringLiteral("2. Réglez filtres, colonnes et couleurs pour garder visibles les données utiles."),
                        QStringLiteral("3. Ouvrez Configuration > Statistiques > Tracer les graphiques et choisissez les graphiques nécessaires à l'audit."),
                        QStringLiteral("4. Ouvrez Fichier > Statistiques ou appuyez sur Ctrl+G pour générer l'analyse visuelle."),
                        QStringLiteral("5. Exportez seulement après avoir confirmé que tableau et graphiques montrent le périmètre voulu."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("utiliser-menu-statistiques-graphiques"),
            QStringLiteral("Utiliser Configuration > Statistiques > Tracer les graphiques"),
            {
                QStringLiteral("Ce sous-menu contrôle les graphiques générés dans la fenêtre Statistiques. Les éléments cochés sont enregistrés dans statistics_charts_config.json dans le dossier persistant de l'application et réutilisés aux ouvertures suivantes."),
            },
            {
                QStringLiteral("Cochez uniquement les graphiques à générer pour réduire le temps de traitement et garder la fenêtre lisible."),
                QStringLiteral("Décochez les graphiques lourds ou inutiles pendant l'analyse d'un grand nombre d'événements."),
                QStringLiteral("Après modification, ouvrez Fichier > Statistiques ou appuyez sur Ctrl+G pour générer la fenêtre avec le jeu choisi."),
            },
            {
                {
                    QStringLiteral("Choisir les groupes de graphiques"),
                    {
                        QStringLiteral("Utilisez Camembert, Barres, Pareto et Distributions pour comparer volumes par type, taille ou opération."),
                        QStringLiteral("Utilisez Chronologie, Opérations par jour, Semaine/Heure et Heatmap pour étudier la concentration temporelle."),
                        QStringLiteral("Utilisez Sankey, Événement par répertoire et Type par répertoire pour identifier les flux entre opération, type de fichier et dossier surveillé."),
                        QStringLiteral("Utilisez Arbre de répertoires pour repérer les niveaux de dossier les plus actifs."),
                        QStringLiteral("Utilisez Scatter, Radar et Dotplot pour comparer tailles, fréquence et distribution des opérations."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("utiliser-fenetre-statistiques"),
            QStringLiteral("Utiliser la fenêtre Statistiques"),
            {
                QStringLiteral("La fenêtre Statistiques lit la base de surveillance et affiche les graphiques sélectionnés. Ouvrez-la seulement lorsque le tableau contient des données ; pendant les analyses lourdes, attendez la stabilisation de l'état avant d'actualiser."),
            },
            {
                QStringLiteral("Utilisez le panneau Sélectionner les graphiques pour afficher ou masquer des graphiques dans la session courante."),
                QStringLiteral("Utilisez Tout sélectionner pour activer tous les graphiques disponibles."),
                QStringLiteral("Utilisez Enregistrer la sélection pour exporter uniquement les graphiques cochés en PNG."),
                QStringLiteral("Utilisez Tout enregistrer pour exporter tous les graphiques générés vers un dossier horodaté."),
                QStringLiteral("Utilisez Actualiser après de nouveaux événements, des changements de filtres ou une modification du menu de sélection."),
                QStringLiteral("Masquez le panneau de sélection lorsque vous avez besoin de plus d'espace pour comparer les onglets et détails visuels."),
            },
            {}
        },
        {
            QStringLiteral("utiliser-menu-securite"),
            QStringLiteral("Utiliser Configuration > Sécurité"),
            {
                QStringLiteral("Le sous-menu Sécurité réunit ressources d'audit, suivi des sessions en temps réel, quarantaine, restauration, références cryptographiques et paquets de preuve. Utilisez-le après avoir configuré les répertoires et de préférence après une analyse initiale."),
            },
            {},
            {
                {
                    QStringLiteral("Profils et multi-répertoire"),
                    {
                        QStringLiteral("Ouvrez Configuration > Sécurité > Profils et multi-répertoire pour gérer le profil actif."),
                        QStringLiteral("Utilisez Ajouter un répertoire pour inclure un autre dossier et Supprimer la sélection pour retirer le dossier surligné."),
                        QStringLiteral("Modifiez le nom du profil puis cliquez Enregistrer le profil pour identifier l'ensemble surveillé."),
                        QStringLiteral("Cliquez Actualiser pour recharger le répertoire principal, le nombre de répertoires et le profil actif."),
                    },
                    {}
                },
                {
                    QStringLiteral("Centre d'alertes en temps réel"),
                    {
                        QStringLiteral("Ouvrez Configuration > Sécurité > Centre d'alertes pour examiner les événements classés par niveaux de risque : Faible, Moyen, Élevé et Critique."),
                        QStringLiteral("Consultez le résumé de l'alerte, les règles déclenchées (y compris l'entropie anormale pour les fichiers potentiellement empaquetés, obfusqués ou chiffrés, ajoutant +15 points au score de risque), le chemin, le nom de fichier, la session associée et l'identifiant de preuve."),
                        QStringLiteral("Traitez les alertes Critiques ou Élevées en priorité avant les événements courants dans le tableau principal."),
                        QStringLiteral("Cliquez sur Actualiser pour interroger de nouvelles alertes sans interrompre la surveillance active."),
                    },
                    {}
                },
                {
                    QStringLiteral("Sessions en temps réel asynchrones"),
                    {
                        QStringLiteral("Ouvrez Configuration > Sécurité > Sessions en temps réel pour inspecter les blocs d'activité du système de fichiers."),
                        QStringLiteral("Le chargement s'exécute en arrière-plan via un thread de travail dédié, évitant tout gel ou ralentissement visuel même sur de volumineuses bases historiques."),
                        QStringLiteral("Consultez l'horodatage, le libellé convivial de session, le total d'événements, le résumé des répertoires et l'identifiant unique."),
                        QStringLiteral("Survolez la colonne des répertoires pour visualiser la liste complète des chemins lorsqu'une session implique plusieurs dossiers."),
                        QStringLiteral("Utilisez Actualiser pour charger de nouvelles sessions incrémentales pendant la surveillance continue."),
                    },
                    {}
                },
                {
                    QStringLiteral("Quarantaine et restauration intelligente"),
                    {
                        QStringLiteral("Ouvrez Configuration > Sécurité > Quarantaine et restauration pour accéder aux onglets Quarantaine et Versions surveillées."),
                        QStringLiteral("Les tableaux utilisent une synchronisation différentielle sans scintillement : votre sélection active, le tri et la position de défilement restent stables lors des actualisations."),
                        QStringLiteral("Dans l'onglet Quarantaine, sélectionnez un instantané en quarantaine logique et utilisez Ouvrir le dossier sélectionné pour inspecter son chemin d'origine dans l'Explorateur Windows."),
                        QStringLiteral("Cliquez sur Restaurer la copie sélectionnée pour ouvrir la boîte de dialogue de choix de destination : restaurez vers l'emplacement d'origine ou choisissez un dossier sécurisé pour analyse."),
                        QStringLiteral("Dans l'onglet Versions surveillées, sélectionnez un instantané de référence cryptographique et cliquez sur Restaurer la version surveillée pour le récupérer."),
                        QStringLiteral("Le système valide l'intégrité cryptographique SHA-256 et affiche une confirmation immédiate de succès après restauration."),
                    },
                    {}
                },
                {
                    QStringLiteral("Paquet de preuve et audit"),
                    {
                        QStringLiteral("Ouvrez Configuration > Sécurité > Paquet de preuve pour exporter un ensemble d'audit structuré."),
                        QStringLiteral("Choisissez le dossier de destination, cliquez sur Exporter maintenant et examinez le paquet généré contenant les références cryptographiques et les journaux structurés."),
                        QStringLiteral("Utilisez Effacer la base de sécurité uniquement après avoir exporté vos preuves et confirmé que l'historique antérieur n'est plus nécessaire."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("utiliser-notifications-export"),
            QStringLiteral("Utiliser notifications et options d'exportation"),
            {
                QStringLiteral("Les notifications de sécurité et les options d'exportation aident à contrôler le volume d'information, la fréquence des alertes et la forme des données enregistrées."),
            },
            {
                QStringLiteral("Ouvrez Configuration > Sécurité > Notifications pour activer les résumés de pied/statut ou configurer les types de popup."),
                QStringLiteral("Dans les popups d'alertes, sessions ou quarantaine, réglez Activer ce popup, Déclencher à, Nombre maximal de lignes et Cooldown entre popups."),
                QStringLiteral("Ouvrez Configuration > Options d'exportation pour choisir si le fichier respecte les colonnes actives, filtres actifs ou lignes sélectionnées."),
                QStringLiteral("Utilisez Réinitialiser les options d'exportation pour revenir au comportement standard avant de générer CSV, TXT, JSON, XML, DB, XLSX ou paquets de preuve."),
            },
            {}
        },
        {
            QStringLiteral("vue-generale"),
            QStringLiteral("Vue d'ensemble"),
            {
            QStringLiteral("Linceu Lighthouse vous aide à inspecter, surveiller et analyser des fichiers et dossiers à travers plusieurs emplacements de votre ordinateur. Il centralise les informations des éléments et fournit des outils pour filtrer, générer des statistiques et extraire les métadonnées."),
        },
            {},
            {}
        },
        {
            QStringLiteral("ecran-principal"),
            QStringLiteral("Écran principal — Éléments"),
            {},
            {
            QStringLiteral("𝐁𝐚𝐫𝐫𝐞 𝐝'𝐨𝐮𝐭𝐢𝐥𝐬: Accès rapide à : Ajouter un répertoire, Démarrer l'analyse, Arrêter, Actualiser et Préférences."),
            QStringLiteral("𝐒é𝐥𝐞𝐜𝐭𝐞𝐮𝐫 𝐝𝐞 𝐫é𝐩𝐞𝐫𝐭𝐨𝐢𝐫𝐞𝐬: Zone pour ajouter, supprimer ou basculer les dossiers surveillés."),
            QStringLiteral("𝐓𝐚𝐛𝐥𝐞 𝐝𝐞𝐬 é𝐥é𝐦𝐞𝐧𝐭𝐬: Liste centrale avec colonnes (Nom, Type, Taille, Date, Événement) supportant tri et filtre."),
            QStringLiteral("𝐏𝐚𝐧𝐧𝐞𝐚𝐮 𝐝𝐞 𝐝é𝐭𝐚𝐢𝐥𝐬: Affiche les métadonnées et actions rapides pour l'élément sélectionné."),
            QStringLiteral("𝐌𝐞𝐬𝐬𝐚𝐠𝐞𝐬 & 𝐩𝐫𝐨𝐠𝐫𝐞𝐬𝐬𝐢𝐨𝐧: Affiche notifications, journaux d'opération et barres de progression."),
            QStringLiteral("𝐒𝐭𝐚𝐭𝐢𝐬𝐭𝐢𝐪𝐮𝐞𝐬: Zone pour graphiques et rapports générés à partir des données collectées."),
        },
            {}
        },
        {
            QStringLiteral("demarrage"),
            QStringLiteral("Commencer"),
            {},
            {
            QStringLiteral("Ouvrez l'application via le raccourci ou l'exécutable."),
            QStringLiteral("Cliquez sur 𝐀𝐣𝐨𝐮𝐭𝐞𝐫 𝐮𝐧 𝐫é𝐩𝐞𝐫𝐭𝐨𝐢𝐫𝐞 et choisissez le dossier à surveiller."),
            QStringLiteral("Lancez une analyse initiale avec 𝐃é𝐦𝐚𝐫𝐫𝐞𝐫/𝐀𝐧𝐚𝐥𝐲𝐬𝐞𝐫."),
            QStringLiteral("Patientez ; les éléments apparaîtront avec les métadonnées disponibles."),
            QStringLiteral("Activez 𝐒𝐮𝐫𝐯𝐞𝐢𝐥𝐥𝐚𝐧𝐜𝐞 𝐜𝐨𝐧𝐭𝐢𝐧𝐮𝐞 pour détecter les changements automatiquement."),
        },
            {}
        },
        {
            QStringLiteral("modes-fonctionnement"),
            QStringLiteral("Modes de fonctionnement"),
            {},
            {
            QStringLiteral("𝐀𝐧𝐚𝐥𝐲𝐬𝐞 𝐮𝐧𝐢𝐪𝐮𝐞: Vérification immédiate du/des dossier(s) sélectionné(s)."),
            QStringLiteral("𝐒𝐮𝐫𝐯𝐞𝐢𝐥𝐥𝐚𝐧𝐜𝐞 𝐜𝐨𝐧𝐭𝐢𝐧𝐮𝐞: Surveillance des changements en temps réel et mise à jour automatique de la table."),
            QStringLiteral("𝐓𝐫𝐚𝐢𝐭𝐞𝐦𝐞𝐧𝐭 𝐩𝐚𝐫 𝐥𝐨𝐭𝐬: Extraction de métadonnées ou exécution d'actions sur plusieurs fichiers simultanément."),
        },
            {}
        },
        {
            QStringLiteral("comprendre-table"),
            QStringLiteral("Comprendre la table des éléments"),
            {
            QStringLiteral("Chaque colonne représente une propriété de l'élément. Utilisez le tri, les filtres et la sélection pour trouver et inspecter efficacement les éléments."),
        },
            {
            QStringLiteral("𝐍𝐨𝐦: Nom du fichier ou dossier ; double-clic pour ouvrir."),
            QStringLiteral("𝐓𝐲𝐩𝐞: Type détecté (image, vidéo, document, dossier)."),
            QStringLiteral("𝐓𝐚𝐢𝐥𝐥𝐞: Affiché en unités lisibles (KB/MB/GB)."),
            QStringLiteral("𝐃𝐚𝐭𝐞: Date de la dernière modification ou de l'événement enregistré."),
            QStringLiteral("É𝐯é𝐧𝐞𝐦𝐞𝐧𝐭: Action détectée (créé, modifié, déplacé, supprimé)."),
        },
            {}
        },
        {
            QStringLiteral("panneau-details"),
            QStringLiteral("Panneau de détails et métadonnées"),
            {
            QStringLiteral("La sélection d'un élément affiche les métadonnées pertinentes et des actions rapides (ouvrir dossier, copier le chemin, actualiser les métadonnées)."),
        },
            {
            QStringLiteral("𝐂𝐡𝐞𝐦𝐢𝐧 𝐜𝐨𝐦𝐩𝐥𝐞𝐭: Emplacement du fichier sur le disque."),
            QStringLiteral("𝐀𝐮𝐭𝐞𝐮𝐫 / 𝐂𝐫é𝐚𝐭𝐞𝐮𝐫: Si présent dans les métadonnées."),
            QStringLiteral("𝐃𝐢𝐦𝐞𝐧𝐬𝐢𝐨𝐧𝐬: Pour les images (largeur × hauteur)."),
            QStringLiteral("𝐃𝐮𝐫é𝐞: Pour les fichiers audio/vidéo."),
            QStringLiteral("𝐃é𝐛𝐢𝐭: Pour les médias, si disponible."),
            QStringLiteral("𝐏𝐞𝐫𝐦𝐢𝐬𝐬𝐢𝐨𝐧𝐬: Indique la protection ou les restrictions d'écriture."),
        },
            {}
        },
        {
            QStringLiteral("actions-fichiers"),
            QStringLiteral("Actions sur les fichiers"),
            {},
            {
            QStringLiteral("𝐎𝐮𝐯𝐫𝐢𝐫: Ouvrir avec l'application par défaut du système (double-clic ou bouton Ouvrir)."),
            QStringLiteral("𝐂𝐨𝐩𝐢𝐞𝐫 / 𝐃é𝐩𝐥𝐚𝐜𝐞𝐫: Utilisez copier/coller ou glisser-déposer pour déplacer des fichiers entre dossiers."),
            QStringLiteral("𝐑𝐞𝐧𝐨𝐦𝐦𝐞𝐫 / 𝐒𝐮𝐩𝐩𝐫𝐢𝐦𝐞𝐫: Utilisez le menu contextuel ; les actions permanentes nécessitent une confirmation."),
            QStringLiteral("𝐑𝐞𝐬𝐭𝐚𝐮𝐫𝐞𝐫: Lorsque disponible, récupérer les suppressions récentes via la fonction de restauration."),
            QStringLiteral("𝐏𝐫𝐨𝐩𝐫𝐢é𝐭é𝐬: Voir les métadonnées complètes et l'historique des événements du fichier."),
        },
            {}
        },
        {
            QStringLiteral("recherche-filtres"),
            QStringLiteral("Recherche et filtres"),
            {},
            {
            QStringLiteral("𝐑𝐞𝐜𝐡𝐞𝐫𝐜𝐡𝐞: Utilisez la zone de recherche pour trouver des éléments par nom ou terme."),
            QStringLiteral("𝐅𝐢𝐥𝐭𝐫𝐞𝐬: Appliquez des filtres par type, taille, date ou événement pour affiner les résultats."),
            QStringLiteral("𝐂𝐨𝐦𝐛𝐢𝐧𝐞𝐫 𝐥𝐞𝐬 𝐟𝐢𝐥𝐭𝐫𝐞𝐬: Combinez plusieurs filtres pour des résultats précis."),
        },
            {}
        },
        {
            QStringLiteral("sauvegarder-restaurer"),
            QStringLiteral("Sauvegarder et restaurer la vue"),
            {},
            {
            QStringLiteral("𝐒𝐚𝐮𝐯𝐞𝐠𝐚𝐫𝐝𝐞𝐫 𝐥'é𝐭𝐚𝐭: Enregistrez la disposition actuelle des colonnes et les filtres comme profil."),
            QStringLiteral("𝐑𝐞𝐬𝐭𝐚𝐮𝐫𝐞𝐫 𝐥'é𝐭𝐚𝐭: Chargez un profil enregistré pour retrouver la disposition et les filtres."),
        },
            {}
        },
        {
            QStringLiteral("traitement-lots"),
            QStringLiteral("Traitement par lots"),
            {
            QStringLiteral("Sélectionnez plusieurs éléments pour extraire des métadonnées ou effectuer des actions par lots. La progression et les contrôles permettent de mettre en pause ou d'annuler."),
        },
            {
            QStringLiteral("𝐃é𝐦𝐚𝐫𝐫𝐞𝐫 𝐥'𝐞𝐱𝐭𝐫𝐚𝐜𝐭𝐢𝐨𝐧: Choisissez des éléments et lancez l'extraction des métadonnées par lot."),
            QStringLiteral("𝐒𝐮𝐫𝐯𝐞𝐢𝐥𝐥𝐞𝐫 𝐥𝐚 𝐩𝐫𝐨𝐠𝐫𝐞𝐬𝐬𝐢𝐨𝐧: Suivez via la barre de progression et le panneau de messages."),
            QStringLiteral("𝐏𝐚𝐮𝐬𝐞/𝐀𝐧𝐧𝐮𝐥𝐞𝐫: Utilisez les contrôles pour interrompre le traitement."),
        },
            {}
        },
        {
            QStringLiteral("rapports-statistiques"),
            QStringLiteral("Rapports et statistiques"),
            {
            QStringLiteral("La section statistiques produit des graphiques sur les types de fichiers, l'utilisation du disque et les tendances d'événements. Exportez images ou CSV pour une analyse externe."),
        },
            {
            QStringLiteral("𝐆é𝐧é𝐫𝐞𝐫 𝐝𝐞𝐬 𝐠𝐫𝐚𝐩𝐡𝐢𝐪𝐮𝐞𝐬: Sélectionnez des métriques pour visualiser des distributions et tendances."),
            QStringLiteral("𝐄𝐱𝐩𝐨𝐫𝐭𝐞𝐫: Enregistrez les graphiques en images ou exportez les données en CSV."),
        },
            {}
        },
        {
            QStringLiteral("monitorage-evenements"),
            QStringLiteral("Surveillance des événements"),
            {},
            {
            QStringLiteral("𝐓𝐲𝐩𝐞𝐬 𝐝'é𝐯é𝐧𝐞𝐦𝐞𝐧𝐭𝐬: Création, modification, suppression et déplacement."),
            QStringLiteral("𝐕𝐮𝐞 𝐭𝐞𝐦𝐩𝐬 𝐫é𝐞𝐥: Les événements récents sont mis en évidence pour une inspection rapide."),
            QStringLiteral("𝐍𝐨𝐭𝐢𝐟𝐢𝐜𝐚𝐭𝐢𝐨𝐧𝐬: Configurez des alertes visuelles ou sonores dans Préférences."),
        },
            {}
        },
        {
            QStringLiteral("preferences-fr"),
            QStringLiteral("Préférences"),
            {
            QStringLiteral("Ajustez la langue, le comportement d'analyse, les notifications et les mises à jour. Vérifiez ces options après l'installation."),
        },
            {
            QStringLiteral("𝐋𝐚𝐧𝐠𝐮𝐞: Choisissez la langue de l'interface."),
            QStringLiteral("𝐀𝐧𝐚𝐥𝐲𝐬𝐞: Configurez la fréquence, la profondeur et les exclusions."),
            QStringLiteral("𝐍𝐨𝐭𝐢𝐟𝐢𝐜𝐚𝐭𝐢𝐨𝐧𝐬: Activez ou désactivez les alertes."),
            QStringLiteral("𝐌𝐢𝐬𝐞𝐬 à 𝐣𝐨𝐮𝐫: Choisissez vérification automatique ou manuelle."),
        },
            {}
        },
        {
            QStringLiteral("problemes-communs-fr"),
            QStringLiteral("Problèmes courants et solutions"),
            {},
            {
            QStringLiteral("𝐀𝐧𝐚𝐥𝐲𝐬𝐞 𝐛𝐥𝐨𝐪𝐮é𝐞 𝐨𝐮 𝐞𝐫𝐫𝐞𝐮𝐫: Patientez ; si cela persiste, redémarrez l'analyse ou l'application."),
            QStringLiteral("É𝐥é𝐦𝐞𝐧𝐭𝐬 𝐦𝐚𝐧𝐪𝐮𝐚𝐧𝐭𝐬: Vérifiez que le dossier a été ajouté et que l'application dispose des droits de lecture."),
            QStringLiteral("𝐈𝐦𝐩𝐨𝐬𝐬𝐢𝐛𝐥𝐞 𝐝'𝐨𝐮𝐯𝐫𝐢𝐫: Assurez-vous qu'une application est associée au type de fichier."),
            QStringLiteral("𝐌é𝐭𝐚𝐝𝐨𝐧𝐧é𝐞𝐬 𝐦𝐚𝐧𝐪𝐮𝐚𝐧𝐭𝐞𝐬: Tous les fichiers n'incluent pas de métadonnées ; essayez d'actualiser ou de traiter par lots."),
        },
            {}
        },
        {
            QStringLiteral("raccourcis-fr"),
            QStringLiteral("Raccourcis"),
            {},
            shortcut_lines(QStringLiteral("fr_FR")),
            {}
        },
        {
            QStringLiteral("bonnes-pratiques-fr"),
            QStringLiteral("Bonnes pratiques"),
            {},
            {
            QStringLiteral("Effectuez une première analyse sur un petit dossier avant les opérations volumineuses."),
            QStringLiteral("Sauvegardez états et configurations avant les traitements par lots."),
            QStringLiteral("Utilisez des filtres pour vous concentrer sur les éléments pertinents."),
        },
            {}
        },
        {
            QStringLiteral("logs-diagnostic-fr"),
            QStringLiteral("Journaux et diagnostic"),
            {},
            {
            QStringLiteral("Les journaux de l'application peuvent aider à diagnostiquer les problèmes ; consultez le fichier journal généré par l'application ici : ") + dataDir,
        },
            {}
        },
        {
            QStringLiteral("faq-fr"),
            QStringLiteral("Questions fréquentes (FAQ)"),
            {},
            {},
            {
        {
            QStringLiteral("Où mes données sont-elles enregistrées ?"),
            {
            QStringLiteral("Les tâches et fichiers de configuration sont stockés dans : ") + dataDir,
            QStringLiteral("Consultez ce répertoire pour trouver les fichiers de persistance et les journaux."),
        },
            {}
        },
    }
        },
        {
            QStringLiteral("support-fr"),
            QStringLiteral("Comment obtenir de l'aide et du support"),
            {},
            {
            QStringLiteral("Consultez la section À propos dans l'application pour les informations officielles et les notes de version."),
            QStringLiteral("Pour les problèmes complexes, générez des journaux et envoyez-les au support. Les fichiers journaux se trouvent ici : ") + dataDir,
            QStringLiteral("Envoyez les journaux et une description détaillée du problème à l'email de support : linceu_lighthouse@outlook.com."),
        },
            {}
        },
    };
}

}  // namespace source::ui::manual
