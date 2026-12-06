#!/usr/bin/env python3
"""tools/vtcheck.py UNIT [UNIT...]: compare each compiled vtable of a unit with the original's.

fncmp marks a vtable whose bytes differ with `$$` on the constructor's or
destructor's vtable load, without saying which slot. This reads the
compiled object (build/GNOE78/src/UNIT.o, from the last ninja or fncmp
build) and, for each `_vt.*` object in its .rodata, compares every
4-byte word's relocation target with the original table in
build/GNOE78/asm, by address (config/GNOE78/symbols.txt), and prints the
slots that differ:

    _vt.15APopperSchedule slot 17: ours fn_7F0C660C (0x7F0C660C), original Unk7F105E08__15APopperScheduleif (0x7F105E08)

Slots are numbered as in the headers (slot 1 is the destructor). A slot
pointing at a function of the unit that has no address yet (an old name
in symbols.txt) is compared by name. Run `ninja` (or fncmp on the unit)
first so the object is current.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJDUMP = ROOT / "build/binutils/powerpc-eabi-objdump"


def symbols():
    addr = {}
    for line in (ROOT / "config/GNOE78/symbols.txt").read_text().splitlines():
        m = re.match(r"(\S+) = \.\w+:0x([0-9A-Fa-f]+);", line)
        if m:
            addr[m.group(1)] = int(m.group(2), 16)
    return addr


def asm_files():
    """The disassembly files, newest first: dtk leaves files of old splits
    behind, and a table can be in one of those too."""
    return sorted((ROOT / "build/GNOE78/asm").rglob("*.s"), key=lambda f: f.stat().st_mtime, reverse=True)


def original(name):
    for f in asm_files():
        text = f.read_text(errors="replace")
        m = re.search(r"^\.obj " + re.escape(name) + r", \w+\n(.*?)^\.endobj", text, re.M | re.S)
        if m:
            return re.findall(r"\.4byte (\S+)", m.group(1))
    return None


def compiled(obj):
    """{vtable name: [target or None for each word]} from the object's .rodata."""
    syms = subprocess.run([str(OBJDUMP), "-t", str(obj)], capture_output=True, text=True).stdout
    tables = []
    for line in syms.splitlines():
        m = re.match(r"([0-9a-f]+) .{7} \.rodata\s+([0-9a-f]+) (_vt\.\S+)$", line)
        if m:
            tables.append((int(m.group(1), 16), int(m.group(2), 16), m.group(3)))
    relocs = {}
    out = subprocess.run([str(OBJDUMP), "-r", "-j", ".rodata", str(obj)], capture_output=True, text=True).stdout
    for line in out.splitlines():
        m = re.match(r"([0-9a-f]{8}) R_PPC_ADDR32\s+(\S+)", line)
        if m:
            target = m.group(2)
            relocs[int(m.group(1), 16)] = target
    raw = {}
    dump = subprocess.run([str(OBJDUMP), "-s", "-j", ".rodata", str(obj)], capture_output=True, text=True).stdout
    for line in dump.splitlines():
        m = re.match(r"\s([0-9a-f]{4,8}) ((?:[0-9a-f]{8} ){0,3}[0-9a-f]{2,8})", line)
        if m:
            base = int(m.group(1), 16)
            for k, w in enumerate(m.group(2).split()):
                raw[base + 4 * k] = int(w, 16) if len(w) == 8 else None
    res = {}
    for start, size, name in tables:
        res[name] = [relocs.get(start + i) or "0x%08X" % (raw.get(start + i) or 0) for i in range(0, size, 4)]
    return res


def guess_label(obj, name, addr):
    """The original's label for a compiled vtable that has no name there yet.

    Finds a function of the object that loads the table (`lis rX,_vt@ha`),
    takes its address from symbols.txt, and reads the label the original
    loads at the same offset. Returns None when no such function has an
    address.
    """
    syms = subprocess.run([str(OBJDUMP), "-t", str(obj)], capture_output=True, text=True).stdout
    funcs = []
    for line in syms.splitlines():
        m = re.match(r"([0-9a-f]+) .{7} \.(?:text|vmtext)\s+([0-9a-f]+) (\S+)$", line)
        if m and int(m.group(2), 16):
            funcs.append((int(m.group(1), 16), int(m.group(2), 16), m.group(3)))
    out = subprocess.run([str(OBJDUMP), "-r", str(obj)], capture_output=True, text=True).stdout
    section = None
    for line in out.splitlines():
        if line.startswith("RELOCATION RECORDS FOR"):
            section = line.split("[")[1].split("]")[0]
            continue
        if section not in (".text", ".vmtext"):
            continue
        m = re.match(r"([0-9a-f]{8}) R_PPC_ADDR16_HA\s+(\S+)$", line)
        if not m or m.group(2) != name:
            continue
        off = int(m.group(1), 16) & ~3
        for start, size, fn in funcs:
            if start <= off < start + size and fn in addr:
                target = "%08X" % (addr[fn] + off - start)
                for f in asm_files():
                    text = f.read_text(errors="replace")
                    mm = re.search(r"/\* " + target + r" .*?(lbl_[0-9A-F]{8})@ha", text)
                    if mm:
                        return mm.group(1)
    return None


def address(name, addr):
    """The address of a symbol name, a `fn_`/`lbl_` name or a number, or None."""
    if name in addr:
        return addr[name]
    m = re.fullmatch(r"(?:fn|lbl)_([0-9A-F]{8})", name)
    if m:
        return int(m.group(1), 16)
    if re.fullmatch(r"0x[0-9A-Fa-f]+", name):
        return int(name, 16)
    return None


def main():
    addr = symbols()
    bad = 0
    for unit in sys.argv[1:]:
        unit = unit.removeprefix("src/").removesuffix(".cpp")
        obj = ROOT / "build/GNOE78/src" / (unit + ".o")
        if not obj.exists():
            print(f"{unit}: no object ({obj}); run ninja")
            continue
        for name, ours in compiled(obj).items():
            orig = original(name)
            label = None
            if orig is None:
                label = guess_label(obj, name, addr)
                if label is not None:
                    orig = original(label)
                    if orig is not None:
                        print(f"{name}: compared with {label} (still a lbl_ label in the original)")
                        orig = orig[:len(ours)]
            if orig is None:
                # The original's table still has a lbl_ name: fncmp's $$ check
                # on the constructor's vtable load compares it.
                print(f"{name}: no table of this name in the original (still a lbl_ label?); check the constructor with fncmp")
                continue
            if len(orig) != len(ours):
                print(f"{name}: {len(ours)} words, original {len(orig)}")
                bad += 1
            for i, (a, b) in enumerate(zip(ours, orig)):
                va, vb = address(a, addr), address(b, addr)
                if a == b or (va is not None and va == vb):
                    continue
                slot = (i - 2) // 2 + 1 if i >= 2 else 0
                fa = f"{a} (0x{va:X})" if va is not None and not a.startswith("0x") else a
                fb = f"{b} (0x{vb:X})" if vb is not None and not b.startswith("0x") else b
                print(f"{name} slot {slot}: ours {fa}, original {fb}")
                bad += 1
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
