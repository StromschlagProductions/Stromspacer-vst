# Fachliche Studiengrundlage und Einordnung

1. **ANSI S3.5-1997, Methods for Calculation of the Speech Intelligibility
   Index.** Als in der Literatur dokumentierte Modellfamilie betrachtet,
   nicht als implementierte Normkonformität. Der Normtext ist nicht Teil
   dieses Quellpakets. Eine vollständige SII-Berechnung müsste Hörbarkeit,
   Hörschwellen, Maskierung und normierte Bandgewichtungen berücksichtigen.
   Stromspacer verwendet stattdessen eine offen dokumentierte breite
   heuristische Relevanzkurve und echte Sprach-/Hintergrundenergien.
2. **Comparing Binaural Pre-processing Strategies III: Speech Intelligibility
   of Normal-Hearing and Hearing-Impaired Listeners.** Trends in Hearing,
   DOI [10.1177/2331216515618609](https://doi.org/10.1177/2331216515618609),
   [offener Volltext](https://pmc.ncbi.nlm.nih.gov/articles/PMC4771033/).
   Der Volltext wurde für diese Entwicklung gelesen, insbesondere die
   Beschreibung getrennter Sprach-/Störsignal-Analyse mit Filterbank,
   frequenzbezogenen SNRs und anschließender SII-Auswertung sowie die
   Grenzen linearer Bandgewichtungen und Unterschiede zwischen Personen.
   Stromspacer übernimmt weder BSIM noch Equalization-Cancellation; es
   verändert das vorhandene Hintergrundsignal stereokohärent, ohne eine
   menschliche Hörsituation vollständig zu modellieren.
3. **C. H. Taal, R. C. Hendriks, R. Heusdens, J. Jensen (2011): An Algorithm
   for Intelligibility Prediction of Time-Frequency Weighted Noisy Speech.**
   IEEE TASLP, DOI [10.1109/TASL.2011.2114881](https://doi.org/10.1109/TASL.2011.2114881).
   STOI wird ausschließlich als Offline-Indikator mit pystoi 0.4.1 verwendet.
   Keine Behauptung, dass gleiche STOI-Werte bei Musikmaskierung identische
   subjektive Verständlichkeit oder Klangqualität belegen.

Die Sprachgewichtung ist **nicht** aus den zwei Teststimmen trainiert oder
als wissenschaftlich optimal ausgewiesen. Die Beispiele prüfen nur, ob die
eigene klassische und fokussierte Betriebsweise im messbaren Sinn
unterschiedlich reagieren. Sie begründen keine Überlegenheit gegenüber
Trackspacer oder eine allgemeine Produktionsfreigabe.

DSP-Verfahren: kausale bilinear transformierte, topologieerhaltende SVF-
Filter mit festem Q und geglättetem Bandpass-Mix; eigene Implementierung in
`Source/SpacerEngine.h`. Keine externe DSP-Implementierung kopiert.
