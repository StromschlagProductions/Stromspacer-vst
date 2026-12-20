# Stromspacer v1.0 · tatsächliches Release-Testprotokoll

Getesteter Produkt-Commit: `b9ffe12a8dde3dd7c0df08d8e322c30d8e9cea3c`. Abgenommene Grundlage: `dev/0.1` / `4ba7e705542f9d763953b0d266681bba16ea483d`.

[Abgeschlossener nativer Validierungslauf](https://github.com/StromschlagProductions/Stromspacer-vst/actions/runs/50596087338). Windows-, Linux- und Sanitizer-Jobs sind vollständig erfolgreich. Paket-/Screenshot-Erstellung und Veröffentlichung verwenden exakt diesen Produkt-Commit.

| Prüfung | Tatsächliches Ergebnis |
|---|---|
| Windows x64 | Nativer Release-Build, alle bestehenden CTest-Prüfungen bestanden |
| Linux | Nativer Build und alle bestehenden Prozessor-/Zustands-/GUI-Prüfungen bestanden |
| pluginval | Strictness 8 unter Windows und Linux, vollständig abgeschlossenes SUCCESS ohne Fehlermarker |
| ASan/UBSan | Vorhandene instrumentierte Prüfungen bestanden; Umfang siehe vollständige Logs |
| Audio/Kompatibilität | Abgenommene DSP-/Prozessorquellen, Parameter-/Hersteller-/Plugin-IDs und Zustandsmigrationen unverändert; tatsächliche und gemeldete 0-Sample-Zusatzlatenz in den vorhandenen Prüfungen bestätigt |
| GUI | v1.0 statt DEV, sechs echte Windows-Aufnahmen (75–200 % und 2× Pixeldichte); vorhandene Skalierungs-, Recall- und Bypass-Prüfungen bestanden |
| Pakete | CRC, SHA256, AMD64-PE, VST3-Name/Version/CIDs, Binärhash, vollständiger passender Quellcode, JUCE und Lizenzen geprüft |

Die unveränderten Rohprotokolle und tatsächlichen Diagnosedaten liegen in beiden Paketen unter `docs/releases/v1.0/validation/`. Der genaue Stand und die eingefrorenen Quelldateihashes stehen in `docs/BUILDINFO.json`. Die Quellen im Source-Archiv wurden gegen sämtliche aufgezeichneten Release-Build-Eingaben geprüft. Die veröffentlichte DLL bleibt bytegleich mit dem validierten Windows-Build.

Der Auftraggeber hat die praktische Hörabnahme des angegebenen Entwicklungsstands bestätigt. Eine zusätzliche durch den Agenten durchgeführte Studio-One-Sitzung wird nicht behauptet. Screenshots stammen aus dem tatsächlichen Editor mit den vorhandenen dokumentierten Testsignalen, nicht aus einer Studio-One-Sitzung. Keine erneute Klangabstimmung und keine neuen Audiofunktionen. Produktgrenzen und notwendige Upgrade-/RELEARN-Schritte bleiben gemäß Installation, Technik und Migration bestehen.
