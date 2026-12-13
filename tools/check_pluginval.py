"""Accept only a completed pluginval run with explicit SUCCESS and no failures."""
import pathlib
import re
import sys
logs = pathlib.Path(sys.argv[1])
text = '\n'.join(p.read_text(encoding='utf-8', errors='replace') for p in logs.glob('*.txt'))
if re.search(r'(?m)(FAILED!!|^\s*\*{3} FAILED|^\s*FAILURE\s*$|!!! Test \d+ failed)', text):
    raise SystemExit('pluginval reported failure')
if not re.search(r'(?m)^SUCCESS\s*$', text):
    raise SystemExit('pluginval did not confirm SUCCESS')
print('pluginval confirmed SUCCESS')
