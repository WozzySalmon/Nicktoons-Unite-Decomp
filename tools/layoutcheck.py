#!/usr/bin/env python3
"""Compare every unit's variables with the original's: place, size and starting value.

Usage: tools/layoutcheck.py        (after ninja; exit code 1 if something is wrong)

fncmp and objdiff look at functions. This looks at .sdata, .sdata2, .data, .bss and
.sbss of the compiled objects, against splits.txt, symbols.txt and the original DOL:
  NO RANGE  the unit has data in a section where splits.txt gives it none
  SIZE      the unit's section isn't as long as its range
  ORDER     a variable isn't where the original has it (usually the order of the definitions)
  VALUE     a word starts with another value
  NO VALUE  a variable without a starting value that the original starts with one: a
            common symbol, which takes the original's bytes as long as those are linked
If the linked files differ from the original's, it also lists the units where they do.
"""
import re
import struct
import subprocess
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import ROOT, all_units_ranges, original_bytes, symbols  # noqa: E402

SECTIONS = (".sdata", ".sdata2", ".data", ".bss", ".sbss")
OUT = ROOT / "build/GNOE78"


class Elf:
    """The sections, symbols and relocations of a 32-bit big-endian object."""

    def __init__(self, path):
        d = self.data = Path(path).read_bytes()
        shoff, = struct.unpack_from(">I", d, 0x20)
        num, strndx = struct.unpack_from(">HH", d, 0x30)
        heads = [struct.unpack_from(">10I", d, shoff + i * 40) for i in range(num)]
        name = lambda tab, off: d[tab + off:d.index(b"\0", tab + off)].decode()
        self.names = [name(heads[strndx][4], h[0]) for h in heads]
        self.size = {n: h[5] for n, h in zip(self.names, heads)}
        self.align = {n: h[8] for n, h in zip(self.names, heads)}
        self.body = {n: d[h[4]:h[4] + h[5]] for n, h in zip(self.names, heads) if h[1] != 8}
        self.syms, self.relocs = [], {}
        for h in heads:
            if h[1] == 2:  # SHT_SYMTAB
                strs = heads[h[6]][4]
                for o in range(h[4], h[4] + h[5], 16):
                    n, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", d, o)
                    sec = self.names[shndx] if 0 < shndx < num else None
                    self.syms.append((name(strs, n), sec, value, size, info & 15))
        for h in heads:
            if h[1] == 4:  # SHT_RELA
                self.relocs[self.names[h[7]]] = {
                    off: (self.syms[info >> 8], add) for off, info, add in
                    (struct.unpack_from(">IIi", d, o) for o in range(h[4], h[4] + h[5], 12))}


def check_unit(unit, ranges, address):
    obj = OUT / "src" / f"{unit}.o"
    if not obj.exists():
        return
    e = Elf(obj)
    for sec in SECTIONS:
        size = e.size.get(sec, 0)
        if sec not in ranges:
            if size:
                names = ", ".join(n for n, s, _, _, kind in e.syms if s == sec and n and kind != 3)
                yield f"NO RANGE  {unit} {sec}: {size:#x} bytes ({names[:80]})"
            continue
        start, end = ranges[sec]
        zero = sec in (".bss", ".sbss")
        # up to 4 zero bytes at the end only align the next file's data
        pad = end - start - size
        if size > end - start or (pad and not zero and (pad > 4 or any(original_bytes(end - pad, pad)))):
            yield f"SIZE      {unit} {sec}: {size:#x}, the original has {end - start:#x}"
        for name, s, value, _, _ in e.syms:
            at = address.get(name)
            if s == sec and at and start <= at[1] < end and at[1] != start + value:
                yield f"ORDER     {unit} {sec}: {name} is at +{value:#x}, the original has it at +{at[1] - start:#x}"
        if not zero and size == end - start:
            theirs, relocs = original_bytes(start, size), e.relocs.get(sec, {})
            for o in range(0, size - 3, 4):
                if o not in relocs and e.body[sec][o:o + 4] != theirs[o:o + 4]:
                    yield f"VALUE     {unit} {sec}: {start + o:08X} is {e.body[sec][o:o + 4].hex()}, the original has {theirs[o:o + 4].hex()}"


def commons(address):
    objs = [str(p) for p in (OUT / "src").rglob("*.o")]
    out = subprocess.run([str(OUT.parent / "binutils/powerpc-eabi-nm"), "-A", *objs], capture_output=True, text=True).stdout
    for obj, name in sorted(set(re.findall(r"^(\S+?):\w+ C (\S+)$", out, re.M))):
        if name in address and "bss" not in address[name][0]:
            yield f"NO VALUE  {Path(obj).stem}: {name} is in the original's {address[name][0]}"


def segments(dol):
    d = dol.read_bytes()
    h = struct.unpack(">54I", d[:0xD8])
    return {h[18 + i]: d[h[i]:h[i] + h[36 + i]] for i in range(18) if h[36 + i]}


def linked_differences(units):
    ours, theirs = segments(OUT / "main_vm.dol"), segments(ROOT / "orig/GNOE78/main_vm.dol")
    where = Counter()
    owners = sorted((a, b, f"{unit} {sec}") for unit, r in units for sec, (a, b) in r.items())
    for start, data in theirs.items():
        mine = ours.get(start, b"")
        if len(mine) != len(data):
            yield f"LENGTH    the part at {start:08X} is {len(mine):#x} long, the original's {len(data):#x}"
        if mine == data:
            continue
        for o in range(0, min(len(mine), len(data)), 4):
            if mine[o:o + 4] != data[o:o + 4]:
                where[next((n for a, b, n in owners if a <= start + o < b), "no unit")] += 1
    for name, count in where.most_common(20):
        yield f"LINKED    {name}: {count} words differ"


def main():
    if len(sys.argv) > 1:
        sys.exit(__doc__)
    address = {name: (sec, at) for name, sec, at, _, _ in symbols()}
    units = [(f.rsplit(".", 1)[0], r) for f, r in all_units_ranges()]
    found = [line for unit, ranges in units for line in check_unit(unit, ranges, address)]
    found += commons(address)
    found += linked_differences(units)
    print("\n".join(found + [f"{len(found)} problems in {len(units)} units"]))
    sys.exit(bool(found))


if __name__ == "__main__":
    main()
