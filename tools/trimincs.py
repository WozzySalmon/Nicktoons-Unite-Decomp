#!/usr/bin/env python3
"""Drop the #include lines a source file doesn't need.

Usage: tools/trimincs.py SRC [KEEP ...]     (SRC like src/game/AFoo.cpp)

Tries removing each #include, last first, and keeps it removed when the file
still compiles and `tools/fncmp.py SRC --all -q`'s summary line stays the
same. <new> and the KEEP headers always stay. The header set decides which
strings land in a unit's .rodata after "bad_alloc" (see docs/prodg_notes.md),
so check the unit's .rodata (tools/secdiff.py) after trimming.
"""
import subprocess, sys
from pathlib import Path
root = str(Path(__file__).resolve().parent.parent)
import re
src = sys.argv[1]; keep = set(sys.argv[2:]) | {'<new>'}
path = f'{root}/{src}'


def summ():
    r = subprocess.run(['python3', 'tools/fncmp.py', src, '--all', '-q'], cwd=root, capture_output=True, text=True)
    out = (r.stdout + r.stderr).strip().split('\n')[-1]
    return out if 'summary' in out else None


base = summ()
if base is None:
    sys.exit('trimincs: the file does not compile (or fncmp failed) before any change; nothing done')
print('base:', base)
orig = open(path).read()
L = orig.split('\n')
try:
    idx = [i for i, l in enumerate(L) if re.match(r'\s*#\s*include\b', l)]
    for i in reversed(idx):
        m = re.match(r'\s*#\s*include\s*[<"]([^>"]+)[>"]', L[i])
        if not m:
            continue
        inc = m.group(1)
        if inc in keep or f'<{inc}>' in keep:
            continue
        trial = L[:i] + L[i + 1:]
        open(path, 'w').write('\n'.join(trial))
        if summ() == base:
            L = trial
            print('dropped', inc)
finally:
    open(path, 'w').write('\n'.join(L))  # also on Ctrl-C: the last good state
