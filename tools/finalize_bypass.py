"""Run only after native Windows/Linux validation, including real editor tests."""
import base64
import hashlib
import json
import os
import pathlib
import shutil
import subprocess
import zipfile

root = pathlib.Path.cwd()
base = '5d9424117c3893aaabdbb1786ccf6d9a2b6cb388'
tested = os.environ['GITHUB_SHA']
version = '0.1.1'
def git(*args):
    return subprocess.check_output(['git', *args], text=True).strip()
def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
audio_files = ['Source/SpacerEngine.h','Source/PluginProcessor.h','Source/PluginProcessor.cpp']
for name in audio_files:
    before = subprocess.check_output(['git','show',base+':'+name])
    assert before == (root/name).read_bytes(), 'Audio processing changed: '+name
art = root/'build-artifacts'
windows = art/'Stromspacer-0.1.1-DEV-Windows-x64'
linux = art/'Stromspacer-0.1.1-DEV-Linux-validation'
sanitizers = art/'Stromspacer-0.1.1-DEV-Sanitizers'
for line in (windows/'SHA256SUMS.txt').read_text(encoding='utf-8-sig').splitlines():
    digest,name=line.split()
    assert sha(windows/name)==digest
extract = root/'delivery-work'
extract.mkdir()
with zipfile.ZipFile(windows/'Stromspacer-0.1.1-DEV-Windows-x64-VST3.zip') as z:
    assert z.testzip() is None
    for name in z.namelist():
        if name.startswith('Stromspacer.vst3/'):z.extract(name,extract)
with zipfile.ZipFile(windows/'Stromspacer-0.1.1-DEV-Source.zip') as z:
    assert z.testzip() is None
    for name in z.namelist():
        if name.startswith('third_party/JUCE/'):z.extract(name,extract)
records = {}
for platform,folder in [('windows',windows),('linux',linux)]:
    result=json.loads((folder/'docs/BYPASS-v0.1.1-results.json').read_text())
    assert len(result)==10
    assert {r['case'] for r in result} == {'initial-off','click-on','click-off','project-load-on','project-load-off','reopen-on','reopen-off','automation-on','automation-off','automation-on-again'}
    assert all(r['whiteTextPixels']>10 and r['statusPixelMismatches']==0 for r in result)
    records[platform]=result
    dest=root/('docs/bypass-v0.1.1/'+platform)
    dest.mkdir(parents=True,exist_ok=True)
    for p in (folder/'docs').glob('*v0.1.1-BYPASS-*.png'):shutil.copy2(p,dest/p.name)
    shutil.copy2(folder/'docs/BYPASS-v0.1.1-results.json',dest/'results.json')
    if platform=='windows':
        for state in ['on','off']:
            data=(dest/('Stromspacer-v0.1.1-BYPASS-click-'+state+'.png')).read_bytes()
            (dest/('preview-'+state+'.base64.txt')).write_text(base64.b64encode(data).decode('ascii'),encoding='ascii')
    for p in (folder/'docs').glob('Stromspacer-0.1.1-DEV-*.png'):shutil.copy2(p,root/'docs'/p.name)
    logs=root/('docs/validation-v0.1.1/'+platform);logs.mkdir(parents=True,exist_ok=True)
    shutil.copy2(folder/(platform+'-tests.txt'),logs/'tests.txt')
    shutil.copytree(folder/'pluginval-logs',logs/'pluginval',dirs_exist_ok=True)
    text='\n'.join(p.read_text(encoding='utf-8',errors='replace') for p in (logs/'pluginval').glob('*.txt'))
    assert '\nSUCCESS' in text and 'FAILED!!' not in text
