# Objektiver Vergleich mit realen Audiosignalen

48 kHz, je bis 14 s. Originalquellen: LibriSpeech Garth Comira / Heather Barnett (CC BY 4.0), Brahms / US Army Strings (Public Domain), via librosa. Originaldateien 22,05 kHz mono, auf 48 kHz resampelt; kein echter Stereo-Orchesterdatensatz.

Dialog auf −23 dBFS RMS, Orchester auf −20 dBFS RMS kalibriert. Die Stimme bleibt unverändert. STOI misst die Mischung gegen die saubere Stimme; es ist ein technischer Indikator und kein Hörtest oder garantierter Nachweis für Hörspielverständlichkeit.

| Stimme | Modus | AMOUNT | STOI | Hintergrundänderung RMS / Original | Hintergrundpegeländerung |
|---|---|---:|---:|---:|---:|
| male | Original | 0 | 0.5640 | 0 % | 0 dB |
| male | classic, FOCUS 0 | 40 | 0.6266 | 35.50 % | -3.32 dB |
| male | focused, FOCUS 100 | 60 | 0.6221 | 32.15 % | -2.67 dB |

male: STOI-Differenz focused − classic -0.0045; relative Änderung der Hintergrundabweichung -9.4 %. Klassischer AMOUNT-Wert aus 10/20/30/40/50/60 mit dem nächstgelegenen STOI gewählt. Keine exakte Gleichheit erzwungen.

| Stimme | Modus | AMOUNT | STOI | Hintergrundänderung RMS / Original | Hintergrundpegeländerung |
|---|---|---:|---:|---:|---:|
| female | Original | 0 | 0.6287 | 0 % | 0 dB |
| female | classic, FOCUS 0 | 40 | 0.6917 | 35.29 % | -3.19 dB |
| female | focused, FOCUS 100 | 60 | 0.6889 | 34.69 % | -2.75 dB |

female: STOI-Differenz focused − classic -0.0028; relative Änderung der Hintergrundabweichung -1.7 %. Klassischer AMOUNT-Wert aus 10/20/30/40/50/60 mit dem nächstgelegenen STOI gewählt. Keine exakte Gleichheit erzwungen.

Alle Varianten und Rohwerte stehen in measurements.json. RMS-Hintergrundabweichung berücksichtigt auch die kausalen Phasenänderungen und ist kein Wahrnehmungsmodell. Ein geringerer Hintergrundpegel allein gilt nicht als Qualitätsurteil.

Die WAV-Beispiele erhalten denselben gemeinsamen Sicherheitsgain pro Stimme, keine getrennte Lautheitsnormalisierung. Sie sind abgeleitete Testmischungen; Attribution und Bearbeitungsangabe siehe AUDIO-LIZENZEN.md. Keine kommerziellen Trackspacer-Vergleichstests.

Reproduktion: `python tools/measure.py build/SpacerRender work/audio docs/measurements` mit numpy/scipy/soundfile/pystoi/matplotlib. Verwendet wurden soundfile 0.14.0 und pystoi 0.4.1 (MIT), nur zur Offline-Auswertung.
