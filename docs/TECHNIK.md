# DSP-Engine · Stromspacer 0.1 DEV

## Architektur und Latenz

28 logarithmisch verteilte Bänder von 65 Hz bis 16 kHz, bei niedrigen
Sampleraten begrenzt auf 0,42 × Samplerate. Analyse und Bearbeitung verwenden
kausale TPT-State-Variable-Filter, Q=2,4. Hauptsignal und Sidechain werden
separat analysiert, Energie aller Kanäle wird gemittelt. Die Absenkung ist
für alle Hauptkanäle identisch. Keine Signaladdition des Sidechains.

Jede EQ-Stufe berechnet `y = x + (a - 1) × B(x)`, wobei B ein normalisierter
Bandpass und a eine geglättete Amplitude zwischen 0 und 1 ist. Bei a=1 ist
die Stufe exakt neutral. Es gibt kein Analyse/Rekonstruktionsfilterbank-
Summensignal mit bleibendem Phasengang. Auch ein fehlender Sidechain führt
nach dem Ausklingen zu bitgenauem Durchgang des Originalpuffers.

Im Hauptsignal existieren keine Delayline, kein Lookahead, kein FFT-Block-
Warten, kein Oversampling und keine lineare Phase. Der aktuelle Eingang
trägt unmittelbar zum aktuellen Ausgangssample bei. JUCE meldet immer 0
Samples Hostlatenz. Aktive kausale Filter verändern dennoch den
frequenzabhängigen Phasengang und besitzen Gruppenlaufzeit. Das ist keine
zusätzliche konstante Transportverzögerung; Stereo- und Monosignale erhalten
denselben Phasengang. Beim neutralen Durchgang fällt auch diese Veränderung
vollständig weg. Ein bearbeitetes Signal muss nicht sampleweise mit einer
parallel unbearbeiteten Kopie phasenidentisch sein.

Dem Host wird konservativ eine Sekunde IIR-Ausklingzeit gemeldet. Diese
Tail-Angabe ist keine Verarbeitungslatenz und fügt keinen Audiopuffer ein.

## Klassische und sprachgewichtete Analyse

SC-Bandenergie wird auf ihr aktuelles Maximum bezogen und mit Exponent 0,65
komprimiert. Das erzeugt die spiegelbildliche spektrale Anforderung. Die
Stimme ist bei jedem FOCUS-Wert die Grundlage, keine feste Mittenkerbe.

FOCUS 0 % verwendet ausschließlich diese Form mit einer Pegelaktivierung.
FOCUS 100 % multipliziert sie mit einer breiten heuristischen
Sprachrelevanzgewichtung und tatsächlich gemessener Konkurrenz. Deren
Maximum liegt um 2,1 kHz; tiefer Bass und extreme Höhen werden deutlich
zurückhaltender behandelt. Die Konkurrenzfunktion berücksichtigt sowohl
Hintergrundenergie relativ zum eigenen Spektralmaximum als auch das
Energieverhältnis zum jeweiligen SC-Band. Ein fehlender Hintergrundanteil
erzeugt bei 100 % keine unnötige Absenkung. 50 % ist die lineare Mischung
beider *Anforderungen*, keine Verschiebung einer Filtermittenfrequenz.

Anschließend werden Nachbarbänder mit 0,25/0,5/0,25 geglättet. Eine
Vorberechnung begrenzt den stationären zusammengesetzten Maximalfrequenzgang
auf nominell 12 dB mit 0,25 dB Reserve über ein dichtes Frequenzraster. Die
maximale Einzelbandabsenkung wird je Samplerate passend bestimmt. Diese
Grenze ist keine Sample-Peak- oder Limitergarantie für modulierte Signale.

## Zeitverhalten und Aktivität

