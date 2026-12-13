# Lizenzen und Herkunft

- Stromspacer-Quellcode: Copyright (C) 2026 Stromschlag Audio, AGPL-3.0,
  vollständiger Lizenztext in `LICENSE`. Keine Gewährleistung.
- Direkt übernommene `Source/LiveSeries.h`, `Source/EditorGeometry.h`, Logo
  und Lucide-Asset: StromschlagProductions/Stromclip-vst; genaue Commits und
  Anpassungen in `docs/REFERENZ.md`. Originale Kennzeichnung bleibt erhalten.
- JUCE 8.0.9, Commit `f72bad64d29715216226685810c5196bd0d79d77`,
  https://github.com/juce-framework/JUCE : AGPLv3/commercial. Für diese DEV-
  Fassung gilt die AGPLv3-Option. Vollständige unveränderte Bedingungen in
  `third_party/JUCE/LICENSE.md` und den jeweiligen Modulen. Der vollständige
  JUCE-Quellbaum gehört zum Quellpaket, einschließlich eingebetteter Lizenzen.
- VST3-SDK im JUCE-Baum: Steinberg Media Technologies, dortige GPLv3-
  Lizenztexte unverändert. VST ist eine Marke der Steinberg Media Technologies.
- Produktsymbol `audio-lines`: Lucide Contributors / Feather, ISC, siehe
  `Assets/LUCIDE-LICENSE` und `Assets/icons/ORIGIN.md`.
- Originales Herstellerlogo: unverändert aus Stromclip; dessen Ursprung ist
  `Gale-vst/docs/logo-dunkel.png`, Commit
  `3c2242fbf2677ddc45b1d9e7865f9e4f9d69d786`. Markenrechte verbleiben beim
  Rechteinhaber, unabhängig von der Quellcodelizenz.
- Aktuell native Sans-Serif-Schrift des Betriebssystems, fett für den Titel,
  entsprechend dem tatsächlich vorgefundenen Referenzstand. Keine externe
  Fontdatei und keine erfundene Fontlizenz. Siehe ausstehender Fontabgleich.
- Eigenständig entwickelte DSP-Engine. Kein Wavesfactory-/Trackspacer-Code,
  keine proprietären Sprachmodelle oder Zielkurven übernommen.
- pluginval 1.0.4 (Tracktion) wird nur zur Prüfung eingesetzt und separat mit
  SHA256 verifiziert heruntergeladen; nicht Bestandteil der Plugin-Laufzeit.

Weitere Testdaten und reine Auswertungswerkzeuge sind gegebenenfalls separat
in `docs/MESSUNGEN.md` genannt; sie werden nicht in den Audioprozessor geladen.
