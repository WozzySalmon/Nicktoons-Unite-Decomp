#!/usr/bin/env python3
"""Compile one file with ProDG using GCC's template repository (-frepo).

Adapted from the Bustin' Out decomp's tools/prodg_cc.py (CC0).

With -frepo, the compiler emits no template instance where it is used. It
writes a repository file (NAME.rpo, in the folder it runs in) that lists each
instance the file could provide ("O" lines). The original link step gave each
instance to one object, the first in link order that offered it, marked it
chosen ("C") and compiled that object again. The chosen instances are then
global functions near the end of that object. In this game, AApplication (first
in link order) holds 21 such copies its own code never calls.

This script does the same for one object. It compiles, marks as chosen the
offered instances it should provide, and compiles again until nothing changes.
With --unit NAME (the unit's name in splits.txt), those are the instances whose
mangled name is a symbol inside the unit's address ranges in symbols.txt.
Without --unit, every instance the object itself needs is chosen (for scratch
files). --also SYMBOL chooses that instance as well, if offered: fncmp uses it
to compare a template function before it has its name in symbols.txt.

Chosen instances come after the unit's ordinary functions, in the order they
were first needed, and before its static initialiser and the inline virtual
functions of its classes, if the template's functions are defined outside the
class body (inside it, they come after those).

Usage: tools/prodg_cc.py [--unit NAME] [--also SYMBOL] -- COMPILER_COMMAND... -c SRC -o OBJ
"""
import fcntl
import os
import re
import shutil
import signal
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NM = ROOT / "build/binutils/powerpc-eabi-nm"
OBJDUMP = ROOT / "build/binutils/powerpc-eabi-objdump"
CONFIG = ROOT / "config/GNOE78"
COMPILE_TIMEOUT = int(os.environ.get("PRODG_CC_TIMEOUT", "90"))
COMPILE_RETRIES = int(os.environ.get("PRODG_CC_RETRIES", "3"))


