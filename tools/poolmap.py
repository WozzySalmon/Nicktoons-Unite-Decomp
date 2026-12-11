#!/usr/bin/env python3
"""Side by side `.rodata` words of a unit: original | compiled.

Usage: tools/poolmap.py UNIT [LO_OFF HI_OFF]      (UNIT like game/AFoo)

Each line is one word at an offset from the unit's `.rodata` start, marked
`!!` where the two differ, with the functions that reference it on each
side (original: through the label at that word; compiled: relocations).
The original side needs the unit's `.rodata` range in splits.txt. Run
`ninja` (or build the unit's object) first. Useful to see which constants
are missing (stand-ins), out of order (function order, `const` locals) or
which header strings the file should start with.
"""
import sys, re, subprocess, collections, struct
from pathlib import Path
import tempfile, os
root = str(Path(__file__).resolve().parent.parent)
unit = sys.argv[1]
lo = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0
hi = int(sys.argv[3], 16) if len(sys.argv) > 3 else 1 << 30
def refs(obj):
    out = subprocess.run([f'{root}/build/binutils/powerpc-eabi-objdump', '-dr', obj], capture_output=True, text=True).stdout
    r = collections.defaultdict(list); f = None
    for line in out.splitlines():
        m = re.match(r'^[0-9a-f]+ <(.*)>:', line)
        if m: f = m.group(1); continue
        m = re.search(r'R_PPC_\w+\s+(\S+)', line)
        if m and f:
            t = m.group(1)
            m2 = re.match(r'\.rodata\+0x([0-9a-f]+)$', t) or re.match(r'\.rodata$', t)
            if m2:
                off = int(m2.group(1), 16) if m2.groups() else 0
                if f not in r[off]: r[off].append(f)
            else:
                r[t].append(f) if f not in r[t] else None
    return r
def syms(obj):
    out = subprocess.run([f'{root}/build/binutils/powerpc-eabi-objdump', '-t', obj], capture_output=True, text=True).stdout
    s = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 5 and '.rodata' in line and p[-1] != '.rodata':
            s[int(p[0], 16)] = p[-1]
    return s
def data(obj):
    fd, tmp = tempfile.mkstemp(dir='/dev/shm', suffix='.bin'); os.close(fd)
    subprocess.run([f'{root}/build/binutils/powerpc-eabi-objcopy', '-O', 'binary', '-j', '.rodata', obj, tmp])
    b = open(tmp, 'rb').read(); os.unlink(tmp)
    return b
o_obj = f'{root}/build/GNOE78/obj/{unit}.o'; c_obj = f'{root}/build/GNOE78/src/{unit}.o'
od, cd = data(o_obj), data(c_obj)
orf, crf = refs(o_obj), refs(c_obj)
osy, csy = syms(o_obj), syms(c_obj)
short = lambda fs: ','.join(f.split('__')[0] for f in fs)[:60]
for k in range(lo, min(hi, max(len(od), len(cd))), 4):
    ow = od[k:k+4].hex() if k < len(od) else '--------'
    cw = cd[k:k+4].hex() if k < len(cd) else '--------'
    on = osy.get(k, '')
    ofs = orf.get(on, []) if on else []
    cfs = crf.get(k, [])
    mark = '  ' if ow == cw else '!!'
    print(f'{k:5x} {mark} {ow} {short(ofs):40s} | {cw} {csy.get(k,"")[:20]:20s} {short(cfs)}')
