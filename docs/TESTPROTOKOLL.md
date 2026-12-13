# Prüfstand · 0.1 DEV

Dieses Dokument wird mit den tatsächlich ausgeführten Prüfungen vervollständigt.
Build-Erfolg ist kein Hörtest. Rohprotokolle stehen unter `validation/`.

## Bereits lokal ausgeführt

GCC 14.2, Linux x64; portable DSP-Suite und dieselbe Suite mit ASan/UBSan
ohne Befund. Alle Assertions aktiv; keine von NDEBUG abhängigen Tests.

- Bitgenaue Neutralität ohne Sidechain, bei AMOUNT 0 und nach 9 s
  Rücklauf, geprüft bei 44,1/48/96/192 kHz.
- Sample 0 des aktiven Signalpfads enthält bereits die Impulsantwort.
- Sidechain allein am Hauptausgang: exakt 0.
- Klassischer 1-kHz-Sinus: −8,451 dB bei 1 kHz gegenüber −0,206 dB bei 80 Hz
  (AMOUNT 100 %). Frequenzselektivität nachgewiesen.
- Bass 100 Hz: FOCUS 0 → 100 reduziert den Eingriff von −8,116 auf −2,047 dB.
- Geringe spektrale Konkurrenz: −8,451 auf −0,596 dB.
- Kontinuierliche/monotone FOCUS-Zwischenwerte; leises Steuersignal mit
  0,0005 Spitzenamplitude (ca. −69 dBFS RMS) löst Bearbeitung aus.
- Rauschtest, Sample-Raten 8/22,05/44,1/48/96/192 kHz, 8000-Punkt-
  Frequenzprüfung, Filter stabil, gemessene Absenkungen unter 12 dB.
- Stereo-Hauptsignal mit identischen Kanälen bleibt identisch; ein
  gegenphasiger Stereo-Sidechain wird erkannt, Stereo-Pegelrelation bleibt
  auf 1e−12 erhalten. Bypass kehrt vollständig zur Neutralität zurück.
- Überwachte `operator new`/`new[]`-Aufrufe im portablen Audiopfad: 0.
- Ein lokaler Benchmark: 0,263 s für 10 s Stereo-Audio bei 48 kHz,
  ca. 2,63 % eines CPU-Kerns inklusive Testsignalerzeugung. Keine universelle
  CPU-Zusage; ASan-Lauf ca. 6,72 %. Details in den Rohlogs.

## Weitere Prüfungen

Native JUCE-Prozessor-/GUI-Tests, Windows-x64-Build und pluginval Strictness 8
unter Windows/Linux: vor Abschluss noch auszuführen beziehungsweise
abzuwarten. Ergebnisse werden nicht vorweggenommen.

## Praktische Abnahme

Studio One Pro 8, echte Produktionsprojekte, Orchester-Tutti, ruhige
Streicher, Atmosphären, männliche/weibliche Stimmen, Flüstern, Atmer und
Sprechpausen sind durch den Auftraggeber praktisch zu bewerten. Synthetische
Einzeltests ersetzen diese Bewertung nicht. Kein Vergleich mit dem
kommerziellen Trackspacer, keine erfundenen Hörurteile.
