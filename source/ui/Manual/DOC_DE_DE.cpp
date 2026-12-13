// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (C) 2025-2026 Fernando Nillsson Cidade

#include "DOC_DE_DE.h"

namespace source::ui::manual {

std::vector<ManualSection> doc_de_de() {
    const QString dataDir = data_dir();
    return {
        {
            QStringLiteral("neue-funktionen"),
            QStringLiteral("Neue Funktionen"),
            {
                QStringLiteral("Version 2026.11.18.0 ergänzt automatische Erkennung anomaler Shannon-Entropie, um potenziell verschlüsselte, gepackte oder verschleierte Dateien in der Alarmzentrale und Risikobewertung hervorzuheben, erweitert das CLI-Werkzeug um Shannon-Entropie bei 'metadata' und Dateigrößenstatistiken bei 'scan' und beschleunigt Dateiklassifizierung, Sortierung, Filter und kooperatives Stoppen deutlich."),
                QStringLiteral("Version 2026.11.2.0 bringt einen gewaltigen Leistungssprung bei der Verarbeitung mit sich, wodurch Verzeichnisscans und Echtzeitüberwachung mehr als 30-mal schneller ablaufen, und führt das integrierte zusammenfassende Filterfeld im Hauptfenster, vollständige Anpassbarkeit der Zeileneinfügereihenfolge sowie eine intelligente dynamische Größenanpassung ohne Leerräume ein."),
                QStringLiteral("Version 2026.10.21.0 führte das eigenständige Konsolenwerkzeug (linceu-lighthouse-cli) ein, bietet neue Befehlszeilenparameter für die Desktop-Anwendung, optimiert visuelle Ressourcen für hochauflösende Bildschirme und formalisierte erstmals die Lizenzbedingungen (Quellcode aktuell unter GNU AGPLv3-only)."),
                QStringLiteral("Die folgenden Anweisungen erläutern, wie diese Funktionen im Arbeitsalltag sicher, vorhersehbar und effizient eingesetzt werden."),
            },
            {
                QStringLiteral("Automatische Erkennung anomaler Shannon-Entropie (≥ 7,25 Bit/Byte): meldet ausführbare Dateien, Skripte sowie überwachte Text- oder Quellcodedateien mit hoher Zufälligkeit in der Alarmzentrale und addiert +15 Risikopunkte."),
                QStringLiteral("Erweiterte CLI-Berichte: 'metadata' liefert die Shannon-Entropie (Text, JSON und CSV) und 'scan' berechnet Statistiken zur Dateigrößenverteilung (Mittelwert, Standardabweichung, Minimum, Maximum sowie Schiefe in JSON)."),
                QStringLiteral("Extreme Scan- und Überwachungsgeschwindigkeit: mehr als 30-fache Beschleunigung durch hocheffizientes Batch-Laden und optimierte lokale Datenbankschreibvorgänge."),
                QStringLiteral("Zusammenfassendes Filterfeld: Sofortsuche, Live-Ereigniszähler pro Vorgang, Erweiterungsfilter und Schnellzugriffe direkt im Hauptfenster."),
                QStringLiteral("Sichtbarkeitssteuerung für Filter: Aktivieren oder deaktivieren Sie das zusammenfassende Filterfeld unter Einstellungen > Filter > Zusammengefasstes Filterfeld anzeigen."),
                QStringLiteral("Anpassbare Zeileneinfügereihenfolge: Wählen Sie unter Einstellungen > Zeilenreihenfolge, ob neue Einträge oben oder unten für Scan und Überwachung erscheinen."),
                QStringLiteral("Intelligente dynamische Größenanpassung: Laufzeitbreite berechnet anhand der tatsächlichen Textlänge, wodurch die Tabelle bündig an den Rahmen anliegt."),
                QStringLiteral("Adaptiver Umschaltknopf: automatische kontextbezogene Beschriftungen ('Bedienfeld einklappen/ausklappen' oder 'Aktionsleiste einklappen/ausklappen')."),
                QStringLiteral("Selbstschließende Informationsmeldungen: Bereinigungsbenachrichtigungen oben in der Tabelle verschwinden nach 5 Sekunden und stellen den vorherigen Status wieder her."),
                QStringLiteral("Eigenständiges CLI-Werkzeug (linceu-lighthouse-cli.exe): Terminalausführung für Scan, Echtzeitüberwachung, PE-Metadaten, Baseline und Quarantäne."),
                QStringLiteral("Intelligente Quarantäne und Wiederherstellung mit Zielordnerauswahl und kryptografischer SHA-256-Integritätsprüfung."),
                QStringLiteral("Alarmzentrale mit strukturierter Einstufung nach Risikostufen und deterministischer Regelüberprüfung."),
            },
            {
                {
                    QStringLiteral("Verwendung der Shannon-Entropie-Erkennung und neuer CLI-Metriken"),
                    {
                        QStringLiteral("In der grafischen Oberfläche berechnet die Sicherheits-Engine SHA-256 und Shannon-Entropie in einem einzigen Durchgang; überwachte ausführbare Dateien, Skripte oder Text-/Codedateien ab ≥ 7,25 Bit/Byte (mindestens 256 Bytes) lösen die Regel entropia_anomala_payload aus (+15 Risikopunkte: alta_entropia_shannon)."),
                        QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Alarmzentrale, um Dateien mit hoher Entropie priorisiert zu prüfen, da sie auf gepackte Binärdateien, verschleierte Payloads oder verdächtige Verschlüsselung hinweisen können."),
                        QStringLiteral("Führen Sie im Terminal linceu-lighthouse-cli.exe metadata \"C:\\Pfad\\datei.exe\" (oder --format json / csv) aus, um Bit/Byte, normierten Prozentsatz, eindeutige Bytewerte und das Flag high_entropy zu prüfen."),
                        QStringLiteral("Führen Sie linceu-lighthouse-cli.exe scan \"C:\\MeineDaten\" (oder mit --format json) aus, um Mittelwert, Standardabweichung, Minimum und Maximum der Dateigrößen (sowie die Schiefe in JSON) auszuwerten."),
                    },
                    {}
                },
                {
                    QStringLiteral("Verwendung des zusammenfassenden Filterfelds"),
                    {
                        QStringLiteral("Verwenden Sie auf der linken Seite des Hauptfensters, direkt über den Aktionsschaltflächen, das Feld 'Sofortsuche', um Einträge sofort nach Name oder Pfad zu filtern."),
                        QStringLiteral("Verfolgen Sie in den Vorgangsbeschriftungen die Live-Zählung hinzugefügter, geänderter, gelöschter, umbenannter, verschobener und gescannter Dateien."),
                        QStringLiteral("Aktivieren oder deaktivieren Sie beliebige Vorgangskontrollkästchen, um Tabellenzeilen sofort ohne Datenverlust zu filtern."),
                        QStringLiteral("Geben Sie Dateierweiterungen in das entsprechende Feld ein (z. B. txt, log, doc), um angezeigte Dateien einzugrenzen."),
                        QStringLiteral("Verwenden Sie 'Erweiterte Filter', um den vollständigen Filterdialog zu öffnen, oder 'Filter zurücksetzen' für schnelle Filter."),
                    },
                    {}
                },
                {
                    QStringLiteral("Konfiguration der Zeileneinfügereihenfolge in der Tabelle"),
                    {
                        QStringLiteral("Öffnen Sie das Menü Einstellungen > Zeilenreihenfolge."),
                        QStringLiteral("Wählen Sie für den Scan, ob neue Dateien oben (neueste zuerst) oder unten (neueste zuletzt) erscheinen sollen."),
                        QStringLiteral("Konfigurieren Sie für die Echtzeit-Überwachung unabhängig die gewünschte Einfügereihenfolge."),
                        QStringLiteral("Die Einstellungen werden automatisch gespeichert und bleiben für zukünftige Sitzungen erhalten."),
                    },
                    {}
                },
                {
                    QStringLiteral("Umschalten und Einklappen der Seitenbereiche"),
                    {
                        QStringLiteral("Klicken Sie auf die vertikale gedrehte Schaltfläche am linken Rand, um die Seitenbereiche einzuklappen und den Tabellenbereich zu maximieren."),
                        QStringLiteral("Wenn das zusammenfassende Filterfeld aktiv ist, zeigt die Schaltfläche 'Bedienfeld einklappen/ausklappen' an."),
                        QStringLiteral("Wenn nur die Aktionsleiste sichtbar ist, passt sich die Schaltfläche an 'Aktionsleiste einklappen/ausklappen' an."),
                        QStringLiteral("Die Größenanpassung erfolgt flüssig und bündig, wodurch der Bildschirm optimal ohne störende Freiräume genutzt wird."),
                    },
                    {}
                },
                {
                    QStringLiteral("Empfohlener Ablauf für kontinuierliche Überwachung"),
                    {
                        QStringLiteral("1) Zielverzeichnisse hinzufügen und einen vollständigen initialen Scan ausführen."),
                        QStringLiteral("2) Prüfen, ob Tabelle und Statusanzeigen korrekt aktualisiert wurden."),
                        QStringLiteral("3) Kontinuierliche Überwachung aktivieren, um neue Ereignisse in Echtzeit zu erfassen."),
                        QStringLiteral("4) Filter verwenden, um Rauschen zu reduzieren und Audits zu beschleunigen."),
                    },
                    {}
                },
                {
                    QStringLiteral("Sicherer Einsatz von Pause, Fortsetzen und Stoppen"),
                    {
                        QStringLiteral("Bei langen Vorgängen Überwachung pausieren und Zwischenprüfung durchführen."),
                        QStringLiteral("Erst nach Validierung der sichtbaren Daten fortsetzen."),
                        QStringLiteral("Vor dem Beenden Überwachung/Scan explizit stoppen und letzte Statusaktualisierung abwarten."),
                    },
                    {}
                },
                {
                    QStringLiteral("Asynchrone Echtzeitsitzungen verwenden"),
                    {
                        QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Echtzeitsitzungen."),
                        QStringLiteral("Der Sitzungsverlauf wird in einem separaten Hintergrund-Worker geladen, sodass die Benutzeroberfläche selbst bei Tausenden Ereignissen flüssig bleibt."),
                        QStringLiteral("Prüfen Sie die Spalten: Aktualisiert am, Sitzungsbezeichnung, Ereignisanzahl, Überwachte Verzeichnisse und Evidenzkennung."),
                        QStringLiteral("Fahren Sie mit der Maus über die Verzeichnisse, um bei mehreren überwachten Ordnern die vollständige Pfadliste einzusehen."),
                        QStringLiteral("Klicken Sie jederzeit auf Aktualisieren, um neue inkrementelle Ereignisse abzufragen, ohne das Dialogfenster zu schließen."),
                    },
                    {}
                },
                {
                    QStringLiteral("Intelligente Quarantäne und Wiederherstellung bedienen"),
                    {
                        QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Quarantäne und Wiederherstellung."),
                        QStringLiteral("Wechseln Sie zwischen den Registern Quarantäne (logische SQLite-Snapshots mit DPAPI-Schutz, ohne Löschen oder Sperren der Originaldatei) und Überwachte Versionen (kryptografische Baseline-Snapshots)."),
                        QStringLiteral("Die Tabellenaktualisierung erfolgt differentiell: neue Datensätze verändern weder Ihre aktuelle Zeilenmarkierung noch die Scrollposition."),
                        QStringLiteral("Wählen Sie eine Datei und klicken Sie auf Ausgewählten Ordner öffnen, um den Speicherort im Windows-Explorer zu öffnen."),
                        QStringLiteral("Klicken Sie auf Ausgewählte Kopie wiederherstellen (oder Überwachte Version wiederherstellen), um einen sicheren Zielordner festzulegen und die Datei mit Integritätsbestätigung zurückzuholen."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("befehlszeilenwerkzeug-cli"),
            QStringLiteral("Befehlszeilenwerkzeug (CLI) und Automatisierung"),
            {
                QStringLiteral("Die ausführbare Datei 'linceu-lighthouse-cli.exe' ist das dedizierte Konsolenwerkzeug der Anwendung. Es wurde für den direkten Einsatz in PowerShell, Eingabeaufforderung (CMD), Windows-Aufgabenplanung (Task Scheduler) und Automatisierungspipelines ohne Benutzeroberfläche entwickelt."),
                QStringLiteral("Sowohl die Desktop-Anwendung (Linceu_Lighthouse.exe) als auch das CLI-Werkzeug arbeiten zu 100 % lokal und teilen dieselbe kryptografische Engine, deterministische Sicherheitsregeln und die SQLite-Datenbank in %LOCALAPPDATA%/LinceuLighthouse/monitoramento.db."),
            },
            {
                QStringLiteral("Allgemeine CLI-Syntax: linceu-lighthouse-cli.exe <Befehl> [Optionen]"),
                QStringLiteral("Unterstützte Befehle: scan, monitor, metadata, baseline, alerts, quarantine und sessions."),
                QStringLiteral("Globale Optionen: --format <text|json|csv>, --depth <n>, --risks-only, --duration <Sekunden>, --no-banner, --help und --version."),
                QStringLiteral("Parameter der Desktop-Anwendung: Linceu_Lighthouse.exe [Pfad], --dir <Pfad>, --profile <Name>, --scan-only und --export <Format> <Datei>."),
                QStringLiteral("Grafische Optimierung: schneller Start und minimaler Speicherverbrauch durch Umstellung auf hochauflösende Grafiken (High-DPI)."),
                QStringLiteral("GNU-AGPLv3-only-Quellcodelizenz: Freiheit zum Studieren, Ändern und Weitergeben unter GNU AGPLv3 (während offizielle Store-Pakete ihrem kommerziellen EULA unterliegen)."),
            },
            {
                {
                    QStringLiteral("Scans über das Terminal ausführen (scan)"),
                    {
                        QStringLiteral("Der Befehl 'scan' erfasst und analysiert Dateien im Zielverzeichnis, berechnet SHA-256-Hashes, Dateigrößenstatistiken (Mittelwert, Standardabweichung, Minimum, Maximum sowie Schiefe in JSON) und bewertet Risiken ohne GUI."),
                        QStringLiteral("Einfacher Scan: linceu-lighthouse-cli.exe scan \"C:\\MeineDaten\""),
                        QStringLiteral("Scan mit begrenzter Tiefe und JSON-Ausgabe: linceu-lighthouse-cli.exe scan \"C:\\MeineDaten\" --depth 2 --format json"),
                        QStringLiteral("Scan gefiltert nur nach risikobehafteten Elementen: linceu-lighthouse-cli.exe scan \"C:\\MeineDaten\" --risks-only"),
                    },
                    {}
                },
                {
                    QStringLiteral("Dateisystem-Ereignisse in Echtzeit überwachen (monitor)"),
                    {
                        QStringLiteral("Der Befehl 'monitor' überwacht Dateisystemänderungen kontinuierlich über native Windows-APIs (ReadDirectoryChangesW)."),
                        QStringLiteral("Kontinuierliche Überwachung: linceu-lighthouse-cli.exe monitor \"C:\\inetpub\\wwwroot\""),
                        QStringLiteral("Zeitlich begrenzte Überwachung (z. B. 1 Stunde): linceu-lighthouse-cli.exe monitor \"D:\\Daten\" --duration 3600"),
                        QStringLiteral("Drücken Sie jederzeit Strg+C, um die Sitzung sauber zu beenden."),
                    },
                    {}
                },
                {
                    QStringLiteral("PE-Metadaten und Signaturen prüfen (metadata)"),
                    {
                        QStringLiteral("Der Befehl 'metadata' extrahiert tiefe technische Attribute aus ausführbaren Dateien (Architektur, Sektionen, Zeitstempel und Authenticode-Zertifikate) sowie die Shannon-Entropie (Bit/Byte, Prozentanteil, eindeutige Bytes und Hoch-Entropie-Markierung in Text, JSON und CSV)."),
                        QStringLiteral("Beispiel: linceu-lighthouse-cli.exe metadata \"C:\\Windows\\notepad.exe\""),
                    },
                    {}
                },
                {
                    QStringLiteral("Baseline-Abweichungen und Integrität auditieren (baseline)"),
                    {
                        QStringLiteral("Der Befehl 'baseline' erkennt Abweichungen (Drift) durch Abgleich des Dateisystemstatus mit der in SQLite gespeicherten kryptografischen Baseline."),
                        QStringLiteral("Abweichungen prüfen: linceu-lighthouse-cli.exe baseline \"C:\\Konfigurationen\""),
                        QStringLiteral("Baseline registrieren oder aktualisieren: linceu-lighthouse-cli.exe baseline \"C:\\Konfigurationen\" --update"),
                    },
                    {}
                },
                {
                    QStringLiteral("Sicherheitswarnungen und Quarantäne verwalten (alerts und quarantine)"),
                    {
                        QStringLiteral("Audit-Warnungen abfragen: linceu-lighthouse-cli.exe alerts --format json"),
                        QStringLiteral("Snapshots in der logischen Quarantäne auflisten: linceu-lighthouse-cli.exe quarantine list"),
                        QStringLiteral("Logischen Quarantäne-Snapshot mit SHA-256-Prüfung wiederherstellen: linceu-lighthouse-cli.exe quarantine restore <id> \"C:\\SichererZielordner\""),
                    },
                    {}
                },
                {
                    QStringLiteral("Nützliche Startparameter der Desktop-Anwendung (Linceu_Lighthouse.exe)"),
                    {
                        QStringLiteral("Direktstart mit Ordner: Linceu_Lighthouse.exe \"D:\\Projekte\""),
                        QStringLiteral("Gespeichertes Profil laden: Linceu_Lighthouse.exe --profile \"ServerAudit\""),
                        QStringLiteral("Stiller Scan und sofortiger Export: Linceu_Lighthouse.exe --dir \"C:\\Daten\" --scan-only --export xlsx bericht.xlsx"),
                        QStringLiteral("Grafikbeschleunigungsmodus über Umgebungsvariable LINCEU_OPENGL_MODE festlegen (auto, desktop, angle, software)."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("dateien-oeffnen-mime-ordnerdaten"),
            QStringLiteral("Dateien öffnen, MIME und Ordnerdaten"),
            {
                QStringLiteral("Die Tabelle hilft nun dabei, gemeldete Elemente auch dann zu öffnen, wenn es keine Textdateien sind. Bei Öffnen oder Doppelklick auf eine Dateizeile versucht die Anwendung, die Windows-Standard-App zu verwenden, und kann weitere kompatible Optionen anbieten."),
                QStringLiteral("Die MIME-Spalte zeigt den tatsächlichen Inhaltstyp in lesbarer Form in der aktuellen Sprache und behält die ursprüngliche Kennung in Klammern für Audits bei. Erstellungsdatum, Änderungsdatum und Zugriffsdatum werden während des Scans auch für Ordner, Unterordner und untergeordnete Verzeichnisse gefüllt."),
            },
            {
                QStringLiteral("Nutzen Sie Öffnen oder Doppelklick für Dokumente, Bilder, Videos, Tabellen, ausführbare Dateien, Archive und andere vom System erkannte Dateitypen."),
                QStringLiteral("Wenn Windows mehrere Optionen meldet, wählen Sie die gewünschte Anwendung im Auswahlfenster."),
                QStringLiteral("Aktivieren Sie die MIME-Spalte, um erkannte Inhaltsfamilie und Untertyp zu prüfen."),
                QStringLiteral("Aktivieren Sie die drei Datumsspalten, um zu prüfen, wann Ordner und Dateien erstellt, geändert oder aufgerufen wurden."),
            },
            {
                {
                    QStringLiteral("Beliebige Dateitypen öffnen"),
                    {
                        QStringLiteral("1) Wählen Sie eine Zeile, die eine vorhandene Datei darstellt."),
                        QStringLiteral("2) Doppelklicken Sie darauf oder verwenden Sie die Aktion Öffnen."),
                        QStringLiteral("3) Wenn ein Auswahlfenster erscheint, wählen Sie die gewünschte Anwendung und bestätigen Sie."),
                        QStringLiteral("4) Wenn das Element ein Ordner ist, nutzen Sie die Ordner-öffnen-Aktion, um ihn im Datei-Explorer anzuzeigen."),
                    },
                    {}
                },
                {
                    QStringLiteral("MIME-Spalte verstehen"),
                    {
                        QStringLiteral("Der erste Teil zeigt die Inhaltsfamilie, etwa Text, Bild, Video, Audio oder Anwendung."),
                        QStringLiteral("Der zweite Teil zeigt den Untertyp in einfacher Sprache, etwa PDF, PNG, ZIP oder Einfacher Text."),
                        QStringLiteral("Der Text in Klammern behält die ursprüngliche Kennung bei, zum Beispiel text/plain oder application/pdf."),
                    },
                    {}
                },
                {
                    QStringLiteral("Daten von Ordnern und Unterordnern prüfen"),
                    {
                        QStringLiteral("1) Öffnen Sie das Spaltenmenü und aktivieren Sie Erstellungsdatum, Änderungsdatum und Zugriffsdatum."),
                        QStringLiteral("2) Führen Sie einen neuen Scan für das gewählte Verzeichnis aus."),
                        QStringLiteral("3) Sortieren oder filtern Sie die Tabelle, um untergeordnete Ordner und tiefere Verzeichnisse zu prüfen."),
                        QStringLiteral("4) Nutzen Sie diese Daten, um aktuelle Änderungen mit aufgezeichneten Ereignissen zu vergleichen."),
                    },
                    {}
                },
                {
                    QStringLiteral("Wenn eine Datei nicht geöffnet wird"),
                    {
                        QStringLiteral("Prüfen Sie, ob der Pfad noch existiert und ob Sie Leserechte besitzen."),
                        QStringLiteral("Prüfen Sie, ob Windows eine Anwendung mit diesem Dateityp verknüpft hat."),
                        QStringLiteral("Wählen Sie bei Bedarf manuell eine andere kompatible Anwendung im Auswahlfenster."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("betrieb-bei-hoher-last"),
            QStringLiteral("Betrieb bei hoher Last"),
            {
                QStringLiteral("Wenn viele Dateien in kurzer Folge geändert werden, in kurzen Zyklen arbeiten: erfassen, prüfen, filtern und exportieren."),
            },
            {
                QStringLiteral("Nach Datum/Ereignis sortieren, um aktuelle Änderungen zu priorisieren."),
                QStringLiteral("Vor dem Export Filter nach Typ/Verzeichnis setzen."),
                QStringLiteral("Strategische Pausen nutzen, um klare Prüfpunkte zu schaffen."),
            },
            {
                {
                    QStringLiteral("Sprachwechsel bei hoher Aktivität"),
                    {
                        QStringLiteral("Ein Sprachwechsel ist bei aktiver Überwachung möglich, für kritische Sichtprüfungen wird jedoch eine Pause empfohlen."),
                        QStringLiteral("Nach dem Wechsel Menüs, Tabellenköpfe, Hilfe und Statistiktexte validieren."),
                    },
                    {}
                },
                {
                    QStringLiteral("Schnelle Stabilitätsprüfung"),
                    {
                        QStringLiteral("Prüfen, ob nach dem Fortsetzen weiterhin neue Ereignisse erscheinen."),
                        QStringLiteral("Sicherstellen, dass Status- und Fortschrittsanzeigen korrekt zwischen Zuständen wechseln."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("komplementaere-nutzungsressourcen"),
            QStringLiteral("Komplementäre Nutzungsressourcen"),
            {
                QStringLiteral("Diese Version ergänzt den Alltagseinsatz um praktische Ressourcen: konfigurierbares Sicherheits-Popup, präzisere Ereignisklassifikation und Statistikaufruf mit Konsistenzprüfung."),
            },
            {
                QStringLiteral("Sicherheits-Popup-Kontrollen: Mindestschwelle, maximale Zeilen und Intervall zwischen Warnungen."),
                QStringLiteral("Klarere Trennung zwischen Umbenannt- und Verschoben-Ereignissen für Audits."),
                QStringLiteral("Konsistenterer Statistikablauf, wenn noch Schreibvorgänge ausstehen."),
            },
            {
                {
                    QStringLiteral("Sicherheits-Popup konfigurieren"),
                    {
                        QStringLiteral("Öffnen Sie das Sicherheitsmenü und rufen Sie die Popup-/Benachrichtigungseinstellungen auf."),
                        QStringLiteral("Legen Sie die Mindestschwelle für die Auslösung einer Warnung fest."),
                        QStringLiteral("Definieren Sie die maximale Anzahl der pro Popup angezeigten Zeilen."),
                        QStringLiteral("Stellen Sie das Intervall zwischen Warnungen ein und speichern Sie die Einstellungen."),
                    },
                    {}
                },
                {
                    QStringLiteral("Umbenannt vs Verschoben interpretieren"),
                    {
                        QStringLiteral("Umbenannt: gleiches Verzeichnis, nur der Name ändert sich."),
                        QStringLiteral("Verschoben: Verzeichniswechsel, mit oder ohne Namensänderung."),
                        QStringLiteral("Für Audits nach Ereignis filtern und Quell-/Zielpfade im Detailbereich prüfen."),
                    },
                    {}
                },
                {
                    QStringLiteral("Statistiken mit stabilen Daten öffnen"),
                    {
                        QStringLiteral("Beenden Sie schwere Vorgänge oder pausieren Sie die Überwachung vor dem Öffnen der Statistik."),
                        QStringLiteral("Nach dem Öffnen prüfen, ob keine ausstehenden Verarbeitungszustände vorhanden sind."),
                        QStringLiteral("Bei Abweichungen die Ansicht schließen und nach Stabilisierung erneut öffnen."),
                    },
                    {}
                },
                {
                    QStringLiteral("Erweiterter Grafikmodus (optional)"),
                    {
                        QStringLiteral("Bei Grafik-Kompatibilitätsproblemen LINCEU_OPENGL_MODE vor dem Start setzen."),
                        QStringLiteral("Akzeptierte Werte: auto, desktop, angle und software."),
                        QStringLiteral("software nur zur Diagnose nutzen, da die Leistung sinken kann."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("operativer-ablauf-aktualisierte-menues"),
            QStringLiteral("Operativer Ablauf der aktualisierten Menüs"),
            {
                QStringLiteral("Die Menüs Datei, Einstellungen und Optionen decken nun den vollständigen Arbeitszyklus ab: Verzeichnisse wählen, Analyse starten oder pausieren, Tabelle vorbereiten, Statistiken konfigurieren, Daten exportieren und Sicherheitsressourcen prüfen."),
            },
            {
                QStringLiteral("Nutzen Sie Datei > Verzeichnis auswählen oder Strg+Shift+O vor dem ersten Scan."),
                QStringLiteral("Nutzen Sie Datei > Start/Stopp oder Strg+R zur Steuerung der Analyse und Datei > Pause oder Strg+P für einen Prüfpunkt ohne Löschen des aktuellen Zustands."),
                QStringLiteral("Nutzen Sie Einstellungen > Filter, Spalten und Farbige Spalten vor Export oder Statistik, damit nur relevante Daten hervorgehoben werden."),
                QStringLiteral("Nutzen Sie Optionen > Handbuch, wenn Sie diese Anweisungen ohne Neustart erneut öffnen möchten."),
            },
            {
                {
                    QStringLiteral("Empfohlene Sequenz"),
                    {
                        QStringLiteral("1. Wählen Sie ein Verzeichnis und führen Sie den ersten Scan aus."),
                        QStringLiteral("2. Passen Sie Filter, Spalten und Farben an, sodass nur nützliche Daten sichtbar bleiben."),
                        QStringLiteral("3. Öffnen Sie Einstellungen > Statistiken > Diagramme zeichnen und wählen Sie die benötigten Diagramme."),
                        QStringLiteral("4. Öffnen Sie Datei > Statistiken oder drücken Sie Strg+G, um die visuelle Analyse zu erzeugen."),
                        QStringLiteral("5. Exportieren Sie erst, wenn Tabelle und Diagramme den gewünschten Umfang zeigen."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("statistik-menue-diagramme-verwenden"),
            QStringLiteral("Einstellungen > Statistiken > Diagramme zeichnen verwenden"),
            {
                QStringLiteral("Dieses Untermenü steuert, welche Diagramme im Statistikfenster erzeugt werden. Aktivierte Einträge werden in statistics_charts_config.json im persistenten Datenordner gespeichert und beim nächsten Öffnen wiederverwendet."),
            },
            {
                QStringLiteral("Aktivieren Sie nur die benötigten Diagramme, um Verarbeitungszeit zu reduzieren und das Fenster übersichtlich zu halten."),
                QStringLiteral("Deaktivieren Sie schwere oder unnötige Diagramme, wenn viele Ereignisse analysiert werden."),
                QStringLiteral("Öffnen Sie nach der Änderung Datei > Statistiken oder drücken Sie Strg+G, um das Fenster mit der gewählten Auswahl zu erzeugen."),
            },
            {
                {
                    QStringLiteral("Diagrammgruppen auswählen"),
                    {
                        QStringLiteral("Nutzen Sie Kreis, Balken, Pareto und Verteilungen, um Mengen nach Typ, Größe oder Operation zu vergleichen."),
                        QStringLiteral("Nutzen Sie Zeitachse, Operationen pro Tag, Woche/Stunde und Heatmap zur Untersuchung zeitlicher Konzentration."),
                        QStringLiteral("Nutzen Sie Sankey, Ereignis pro Verzeichnis und Typ pro Verzeichnis, um Flüsse zwischen Operation, Dateityp und überwachtem Ordner zu erkennen."),
                        QStringLiteral("Nutzen Sie Verzeichnisbaum, um aktive Ordnerebenen zu finden."),
                        QStringLiteral("Nutzen Sie Scatter, Radar und Dotplot zum Vergleich von Größen, Häufigkeit und Operationsverteilung."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("statistikfenster-verwenden"),
            QStringLiteral("Statistikfenster verwenden"),
            {
                QStringLiteral("Das Statistikfenster liest die Überwachungsdatenbank und zeigt die ausgewählten Diagramme. Öffnen Sie es erst, wenn die Tabelle Daten enthält; warten Sie bei sehr großen Scans vor dem Aktualisieren auf einen stabilen Status."),
            },
            {
                QStringLiteral("Nutzen Sie das Auswahlfeld Diagramme auswählen, um Diagramme in der aktuellen Sitzung ein- oder auszublenden."),
                QStringLiteral("Nutzen Sie Alle auswählen, um alle verfügbaren Diagramme zu aktivieren."),
                QStringLiteral("Nutzen Sie Ausgewählte speichern, um nur markierte Diagramme als PNG zu exportieren."),
                QStringLiteral("Nutzen Sie Alle speichern, um alle erzeugten Diagramme in einen Ordner mit Zeitstempel zu exportieren."),
                QStringLiteral("Nutzen Sie Aktualisieren nach neuen Ereignissen, relevanten Filteränderungen oder Änderungen im Diagrammauswahlmenü."),
                QStringLiteral("Blenden Sie das Auswahlfeld aus, wenn Sie mehr Platz zum Vergleichen von Registerkarten und visuellen Details benötigen."),
            },
            {}
        },
        {
            QStringLiteral("sicherheitsmenue-verwenden"),
            QStringLiteral("Einstellungen > Sicherheit verwenden"),
            {
                QStringLiteral("Das Sicherheitsuntermenü vereint Auditressourcen, Echtzeit-Sitzungsverfolgung, Quarantäne, Wiederherstellung, kryptografische Baselines und Evidenzpakete. Verwenden Sie es nach der Verzeichniskonfiguration und vorzugsweise nach einem initialen Scan."),
            },
            {},
            {
                {
                    QStringLiteral("Profile und Multi-Verzeichnis"),
                    {
                        QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Profile und Multi-Verzeichnis, um das aktive Profil zu verwalten."),
                        QStringLiteral("Nutzen Sie Verzeichnis hinzufügen, um einen weiteren Ordner in das Profil aufzunehmen, und Ausgewähltes entfernen, um den markierten Ordner zu entfernen."),
                        QStringLiteral("Bearbeiten Sie Profilname und klicken Sie Profil speichern, um die überwachte Ordnergruppe zu benennen."),
                        QStringLiteral("Klicken Sie Aktualisieren, um Hauptverzeichnis, Verzeichnisanzahl und aktives Profil neu zu laden."),
                    },
                    {}
                },
                {
                    QStringLiteral("Echtzeit-Alarmzentrale"),
                    {
                        QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Alarmzentrale, um Sicherheitsereignisse nach Risikostufen zu prüfen: Niedrig, Mittel, Hoch und Kritisch."),
                        QStringLiteral("Prüfen Sie Alarmzusammenfassung, ausgelöste Regeln (einschließlich anomaler Entropie bei potenziell gepackten, verschleierten oder verschlüsselten Dateien mit +15 Risikopunkten), Pfad, Dateiname, beteiligte Sitzung und Evidenzkennung."),
                        QStringLiteral("Priorisieren Sie die Untersuchung kritischer oder hoher Alarme vor der Durchsicht gewöhnlicher Ereignisse in der Haupttabelle."),
                        QStringLiteral("Klicken Sie auf Aktualisieren, um neu erkannte Alarme abzufragen, ohne die laufende Überwachung zu unterbrechen."),
                    },
                    {}
                },
                {
                    QStringLiteral("Asynchrone Echtzeitsitzungen"),
                    {
                        QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Echtzeitsitzungen, um Aktivitätsblöcke des Dateisystems nachzuvollziehen."),
                        QStringLiteral("Das Laden erfolgt in einem dedizierten Hintergrund-Worker, wodurch visuelle Verzögerungen selbst bei umfangreichen Verlaufsdaten vermieden werden."),
                        QStringLiteral("Prüfen Sie Zeitstempel, lesbare Sitzungsbezeichnung, Gesamtereignisanzahl, Verzeichnisübersicht und eindeutige Sitzungs-ID."),
                        QStringLiteral("Fahren Sie mit der Maus über die Verzeichnisspalte, um bei mehreren Ordnern die vollständige Pfadliste anzuzeigen."),
                        QStringLiteral("Nutzen Sie Aktualisieren, um neu erfasste inkrementelle Sitzungen bei aktiver Überwachung einzusehen."),
                    },
                    {}
                },
                {
                    QStringLiteral("Intelligente Quarantäne und Wiederherstellung"),
                    {
                        QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Quarantäne und Wiederherstellung für Zugriff auf die Register Quarantäne und Überwachte Versionen."),
                        QStringLiteral("Die Tabellen nutzen flackerfreie differentielle Synchronisation: Zeilenauswahl, Sortierung und Scrollposition bleiben während Aktualisierungen erhalten."),
                        QStringLiteral("Wählen Sie im Register Quarantäne einen logischen Quarantäne-Snapshot und nutzen Sie Ausgewählten Ordner öffnen zur Anzeige des Ursprungspfads im Windows-Explorer."),
                        QStringLiteral("Klicken Sie auf Ausgewählte Kopie wiederherstellen, um das Zielauswahlfenster zu öffnen: stellen Sie am Ursprungspfad oder in einem sicheren Prüfordner wieder her."),
                        QStringLiteral("Wählen Sie im Register Überwachte Versionen einen Baseline-Snapshot und nutzen Sie Überwachte Version wiederherstellen für den Abruf."),
                        QStringLiteral("Das System validiert die kryptografische SHA-256-Integrität und bestätigt die erfolgreiche Wiederherstellung umgehend."),
                    },
                    {}
                },
                {
                    QStringLiteral("Evidenzpaket und Audit"),
                    {
                        QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Evidenzpaket, um strukturierte, revisionssichere Berichte zu exportieren."),
                        QStringLiteral("Wählen Sie den Zielordner, klicken Sie auf Jetzt exportieren und prüfen Sie das generierte Paket mit kryptografischen Baselines und strukturierten Protokollen."),
                        QStringLiteral("Verwenden Sie Sicherheitsdatenbank leeren ausschließlich nach dem Sichern von Evidenzpaketen und Bestätigung, dass Altdaten nicht mehr benötigt werden."),
                    },
                    {}
                },
            }
        },
        {
            QStringLiteral("benachrichtigungen-exportoptionen-verwenden"),
            QStringLiteral("Benachrichtigungen und Exportoptionen verwenden"),
            {
                QStringLiteral("Sicherheitsbenachrichtigungen und Exportoptionen helfen, Informationsmenge, Alarmhäufigkeit und Format gespeicherter Daten zu steuern."),
            },
            {
                QStringLiteral("Öffnen Sie Einstellungen > Sicherheit > Benachrichtigungen, um Fuß-/Statuszusammenfassungen zu aktivieren oder Popup-Typen zu konfigurieren."),
                QStringLiteral("In Alarm-, Sitzungs- oder Quarantäne-Popups steuern Sie Dieses Popup aktivieren, Auslösen ab, Maximale Zeilen im Überblick und Cooldown zwischen Popups."),
                QStringLiteral("Öffnen Sie Einstellungen > Exportoptionen, um festzulegen, ob die Datei aktive Spalten, aktive Filter oder nur ausgewählte Zeilen berücksichtigt."),
                QStringLiteral("Nutzen Sie Exportoptionen zurücksetzen, um vor CSV, TXT, JSON, XML, DB, XLSX oder Evidenzpaketen zum Standardverhalten zurückzukehren."),
            },
            {}
        },
        {
            QStringLiteral("uebersicht"),
            QStringLiteral("Übersicht"),
            {
            QStringLiteral("Linceu Lighthouse hilft Ihnen, Dateien und Ordner an mehreren Speicherorten Ihres Computers zu prüfen, zu überwachen und zu analysieren. Es zentralisiert Elementinformationen und bietet Werkzeuge zum Filtern, Erstellen von Statistiken und Extrahieren von Metadaten."),
        },
            {},
            {}
        },
        {
            QStringLiteral("hauptbildschirm"),
            QStringLiteral("Hauptbildschirm — Elemente"),
            {},
            {
            QStringLiteral("𝐖𝐞𝐫𝐤𝐳𝐞𝐮𝐠𝐥𝐞𝐢𝐬𝐭𝐞: Schnellzugriff auf: Verzeichnis hinzufügen, Scan starten, Stopp, Aktualisieren und Einstellungen."),
            QStringLiteral("𝐕𝐞𝐫𝐳𝐞𝐢𝐜𝐡𝐧𝐢𝐬𝐰𝐚𝐡𝐥: Bereich zum Hinzufügen, Entfernen oder Wechseln überwachten Ordnern."),
            QStringLiteral("𝐄𝐥𝐞𝐦𝐞𝐧𝐭𝐭𝐚𝐛𝐞𝐥𝐥𝐞: Zentrales Listing mit Spalten (Name, Typ, Größe, Datum, Ereignis) mit Sortier-/Filterunterstützung."),
            QStringLiteral("𝐃𝐞𝐭𝐚𝐢𝐥𝐛𝐞𝐫𝐞𝐢𝐜𝐡: Zeigt Metadaten und Schnellaktionen für das ausgewählte Element an."),
            QStringLiteral("𝐌𝐞𝐥𝐝𝐮𝐧𝐠𝐞𝐧 & 𝐅𝐨𝐫𝐭𝐬𝐜𝐡𝐫𝐢𝐭𝐭: Zeigt Benachrichtigungen, Betriebsprotokolle und Fortschrittsbalken an."),
            QStringLiteral("𝐒𝐭𝐚𝐭𝐢𝐬𝐭𝐢𝐤𝐞𝐧: Bereich für Diagramme und Berichte, die aus gesammelten Daten erzeugt werden."),
        },
            {}
        },
        {
            QStringLiteral("erste-schritte"),
            QStringLiteral("Erste Schritte"),
            {},
            {
            QStringLiteral("Starten Sie die Anwendung über die Verknüpfung oder die ausführbare Datei."),
            QStringLiteral("Klicken Sie auf 𝐕𝐞𝐫𝐳𝐞𝐢𝐜𝐡𝐧𝐢𝐬 𝐡𝐢𝐧𝐳𝐮𝐟ü𝐠𝐞𝐧 und wählen Sie den zu überwachenden Ordner aus."),
            QStringLiteral("Führen Sie einen ersten Scan mit 𝐒𝐭𝐚𝐫𝐭/𝐒𝐜𝐚𝐧 durch."),
            QStringLiteral("Warten Sie; die Elemente werden mit den verfügbaren Metadaten angezeigt."),
            QStringLiteral("Aktivieren Sie 𝐊𝐨𝐧𝐭𝐢𝐧𝐮𝐢𝐞𝐫𝐥𝐢𝐜𝐡𝐞 Ü𝐛𝐞𝐫𝐰𝐚𝐜𝐡𝐮𝐧𝐠 für automatische Aktualisierungen."),
        },
            {}
        },
        {
            QStringLiteral("betriebsmodi"),
            QStringLiteral("Betriebsmodi"),
            {},
            {
            QStringLiteral("𝐄𝐢𝐧𝐦𝐚𝐥𝐢𝐠𝐞𝐫 𝐒𝐜𝐚𝐧: Sofortige Überprüfung des/der ausgewählten Ordners/Ordner."),
            QStringLiteral("𝐊𝐨𝐧𝐭𝐢𝐧𝐮𝐢𝐞𝐫𝐥𝐢𝐜𝐡𝐞 Ü𝐛𝐞𝐫𝐰𝐚𝐜𝐡𝐮𝐧𝐠: Beobachtet Änderungen in Echtzeit und aktualisiert die Tabelle automatisch."),
            QStringLiteral("𝐒𝐭𝐚𝐩𝐞𝐥𝐯𝐞𝐫𝐚𝐫𝐛𝐞𝐢𝐭𝐮𝐧𝐠: Extrahiert Metadaten oder führt Aktionen für mehrere Dateien gleichzeitig aus."),
        },
            {}
        },
        {
            QStringLiteral("tabelle-verstehen"),
            QStringLiteral("Verstehen der Elementtabelle"),
            {
            QStringLiteral("Jede Spalte zeigt eine Eigenschaft des Elements. Verwenden Sie Sortierung, Filter und Auswahl, um Elemente effizient zu finden und zu untersuchen."),
        },
            {
            QStringLiteral("𝐍𝐚𝐦𝐞: Dateiname oder Ordner; Doppelklick öffnet das Element."),
            QStringLiteral("𝐓𝐲𝐩: Erkannten Typ (Bild, Video, Dokument, Ordner)."),
            QStringLiteral("𝐆𝐫öß𝐞: In lesbaren Einheiten angezeigt (KB/MB/GB)."),
            QStringLiteral("𝐃𝐚𝐭𝐮𝐦: Letzte Änderung oder aufgezeichnetes Ereignisdatum."),
            QStringLiteral("𝐄𝐫𝐞𝐢𝐠𝐧𝐢𝐬: Angezeigte Aktion (erstellt, geändert, verschoben, gelöscht)."),
        },
            {}
        },
        {
            QStringLiteral("detailbereich"),
            QStringLiteral("Detailbereich & Metadaten"),
            {
            QStringLiteral("Wenn ein Element ausgewählt ist, zeigt der Seitenbereich relevante Metadaten und Schnellaktionen (Ordner öffnen, Pfad kopieren, Metadaten aktualisieren)."),
        },
            {
            QStringLiteral("𝐕𝐨𝐥𝐥𝐬𝐭ä𝐧𝐝𝐢𝐠𝐞𝐫 𝐏𝐟𝐚𝐝: Speicherort der Datei auf der Festplatte."),
            QStringLiteral("𝐀𝐮𝐭𝐨𝐫 / 𝐄𝐫𝐬𝐭𝐞𝐥𝐥𝐞𝐫: Falls in den Metadaten vorhanden."),
            QStringLiteral("𝐀𝐛𝐦𝐞𝐬𝐬𝐮𝐧𝐠𝐞𝐧: Für Bilder (Breite × Höhe)."),
            QStringLiteral("𝐃𝐚𝐮𝐞𝐫: Für Audio/Video."),
            QStringLiteral("𝐁𝐢𝐭𝐫𝐚𝐭𝐞: Für Medien, falls verfügbar."),
            QStringLiteral("𝐁𝐞𝐫𝐞𝐜𝐡𝐭𝐢𝐠𝐮𝐧𝐠𝐞𝐧: Zeigt Schutz- oder Schreibbeschränkungen an."),
        },
            {}
        },
        {
            QStringLiteral("datei-aktionen"),
            QStringLiteral("Aktionen für Dateien"),
            {},
            {
            QStringLiteral("Ö𝐟𝐟𝐧𝐞𝐧: Öffnen mit der systemweiten Standardanwendung (Doppelklick oder Öffnen-Button)."),
            QStringLiteral("𝐊𝐨𝐩𝐢𝐞𝐫𝐞𝐧 / 𝐕𝐞𝐫𝐬𝐜𝐡𝐢𝐞𝐛𝐞𝐧: Verwenden Sie Kopieren/Einfügen oder Drag & Drop, um Dateien zwischen Ordnern zu verschieben."),
            QStringLiteral("𝐔𝐦𝐛𝐞𝐧𝐞𝐧𝐧𝐞𝐧 / 𝐋ö𝐬𝐜𝐡𝐞𝐧: Über das Kontextmenü; permanente Aktionen erfordern eine Bestätigung."),
            QStringLiteral("𝐖𝐢𝐞𝐝𝐞𝐫𝐡𝐞𝐫𝐬𝐭𝐞𝐥𝐥𝐞𝐧: Falls verfügbar, zuletzt gelöschte Elemente wiederherstellen."),
            QStringLiteral("𝐄𝐢𝐠𝐞𝐧𝐬𝐜𝐡𝐚𝐟𝐭𝐞𝐧: Vollständige Metadaten und Ereignishistorie der Datei anzeigen."),
        },
            {}
        },
        {
            QStringLiteral("suche-filter"),
            QStringLiteral("Suche und Filter"),
            {},
            {
            QStringLiteral("𝐒𝐮𝐜𝐡𝐞: Verwenden Sie das Suchfeld, um Elemente nach Name oder Begriff zu finden."),
            QStringLiteral("𝐅𝐢𝐥𝐭𝐞𝐫: Wenden Sie Filter nach Typ, Größe, Datum oder Ereignis an, um Ergebnisse einzugrenzen."),
            QStringLiteral("𝐅𝐢𝐥𝐭𝐞𝐫 𝐤𝐨𝐦𝐛𝐢𝐧𝐢𝐞𝐫𝐞𝐧: Verwenden Sie mehrere Filter zusammen für präzise Ergebnisse."),
        },
            {}
        },
        {
            QStringLiteral("speichern-wiederherstellen"),
            QStringLiteral("Speichern und Wiederherstellen der Ansicht"),
            {},
            {
            QStringLiteral("𝐒𝐭𝐚𝐭𝐮𝐬 𝐬𝐩𝐞𝐢𝐜𝐡𝐞𝐫𝐧: Speichern Sie die aktuelle Spaltenanordnung und Filter als Profil."),
            QStringLiteral("𝐖𝐢𝐞𝐝𝐞𝐫𝐡𝐞𝐫𝐬𝐭𝐞𝐥𝐥𝐞𝐧: Laden Sie ein gespeichertes Profil, um Layout und Filter wiederherzustellen."),
        },
            {}
        },
        {
            QStringLiteral("stapelverarbeitung"),
            QStringLiteral("Stapelverarbeitung"),
            {
            QStringLiteral("Wählen Sie mehrere Elemente aus, um Metadaten zu extrahieren oder Batch-Aktionen auszuführen. Fortschritt und Steuerungen sind verfügbar, um anzuhalten oder abzubrechen."),
        },
            {
            QStringLiteral("𝐄𝐱𝐭𝐫𝐚𝐤𝐭𝐢𝐨𝐧 𝐬𝐭𝐚𝐫𝐭𝐞𝐧: Wählen Sie Elemente und führen Sie die Batch-Metadatenextraktion aus."),
            QStringLiteral("𝐅𝐨𝐫𝐭𝐬𝐜𝐡𝐫𝐢𝐭𝐭 ü𝐛𝐞𝐫𝐰𝐚𝐜𝐡𝐞𝐧: Verfolgen Sie über Fortschrittsbalken und Meldungsbereich."),
            QStringLiteral("𝐏𝐚𝐮𝐬𝐞/𝐀𝐛𝐛𝐫𝐞𝐜𝐡𝐞𝐧: Verwenden Sie die Steuerelemente, um die Verarbeitung zu unterbrechen."),
        },
            {}
        },
        {
            QStringLiteral("berichte-statistiken"),
            QStringLiteral("Berichte & Statistiken"),
            {
            QStringLiteral("Der Statistik-Bereich erstellt Diagramme zu Dateitypen, Festplattennutzung und Ereignistrends. Exportieren Sie Bilder oder CSV für die externe Analyse."),
        },
            {
            QStringLiteral("𝐃𝐢𝐚𝐠𝐫𝐚𝐦𝐦𝐞 𝐞𝐫𝐬𝐭𝐞𝐥𝐥𝐞𝐧: Wählen Sie Metriken, um Verteilungen und Trends zu visualisieren."),
            QStringLiteral("𝐄𝐱𝐩𝐨𝐫𝐭𝐢𝐞𝐫𝐞𝐧: Speichern Sie Diagramme als Bilder oder exportieren Sie Daten als CSV."),
        },
            {}
        },
        {
            QStringLiteral("ereignis-ueberwachung"),
            QStringLiteral("Ereignisüberwachung"),
            {},
            {
            QStringLiteral("𝐄𝐫𝐞𝐢𝐠𝐧𝐢𝐬𝐭𝐲𝐩𝐞𝐧: Erstellung, Änderung, Entfernung und Verschiebung."),
            QStringLiteral("𝐄𝐜𝐡𝐭𝐳𝐞𝐢𝐭𝐚𝐧𝐬𝐢𝐜𝐡𝐭: Kürzliche Ereignisse werden zur schnellen Überprüfung hervorgehoben."),
            QStringLiteral("𝐁𝐞𝐧𝐚𝐜𝐡𝐫𝐢𝐜𝐡𝐭𝐢𝐠𝐮𝐧𝐠𝐞𝐧: Konfigurieren Sie visuelle oder akustische Alarme in den Einstellungen."),
        },
            {}
        },
        {
            QStringLiteral("einstellungen-de"),
            QStringLiteral("Einstellungen"),
            {
            QStringLiteral("Passen Sie Sprache, Scan-Verhalten, Benachrichtigungen und Updates an. Überprüfen Sie diese Optionen nach der Installation."),
        },
            {
            QStringLiteral("𝐒𝐩𝐫𝐚𝐜𝐡𝐞: Wählen Sie die UI-Sprache."),
            QStringLiteral("𝐒𝐜𝐚𝐧-𝐕𝐞𝐫𝐡𝐚𝐥𝐭𝐞𝐧: Konfigurieren Sie Zeitplan, Tiefe und Ausnahmen."),
            QStringLiteral("𝐁𝐞𝐧𝐚𝐜𝐡𝐫𝐢𝐜𝐡𝐭𝐢𝐠𝐮𝐧𝐠𝐞𝐧: Aktivieren oder deaktivieren Sie Warnungen."),
            QStringLiteral("𝐔𝐩𝐝𝐚𝐭𝐞𝐬: Wählen Sie automatische oder manuelle Prüfungen."),
        },
            {}
        },
        {
            QStringLiteral("haeufige-probleme-de"),
            QStringLiteral("Häufige Probleme und Lösungen"),
            {},
            {
            QStringLiteral("𝐒𝐜𝐚𝐧 𝐡ä𝐧𝐠𝐭 𝐨𝐝𝐞𝐫 𝐅𝐞𝐡𝐥𝐞𝐫: Warten Sie kurz; wenn es weiterhin besteht, starten Sie den Scan oder die Anwendung neu."),
            QStringLiteral("𝐄𝐥𝐞𝐦𝐞𝐧𝐭𝐞 𝐟𝐞𝐡𝐥𝐞𝐧: Überprüfen Sie, ob der Ordner hinzugefügt wurde und die App Leserechte hat."),
            QStringLiteral("𝐊𝐚𝐧𝐧 𝐧𝐢𝐜𝐡𝐭 ö𝐟𝐟𝐧𝐞𝐧: Stellen Sie sicher, dass eine zugeordnete Anwendung für den Dateityp vorhanden ist."),
            QStringLiteral("𝐌𝐞𝐭𝐚𝐝𝐚𝐭𝐞𝐧 𝐟𝐞𝐡𝐥𝐞𝐧: Nicht alle Dateien enthalten Metadaten; versuchen Sie, zu aktualisieren oder per Batch zu verarbeiten."),
        },
            {}
        },
        {
            QStringLiteral("kuerzel-de"),
            QStringLiteral("Tastenkürzel"),
            {},
            shortcut_lines(QStringLiteral("de_DE")),
            {}
        },
        {
            QStringLiteral("best-practices-de"),
            QStringLiteral("Gute Praxis"),
            {},
            {
            QStringLiteral("Führen Sie einen ersten Scan in einem kleinen Ordner durch, bevor Sie große Vorgänge starten."),
            QStringLiteral("Sichern Sie Zustände und Einstellungen vor Batch-Vorgängen."),
            QStringLiteral("Verwenden Sie Filter, um sich auf relevante Elemente zu konzentrieren."),
        },
            {}
        },
        {
            QStringLiteral("logs-diagnostik-de"),
            QStringLiteral("Logs und Diagnose"),
            {},
            {
            QStringLiteral("Die Anwendungsprotokolle können bei der Diagnose helfen; prüfen Sie die von der Anwendung erzeugte Logdatei hier: ") + dataDir,
        },
            {}
        },
        {
            QStringLiteral("faq-de"),
            QStringLiteral("Häufig gestellte Fragen (FAQ)"),
            {},
            {},
            {
        {
            QStringLiteral("Wo werden meine Daten gespeichert?"),
            {
            QStringLiteral("Aufgaben und Konfigurationsdateien werden gespeichert in: ") + dataDir,
            QStringLiteral("Prüfen Sie dieses Verzeichnis, um Persistenzdateien und Logs zu finden."),
        },
            {}
        },
    }
        },
        {
            QStringLiteral("support-de"),
            QStringLiteral("Wie erhalte ich Hilfe und Support"),
            {},
            {
            QStringLiteral("Prüfen Sie den Abschnitt 'Über' in der Anwendung für offizielle Informationen und Versionshinweise."),
            QStringLiteral("Für komplexe Probleme erzeugen Sie Logs und senden Sie diese an den Support. Logdateien befinden sich unter: ") + dataDir,
            QStringLiteral("Senden Sie die Logdateien und eine detaillierte Problembeschreibung an die Support-E-Mail: linceu_lighthouse@outlook.com."),
        },
            {}
        },
    };
}

}  // namespace source::ui::manual
