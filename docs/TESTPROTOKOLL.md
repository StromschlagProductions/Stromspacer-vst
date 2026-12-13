# Stromspacer 0.1 DEV · tatsächliche Prüfergebnisse

**Prüfdatum:** 13.12.2026. **Geprüfter Codecommit:**
`1ab622e3dd19443bf602aa6c758d3ddc2f216bcc`.
[Abgeschlossener CI-Lauf 49156536574](https://github.com/StromschlagProductions/Stromspacer-vst/actions/runs/49156536574):
Windows, Linux und Sanitizers jeweils **SUCCESS**. Spätere Liefer-/Dokumentations-
Commits ändern keine geprüften DSP-, GUI-, Ressourcen- oder Builddateien;
das Paketwerkzeug prüft diese Dateien byteweise gegen den Codecommit.
Dateihashes und Referenzstände stehen in BUILDINFO.json. Die finale GUI-Fußzeile zeigt v0.1 DEV.

## Automatische Prüfungen

| Prüfung | Tatsächlich ausgeführt / Ergebnis |
|---|---|
| Nativer Windows-x64-VST3-Build | Visual Studio / Windows GitHub Runner, erfolgreich |
| Nativer Linux-x64-VST3-Build | GCC / Ubuntu GitHub Runner und GCC 14.2 lokal, erfolgreich |
| pluginval Strictness 8 | Windows und Linux: Exitcode 0, explizites SUCCESS, keine Fehlermarker |
| ASan / UBSan | Portable DSP-Suite auf Linux lokal und im CI, ohne Befund; keine vollständige instrumentierte Windows-/Host-Prüfung |
| Tatsächliche Transportlatenz | Impulsantwort beginnt und hat ihr Maximum bei Sample 0, auch mit aufgebauter aktiver Bearbeitung, 44,1/48/96/192 kHz |
| Gemeldete Hostlatenz | 0 Samples im JUCE-Prozessor und im nativen pluginval-Scan |
| Neutralität | Bitgleich ohne Sidechain, bei AMOUNT 0 und nach vollständigem Rücklauf; float-Prozessor und double-Engine |
| Kein Sidechain-Übersprechen | Hauptsignal 0, Sidechain aktiv: Ausgang exakt 0, bei zurückgesetztem Hauptsignal-Filterzustand |
| Buskonfigurationen | Mono, Stereo, 5.1 und 7.1 jeweils mit deaktiviertem, Mono- oder Stereo-Sidechain; zusätzlich pluginval-Busprüfungen |
| Blockgrößen | Bitgleiche Resultate bei Partitionen 1/17/64/257/1024 Samples; pluginval zusätzlich 64–1024 mit Automations-Unterblöcken |
| Parameter / Zustand | AMOUNT/FOCUS/Bypass, XML-State, Parameter-Restore, Hostautomatisierung und Fuzzing; Fenstergrößen-Recall |
| GUI | Echte JUCE-Editoransichten 495/660/825/990/1320 px, 75–200 %, zusätzlich 2× HiDPI; Layoutprüfungen auf Textüberlauf/Überlappung bestanden |
| Bildschirm-Fitting | Wiederhergestellte Größe wird gegen tatsächlich verfügbare logische Bildschirmfläche geprüft, auch auf dem kleineren Windows-Runner-Desktop |
| Echtzeit | Überwachte new/new[]-Aufrufe im portablen Audiopfad: 0. Feste Arrays, keine Locks oder Dateizugriffe im Prozesspfad |
| Stereo | Identische Kanäle bleiben identisch; ursprüngliche Pegelrelation bis 1e−12 erhalten; gegenphasiger Stereo-Sidechain wird detektiert |
| Stabilität | Rauschen und Parameterwechsel bei 8/22,05/44,1/48/96/192 kHz: finite Ausgaben, keine instabilen Filter |

Die GUI-Bilder sind echte Komponentensnapshots mit ausdrücklich synthetischer
harmonischer Musik-/Sidechain-Anregung. Sie sind keine Mockups und keine
Screenshots einer Studio-One-Sitzung. Windows-Captures und Linux-Nachweise
sind gesondert abgelegt. Das Produkttitelfont entspricht exakt Stromclip
v1.0: Selawik Bold 1.01, Originalressource samt OFL-Lizenz eingebettet.

## Quantitative DSP-Befunde

- FOCUS 0 %, AMOUNT 100 %, 1-kHz-Sidechain: **−8,451 dB bei 1 kHz**,
  dagegen **−0,206 dB bei 80 Hz**. Frequenzselektivität nachgewiesen.
- 100-Hz-Sidechain und passender Hintergrund: FOCUS 0 → 100 reduziert den
  Eingriff von **−8,116 auf −2,047 dB**. Bass wird zurückhaltender behandelt.
- 1-kHz-Stimme gegen 100-Hz-Hintergrund: **−8,451 auf −0,596 dB**;
  Konkurrenzanalyse verringert unnötige Bearbeitung.
- Zwischenwerte FOCUS 0/25/50/75/100 ergeben kontinuierliche, monotone
  Anforderungsänderungen. Bei fehlender Konkurrenz wird FOCUS 100 neutral.
- Leises synthetisches Steuersignal mit 0,0005 Spitzenamplitude,
  etwa **−69 dBFS RMS**, löst weiterhin Bearbeitung aus. Das ist kein
  Nachweis einer semantischen Flüstererkennung.
- Zeitverlauf im 1-kHz-Test: aktiv **8,514 dB**, nach **30 ms** Pause
  **8,506 dB**, nach **3,03 s** Pause **0,00115 dB**. Nach 9 s ist das
  Signal bitgenau neutral. Keine vollständige Freigabe zwischen kurzen
  Silbenpausen.
- Vorberechnete stationäre Obergrenze nominell 12 dB mit 0,25 dB Reserve.
  Im Rauschtest gemessene Maxima über ein 8000-Punkt-Raster: ca.
  **8,75–9,60 dB**, abhängig von Samplerate. Die Grenze ist keine
  Sample-Peak-Garantie für transientes oder moduliertes Material.
- Einzelkern-Benchmark inklusive Testsignalerzeugung für 10 s Stereo / 48 kHz:
  **Windows 0,337 s (3,37 %)**, **Linux CI 0,223 s (2,23 %)**,
  lokal zuletzt **0,270 s (2,70 %)**. Diese Werte sind Messungen auf den
  jeweiligen Runnern, keine allgemeine CPU-Zusage. GUI-Last ist separat.

## Reale Sprache mit Streicherorchester

Zwei rechtmäßig nutzbare Sprachaufnahmen (männlich/weiblich, LibriSpeech,
CC BY 4.0) wurden mit Brahms / US Army Strings (Public Domain) kombiniert.
Je bis 14 s, Originaldateien 22,05 kHz mono, auf 48 kHz resampelt. Sämtliche
Quellen, SHA256, Pegel, Skripte und Einzelwerte:
[Messbericht](measurements/MESSUNGEN.md), [Attribution](measurements/AUDIO-LIZENZEN.md).

| Test | Original-STOI | Klassisch: AMOUNT 40, FOCUS 0 | Fokussiert: AMOUNT 60, FOCUS 100 | Änderung der relativen Hintergrundabweichung |
|---|---:|---:|---:|---:|
| Männliche Stimme | 0,5640 | 0,6266 | 0,6221 | −9,4 % |
| Weibliche Stimme | 0,6287 | 0,6917 | 0,6889 | −1,7 % |

Der klassische AMOUNT-Vergleich wurde aus 10/20/30/40/50/60 nach dem
nächstgelegenen STOI-Wert gewählt. Die Werte sind **ähnlich, nicht identisch**.
Die Hintergrundabweichung ist RMS(processed − original)/RMS(original) und
berücksichtigt auch kausale Phasenänderungen. Sie ist kein Wahrnehmungsmodell.
Die zwei Beispiele stützen das Entwicklungsziel eingeschränkt, begründen
aber weder allgemeine Überlegenheit noch garantierte Verständlichkeit.
Keine exakte SII-Berechnung, kein kommerzieller Trackspacer-Vergleich,
keine erfundenen subjektiven Hörtests. Die Werkseinstellungen 40/65 bleiben
bewusst konservative Ausgangswerte für die praktische Abnahme.

## Verbleibende praktische Abnahme

Studio One Pro 8 ist in der Entwicklungsumgebung nicht installiert. Das
Routing wurde als regulärer externer VST3-Sidechain implementiert und auf
Prozessor-/Validator-Ebene geprüft; die konkrete Studio-One-Sitzung und die
Routinganleitung müssen beim Auftraggeber praktisch bestätigt werden.

Die musikalische Bewertung an echten Hörspielprojekten, einschließlich
Orchester-Tutti, ruhigen Streicherflächen, breiten Stereo-Atmosphären,
Wortanfängen, echten Flüsteraufnahmen, Atmern, Sibilanz und Dialograuschen,
ist offen. Die Aktivitätsanzeige ist ausdrücklich eine Pegel-/Spektralschätzung,
keine sichere Spracherkennung. Insbesondere Atmer und stationäres Rauschen
lassen sich damit nicht zuverlässig semantisch unterscheiden.

Kein Lookahead: der allererste Wortanlaut kann vor aufgebauter Analyse
teilweise ungeschützt bleiben. Frequenzabhängige Phase und Reaktionszeiten
sind in TECHNIK.md von der nachgewiesenen Transportlatenz getrennt erklärt.

Keine offizielle Veröffentlichung, kein Homepage-/Bundle-Eingriff und keine
Änderung anderer Plugin-Repositories. Nach Auslieferung gilt Entwicklungsstopp
bis zur praktischen Abnahme durch den Auftraggeber.
