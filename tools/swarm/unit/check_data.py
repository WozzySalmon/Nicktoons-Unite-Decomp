#!/usr/bin/env python3
"""check_data.py WT: compare a Matching job's compiled data sections with the
original bytes of their ranges in link.json, skipping relocated words.

Prints the first differing offset per section (or "data: ok") so land.sh can
stop before a merge that would break main's OK check. Exit 1 on a difference.
"""
import json
import re
import struct
import subprocess
import sys

wt = sys.argv[1]
j = json.load(open(wt + "/link.json"))
if not j.get("matching"):
    sys.exit(0)
obj = wt + "/build/GNOE78/src/" + j["name"][:-4] + ".o"
od = wt + "/build/binutils/powerpc-eabi-objdump"
dol = open("/root/projects/Nicktoons_Unite_Decomp/orig/GNOE78/main_vm.dol", "rb").read()
offs = struct.unpack(">18I", dol[0:72])
addrs = struct.unpack(">18I", dol[72:144])
sizes = struct.unpack(">18I", dol[144:216])


def orig(a, n):
    for o, ad, s in zip(offs, addrs, sizes):
        if ad <= a < ad + s:
            return dol[o + a - ad:o + a - ad + n]
    return None


def section(sec):
    out = subprocess.run([od, "-s", "-j", sec, obj], capture_output=True, text=True).stdout
    data = bytearray()
    for l in out.splitlines():
        m = re.match(r" ([0-9a-f]{4,}) ((?:[0-9a-f]{2,8} ?){1,4})", l)
        if m:
            data += bytes.fromhex(m.group(2).replace(" ", ""))
    return bytes(data)


def relocs(sec):
    out = subprocess.run([od, "-r", "-j", sec, obj], capture_output=True, text=True).stdout
    return {int(m.group(1), 16) for m in re.finditer(r"^([0-9a-f]{8}) R_PPC", out, re.M)}


bad = 0
for sec, (a, b) in j.get("ranges", {}).items():
    if sec not in (".rodata", ".data", ".sdata", ".sdata2"):
        continue
    a, b = int(a, 16), int(b, 16)
    mine = section(sec)
    ref = orig(a, b - a)
    if ref is None:
        continue
    skip = relocs(sec)
    for i in range(min(len(mine), len(ref))):
        if any(r <= i < r + 4 for r in skip if r <= i):
            continue
        if mine[i] != ref[i]:
            print(f"data: {sec} differs at +0x{i:X} (0x{a + i:08X}): ours {mine[i:i + 8].hex()} original {ref[i:i + 8].hex()}")
            bad = 1
            break
    else:
        if len(mine) > len(ref):
            print(f"data: {sec} is 0x{len(mine):X} bytes, its range 0x{len(ref):X}")
            bad = 1
print("data: ok" if not bad else "data: DIFFERS")
sys.exit(bad)
