"""Reproducible, offline objective comparison; not a subjective listening test.

python tools/measure.py RENDER_EXECUTABLE WORK_DIRECTORY RESULTS_DIRECTORY
Requires numpy, scipy, soundfile, pystoi, matplotlib. Downloads hash-pinned
CC-BY/public-domain examples into WORK_DIRECTORY; never used by the plugin.
"""
import hashlib
import json
import pathlib
import subprocess
import sys
import urllib.request
import numpy as np
import soundfile as sf
from scipy.signal import resample_poly
from pystoi import stoi
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt

renderer = pathlib.Path(sys.argv[1]).resolve()
work = pathlib.Path(sys.argv[2]).resolve()
out = pathlib.Path(sys.argv[3]).resolve()
work.mkdir(parents=True, exist_ok=True)
out.mkdir(parents=True, exist_ok=True)
sr = 48000
assets = {
    'male': ('5703-47212-0000.ogg', 'a284612b46af0535f7e1873758c4387bb8369f6dbbe192ffdec1f171108f98dd'),
    'female': ('198-209-0000.ogg', '0473ba9613befa1026db5e254546f105aeffba8366b5468fc5e8d474d844ca1d'),
    'orchestra': ('Hungarian_Dance_number_5_-_Allegro_in_F_sharp_minor_(string_orchestra).ogg', '919b48aa4cc66a0357d2cd5728664c5ab8f15c4b3469460df4b59470d35d3e49'),
}
audio = {}
for key, (name, sha) in assets.items():
    path = work / name
    if not path.exists():
        urllib.request.urlretrieve('https://librosa.org/data/audio/' + urllib.request.quote(name), path)
    if hashlib.sha256(path.read_bytes()).hexdigest() != sha:
        raise RuntimeError('Test asset checksum mismatch: ' + name)
    x, rate = sf.read(path)
    if x.ndim > 1:
        x = x.mean(axis=1)
    divisor = np.gcd(sr, rate)
    audio[key] = resample_poly(x, sr // divisor, rate // divisor)

def rms(x):
    return np.sqrt(np.mean(np.square(x)))

def decibel(x):
    return 20 * np.log10(max(float(x), 1e-12))

def render(voice, music, amount, focus, tag):
    source = work / (tag + '.in')
    dest = work / (tag + '.out')
    np.stack([music, music, voice]).astype('<f8').tofile(source)
    subprocess.run([str(renderer), str(sr), str(source), str(dest), str(amount), str(focus)], check=True)
    processed = np.fromfile(dest, dtype='<f8').reshape(2, -1)[0]
    curves = np.loadtxt(str(dest) + '.csv', delimiter=',', skiprows=1)
    return processed, curves

results = []
fig, axes = plt.subplots(2, 2, figsize=(11, 7), constrained_layout=True)
for row, key in enumerate(['male', 'female']):
    n = min(len(audio[key]), 14 * sr)
    voice = audio[key][:n].copy()
    music = audio['orchestra'][5 * sr:5 * sr + n].copy()
    voice *= 10 ** (-23 / 20) / rms(voice)
    music *= 10 ** (-20 / 20) / rms(music)
    unprocessed = float(stoi(voice, voice + music, sr))
    comparisons = []
    for focus, amounts in [(0, [10, 20, 30, 40, 50, 60]), (65, [40]), (100, [40, 60])]:
        for amount in amounts:
            tag = f'{key}-a{amount}-f{focus}'
            processed, curves = render(voice, music, amount, focus, tag)
            score = float(stoi(voice, voice + processed, sr))
            error = float(rms(processed - music) / rms(music))
            item = dict(voice=key, amount=amount, focus=focus, stoi=score,
                        background_error_ratio=error, background_error_db=decibel(error),
                        background_level_change_db=decibel(rms(processed) / rms(music)),
                        maximum_eq_cut_db=float(-curves[:, 1:].min()))
            comparisons.append((item, processed, curves))
            print(json.dumps(item), flush=True)
    focused = next(c for c in comparisons if c[0]['focus'] == 100 and c[0]['amount'] == 60)
    classic = min((c for c in comparisons if c[0]['focus'] == 0), key=lambda c: abs(c[0]['stoi'] - focused[0]['stoi']))
    results.append(dict(voice=key, seconds=n / sr, input_stoi=unprocessed,
                        rows=[c[0] for c in comparisons],
                        matched_stoi_comparison=dict(classic=classic[0], focused=focused[0],
                            stoi_difference=focused[0]['stoi'] - classic[0]['stoi'],
                            error_ratio_change_percent=100 * (focused[0]['background_error_ratio'] / classic[0]['background_error_ratio'] - 1))))
    a = axes[row, 0]
    for selection, label, colour in [(classic, 'Classic / matched STOI', '#8296A8'), (focused, 'Focus 100 / Amount 60', '#E0AA5A')]:
        curve = selection[2]
        a.plot(curve[:, 0], -curve[:, 1:].min(axis=1), label=label, color=colour)
    a.set(xlabel='Time / s', ylabel='Maximum actual EQ cut / dB', title=key + ' speech + string orchestra')
    a.set_ylim(0, 12); a.legend(fontsize=8); a.grid(alpha=.2)
    b = axes[row, 1]
    for selection, label, colour in [(classic, 'Classic / matched STOI', '#8296A8'), (focused, 'Focused', '#E0AA5A')]:
        curve = selection[2]
        frequencies = np.geomspace(65, 16000, 64)
        b.semilogx(frequencies, curve[:, 1:].mean(axis=0), label=label, color=colour)
    b.set(xlabel='Frequency / Hz', ylabel='Mean actual EQ / dB'); b.grid(alpha=.2); b.legend(fontsize=8)
    # One common gain for all listening examples: no per-variant normalization.
    listen = {'Original': voice + music, 'Classic': voice + classic[1], 'Focused': voice + focused[1]}
    scale = min(1., .95 / max(np.max(np.abs(x)) for x in listen.values()))
    for name, mix in listen.items():
        sf.write(out / f'{key}-{name}.wav', mix * scale, sr, subtype='PCM_24')
fig.suptitle('Stromspacer 0.1 DEV — measured on two licensed excerpts; no listening verdict')
fig.savefig(out / 'Real-audio-comparison.png', dpi=160)
(out / 'measurements.json').write_text(json.dumps(results, indent=2), encoding='utf-8')

lines = ['# Objektiver Vergleich mit realen Audiosignalen', '',
    '48 kHz, je bis 14 s. Originalquellen: LibriSpeech Garth Comira / Heather Barnett (CC BY 4.0), Brahms / US Army Strings (Public Domain), via librosa. Originaldateien 22,05 kHz mono, auf 48 kHz resampelt; kein echter Stereo-Orchesterdatensatz.', '',
    'Dialog auf −23 dBFS RMS, Orchester auf −20 dBFS RMS kalibriert. Die Stimme bleibt unverändert. STOI misst die Mischung gegen die saubere Stimme; es ist ein technischer Indikator und kein Hörtest oder garantierter Nachweis für Hörspielverständlichkeit.', '',
    '| Stimme | Modus | AMOUNT | STOI | Hintergrundänderung RMS / Original | Hintergrundpegeländerung |',
    '|---|---|---:|---:|---:|---:|']
for result in results:
    if result is not results[0]:
        lines += ['| Stimme | Modus | AMOUNT | STOI | Hintergrundänderung RMS / Original | Hintergrundpegeländerung |', '|---|---|---:|---:|---:|---:|']
    lines.append(f"| {result['voice']} | Original | 0 | {result['input_stoi']:.4f} | 0 % | 0 dB |")
    match = result['matched_stoi_comparison']
    for name in ['classic', 'focused']:
        x = match[name]
        lines.append(f"| {result['voice']} | {name}, FOCUS {x['focus']} | {x['amount']} | {x['stoi']:.4f} | {100*x['background_error_ratio']:.2f} % | {x['background_level_change_db']:.2f} dB |")
    lines.extend(['', f"{result['voice']}: STOI-Differenz focused − classic {match['stoi_difference']:+.4f}; relative Änderung der Hintergrundabweichung {match['error_ratio_change_percent']:+.1f} %. Klassischer AMOUNT-Wert aus 10/20/30/40/50/60 mit dem nächstgelegenen STOI gewählt. Keine exakte Gleichheit erzwungen.", ''])
lines += ['Alle Varianten und Rohwerte stehen in measurements.json. RMS-Hintergrundabweichung berücksichtigt auch die kausalen Phasenänderungen und ist kein Wahrnehmungsmodell. Ein geringerer Hintergrundpegel allein gilt nicht als Qualitätsurteil.', '',
    'Die WAV-Beispiele erhalten denselben gemeinsamen Sicherheitsgain pro Stimme, keine getrennte Lautheitsnormalisierung. Sie sind abgeleitete Testmischungen; Attribution und Bearbeitungsangabe siehe AUDIO-LIZENZEN.md. Keine kommerziellen Trackspacer-Vergleichstests.', '',
    'Reproduktion: `python tools/measure.py build/SpacerRender work/audio docs/measurements` mit numpy/scipy/soundfile/pystoi/matplotlib. Verwendet wurden soundfile 0.14.0 und pystoi 0.4.1 (MIT), nur zur Offline-Auswertung.']
(out / 'MESSUNGEN.md').write_text('\n'.join(lines) + '\n', encoding='utf-8')
