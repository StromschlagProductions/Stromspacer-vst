# Stromspacer v0.1.1 DEV — BYPASS-Anzeige

GUI-Korrektur entsprechend Stromvoice 0.2 und LIVE SERIES.
Eingeschaltet: Auswahlfarbe #76542C, ausgeschaltet: dunkelgrau #272D34.
Die Schrift ist in beiden Zuständen #EEEEEE. JUCE moduliert die Farbe bei
Hover/Tastaturfokus entsprechend dem unveränderten LIVE-SERIES-LookAndFeel.

Die vorhandene APVTS-ButtonAttachment-Verbindung bleibt die einzige Quelle
des sichtbaren Schaltzustands. Die zusätzliche Anzeige BYPASSED folgt jetzt
ebenfalls diesem Zustand und bleibt auch bei stehendem Transport aktuell.

## Tatsächlich geprüft

Windows: natives Editorfenster; Linux: echte JUCE-Editor-Komponente mit
Ereignisschleife und Offscreen-Rendering (Xvfb ohne Fenstermanager).
Prüfung auf der unveränderten logischen Editorfläche: echter Button-Klick ein/aus,
Projektzustand laden ein/aus bei offenem Editor, erneutes Öffnen ein/aus
und Host-Automation von einem Hintergrundthread ein/aus/ein.
Insgesamt zehn Zustände je Plattform. Gerenderte Hintergrundpixel,
weiße Schriftpixel und die tatsächlich gezeichnete zusätzliche Statuszeile
wurden geprüft. Der Schriftkantenvergleich erlaubt 2/255 pro Farbkanal für
positionsabhängige Kantenglättung; falsche oder fehlende Statusbeschriftung
überschreitet diese Grenze deutlich. Alle Prüfungen bestanden. Echte Editor-Captures und
Einzelergebnisse befinden sich unter bypass-v0.1.1/windows und linux.
Außerdem: DSP-/Prozessortests, pluginval Strictness 8 unter Windows/Linux
und portable DSP-ASan/UBSan bestanden.

SpacerEngine.h und PluginProcessor.h/.cpp sind bytegleich zum zuvor
ausgelieferten Stand 5d9424117c3893aaabdbb1786ccf6d9a2b6cb388.
Keine Änderung an Signalverarbeitung, Parametern/IDs, Bypass-Funktion oder
Latenz. Numerische Version 0.1.1, GUI v0.1.1 DEV; vollständiger Commit,
Binärhash und Ergebnisdaten in BUILDINFO.json.

Keine offizielle Veröffentlichung und keine Änderungen an Stromclip,
Stromvoice oder anderen Repositories. Eine Studio-One-Sitzung wird nicht
als durchgeführt ausgegeben. Nach Lieferung Entwicklungsstopp.

CI: https://github.com/StromschlagProductions/Stromspacer-vst/actions/runs/49613113180
Codecommit: 7cc86ec0232f7f7a66b35654d71a414b65baba99
