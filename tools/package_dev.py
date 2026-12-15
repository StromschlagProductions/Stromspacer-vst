"""Package the tested Windows VST3 and full corresponding source, without a release.

python tools/package_dev.py WINDOWS_BUNDLE JUCE_SOURCE OUTPUT_DIRECTORY TESTED_COMMIT
Run after copying actual CI logs into docs/validation and finalising the report.
Only packaging/documentation may differ from TESTED_COMMIT; DSP/build inputs
are checked against Git before any binary is packaged.
"""
import hashlib
import json
import pathlib
import re
import subprocess
import struct
import sys
import zipfile

root = pathlib.Path(__file__).resolve().parents[1]
version = (root / 'VERSION').read_text(encoding='ascii').strip()
bundle, juce, out = [pathlib.Path(p).resolve() for p in sys.argv[1:4]]
tested = sys.argv[4]
out.mkdir(parents=True, exist_ok=True)
if bundle.name != 'Stromspacer.vst3' or not (bundle / 'Contents/x86_64-win/Stromspacer.vst3').is_file():
    raise SystemExit('Not a Windows x64 Stromspacer VST3 bundle')
# Steinberg's native moduleinfo writer emits trailing commas. Read the
# generated metadata without modifying the validated bundle on disk.
metadata_text = (bundle / 'Contents/Resources/moduleinfo.json').read_text(encoding='utf-8-sig')
metadata = json.loads(re.sub(r',(?=\s*[}\]])', '', metadata_text))
if metadata['Version'] != version or metadata['Factory Info']['Vendor'] != 'Stromschlag Audio':
    raise SystemExit('Unexpected VST3 metadata')
binary = (bundle / 'Contents/x86_64-win/Stromspacer.vst3').read_bytes()
pe = struct.unpack_from('<I', binary, 0x3c)[0]
if binary[:2] != b'MZ' or binary[pe:pe+4] != b'PE\x00\x00' or struct.unpack_from('<H', binary, pe+4)[0] != 0x8664:
    raise SystemExit('Windows AMD64 PE binary required')
provenance = json.loads((root / 'docs/BUILDINFO.json').read_text(encoding='utf-8'))
if provenance['tested_code_commit'] != tested or provenance.get('windows_binary_sha256') != hashlib.sha256(binary).hexdigest():
    raise SystemExit('Binary provenance does not match the recorded validated build')
if ('v' + version + ' DEV').encode('ascii') not in binary:
    raise SystemExit('Required GUI footer version prefix missing from binary')
if not (juce / 'CMakeLists.txt').is_file() or not (juce / 'LICENSE.md').is_file():
    raise SystemExit('Complete JUCE source required')
tracked = subprocess.check_output(['git', 'ls-files', '-z'], cwd=root).decode().split('\0')
tracked = [p for p in tracked if p and not p.startswith('downloads/')]
for name in tracked:
    if name.startswith(('Source/', 'Assets/', 'Tests/')) or name in ('CMakeLists.txt', 'VERSION'):
        original = subprocess.check_output(['git', 'show', tested + ':' + name], cwd=root)
        if original != (root / name).read_bytes():
            raise SystemExit('Build input differs from tested commit: ' + name)

def files(directory):
    return sorted(p for p in directory.rglob('*') if p.is_file() and '.git' not in p.parts and '__pycache__' not in p.parts)

def archive(path, entries):
    with zipfile.ZipFile(path, 'w', compression=zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        for source, target in entries:
            z.write(source, target)
    with zipfile.ZipFile(path) as z:
        corrupt = z.testzip()
        if corrupt:
            raise RuntimeError('Archive CRC failed: ' + corrupt)

base = 'Stromspacer-' + version + '-DEV-'
windows = out / (base + 'Windows-x64-VST3.zip')
sources = out / (base + 'Source.zip')
examples = out / (base + 'Audio-Examples.zip')
docs = [(p, p.relative_to(root).as_posix()) for p in files(root / 'docs') if p.suffix != '.wav']
common = [(root / n, n) for n in ('README.md', 'LICENSE', 'THIRD_PARTY.md', 'VERSION')]
assets = [(p, p.relative_to(root).as_posix()) for p in files(root / 'Assets')]
license_paths = [
    'modules/juce_core/zip/zlib/LICENSE',
    'modules/juce_graphics/unicode/sheenbidi/LICENSE',
    'modules/juce_graphics/fonts/harfbuzz/COPYING',
    'modules/juce_graphics/image_formats/pnglib/LICENSE',
    'modules/juce_graphics/image_formats/jpglib/README',
    'modules/juce_audio_processors/format_types/VST3_SDK/LICENSE.txt',
    'modules/juce_audio_processors/format_types/VST3_SDK/pluginterfaces/LICENSE.txt',
    'modules/juce_audio_processors/format_types/VST3_SDK/base/LICENSE.txt',
    'modules/juce_audio_processors/format_types/VST3_SDK/public.sdk/LICENSE.txt',
]
licenses = [(juce / n, 'Licenses/JUCE/' + n) for n in license_paths]
archive(windows, [(p, 'Stromspacer.vst3/' + p.relative_to(bundle).as_posix()) for p in files(bundle)] + common + docs + assets + licenses + [(juce / 'LICENSE.md', 'JUCE-LICENSE.md')])
archive(sources, [(root / n, n) for n in tracked] + [(p, 'third_party/JUCE/' + p.relative_to(juce).as_posix()) for p in files(juce)])
audio = root / 'docs/measurements'
if list(audio.glob('*.wav')):
    archive(examples, [(p, p.name) for p in files(audio) if p.suffix == '.wav' or p.name in ('AUDIO-LIZENZEN.md', 'MESSUNGEN.md', 'measurements.json', 'Real-audio-comparison.png')])
lines = [hashlib.sha256(p.read_bytes()).hexdigest() + '  ' + p.name for p in (windows, sources, examples) if p.exists()]
(out / 'SHA256SUMS.txt').write_text('\n'.join(lines) + '\n', encoding='ascii')
print('\n'.join(lines))