def run_compiler(cmd, obj, rpo):
    """Run the compiler in its own process group with a timeout and retries.

    wibo/ProDG occasionally hangs in futex_wait (or inside a child ngcas/cc1plus
    process), which would otherwise hold the .rpo lock indefinitely.
    """
    saved_rpo = rpo.read_bytes() if rpo.exists() else None
    for attempt in range(1, COMPILE_RETRIES + 1):
        p = subprocess.Popen(cmd, start_new_session=True)
        try:
            rc = p.wait(timeout=COMPILE_TIMEOUT)
            return rc
        except subprocess.TimeoutExpired:
            try:
                os.killpg(p.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            p.wait()
            if obj.exists():
                obj.unlink(missing_ok=True)
            if saved_rpo is None:
                rpo.unlink(missing_ok=True)
            else:
                rpo.write_bytes(saved_rpo)
            print(
                f"prodg_cc: compiler timed out after {COMPILE_TIMEOUT}s "
                f"(attempt {attempt}/{COMPILE_RETRIES})",
                file=sys.stderr,
                flush=True,
            )
    sys.exit(f"prodg_cc: compiler timed out after {COMPILE_RETRIES} attempts")


def unit_ranges(unit):
    ranges, current = [], None
    for line in open(CONFIG / "splits.txt"):
        if line.strip() and not line[0].isspace():
            current = line.strip().rstrip(":")
        elif current == unit:
            m = re.search(r"start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", line)
            if m:
                ranges.append((int(m.group(1), 16), int(m.group(2), 16)))
    return ranges


def unit_has_code(unit):
    """True if splits.txt gives `unit` a code range (.vmtext, .text or .init)."""
    current = None
    for line in open(CONFIG / "splits.txt"):
        if line.strip() and not line[0].isspace():
            current = line.strip().rstrip(":")
        elif current == unit and line.split()[:1] in ([".vmtext"], [".text"], [".init"]):
            return True
    return False


def code_size(obj):
    """Bytes of code (.text) in a compiled object."""
    out = subprocess.run([OBJDUMP, "-h", obj], capture_output=True, text=True, check=True, timeout=30).stdout
    return sum(int(p[2], 16) for p in (l.split() for l in out.splitlines()) if len(p) > 2 and p[1] == ".text")


def unit_symbols(unit):
    """Names of all symbols inside the address ranges splits.txt gives to `unit`."""
    ranges = unit_ranges(unit)
    if not ranges:
        sys.exit(f"unit {unit} not found in splits.txt")
    names = set()
    for line in open(CONFIG / "symbols.txt"):
        m = re.match(r"(\S+) = \.\w+:0x([0-9A-Fa-f]+);", line)
        if m and any(a <= int(m.group(2), 16) < b for a, b in ranges):
            names.add(m.group(1))
    return names


def clear_data_addends(obj):
    """Zero the words under R_PPC_ADDR32 relocations in non-code sections when
    they repeat the relocation's addend.

    ProDG's assembler writes RELA relocations and also stores the addend in the
    relocated word of data sections (a pointer to a string at .rodata+0xC holds
    0xC). ngcld uses only the RELA addend, so the bytes make no difference to
    the linked game, but dtk's objects of the original hold 0 there and objdiff
    counts the difference: code that loads such a pointer then fails the strict
    report (game/Unk7F2458BC.cpp, a static pointer to a wide string)."""
    import struct
    data = bytearray(obj.read_bytes())
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        return
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", data, 0x2E)
    sections = [struct.unpack_from(">10I", data, shoff + i * shentsize) for i in range(shnum)]
    changed = False
    for sh in sections:
        if sh[1] != 4:  # SHT_RELA
            continue
        target = sections[sh[7]]
        if target[2] & 4 or target[1] != 1:  # code (SHF_EXECINSTR), or not SHT_PROGBITS
            continue
        for off in range(sh[4], sh[4] + sh[5], 12):
            r_offset, r_info, r_addend = struct.unpack_from(">IIi", data, off)
            if r_info & 0xFF != 1:  # R_PPC_ADDR32
                continue
            pos = target[4] + r_offset
            if struct.unpack_from(">i", data, pos)[0] == r_addend and r_addend != 0:
                struct.pack_into(">i", data, pos, 0)
                changed = True
    if changed:
        obj.write_bytes(bytes(data))


def main():
    args = sys.argv[1:]
    only, also, unit = None, set(), None
    while args and args[0] in ("--unit", "--also"):
        if args[0] == "--unit":
            unit = args[1]
            only = unit_symbols(unit)
        else:
            also.add(args[1])
        args = args[2:]
    if not args or args[0] != "--":
        sys.exit(__doc__)
    cmd = args[1:]
    src = Path(cmd[cmd.index("-c") + 1])
    obj = Path(cmd[cmd.index("-o") + 1])
    # cc1plus writes the repository into the folder it runs in, named after the
    # source. Two sources with the same name (game/X.cpp, toshi/X.cpp) would
    # share it, so hold a lock on that name while compiling.
    rpo = Path.cwd() / (src.stem + ".rpo")
    lock_dir = ROOT / "build"
    lock_dir.mkdir(exist_ok=True)
    with open(lock_dir / f".{src.stem}.rpo.lock", "w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if rpo.exists():
            rpo.unlink()
        try:
            for _ in range(20):
                rc = run_compiler(cmd, obj, rpo)
                if rc:
                    sys.exit(rc)
                if not rpo.exists():
                    break
                lines = rpo.read_text().splitlines()
                if only is None:
                    out = subprocess.run([NM, obj], capture_output=True, text=True, check=True, timeout=30).stdout
                    wanted = {l.split()[-1] for l in out.splitlines() if l.split()[:1] == ["U"]}
                else:
                    wanted = only
                wanted = wanted | also
                changed = False
                for i, line in enumerate(lines):
                    if line.startswith("O ") and line[2:] in wanted:
                        lines[i] = "C" + line[1:]
                        changed = True
                if not changed:
                    break
                rpo.write_text("\n".join(lines) + "\n")
            else:
                sys.exit("template repository did not settle after 20 compiles")
            clear_data_addends(obj)
            # ProDG can exit 0 and write an object with no code at all, with no
            # message (seen when a class is defined twice in one file, e.g. a
            # local stand-in for a class a header also defines). Fail instead.
            if unit is not None and unit_has_code(unit) and code_size(obj) == 0:
                obj.unlink()
                sys.exit(f"prodg_cc: {src} compiled to an object with no code although the unit has a code range; "
                         "ProDG does this silently when a class is defined twice (check for a local class "
                         "that a header also defines)")
            # Keep the repository beside the object, out of the project root. A
            # move, not a rename: the object may be on another filesystem (/tmp).
            if rpo.exists():
                shutil.move(rpo, obj.with_suffix(".rpo"))
        finally:
            if rpo.exists():
                rpo.unlink()


if __name__ == "__main__":
    main()
