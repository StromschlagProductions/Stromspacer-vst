# Stromspacer · v0.1.1 DEV

**Intelligent Dialogue Unmasking · STROMSCHLAG AUDIO / LIVE SERIES**

Frequenzselektive Absenkung eines Hintergrundsignals durch einen externen
Dialog-Sidechain. Zwei Makroregler, eigenständige kausale 28-Band-Engine,
0 Samples Host- und zusätzliche Transportlatenz. Keine offizielle Veröffentlichung.

## DEV-Downloads

v0.1.1 DEV korrigiert ausschließlich die BYPASS-Zustandsanzeige. Ein/aus,
Projektladen und Host-Automation werden in echten nativen Editoren samt
Pixelscreenshots geprüft. Die DSP- und Prozessordateien bleiben bytegleich.
Nachweis: [BYPASS-Korrektur](docs/BYPASS-v0.1.1.md).


Keine offizielle Veröffentlichung. Vollständig geprüfter Entwicklungsstand
im eigenen Repository-Branch dev/0.1:

- [Windows x64 VST3](https://github.com/StromschlagProductions/Stromspacer-vst/raw/refs/heads/dev/0.1/downloads/Stromspacer-0.1.1-DEV-Windows-x64-VST3.zip)
- [Vollständiger Quellcode einschließlich JUCE](https://github.com/StromschlagProductions/Stromspacer-vst/raw/refs/heads/dev/0.1/downloads/Stromspacer-0.1.1-DEV-Source.zip)
- [Hörbeispiele und Messungen](https://github.com/StromschlagProductions/Stromspacer-vst/raw/refs/heads/dev/0.1/downloads/Stromspacer-0.1-DEV-Audio-Examples.zip)
- [SHA256-Prüfsummen v0.1.1](downloads/SHA256SUMS-v0.1.1.txt)

## Bedienung

- **AMOUNT 0–100 %**, Startwert 40 %: Intensität der dynamischen Absenkung.
  0 % wird nach einer kurzen Glättung vollständig neutral.
- **FOCUS 0–100 %**, Startwert 65 %: stufenlos von spiegelbildlicher
  Spektralabsenkung zu Sprachgewichtung und Konkurrenzanalyse. Auch bei 100 %
  bleibt die tatsächlich zugeführte Stimme die Grundlage.
- **BYPASS**: vollständiger neutraler Durchgang nach kurzer weicher Rückkehr.
  Doppelklick auf einen Regler stellt seinen Startwert wieder her.
- Rechts unten am sichtbaren Griff proportional von 75 bis 200 % skalieren.
  Fenstergröße wird im Projektzustand gespeichert; große Fenster werden beim
  Öffnen an den verfügbaren Bildschirm angepasst.

Ohne Sidechain bleibt das Hauptsignal neutral. Nach Ende eines Signals kehrt
die Bearbeitung weich zurück. Es gibt keine interne Ersatzsteuerung, keinen
Lookahead, kein Oversampling und keinen versteckten breitbandigen Ducker.

Die GUI zeigt reale Bandpegel (Graublau: Hintergrund, Grün: Sidechain) und die
aus den aktuell angewendeten Filterverstärkungen berechnete EQ-Antwort (Gold).
Die linke Skala bezeichnet Band-RMS in dBFS, die rechte die EQ-Absenkung in dB.
MAX EQ CUT ist das Maximum der aktuellen zusammengesetzten EQ-Antwort.
SPEECH ACTIVE/PAUSE* ist eine Pegel-/Spektralschätzung, **keine Spracherkennung**.
BUS OFF, SILENT und SIGNAL unterscheiden Routing und tatsächlich empfangene
Signalaktivität. Bei angehaltener Audioverarbeitung steht DISPLAY HOLD.

## Installation unter Windows x64

Die komplette **Stromspacer.vst3**-Ordnerstruktur aus dem Windows-Paket nach
`C:\Program Files\Common Files\VST3\` kopieren. Keine interne DLL einzeln
kopieren. DAW neu starten beziehungsweise Plugins neu einlesen lassen.
Der Pluginname im Host ist **Stromspacer**, Hersteller **Stromschlag Audio**.
Das Plugin wird nicht automatisch installiert; vorhandene Plugins werden
nicht verändert. Zum Entfernen ausschließlich diesen VST3-Ordner löschen.

Routing: [Studio One Pro 8](docs/STUDIO-ONE.md). Engine, Phasenverhalten und
Grenzen: [Technik](docs/TECHNIK.md). Tatsächliche Prüfnachweise:
[Testprotokoll](docs/TESTPROTOKOLL.md). Herkunft und Designstand:
[Referenz](docs/REFERENZ.md). Lizenzen: [Drittanbieter](THIRD_PARTY.md).
Objektiver Vergleich mit zwei Sprachaufnahmen und Streicherorchester:
[Messbericht](docs/measurements/MESSUNGEN.md), [Fachquellen](docs/FACHQUELLEN.md).

## Rebuild

Windows: Visual Studio 2022 oder neuer mit C++ Desktop-Workload, CMake >=3.22.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure -V
```

Linux: GCC/Clang, CMake, ALSA/X11/Freetype/Fontconfig/OpenGL-Entwicklungsdateien
und für GUI-Tests Xvfb (Paketliste im Workflow).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
xvfb-run -a ctest --test-dir build --output-on-failure -V
```

Nur portable DSP-Tests: `-DAUDIO_DSP_ONLY=ON`. Das vollständige Quellpaket
enthält JUCE 8.0.9 unter `third_party/JUCE`; ohne diesen Ordner lädt CMake den
festen, SHA256-geprüften JUCE-Commit. VST3 liegt nach dem Build unter
`build/Stromspacer_artefacts/Release/VST3/`. Kein automatisches Kopieren in
installierte Pluginverzeichnisse. Numerische Buildversion: 0.1.1.

Diese DEV-Version dient der praktischen Abnahme an echten Hörspielprojekten.
Werkseinstellungen sind konservative Entwicklungsausgangswerte. Ein positiver
Hörvergleich und eine garantierte Verbesserung der Verständlichkeit werden
nicht behauptet. Nach Auslieferung gilt Entwicklungsstopp bis zur Abnahme.