shutil.copy2(sanitizers/'sanitizers.txt',root/'docs/validation-v0.1.1/sanitizers.txt')
binary=extract/'Stromspacer.vst3/Contents/x86_64-win/Stromspacer.vst3'
info={
 'product':'Stromspacer','numeric_version':version,'gui_version':'v0.1.1 DEV',
 'tested_code_commit':tested,
 'audio_reference_commit':base,
 'audio_sources_unchanged':True,
 'audio_sources_sha256':{n:sha(root/n) for n in audio_files},
 'windows_binary_sha256':sha(binary),
 'ci_run':os.environ['GITHUB_SERVER_URL']+'/'+os.environ['GITHUB_REPOSITORY']+'/actions/runs/'+os.environ['GITHUB_RUN_ID'],
 'design_reference':'Stromvoice dev/0.2 commit 3c9da17eae38aad4ef817981d1a904373ef501e3',
 'bypass_colors':{'on':'#76542C','off':'#272D34','text_on_and_off':'#EEEEEE'},
 'editor_tests':records,
 'note':'Actual JUCE clicks, project state restore/open, host automation from a worker thread, rendered background/text pixels and BYPASSED status tested on native Windows and Linux; no Studio One session asserted.'
}
(root/'docs/BUILDINFO.json').write_text(json.dumps(info,indent=2)+'\n',encoding='utf-8')
report='''# Stromspacer v0.1.1 DEV — BYPASS-Anzeige

GUI-Korrektur entsprechend Stromvoice 0.2 und LIVE SERIES.
Eingeschaltet: Auswahlfarbe #76542C, ausgeschaltet: dunkelgrau #272D34.
Die Schrift ist in beiden Zuständen #EEEEEE. JUCE moduliert die Farbe bei
Hover/Tastaturfokus entsprechend dem unveränderten LIVE-SERIES-LookAndFeel.

Die vorhandene APVTS-ButtonAttachment-Verbindung bleibt die einzige Quelle
des sichtbaren Schaltzustands. Die zusätzliche Anzeige BYPASSED folgt jetzt
ebenfalls diesem Zustand und bleibt auch bei stehendem Transport aktuell.

## Tatsächlich geprüft

Windows: natives Editorfenster; Linux: echte JUCE-Editor-Komponente mit
Ereignisschleife und Offscreen-Rendering (Xvfb ohne Fenstermanager).
Prüfung auf der unveränderten logischen Editorfläche: echter Button-Klick ein/aus,
Projektzustand laden ein/aus bei offenem Editor, erneutes Öffnen ein/aus
und Host-Automation von einem Hintergrundthread ein/aus/ein.
Insgesamt zehn Zustände je Plattform. Gerenderte Hintergrundpixel,
weiße Schriftpixel und die tatsächlich gezeichnete zusätzliche Statuszeile
wurden geprüft. Der Schriftkantenvergleich erlaubt 2/255 pro Farbkanal für
positionsabhängige Kantenglättung; falsche oder fehlende Statusbeschriftung
überschreitet diese Grenze deutlich. Alle Prüfungen bestanden. Echte Editor-Captures und
Einzelergebnisse befinden sich unter bypass-v0.1.1/windows und linux.
Außerdem: DSP-/Prozessortests, pluginval Strictness 8 unter Windows/Linux
und portable DSP-ASan/UBSan bestanden.

SpacerEngine.h und PluginProcessor.h/.cpp sind bytegleich zum zuvor
ausgelieferten Stand 5d9424117c3893aaabdbb1786ccf6d9a2b6cb388.
Keine Änderung an Signalverarbeitung, Parametern/IDs, Bypass-Funktion oder
Latenz. Numerische Version 0.1.1, GUI v0.1.1 DEV; vollständiger Commit,
Binärhash und Ergebnisdaten in BUILDINFO.json.

Keine offizielle Veröffentlichung und keine Änderungen an Stromclip,
Stromvoice oder anderen Repositories. Eine Studio-One-Sitzung wird nicht
als durchgeführt ausgegeben. Nach Lieferung Entwicklungsstopp.
'''
(root/'docs/BYPASS-v0.1.1.md').write_text(report+'\nCI: '+info['ci_run']+'\nCodecommit: '+tested+'\n',encoding='utf-8')
subprocess.check_call(['git','add','docs'])
out=root/'delivery-packages'
subprocess.check_call(['python','tools/package_dev.py',str(extract/'Stromspacer.vst3'),str(extract/'third_party/JUCE'),str(out),tested])
downloads=root/'downloads'
for name in ['Stromspacer-0.1.1-DEV-Windows-x64-VST3.zip','Stromspacer-0.1.1-DEV-Source.zip']:
    shutil.copy2(out/name,downloads/name)
shutil.copy2(out/'SHA256SUMS.txt',downloads/'SHA256SUMS-v0.1.1.txt')
subprocess.check_call(['git','add','-f','downloads/Stromspacer-0.1.1-DEV-Windows-x64-VST3.zip','downloads/Stromspacer-0.1.1-DEV-Source.zip','downloads/SHA256SUMS-v0.1.1.txt'])
subprocess.check_call(['git','-c','user.name=Stromspacer DEV build','-c','user.email=dev@stromschlag.audio','commit','-m','[skip ci] Deliver validated Stromspacer v0.1.1 DEV bypass GUI correction'])
subprocess.check_call(['git','push','origin','HEAD:refs/heads/dev/0.1'])
print('Delivered GUI commit',tested,'package commit',git('rev-parse','HEAD'))
