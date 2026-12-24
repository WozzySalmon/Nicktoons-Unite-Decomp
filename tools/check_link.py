#!/usr/bin/env python3
"""Check the names a Matching (linked) unit needs before it is linked.

SN's linker resolves a missing symbol to address 0 without an error (Bustin'
Out's notes), so a typo in an __asm__ name or an unsplit global could link to 0.
The final SHA-1 check would fail then, but not say why. This lists, for every
Object(Matching, ...) in configure.py, each undefined symbol of its compiled
object that symbols.txt or the linker script (config/GNOE78/ldscript.ld)
doesn't define and no other linked object defines.

It also reads every object in the link (the linked units and dtk's
original-bytes objects, as listed in build.ninja) and lists each name one of
them needs that no object in the link defines. ngcld exits 99 with no message
then: for example a dtk label (from a false pointer in a data blob, or an
unrenamed fn_ name) inside a linked unit whose compiled object doesn't define it.

Usage: tools/check_link.py   (after ninja has built the objects)
Exit code 1 if any name is missing.
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))
import prodg_cc


def read_elf_syms(path):
    """Return (undef_names, defined_global_names) from a big-endian ELF32 object.

    An undefined name counts only when a relocation uses it: `objcopy
    --strip-debug` leaves names behind that only the debug info mentioned.
    """
    data = path.read_bytes()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        return set(), set()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", data, 0x2E)
    sections = [struct.unpack_from(">10I", data, shoff + i * shentsize) for i in range(shnum)]
    undefs, defs = set(), set()
    used = set()
    for sh in sections:
        if sh[1] in (4, 9):  # SHT_RELA, SHT_REL
            for off in range(sh[4], sh[4] + sh[5], 12 if sh[1] == 4 else 8):
                used.add(struct.unpack_from(">I", data, off + 4)[0] >> 8)
    for sh in sections:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        str_off = sections[sh[6]][4]
        for index, off in enumerate(range(sh[4], sh[4] + sh[5], 16)):
            st_name, _, _, st_info, _, shndx = struct.unpack_from(">IIIBBH", data, off)
            if st_name == 0:
                continue
            bind = st_info >> 4
            if shndx == 0:
                if bind != 2 and index in used:  # not STB_WEAK
                    end = data.index(b"\0", str_off + st_name)
                    undefs.add(data[str_off + st_name : end].decode("ascii", "replace"))
            elif bind in (1, 2):  # STB_GLOBAL or STB_WEAK
                end = data.index(b"\0", str_off + st_name)
                defs.add(data[str_off + st_name : end].decode("ascii", "replace"))
    # GCC's marker at the start of a file. ProDG 3.9.3 leaves it undefined in a
    # file without code; nothing uses it, and ngcld links such a file fine.
    undefs.discard("gcc2_compiled.")
    return undefs, defs


def link_objects():
    """The objects of the main_vm.elf link step in build.ninja."""
    lines = (ROOT / "build.ninja").read_text().split("\n")
    start = next(i for i, l in enumerate(lines) if l.startswith("build build/GNOE78/main_vm.elf: link"))
    objs = []
    for line in lines[start + 1:]:
        objs += [w for w in line.split() if w.endswith(".o")]
        if not line.rstrip().endswith("$"):
            break
    return [ROOT / o for o in objs]


def check_whole_link(script_names):
    """Names an object in the link needs that no object in the link defines."""
    needs, defined = {}, set(script_names)
    for obj in link_objects():
        if not obj.exists():
            sys.exit(f"{obj} not built yet; run ninja first")
        undefs, defs = read_elf_syms(obj)
        defined |= defs
        for name in undefs:
            needs.setdefault(name, obj)
    missing = 0
    for name in sorted(set(needs) - defined):
        print(f"{needs[name].relative_to(ROOT)}: needs {name}, which no object in the link defines (ngcld exits 99)")
        missing += 1
    return missing


def main():
    units = re.findall(r'Object\(Matching,\s*"([^"]+)"', (ROOT / "configure.py").read_text())
    known = set(prodg_cc.symbols_map().keys())
    # Symbols at fixed addresses outside every section (the SDK's low-memory
    # globals, such as __OSBusClock) are defined in the linker script.
    script_names, defined_by_script = set(), set()
    for line in open(ROOT / "config/GNOE78/ldscript.ld"):
        m = re.match(r"\s*([A-Za-z_][A-Za-z0-9_.]*)\s*=\s*0x[0-9A-Fa-f]+\s*;", line)
        if m:
            script_names.add(m.group(1))
        # Section-boundary names such as `_ctors = .;` or `ADDR(...)`.
        m = re.match(r"\s*([A-Za-z_][A-Za-z0-9_.]*)\s*=[^=]", line)
        if m:
            defined_by_script.add(m.group(1))
    known |= script_names
    objects = {u: ROOT / "build/GNOE78/src" / Path(u).with_suffix(".o") for u in units}
    defined, needed = set(), {}
    for unit, obj in objects.items():
        if not obj.exists():
            sys.exit(f"{obj} not built yet; run ninja first")
        u_undefs, u_defs = read_elf_syms(obj)
        if u_undefs:
            needed[unit] = u_undefs
        defined.update(u_defs)
    missing = 0
    for unit, names in sorted(needed.items()):
        for name in sorted(names - known - defined):
            print(f"{unit}: {name} is not defined anywhere (it would link to 0)")
            missing += 1
    missing += check_whole_link(script_names | defined_by_script)
    print(f"{len(units)} linked units checked, {missing} missing names")
    sys.exit(1 if missing else 0)


if __name__ == "__main__":
    main()