Energie-Attack frequenzabhängig 3–28 ms, Energierücklauf 45 ms. Die Kurve wird
alle 64 Samples aktualisiert; ihre Form hängt bei festen Parametern nicht
von der Hostblockgröße ab. Aktivierung weich zwischen −84 und −70 dBFS,
Aktivitätshalt 90 ms, Rücklauf 220 ms. Leise Anteile werden nicht pauschal
als Störgeräusch klassifiziert. Je Band 65 ms Halt und 230–330 ms Rücklauf;
die laufende Energieanalyse und das Halten erlauben programmabhängiges
Verhalten innerhalb von Sätzen. Angewendete Amplituden werden zusätzlich
sampleweise mit 12 ms geglättet. Bypass und AMOUNT 0 umgehen das lange
Halten und blenden kurz zum neutralen Signal zurück.

Diese Reaktionszeiten verzögern **keine** Samples im Hauptsignal. Ohne
Lookahead kann der allererste Konsonant vor einer aufgebauten Analyse
teilweise ungeschützt bleiben. Das wird ausdrücklich nicht durch eine
versteckte Verzögerung kaschiert.

SPEECH ACTIVE ist eine vorsichtige Aktivitätsschätzung aus zugespieltem
Dialog und Pegel-/Spektraldaten. Kein semantischer VAD, keine Garantie der
Unterscheidung von Sprache, Atem, Musik oder stationärem Rauschen. Leises
Rauschen im Dialogbus kann die Steuerung auslösen. Extreme Sibilanz wird
bei hohem FOCUS schwächer priorisiert, nicht sicher als Laut erkannt.
Eine verlässliche Atem-/Flüsterklassifikation und eine zertifizierte
Verständlichkeitssteigerung werden nicht behauptet.

## Echtzeit und GUI

Alle Filterzustände und Zwischenwerte liegen in festen Arrays. Audio-
Verarbeitung enthält weder Heapallokationen noch Locks, Dateizugriffe oder
Netzwerkzugriffe. Filterfrequenzen bleiben fest; nur stabile Mischamplituden
ändern sich kontinuierlich. Doppelpräzise Zustände, float- und double-
Hostverarbeitung. Nichtfinite oder extrem unplausible Eingangswerte werden
defensiv sanitisiert; reguläre neutrale Samples bleiben unverändert.

Die GUI liest 30-mal pro Sekunde aus einer begrenzten lockfreien SPSC-
Queue. Bei Überlauf wird ein Frame verworfen, niemals gewartet. Ohne offene
GUI werden keine Frames kopiert. Kurven, Pfade, Filterantwort und Texte
werden ausschließlich auf dem GUI-Thread berechnet. Angezeigt wird die
zusammengesetzte Antwort der tatsächlich aktuellen Amplituden, nicht die
gewünschte Zielkurve. Kein animiertes Fantasiespektrum.

## Fachliche Einordnung und Grenzen

Sprachverständlichkeit hängt von frequenzabhängiger Hörbarkeit, Maskierung,
zeitlichen Modulationen und Material/Person ab. Die SII-Idee einer Summe
frequenzgewichteter Hörbarkeitsbeiträge begründet hier nur die Richtung:
nicht jedes Band ist gleich relevant. Stromspacer verwendet eine eigene
breite Heuristik und ein vereinfachtes gleichbandiges Konkurrenzmodell.
Es berechnet **keinen normgerechten SII**, keine individuellen Hörschwellen,
keine vollständige Aufwärtsmaskierung und keine garantierte Intelligibilität.
Empirisch optimierte Sprachmodelle werden nicht behauptet.

Eine aufwendige hochauflösende FFT mit Hauptsignalrekonstruktion wurde für
diese DEV-Version zugunsten geringer CPU, kausaler Reaktion und exakter
Neutralität verworfen. 28 Bänder sind ein überprüfbarer Ausgangspunkt;
die endgültige musikalische Eignung hängt von der praktischen Abnahme ab.
Automatisches M/S und Stereobreitenänderungen wurden ohne belastbaren
Nutzen nicht eingeführt. Trackspacer ist funktionale Inspiration und steht
nicht für Vergleichsmessungen zur Verfügung; die eigene Betriebsart FOCUS
0 % ist die dokumentierte technische Vergleichsbasis.

Die konkrete wissenschaftliche Studiengrundlage und deren Grenzen stehen in [FACHQUELLEN.md](FACHQUELLEN.md). Reale Messbeispiele und Skripte: [Messbericht](measurements/MESSUNGEN.md).
