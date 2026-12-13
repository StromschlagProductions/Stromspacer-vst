# Verbindliche Designreferenz · Stromclip v1.0

**Final verwendeter Referenzcommit:**
[`1dbd5a908664a2178f76e49331c991c08dc03e85`](https://github.com/StromschlagProductions/Stromclip-vst/tree/1dbd5a908664a2178f76e49331c991c08dc03e85),
offizieller Tag **v1.0**. Der Tag wurde während dieser Entwicklung verfügbar
und vor Auslieferung erneut geprüft. Alle Referenz-Checkouts ausschließlich
lesend; keine Änderungen an Stromclip oder anderen Plugin-Repositories.

Direkt unverändert übernommen:

- Source/LiveSeries.h, Source/EditorGeometry.h.
- Source/ProductTypography.h und Source/ProductTypography.cpp.
- Assets/stromschlag-logo.png, Assets/LUCIDE-LICENSE.
- Assets/icons/audio-lines.svg, zugehöriges ORIGIN.md.
- Vollständiges Assets/fonts/ mit **Selawik Bold 1.01**, Originaldatei,
  OFL-1.1-Lizenz und Herkunft/Prüfsumme.
- Gemeinsames Designsystem und Dokumentation der Produkttypografie.

Der Titel verwendet exakt live::productFont(38) beziehungsweise
live::FontRole::productTitle aus Stromclip v1.0. Der echte Bold-Schnitt
wird eingebettet, ohne Installation oder synthetische Fettung. SHA256 der
Fontdatei: f0db5e174a90e0956ad7d2844bdca1d5e6da92ec65b2c04e57ba9b180668c904.

Palette, 660×660-Grundfläche, transformierte Inhaltsfläche, Drehregler-
LookAndFeel, Statusfeld und 18-px-Resize-Griff folgen dieser Referenz.
Der Header richtet Logo, Produktsymbol, Titel und Statusfeld auf die
Mittelachse y=67,5 aus. Titelhöhe 38 logische Pixel, funktionale Schriftrollen
unverändert. Screenshot-/Layouttests prüfen den eingebetteten Font in der
echten Editoransicht.

Zu Beginn zusätzlich untersucht: dev/0.2 bei
512f9ade9d00251dc5214506bee32f968ddf3e37 und der damalige Vorabstand
release/1.0 bei f061105ff30c30062476f15010c883176778c40a.
Der ältere Branch dev/0.1 wurde nicht als Basis verwendet.

Aktuelle Titeldefinitionen von SpatialLab-vst und Locations-vst wurden nur
lesend geprüft. Maßgeblich für die tatsächlich eingebettete Schrift ist
der oben genannte finale Stromclip-v1.0-Stand.

## Ergänzung des Auftraggebers zur GUI-Version

Die untere Fußzeile zeigt verbindlich **LIVE SERIES · v0.1 DEV · VST3**.
Das vorangestellte kleine v ist Teil der grafischen Versionsanzeige. Diese
Ergänzung wird ausschließlich in Stromspacer umgesetzt; der veröffentlichte
Stromclip-Stand und seine Binärdateien bleiben unverändert.
