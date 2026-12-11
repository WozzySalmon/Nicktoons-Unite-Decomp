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
src = sys.argv[1]; keep = set(sys.argv[2:]) | {'<new>'}
def summ():
    r = subprocess.run(['python3', 'tools/fncmp.py', src, '--all', '-q'], cwd=root, capture_output=True, text=True)
    out = (r.stdout + r.stderr).strip().split('\n')[-1]
    return out if 'summary' in out else None
base = summ()
print('base:', base)
L = open(f'{root}/{src}').read().split('\n')
idx = [i for i, l in enumerate(L) if l.startswith('#include')]
for i in reversed(idx):
    inc = L[i].split()[1].strip('"')
    if inc in keep: continue
    trial = L[:i] + L[i+1:]
    open(f'{root}/{src}', 'w').write('\n'.join(trial))
    s = summ()
    if s == base:
        L = trial; print('dropped', inc)
    else:
        open(f'{root}/{src}', 'w').write('\n'.join(L))
open(f'{root}/{src}', 'w').write('\n'.join(L))
