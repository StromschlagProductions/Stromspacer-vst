# Stromspacer 1.0

**Intelligent Dialogue Unmasking · Stromschlag Audio · LIVE SERIES**

Frequenzselektiver Platz für Sprache in Musik und Atmosphäre, gesteuert durch einen externen Sidechain. **0 Samples tatsächliche und gemeldete zusätzliche Transportlatenz.** Die abgenommene Audioverarbeitung aus `dev/0.1` / `4ba7e705542f9d763953b0d266681bba16ea483d` wird für dieses offizielle Release unverändert übernommen.

![Stromspacer v1.0 – tatsächlicher nativer Windows-Editor](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-100.png)

## Offizielle Downloads

- [Stromspacer 1.0 Release](https://github.com/StromschlagProductions/Stromspacer-vst/releases/tag/v1.0)
- [Windows x64 VST3](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-Windows-x64-VST3.zip)
- [Vollständiger Quellcode einschließlich JUCE und Lizenzen](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-Source.zip)
- [SHA256-Prüfsummen](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/SHA256SUMS.txt)
- [Tatsächliches Release-Testprotokoll](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-Testprotokoll.md) · [Build-/Kompatibilitätsnachweis](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-BUILDINFO.json)

Maßgeblich ist der unveränderliche Tag **v1.0** am geprüften Produkt-Commit. Öffentliche Version **1.0**, technische Version **1.0.0**, GUI-Fußzeile **LIVE SERIES · v1.0 · VST3**. Produkt-/Bundle-Name **Stromspacer / Stromspacer.vst3**. Frühere DEV-Branches, Downloads und Nachweise bleiben erhalten; sie werden nicht überschrieben.

## Bedienung

Zwei Makroregler: **AMOUNT 0–100 %**, Startwert 40 %, dosiert die Absenkung; **FOCUS 0–100 %**, Startwert 65 %, bewegt sich von spektraler Spiegelabsenkung zu Sprachgewichtung und Konkurrenzanalyse. Auch bei 100 % bleibt das tatsächlich zugeführte Steuersignal die Grundlage. **BYPASS** stellt nach kurzer weicher Rückkehr neutralen Durchgang her; sein Zustand ist deutlich sichtbar. Doppelklick stellt den jeweiligen Startwert wieder her.

Ohne externen Sidechain bleibt das Hauptsignal neutral. Nach Signalende kehrt die Bearbeitung weich zurück. Keine interne Ersatzsteuerung, kein Lookahead, kein Oversampling und kein versteckter breitbandiger Ducker. Die GUI zeigt reale Bandpegel (Graublau: Hintergrund, Grün: Sidechain) und die EQ-Antwort aus den tatsächlich angewendeten Filterverstärkungen (Gold).

SPEECH ACTIVE/PAUSE ist eine Pegel-/Spektralschätzung, keine Spracherkennung. BUS OFF, SILENT und SIGNAL unterscheiden Routing und empfangene Aktivität; bei angehaltener Verarbeitung steht DISPLAY HOLD. Die kausalen Filter können Phase und Frequenzgang verändern; 0 Samples zusätzliche Transportlatenz ist keine Zusage phasenidentischer Bearbeitung.

Originales Herstellerlogo, eingebettetes **Selawik Bold**, bestehende LIVE-SERIES-Palette und sichtbarer Bypass-Zustand bleiben erhalten. Rechts unten proportional von **75–200 %** skalieren. Fenstergröße wird im Hostprojekt gespeichert und beim Öffnen an die verfügbare Arbeitsfläche angepasst.

## Installation und Upgrade

1. DAW schließen, Projektkopie und bisherigen vollständigen **Stromspacer.vst3**-Ordner sichern.
2. Windows-ZIP entpacken und den gesamten neuen **Stromspacer.vst3**-Ordner nach `C:\Program Files\Common Files\VST3\` kopieren. Keine interne DLL einzeln kopieren und keine umbenannte Zweitkopie mit derselben Plugin-ID parallel installieren.
3. Host neu starten beziehungsweise Plugins neu einlesen. Hersteller: **Stromschlag Audio**, Produkt: **Stromspacer**. Fußzeile **v1.0** prüfen.
4. [Upgrade-Hinweise und bestehende Migrationen](docs/UPGRADE.md) beachten.

[Installation](docs/INSTALLATION.md) · [Technik](docs/TECHNIK.md) · [Testprotokoll](docs/TESTPROTOKOLL.md).

## Native Editor-Aufnahmen

[75 %](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-75.png) · [100 %](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-100.png) · [125 %](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-125.png) · [150 %](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-150.png) · [200 %](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-200.png) · [100 % bei 2× Pixeldichte](https://github.com/StromschlagProductions/Stromspacer-vst/releases/download/v1.0/Stromspacer-v1.0-100-HiDPI.png).

Die Bilder werden aus dem tatsächlichen Release-Editor mit den vorhandenen dokumentierten Testsignalen erzeugt, ohne Bildretusche. Keine zusätzliche Studio-One-Sitzung wird behauptet. Die praktische Hörabnahme des Entwicklungsstands hat der Auftraggeber bestätigt.

## Bauen und prüfen

CMake ≥3.22, C++17; Windows: Visual Studio x64 mit C++ Desktop-Workload.

```sh
cmake -S . -B build -A x64
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure -V
```

Das vollständige Source-ZIP enthält das passende JUCE 8.0.9 unter `third_party/JUCE` einschließlich erforderlicher Lizenztexte. Im Git-Checkout lädt CMake den festen SHA256-geprüften JUCE-Commit. Portable Tests: `-DAUDIO_DSP_ONLY=ON`. Linux-Abhängigkeiten und vorhandene Sanitizer-/GUI-/VST3-Prüfungen stehen im Workflow. Windows und Linux müssen pluginval **Strictness 8** vollständig bestehen. Vorhandene fachliche Prüfungen bleiben aktiv; neue Paket-Gates prüfen den unveränderten Audiostand, die alten IDs/CIDs und die Übereinstimmung von Source und Windows-Modul.

Keine Homepage-Bundle-Mitgliedschaft: LIVE SERIES bleibt von den acht Hörspiel-Plugins getrennt. AGPL-3.0; [Lizenz- und Herkunftshinweise](THIRD_PARTY.md).

[Sidechain-Routing in Studio One Pro 8](docs/STUDIO-ONE.md) · [Historische Hörbeispiele und Messungen](docs/measurements/MESSUNGEN.md).
