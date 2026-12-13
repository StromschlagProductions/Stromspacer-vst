# Externer Sidechain · Studio One Pro 8

Vorgesehenes Routing (die genaue deutsche Beschriftung der Host-Schaltflächen
kann mit der Sprache und dem Studio-One-Build variieren):

1. Musik, Atmosphären oder Geräusche auf einen eigenen Hintergrundbus führen.
2. **Stromspacer als Insert auf diesem Hintergrundbus** einsetzen.
3. Im Pluginfenster den externen **Sidechain** des Hosts aktivieren.
4. Auf dem Sprecher-/Dialogbus einen Send anlegen. Unter den Sidechain-
   Zielen die entsprechende Instanz **Stromspacer – Sidechain** wählen.
   Falls mehrere Instanzen existieren, das Ziel anhand des Hintergrundbusses
   eindeutig zuordnen.
5. Den Send einschalten und zunächst auf 0 dB stellen. Ein Post-Fader-Send
   folgt der hörbaren Dialoglautstärke. Ein Pre-Fader-Send steuert unabhängig
   vom Sprecherfader und sollte bewusst gewählt werden.
6. Sprecherbus weiterhin regulär an die Summe routen. Der Sidechain-Send ist
   nur ein Steuersignal; er ersetzt den hörbaren Dialogsignalweg nicht.
7. AMOUNT zunächst 40 %, FOCUS 65 %. Bei reiner Musik ohne Sprache muss
   SIGNAL in SILENT übergehen und die goldene EQ-Kurve weich auf 0 dB
   zurückkehren. Bei abgewähltem Bus muss BUS OFF erscheinen.
8. Mit Bypass vergleichen und AMOUNT sparsam einstellen. Für den Vergleich
   genügend Zeit für die interne weiche Rückkehr lassen.

**Signalfluss:** Dialogbus → hörbare Summe; zusätzlich Dialog-Send →
Stromspacer-Sidechain. Hintergrundbus → Stromspacer-Haupteingang → Summe.
Der Sidechain wird zu keinem Zeitpunkt dem Plugin-Ausgang beigemischt.

Mono-Hintergrund/Mono-Sidechain, Stereo/Mono und Stereo/Stereo werden
unterstützt. Bei Stereo-Sidechain wird Energie beider Kanäle gemittelt,
damit auch gegenphasige Signale den Detektor erreichen. Alle Hauptkanäle
erhalten dieselbe Filterkurve. Kein M/S-Modus, keine Stereo-Verbreiterung.

Fehlersuche: BUS OFF bedeutet deaktivierter externer Bus. SILENT bedeutet
aktivierter Bus ohne messbares Signal. DISPLAY HOLD bedeutet, dass die GUI
keinen neuen Audioframe erhalten hat (z. B. Transport steht oder Host
suspendiert das Plugin). Bei SIGNAL ohne hörbare Wirkung zunächst AMOUNT,
Bypass, Dialogsend und tatsächliche spektrale Konkurrenz prüfen. FOCUS 100 %
kann bei geringer Konkurrenz absichtlich deutlich weniger eingreifen.

Diese Anleitung beschreibt das vorgesehene VST3-Routing. Eine praktische
Studio-One-Pro-8-Sitzung ist separat durch den Auftraggeber abzunehmen;
der Host ist in der Entwicklungsumgebung nicht installiert.
