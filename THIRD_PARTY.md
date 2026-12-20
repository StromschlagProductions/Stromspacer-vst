# Lizenzen und Herkunft

- Stromspacer-Quellcode: Copyright (C) 2026 Stromschlag Audio, AGPL-3.0,
  vollständiger Lizenztext in `LICENSE`. Keine Gewährleistung.
- Direkt übernommene `Source/LiveSeries.h`, `Source/EditorGeometry.h`, Logo
  und Lucide-Asset: StromschlagProductions/Stromclip-vst; genaue Commits und
  Anpassungen in `docs/REFERENZ.md`. Originale Kennzeichnung bleibt erhalten.
- JUCE 8.0.9, Commit `f72bad64d29715216226685810c5196bd0d79d77`,
  https://github.com/juce-framework/JUCE : AGPLv3/commercial. Für diese Release-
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
- Produkttitel: unverändertes Microsoft Selawik Bold 1.01 aus dem finalen
  Stromclip-v1.0-Stand, SHA256
  `f0db5e174a90e0956ad7d2844bdca1d5e6da92ec65b2c04e57ba9b180668c904`.
  Copyright 2015 Microsoft Corporation, Reserved Font Name Selawik, SIL
  Open Font License 1.1. Vollständiger Text in `Assets/fonts/OFL.txt`,
  Herkunft in `Assets/fonts/ORIGIN.md`. Eingebetteter echter Bold-Schnitt,
  keine synthetische Fettung oder Betriebssystemersatzschrift im Titel.
  Funktionale Schriftrollen bleiben native Sans Serif.
- Eigenständig entwickelte DSP-Engine. Kein Wavesfactory-/Trackspacer-Code,
  keine proprietären Sprachmodelle oder Zielkurven übernommen.
- pluginval 1.0.4 (Tracktion) wird nur zur Prüfung eingesetzt und separat mit
  SHA256 verifiziert heruntergeladen; nicht Bestandteil der Plugin-Laufzeit.

Weitere Testdaten und reine Auswertungswerkzeuge sind gegebenenfalls separat
in `docs/measurements/MESSUNGEN.md` genannt; sie werden nicht in den Audioprozessor geladen.

Im Windows-Paket liegen zusätzliche Original-Lizenztexte für die verwendeten
JUCE-Unterkomponenten unter Licenses/JUCE/ (u. a. zlib, libpng, JPEG,
HarfBuzz, SheenBidi und VST3). Der vollständige unveränderte Quellbaum mit
sämtlichen Modulhinweisen ist zusätzlich im zugehörigen Quellpaket enthalten.
