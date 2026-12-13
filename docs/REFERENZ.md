# Design- und Quellreferenzen

Zu Beginn geprüft: Stromclip `dev/0.2`, Commit
`512f9ade9d00251dc5214506bee32f968ddf3e37`.

Zusätzlich verfügbar: `release/1.0`, Commit
`f061105ff30c30062476f15010c883176778c40a`. Von diesem Stand direkt
übernommen: `Source/LiveSeries.h`, `Source/EditorGeometry.h`,
`Assets/stromschlag-logo.png`, `Assets/LUCIDE-LICENSE`,
`Assets/icons/audio-lines.svg` und der zugehörige Herkunftshinweis.
Das Stromclip-Repository wird ausschließlich lesend verwendet.

Palette, 660×660-Grundfläche, transformierte Inhaltsfläche, Drehregler-
LookAndFeel, Statusfeld und 18-px-Resize-Griff folgen dieser Referenz.
Der Header richtet Logo, Produktsymbol, Titel und Statusfeld auf dieselbe
Mittelachse y=67,5 aus. Der längere Produkttitel verwendet 32 logische Pixel
und fett; alle Funktionsbeschriftungen bleiben bei der Referenzgröße lesbar.

## Noch zu prüfende finale Produktschrift

Bei der ersten Prüfung existierte kein offizieller Tag `v1.0`. Auch der
untersuchte `release/1.0`-Commit enthält keine TTF-/OTF-Ressource und verwendet
native Sans-Serif-Schrift. Die angeforderte neue finale Schriftdatei samt
Lizenz kann deshalb aus diesem Stand noch nicht übernommen werden.
Es wird kein Ersatz als bereits finalisierte Produktschrift ausgegeben.
Vor der Auslieferung wird der Remote-Stand erneut geprüft; Ergebnis und
eventuell neuer Referenzcommit werden hier ergänzt.

Zusätzlich nur lesend geprüft: aktuelle Titeldefinitionen von SpatialLab-vst
und Locations-vst. Beide verwenden im untersuchten Editor ebenfalls
`juce::FontOptions(..., juce::Font::bold)` ohne eingebettete Fontressource.
Diese Feststellung ersetzt nicht den ausdrücklich geforderten finalen
Stromclip-Schriftabgleich.
