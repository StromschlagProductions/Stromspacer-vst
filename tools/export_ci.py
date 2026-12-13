"""GitHub runner only: keep validated artifacts in a dedicated non-release branch.

No source branch or installed plugin is modified. Git plumbing preserves the
checkout; a normal non-forced push rejects a concurrent conflicting update.
"""
import json
import pathlib
import subprocess
import sys

def git(*args, data=None):
    return subprocess.check_output(['git', *args], input=data)

root = pathlib.Path(sys.argv[1])
run = json.loads(pathlib.Path('validated-run.json').read_text())
assert run['conclusion'] == 'success'
ref = 'refs/heads/dev-artifacts/0.1'
old = git('ls-remote', 'origin', ref).decode().split()
parents = []
if old:
    git('fetch', 'origin', ref)
    parents = ['-p', old[0]]
entries = []
for path in sorted(root.rglob('*')) + [pathlib.Path('validated-run.json')]:
    if not path.is_file():
        continue
    relative = path.relative_to(root).as_posix() if path.is_relative_to(root) else path.name
    # A flat tree avoids modifying the working index or creating recursive trees.
    name = relative.replace('/', '__')
    sha = git('hash-object', '-w', str(path)).decode().strip()
    entries.append(f'100644 blob {sha}\t{name}\0'.encode())
tree = git('mktree', '-z', data=b''.join(entries)).decode().strip()
commit = git('-c', 'user.name=Stromspacer DEV build', '-c', 'user.email=dev@stromschlag.audio',
             'commit-tree', tree, *parents,
             data=f"Validated Stromspacer DEV artifacts from run {run['id']}\n".encode()).decode().strip()
git('push', 'origin', commit + ':' + ref)
print('Stored validated DEV artifacts at', commit)
