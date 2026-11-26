#!/usr/bin/env python3
"""Generate the .vmtext source-file splits in config/GNOE78/splits.txt.

There is no map file, but GCC 2.95 leaves a marker at the end of every source
file that has global objects: its static-constructor function
(_GLOBAL_.I.<file>), and right after it the static-destructor function
(_GLOBAL_.D.<file>) if the file has one. Their addresses are in the .ctors and
.dtors lists at the end of vmtext.bin, in link order. So each constructor (or
the destructor after it) ends one source file, and the next file starts right
after it.

Files without global objects have no marker, so each unit made here can hold
several original files: the marked file and any unmarked ones before it.
Those edges have to be found by hand later.

Everything after the last marker is middleware (Bink, FMOD with Ogg Vorbis,
math helpers) and becomes one unit, lib/vmtext_libs. Not all middleware is
there: the OPCODE collision library (around fn_7F251F84) is before the last
marker, inside one of the game/ units.

Usage: tools/gen_vmtext_splits.py [--write]
Without --write, prints the units. With --write, replaces every unit that has a
.vmtext range in splits.txt (dtk adds the .ctors/.dtors parts on its next run).
A unit that already exists with the same start address keeps its name (for
example game/AApplication.cpp); manual splits inside a generated range are lost.
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VMTEXT = ROOT / "orig/GNOE78/files/vmtext.bin"
SYMBOLS = ROOT / "config/GNOE78/symbols.txt"
SPLITS = ROOT / "config/GNOE78/splits.txt"
BASE = 0x7F004000
CTORS = 0x7F314920
DTORS = 0x7F315220
CODE_END = CTORS  # .vmtext ends where the .ctors list starts


def read_list(data, addr):
    """Entries of a GCC -1, ..., 0 list."""
    word = lambda a: struct.unpack(">I", data[a - BASE : a - BASE + 4])[0]
    assert word(addr) == 0xFFFFFFFF
    out, addr = [], addr + 4
    while word(addr):
        out.append(word(addr))
        addr += 4
    return out


def function_sizes():
    sizes = {}
    for line in open(SYMBOLS):
        m = re.match(r"\S+ = \.vmtext:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)", line)
        if m:
            sizes[int(m.group(1), 16)] = int(m.group(2), 16)
    return sizes


def units():
    data = VMTEXT.read_bytes()
    ctors, dtors = read_list(data, CTORS), read_list(data, DTORS)
    sizes = function_sizes()
    dtor_set = set(dtors)
    result, start = [], BASE
    for ctor in ctors:
        end = ctor + sizes[ctor]
        if end in dtor_set:
            end += sizes[end]
        result.append((f"game/Unk{start:08X}.cpp", start, end))
        start = end
    result.append(("lib/vmtext_libs", start, CODE_END))
    return result


def main():
    new_units = units()
    if "--write" not in sys.argv:
        for name, start, end in new_units:
            print(f"{name}: {start:#010x}-{end:#010x} ({end - start:#x})")
        print(f"{len(new_units)} units")
        return
    # Keep the Sections header and any unit without a .vmtext range.
    blocks, current = [], None
    for line in SPLITS.read_text().splitlines():
        if line and not line[0].isspace():
            current = [line]
            blocks.append(current)
        elif current is not None:
            current.append(line)
    kept = [b for b in blocks if not any(l.strip().startswith(".vmtext") for l in b[1:])]
    # Names already given to units, by .vmtext start address
    names = {}
    for b in blocks:
        for l in b[1:]:
            m = re.match(r"\s*\.vmtext\s+start:0x([0-9A-Fa-f]+)", l)
            if m:
                names[int(m.group(1), 16)] = b[0].rstrip(":").split(":")[0].strip()
    new_units = [(names.get(start, name), start, end) for name, start, end in new_units]
    out = []
    for block in kept:
        out += block + [""]
    for name, start, end in new_units:
        out += [f"{name}:", f"\t.vmtext     start:0x{start:08X} end:0x{end:08X}", ""]
    SPLITS.write_text("\n".join(out))
    print(f"wrote {len(new_units)} .vmtext units to {SPLITS.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
