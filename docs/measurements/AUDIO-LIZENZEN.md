# Audioquellen und abgeleitete Testmischungen

Die sechs WAV-Dateien sind **bearbeitete Testmischungen**, keine originalen
Produktionen des Auftraggebers. Sprache und Musik wurden auf die im
Messbericht genannten Pegel gebracht und gemischt. Classic und Focused
wenden Stromspacer ausschließlich auf den Hintergrund an. Alle Fassungen
einer Stimme erhielten denselben gemeinsamen Sicherheitsgain. Kein Hörurteil.

| Inhalt | Urheber / Sprecher | Quelle | Lizenz |
|---|---|---|---|
| The Ashiel Mystery – A Detective Story | Garth Comira, Text Mrs. Charles Bryce | [LibriSpeech / OpenSLR 12](https://www.openslr.org/12/), [verwendete Datei](https://librosa.org/data/audio/5703-47212-0000.ogg) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Sense and Sensibility, Chapter 18 | Heather Barnett, Text Jane Austen | [LibriSpeech / OpenSLR 12](https://www.openslr.org/12/), [verwendete Datei](https://librosa.org/data/audio/198-209-0000.ogg) | [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) |
| Hungarian Dance No. 5, Streicherorchester | Johannes Brahms / US Army Strings | [Musopen](https://musopen.org/music/43805-hungarian-dance-no-5-in-f-sharp-minor-woo-1-string-orchestra-arr/), [librosa-Datei](https://librosa.org/data/audio/Hungarian_Dance_number_5_-_Allegro_in_F_sharp_minor_(string_orchestra).ogg) | [Public Domain Mark](https://creativecommons.org/publicdomain/mark/1.0/) |

Die bei librosa mitgelieferten Herkunfts-/Lizenztexte wurden vor Verwendung
gelesen. Die Stimme- und Orchesterdateien werden für die Reproduktion aus
dem librosa-Beispieldatenbestand geladen. Integrität wird jeweils per
SHA256 geprüft:

```text
a284612b46af0535f7e1873758c4387bb8369f6dbbe192ffdec1f171108f98dd  5703-47212-0000.ogg
0473ba9613befa1026db5e254546f105aeffba8366b5468fc5e8d474d844ca1d  198-209-0000.ogg
919b48aa4cc66a0357d2cd5728664c5ab8f15c4b3469460df4b59470d35d3e49  Hungarian_Dance_number_5_-_Allegro_in_F_sharp_minor_(string_orchestra).ogg
```

Das Plugin verarbeitet Audiodaten ausschließlich lokal. Die Downloads sind
nur Teil der ausdrücklich aufgerufenen Offline-Messung, niemals der Plugin-
Laufzeit. Keine Audioaufnahmen des Auftraggebers wurden verwendet.
