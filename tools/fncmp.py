#!/usr/bin/env python3
"""Compile a test file with ProDG and compare function(s) with the original.

Usage:
  tools/fncmp.py SRC SYMBOL TARGET [-v VERSION|all] [-q] [--pairs]
                 [--noreg | --shape | --calls | --seg [K|K..K2]] [-- extra ngccc flags]
  tools/fncmp.py SRC SYMBOL TARGET --variants SPEC [-j N] [-v VERSION|all] [-q] [-- extra flags]
  tools/fncmp.py SRC SYMBOL TARGET --sweep FILE1 [FILE2 ...] [-j N] [-v VERSION|all] [-q] [-- extra flags]
  tools/fncmp.py SRC --all [-v VERSION] [-q] [--pairs] [--noreg|--shape] [-- extra ngccc flags]
  tools/fncmp.py SRC SYM1=TGT1 [SYM2=TGT2 ...] [-v VERSION] [-q] [--pairs] [-- extra ngccc flags]

  SRC     C or C++ file
  SYMBOL  the function's name in the compiled object (mangled for C++)
  TARGET  the original function's name in build/GNOE78/asm (e.g. fn_7F004110);
          UNIT:NAME looks only in that unit's file, for a local name every
          unit has (game/Unk7F22E870:__static_initialization_and_destruction_0)
  --all   compile SRC once and compare every function of its unit (auto-matching
          exact names, link.json renames, Unk<HEX> names, and ctor/dtor);
          prints a summary table plus diffs for differing functions (omit diffs
          with -q)
  SYM=TGT compile SRC once and compare each listed SYMBOL against TARGET
  -v      ProDG version folder under build/compilers/ProDG (default: the build's,
          PRODG_VERSION in configure.py), or
          "all" to try every version
  -q      print only the summary line(s)
  --pairs print each compiled name that was only checked for consistency, with
          the original name it pairs with
  --noreg print a register-blind diff (ignores r3-r31/f0-f31/cr/branch labels/reloc addrs);
          with --all, add each differing function's count as "(noreg N)"
  --shape print a structure-only diff (also ignores immediates, offsets, and shift aliases)
  --seg [K|K..K2]
          split at bl/blrl/bctrl calls; with no range (or 'list') print a per-segment
          summary table, or with K / K..K2 diff only those segments (combinable with
          --noreg or --shape)
  --calls diff the sequence of bl/blrl/bctrl calls and indirect/loop op counts

Exit code: 0 = VERIFIED (code and every target checked), 3 = the code matches
but some targets could not be checked (UNVERIFIED, see below), 1 = it differs.
With -v all, the worst result of all versions.

What is compared, and the mark on a line that fails:
- Instructions as raw 32-bit words. A field the linker fills in (a relocation:
  call target, symbol address, small-data offset) is ignored only when both
  sides have the same kind of relocation there (`@ha`, `@h`, `@l`, sda21,
  branch). A relocation on one side only, or of another kind: "~~". This also
  happens where dtk didn't symbolize an address in the original. Other: "!!".
  The exception is a function calling itself: ProDG writes that branch without
  a relocation, so an identical word there counts as a match.
- Branches inside the function exactly (ProDG relocates them to the section
  plus an offset, which is resolved here). A call to another function in the
  same file is named from the object's symbol table.
- Targets. When both sides' names are in config/GNOE78/symbols.txt, their
  addresses (with offsets) must be the same: "@@".
- Data. When the compiled target is data in the object itself (a string or
  constant in .rodata/.sdata2, a vtable, a static table), its bytes are
  compared with the original game's bytes at the original target's address
  (from orig/GNOE78/main_vm.dol): the loaded width for a load or store, the
  string up to its 0 for a string, the object's size for a named object.
  Pointers inside that data are checked through their relocations. "$$".
  This is done for named data as well: a vtable in symbols.txt must have the
  same address and the same bytes. Unnamed data that isn't a string and that
  no load or store gives a width for is compared over the original label's
  size, or 4 bytes when that isn't known.
- A target whose compiled name isn't in symbols.txt yet (a call to an
  undecompiled function by its C++ name) can't be checked by address. It must
  still pair with one original name, at the same offset, throughout the
  function, and each original name with one compiled name: "%%". That catches
  two swapped calls or stores, but not a single wrong one, so such a function
  is only UNVERIFIED. To verify it, declare the callee with the original's
  name: `void Init() __asm__("fn_7F0115C4");` (see CLAUDE.md).
- Data in .bss (no bytes) or data whose original address is unknown is also
  UNVERIFIED. Such lines are marked "??" in the listing.

Default flags are the game's (configure.py cflags_game): -O2 -g -fno-weak -frepo
(an extra flag -fno-repo removes -frepo, as configure.py's cflags_game_norepo;
units configure.py builds with cflags_game_norepo get it automatically, and
units built with cflags_game_fastmath or cflags_game_norepo_fastmath get
-ffast-math; the environment's FNCMP_FLAGS adds more, also for the tools that
run this script, such as mutate.py) and the include paths. The compile goes through tools/prodg_cc.py like the
build's, and SYMBOL is always emitted if the file offers it as a template
instance, so a template function can be compared before it is renamed.
"""
import collections
import difflib
import json
import os
import re
import signal
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))
import prodg_cc

BIN = ROOT / "build/binutils"
PRODG = ROOT / "build/compilers/ProDG"
WIBO = ROOT / "build/tools/wibo"
SYMBOLS = ROOT / "config/GNOE78/symbols.txt"
ORIG_DOL = ROOT / "orig/GNOE78/main_vm.dol"
SHM_DIR = str(prodg_cc.SHM_ROOT)

DEFAULT_FLAGS = ["-O2", "-g", "-fno-weak", "-frepo", f"-I{ROOT / 'include'}", f"-I{ROOT / 'build/GNOE78/include'}"]

# Relocation kinds and the instruction field each one fills in.
KIND_MASKS = {"addr16_ha": 0xFFFF, "addr16_h": 0xFFFF, "addr16_l": 0xFFFF,
              "sda21": 0x1FFFFF, "rel24": 0x03FFFFFC, "rel14": 0xFFFC}
RELOC_TYPES = {6: "addr16_ha", 5: "addr16_h", 4: "addr16_l", 109: "sda21", 10: "rel24", 11: "rel14"}
R_PPC_ADDR32 = 1

# Bytes a load or store moves, by primary opcode.
ACCESS_WIDTH = {32: 4, 33: 4, 36: 4, 37: 4, 34: 1, 35: 1, 38: 1, 39: 1, 40: 2, 41: 2, 42: 2, 43: 2,
                44: 2, 45: 2, 48: 4, 49: 4, 52: 4, 53: 4, 50: 8, 51: 8, 54: 8, 55: 8}

VERIFIED, UNVERIFIED, DIFFERS = 0, 3, 1


# --- symbols.txt and the original game ---------------------------------------

_symbols = None
_symbol_reads = None


def symbols():
    """name -> (address, size) from symbols.txt. A name given twice maps to None,
    except a vtable with a second copy (CLAUDE.md, "Unique symbol names"): the
    linker sends every reference to the first copy in link order, the lowest
    address, so the name maps to that one."""
    global _symbols
    if _symbols is None:
        _symbols = prodg_cc.symbols_map()
        copies = {n for n, e in _symbols.items() if e is None and n.startswith("_vt.")}
        if copies:
            _symbols = dict(_symbols)
            sym_re = re.compile(r"^(\S+) = \.\w+:0x([0-9A-Fa-f]+);(?:.*size:0x([0-9A-Fa-f]+))?")
            for line in SYMBOLS.read_text().splitlines():
                m = sym_re.match(line)
                if m and m.group(1) in copies:
                    entry = (int(m.group(2), 16), int(m.group(3) or "0", 16))
                    if _symbols[m.group(1)] is None or entry < _symbols[m.group(1)]:
                        _symbols[m.group(1)] = entry
    return _symbols


def split_target(target):
    """'name+0x10' -> ('name', 0x10)."""
    m = re.fullmatch(r"(.+?)(?:\+(0x[0-9a-fA-F]+))?", target)
    return m.group(1), int(m.group(2) or "0", 16)


def symbol_entry(name):
    if _symbol_reads is not None:
        # An unresolved lookup matters too: naming it can verify a relocation.
        _symbol_reads.add(name)
    return symbols().get(name)


def symbol_address(target):
    """Address of `name` or `name+0xN` from symbols.txt, or None if unknown."""
    if not target:
        return None
    name, addend = split_target(target)
    entry = symbol_entry(name)
    return None if entry is None else entry[0] + addend


def symbol_size(target):
    if not target:
        return 0
    name, addend = split_target(target)
    entry = symbol_entry(name)
    return max(entry[1] - addend, 0) if entry else 0


_dol = None


def original_bytes(address, size):
    """`size` bytes of the original game at `address`, or None if outside its sections."""
    global _dol
    if _dol is None:
        data = ORIG_DOL.read_bytes()
        offs = struct.unpack(">18I", data[0:0x48])
        addrs = struct.unpack(">18I", data[0x48:0x90])
        sizes = struct.unpack(">18I", data[0x90:0xD8])
        _dol = (data, [(a, s, o) for o, a, s in zip(offs, addrs, sizes) if s])
    data, sections = _dol
    for a, s, o in sections:
        if a <= address and address + size <= a + s:
            return data[o + address - a : o + address - a + size]
    return None


def parse_function(lines, i):
    """(word, relocation kind or None, text, target) for the function whose .fn line is lines[i]."""
    out = []
    for line in lines[i + 1 :]:
        if line.startswith(".endfn"):
            return out
        m = re.match(r"/\* [0-9A-F]+ [0-9A-F]+  ((?:[0-9A-F]{2} ){4})\*/\t(.*)", line)
        if not m:
            continue
        word = int(m.group(1).replace(" ", ""), 16)
        text = m.group(2)
        kind, target = None, None
        opcode = word >> 26
        reloc = re.search(r"([^\s,()]+)@(sda21|ha|h|l)\b", text)
        if reloc:
            kind = "sda21" if reloc.group(2) == "sda21" else "addr16_" + reloc.group(2)
            target = reloc.group(1)
        elif opcode in (16, 18) and ".L_" not in text:
            # A branch to a symbol rather than a local label
            kind = "rel24" if opcode == 18 else "rel14"
            target = text.split()[-1].split(",")[-1]
        out.append((word, kind, text, target))
    return out


def functions_in_file(path):
    """name -> instructions for every function in one .s file."""
    lines = Path(path).read_text().splitlines()
    out = {}
    for i, line in enumerate(lines):
        m = re.match(r"^\.fn ([^,]+),", line)
        if m:
            out[m.group(1)] = parse_function(lines, i)
    return out


def target_words(name, hint_unit=None):
    """(word, relocation kind or None, text, target) for each instruction of an original function.

    `UNIT:NAME` (e.g. game/Unk7F22E870:__static_initialization_and_destruction_0)
    looks only in that unit's file, for a local name that every unit has."""
    asm = ROOT / "build/GNOE78/asm"
    unit, _, name = name.rpartition(":")
    pattern = re.compile(rf"^\.fn {re.escape(name)},")
    if unit:
        path = asm / f"{unit}.s"
        if not path.is_file():
            sys.exit(f"{path} not found")
        lines = path.read_text().splitlines()
        for i, line in enumerate(lines):
            if pattern.match(line):
                return parse_function(lines, i)
        sys.exit(f"{name} not found in {path}")

    # Fast path: check the source's unit and the symbol's splits.txt unit first
    # instead of scanning all ~1,500 .s files (68 MB).
    candidates = []
    for u in (hint_unit, prodg_cc.symbol_to_unit_map().get(name)):
        if u:
            stem = u[:-4] if u.endswith(".cpp") else (u[:-2] if u.endswith(".c") else u)
            p = asm / f"{stem}.s"
            if p not in candidates and p.is_file():
                candidates.append(p)
    for path in candidates:
        text = path.read_text()
        if f".fn {name}," in text:
            lines = text.splitlines()
            for i, line in enumerate(lines):
                if pattern.match(line):
                    return parse_function(lines, i)

    # Fallback: scan every .s file (catches stale duplicates or unsplit units)
    needle = f".fn {name},"
    found = []
    for path in sorted(asm.rglob("*.s")):
        text = path.read_text()
        if needle not in text:
            continue
        lines = text.splitlines()
        for i, line in enumerate(lines):
            if pattern.match(line):
                found.append((path, lines, i))
    if not found:
        sys.exit(f"{name} not found in build/GNOE78/asm")
    if len(found) > 1:
        # dtk leaves old .s files behind when a unit is renamed.
        sys.exit(f"{name} is in more than one file (delete the stale one): " + ", ".join(str(p) for p, _, _ in found))
    _, lines, i = found[0]
    return parse_function(lines, i)


# --- the compiled object -------------------------------------------------------


class Elf:
    """Just enough of a big-endian ELF32 relocatable object."""

    def __init__(self, path):
        d = self.data = Path(path).read_bytes()
        shoff, = struct.unpack_from(">I", d, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from(">HHH", d, 0x2E)
        heads = [struct.unpack_from(">IIIIIIIIII", d, shoff + i * shentsize) for i in range(shnum)]
        strtab = heads[shstrndx]
        name = lambda tab, off: d[tab[4] + off : d.index(b"\0", tab[4] + off)].decode()
        self.sections = []
        for h in heads:
            self.sections.append({"name": name(strtab, h[0]), "type": h[1], "offset": h[4], "size": h[5],
                                  "link": h[6], "info": h[7], "entsize": h[9]})
        self.symbols = []
        for s in self.sections:
            if s["type"] == 2:  # SYMTAB
                names = heads[s["link"]]
                for off in range(s["offset"], s["offset"] + s["size"], 16):
                    st_name, value, size, info, _, shndx = struct.unpack_from(">IIIBBH", d, off)
                    self.symbols.append({"name": name(names, st_name), "value": value, "size": size,
                                         "type": info & 0xF, "shndx": shndx})
        self.relocs = {}  # section index -> {offset: (type, symbol, addend)}
        for s in self.sections:
            if s["type"] == 4:  # RELA
                table = self.relocs.setdefault(s["info"], {})
                for off in range(s["offset"], s["offset"] + s["size"], 12):
                    r_off, info, addend = struct.unpack_from(">IIi", d, off)
                    table[r_off] = (info & 0xFF, self.symbols[info >> 8], addend)

    def section_index(self, name):
        return next(i for i, s in enumerate(self.sections) if s["name"] == name)

    def section_bytes(self, index):
        if index >= len(self.sections):  # SHN_COMMON and the other special indexes
            return None
        s = self.sections[index]
        return None if s["type"] == 8 else self.data[s["offset"] : s["offset"] + s["size"]]  # 8 = NOBITS

    def function(self, name):
        return next((s for s in self.symbols if s["name"] == name and s["type"] == 2), None)

    def defined_functions(self):
        return [s["name"] for s in self.symbols if s["type"] == 2 and s["shndx"] != 0 and s["name"]]

    def symbol_at(self, shndx, offset, kind=None):
        """A named symbol at that place of a section (functions first)."""
        hits = [s for s in self.symbols if s["shndx"] == shndx and s["value"] == offset and s["name"]
                and s["type"] in (0, 1, 2) and (kind is None or s["type"] == kind)]
        hits.sort(key=lambda s: s["type"] != 2)
        return hits[0] if hits else None

    def symbol_covering(self, shndx, offset):
        for s in self.symbols:
            if (s["shndx"] == shndx and s["type"] in (0, 1) and s["name"]
                    and s["value"] <= offset < s["value"] + max(s["size"], 1)):
                return s
        return None


def describe(elf, sym, addend):
    """(display name, place) for a relocation's target.
    place is ("ext", name, addend) for an undefined symbol, or ("local", shndx, offset)."""
    if sym["type"] == 3 or not sym["name"]:  # SECTION symbol
        sec = elf.sections[sym["shndx"]]["name"] if sym["shndx"] < len(elf.sections) else "?"
        return f"{sec}+{addend:#x}", ("local", sym["shndx"], addend)
    if sym["shndx"] == 0 or sym["shndx"] == 0xFFF2:  # undefined, or a common (its value is the alignment)
        return (sym["name"] + (f"+{addend:#x}" if addend else "")), ("ext", sym["name"], addend)
    return (sym["name"] + (f"+{addend:#x}" if addend else "")), ("local", sym["shndx"], sym["value"] + addend)


def disassemble_all(obj):
    """Disassemble all executable sections of `obj` once: (section_name, offset) -> text."""
    dump = subprocess.run(
        [BIN / "powerpc-eabi-objdump", "-d", "-M", "gekko", obj],
        capture_output=True, text=True, check=True,
    ).stdout
    texts = {}
    sec = None
    for line in dump.splitlines():
        sm = re.match(r"^Disassembly of section (\S+):$", line)
        if sm:
            sec = sm.group(1)
            continue
        m = re.match(r"\s+([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(.*)", line)
        if m and sec is not None:
            texts[(sec, int(m.group(1), 16))] = re.sub(r"\s+", " ", m.group(2)).strip()
    return texts


def object_words(elf, obj, symbol, all_texts=None, need_text=True):
    """(word, kind, text, display target, place) for each instruction of a compiled function."""
    fn = elf.function(symbol)
    if fn is None:
        sys.exit(f"{symbol} not found in {obj}")
    shndx, start, end = fn["shndx"], fn["value"], fn["value"] + fn["size"]
    code = elf.section_bytes(shndx)
    relocs = elf.relocs.get(shndx, {})
    sec_name = elf.sections[shndx]["name"]
    if not need_text:
        texts = {}
    elif all_texts is not None:
        texts = {off: all_texts.get((sec_name, off), "") for off in range(start, end, 4)}
    else:
        dump = subprocess.run(
            [BIN / "powerpc-eabi-objdump", "-d", "-M", "gekko", "--disassemble=" + symbol, obj],
            capture_output=True, text=True, check=True,
        ).stdout
        texts = {}
        for line in dump.splitlines():
            m = re.match(r"\s+([0-9a-f]+):\s+(?:[0-9a-f]{2} ){4}\s*(.*)", line)
            if m:
                texts[int(m.group(1), 16)] = re.sub(r"\s+", " ", m.group(2)).strip()
    out = []
    for off in range(start, end, 4):
        word, = struct.unpack_from(">I", code, off)
        text = texts.get(off, "")
        kind, display, place = None, None, None
        reloc = relocs.get(off) or relocs.get(off + 2)
        if reloc:
            rtype, sym, addend = reloc
            kind = RELOC_TYPES.get(rtype, f"R{rtype}")
            display, place = describe(elf, sym, addend)
            if kind in ("rel24", "rel14") and place[0] == "local" and place[1] == shndx:
                dest = place[2]
                if start <= dest < end:
                    # A branch inside the function: put the real distance in.
                    field = KIND_MASKS[kind]
                    word = (word & ~field) | ((dest - off) & field)
                    kind, display, place = None, None, None
                else:
                    other = elf.symbol_at(shndx, dest, kind=2)
                    if other:
                        display, place = other["name"], ("ext", other["name"], 0)
            if display:
                text += f"  <{display}>"
        out.append((word, kind, text, display, place))
    return out


def local_name(elf, place):
    """Name (or name+0xN) of compiled data or code, if the object names it."""
    sym = elf.symbol_at(place[1], place[2])
    if sym:
        return sym["name"]
    sym = elf.symbol_covering(place[1], place[2])
    if sym:
        return f"{sym['name']}+{place[2] - sym['value']:#x}"
    return None


def check_data(elf, place, word, orig_target, address=None, depth=0):
    """Compare compiled data at `place` with the original's at `orig_target`.
    Returns True (same), False (differs) or None (can't be checked)."""
    if address is None:
        address = symbol_address(orig_target)
    _, shndx, offset = place
    data = elf.section_bytes(shndx)
    if address is None or data is None:
        return None
    opcode = word >> 26
    width = ACCESS_WIDTH.get(opcode)
    named = elf.symbol_covering(shndx, offset)
    if width is None:
        if named and named["size"]:
            width = named["value"] + named["size"] - offset
        else:
            end = data.find(b"\0", offset)
            chunk = data[offset:end]
            if end > offset and all(32 <= c < 127 or c in (9, 10, 13) for c in chunk):
                width = end - offset + 1  # a string and its 0
            elif end == offset and not symbol_size(orig_target):
                width = 1  # an empty string
            else:
                width = symbol_size(orig_target) or 4
    width = min(width, len(data) - offset)
    theirs = original_bytes(address, width)
    if theirs is None:
        return None
    ours = bytearray(data[offset : offset + width])
    # Pointers inside the data: put in the address each relocation stands for.
    unknown = False
    for r_off, (rtype, sym, addend) in elf.relocs.get(shndx, {}).items():
        if not offset <= r_off < offset + width:
            continue
        if rtype != R_PPC_ADDR32:
            unknown = True
            continue
        display, ptr = describe(elf, sym, addend)
        target = None
        if ptr[0] == "ext":
            target = symbol_address(display)
        else:
            name = local_name(elf, ptr)
            target = symbol_address(name) if name else None
        theirs_ptr, = struct.unpack_from(">I", theirs, r_off - offset)
        if target is None and ptr[0] == "local" and elf.symbol_at(ptr[1], ptr[2], kind=2):
            # A function of the object not in symbols.txt yet (a vtable slot):
            # its code is compared on its own, not as data. Unverified.
            pass
        elif target is None and ptr[0] == "local" and depth == 0:
            # A pointer to the object's own data (a string in a table): compare
            # what it points at with what the original's pointer points at.
            inner = check_data(elf, ptr, 0, None, address=theirs_ptr, depth=1)
            if inner is False:
                return False
            if inner is True:
                target = theirs_ptr
        if target is None:
            unknown = True
            ours[r_off - offset : r_off - offset + 4] = theirs[r_off - offset : r_off - offset + 4]
        else:
            struct.pack_into(">I", ours, r_off - offset, target)
    if bytes(ours) != theirs:
        return False
    return None if unknown else True


def source_unit(src):
    """The splits.txt unit a file under src/ belongs to, or None."""
    try:
        name = Path(src).resolve().relative_to(ROOT / "src").as_posix()
    except ValueError:
        return None
    return name if name in prodg_cc._load_meta()[1] else None


_NOREPO_UNITS = None
_FASTMATH_UNITS = None


def norepo_units():
    """Units that configure.py builds with cflags_game_norepo (no -frepo)."""
    global _NOREPO_UNITS
    if _NOREPO_UNITS is None:
        text = (ROOT / "configure.py").read_text()
        _NOREPO_UNITS = set(re.findall(r'Object\(\w+,\s*"([^"]+)",\s*cflags=cflags_game_norepo', text))
    return _NOREPO_UNITS


def fastmath_units():
    """Units that configure.py builds with cflags_game_fastmath (-ffast-math)."""
    global _FASTMATH_UNITS
    if _FASTMATH_UNITS is None:
        text = (ROOT / "configure.py").read_text()
        _FASTMATH_UNITS = set(re.findall(r'Object\(\w+,\s*"([^"]+)",\s*cflags=cflags_game_(?:norepo_)?fastmath', text))
    return _FASTMATH_UNITS


def compile_src(src, version, flags, out, symbol=None, unit_override=None, allow_fail=False):
    """Compile as the build does: through tools/prodg_cc.py, so a unit's template
    instances (-frepo) are emitted the same way."""
    cc = PRODG / version
    env = dict(os.environ, SN_NGC_PATH=str(cc))
    unit = unit_override if unit_override is not None else source_unit(src)
    if unit in norepo_units() and "-fno-repo" not in flags:
        # Compile the unit with the flags the build gives it.
        flags = [*flags, "-fno-repo"]
    if unit in fastmath_units() and "-ffast-math" not in flags:
        flags = [*flags, "-ffast-math"]
    # For mutate.py and evolve.py, which run this script: FNCMP_FLAGS=-ffast-math
    flags = [*flags, *os.environ.get("FNCMP_FLAGS", "").split()]
    if isinstance(symbol, (list, tuple, set)):
        also = tuple(symbol)
    elif symbol:
        also = (symbol,)
    else:
        also = ()
    cmd = [
        # "-fno-repo" (not a ProDG flag) drops -frepo, for a unit compiled
        # without the template repository (configure.py cflags_game_norepo).
        WIBO, cc / "ngccc.exe",
        *[f for f in DEFAULT_FLAGS if not ("-fno-repo" in flags and f == "-frepo")],
        *[f for f in flags if f != "-fno-repo"], "-c", src, "-o", out,
    ]
    rc, output = prodg_cc.compile_command(cmd, unit=unit, also=also, env=env, cwd=ROOT, capture=True)
    if rc:
        if allow_fail:
            return False, output
        sys.exit(f"ProDG {version} failed:\n{output}")
    return True, output


def compare(elf, ours, theirs, verbose, target=None):
    """Returns (result, number of differing lines, number of unverified targets)."""
    diffs = 0
    unverified = 0
    pairing, back = {}, {}
    rows = []
    for i in range(max(len(ours), len(theirs))):
        a = ours[i] if i < len(ours) else None
        b = theirs[i] if i < len(theirs) else None
        mark = "!!"
        same = False
        before = unverified
        if a and b and a[1] is None and b[1] == "rel24" and b[3] == target and a[0] == b[0]:
            # A call to itself: ProDG resolves it in the object (no
            # relocation), dtk names it. The same word is the same offset.
            same = True
        elif a and b and a[1] != b[1]:
            mark = "~~"
        elif a and b:
            mask = KIND_MASKS.get(a[1], 0xFFFFFFFF) if a[1] else 0
            same = (a[0] & ~mask) == (b[0] & ~mask)
            if same and a[1]:
                place, orig = a[4], b[3]
                ours_name = place[1] if place[0] == "ext" else local_name(elf, place)
                ours_addr = symbol_address(ours_name + (f"+{place[2]:#x}" if place[0] == "ext" and place[2] else "")) if ours_name else None
                theirs_addr = symbol_address(orig)
                if ours_addr is not None and theirs_addr is not None:
                    if ours_addr != theirs_addr:
                        same, mark = False, "@@"
                    elif (place[0] == "local" and a[1] not in ("addr16_ha", "addr16_h", "rel24", "rel14")
                          and not elf.symbol_at(place[1], place[2], kind=2)):
                        # Named data in the object (a vtable already in symbols.txt):
                        # the same address isn't enough, its bytes must match too.
                        # (Not for a function's address: its code is compared on its own.)
                        if check_data(elf, place, a[0], orig) is False:
                            same, mark = False, "$$"
                elif place[0] == "local" and a[1] != "addr16_ha" and a[1] != "addr16_h":
                    # Data in the object itself: compare its bytes.
                    result = check_data(elf, place, a[0], orig)
                    if result is False:
                        same, mark = False, "$$"
                    elif result is None:
                        unverified += 1
                elif place[0] == "local":
                    pass  # the @ha half; its @l half checks the data
                else:
                    o_name, o_add = split_target(orig) if orig else (None, 0)
                    key = (place[1], place[2])
                    if o_name is None or o_add != place[2] or (
                        pairing.setdefault(place[1], o_name) != o_name
                        or back.setdefault(o_name, place[1]) != place[1]
                    ):
                        same, mark = False, "%%"
                    else:
                        unverified += 1
        if not same:
            diffs += 1
        if verbose:
            if same and unverified != before:
                mark = "??"  # matches, but the target couldn't be checked
            rows.append(("  " if same and mark != "??" else mark) + f" {a[2] if a else '':<50} {b[2] if b else ''}")
    if verbose:
        print(f"   {'compiled':<50} original")
        print("\n".join(rows))
    compare.pairing = pairing
    if diffs or len(ours) != len(theirs):
        return DIFFERS, diffs, unverified
    return (UNVERIFIED if unverified else VERIFIED), diffs, unverified


# --- alternative diff views (--noreg, --shape, --seg, --calls) ----------------

_NON_TARGET_BRANCHES = {"blr", "blrl", "bctr", "bctrl"}
_ROTATE_OPS = {"rlwinm", "rlwinm.", "clrlslwi", "extrwi", "clrlwi", "clrrwi", "slwi", "srwi", "rotlwi", "insrwi", "inslwi"}


def _raw_text(item):
    """Compact raw disassembly line for display."""
    return item[2] if item else ""


def _call_label(item):
    """Display label if `item` is a call (bl/blrl/bctrl), else None."""
    txt = item[2].strip()
    op = txt.split()[0] if txt else ""
    if op in ("blrl", "bctrl"):
        return op
    if op == "bl":
        if item[3]:
            return item[3]
        m = re.search(r"<([^>]+)>", txt)
        return m.group(1) if m else txt.split()[-1]
    return None


def _norm_insn(item, mode="noreg"):
    """Normalize one instruction tuple for register-blind ('noreg') or structural ('shape') diff."""
    _, kind, text, tgt = item[0], item[1], item[2], item[3]
    s = re.sub(r"\s+<[^>]*>", "", text).strip()
    s = re.sub(r"\s+", " ", s)
    s = re.sub(r"\s*,\s*", ",", s)
    if not s:
        return ""
    parts = s.split(" ", 1)
    op = parts[0]
    rest = parts[1] if len(parts) > 1 else ""

    # Calls & branches
    if op == "bl":
        if tgt:
            addr = symbol_address(tgt)
            key = f"@{addr:08x}" if addr is not None else tgt
            return f"bl {key}" if mode != "shape" else "bl CALL"
        return "bl CALL"
    if op.startswith("b") and op not in _NON_TARGET_BRANCHES:
        # Preserve explicit crN condition if present (e.g., "beq cr1,.L_..." -> "beq cr,L")
        if kind in ("rel24", "rel14") and tgt and op == "b":
            addr = symbol_address(tgt)
            key = f"@{addr:08x}" if addr is not None else tgt
            return f"b {key}" if mode != "shape" else "b L"
        m_cr = re.match(r"^(cr[0-7]),", rest)
        cr_prefix = "CR," if m_cr else ""
        return f"{op} {cr_prefix}L"

    # Relocated immediates / displacements
    if kind in ("addr16_ha", "addr16_h", "addr16_l", "sda21"):
        if kind == "sda21" and op in ("li", "la", "addi"):
            # objdump prints `li rD,0` for R_PPC_EMB_SDA21 on addi rD,0,0 while dtk prints `addi rD,r0,sym@sda21` / `la`
            reg_d = rest.split(",", 1)[0]
            op, rest = "la", f"{reg_d},K(sda)"
        elif "(" in rest:
            # e.g. "f0,208(r9)" or "f0,lbl_...@l(r9)" or "r3,lbl_...@sda21(r0)" or "r3,0(0)"
            if kind == "sda21":
                rest = re.sub(r",[^,(]+\([^)]+\)$", ",K(sda)", rest)
            else:
                rest = re.sub(r",[^,(]+\(([^)]+)\)$", r",K(\1)", rest)
        else:
            # e.g. "r9,0" or "r9,lbl_...@ha" or "r3,r9,lbl_...@l"
            rest = re.sub(r",[^,]+$", ",K", rest)

    # Hex literals -> signed decimal
    rest = re.sub(r"-?0x[0-9a-fA-F]+", lambda m: str(int(m.group(0), 16)), rest)

    # Mnemonic equivalences between objdump and dtk
    if op == "subi":
        m = re.match(r"^([^,]+),([^,]+),(-?\d+)$", rest)
        if m:
            op, rest = "addi", f"{m.group(1)},{m.group(2)},{-int(m.group(3))}"
    elif op == "subic.":
        m = re.match(r"^([^,]+),([^,]+),(-?\d+)$", rest)
        if m:
            op, rest = "addic.", f"{m.group(1)},{m.group(2)},{-int(m.group(3))}"
    elif op == "subis":
        m = re.match(r"^([^,]+),([^,]+),(-?\d+)$", rest)
        if m:
            op, rest = "addis", f"{m.group(1)},{m.group(2)},{-int(m.group(3))}"
    elif op in ("extrwi", "extrwi.", "clrlwi", "clrlwi.", "clrrwi", "clrrwi.",
                "slwi", "slwi.", "srwi", "srwi.", "clrlslwi", "clrlslwi."):
        dot = "." if op.endswith(".") else ""
        base = op[:-1] if dot else op
        toks = rest.split(",")
        if base == "extrwi" and len(toks) == 4:
            a, s_, n, b = toks[0], toks[1], int(toks[2]), int(toks[3])
            op, rest = f"rlwinm{dot}", f"{a},{s_},{(b + n) & 31},{32 - n},31"
        elif base == "clrlwi" and len(toks) == 3:
            a, s_, n = toks[0], toks[1], int(toks[2])
            op, rest = f"rlwinm{dot}", f"{a},{s_},0,{n},31"
        elif base == "clrrwi" and len(toks) == 3:
            a, s_, n = toks[0], toks[1], int(toks[2])
            op, rest = f"rlwinm{dot}", f"{a},{s_},0,0,{31 - n}"
        elif base == "slwi" and len(toks) == 3:
            a, s_, n = toks[0], toks[1], int(toks[2])
            op, rest = f"rlwinm{dot}", f"{a},{s_},{n},0,{31 - n}"
        elif base == "srwi" and len(toks) == 3:
            a, s_, n = toks[0], toks[1], int(toks[2])
            op, rest = f"rlwinm{dot}", f"{a},{s_},{(32 - n) & 31},{n},31"
        elif base == "clrlslwi" and len(toks) == 4:
            a, s_, b, n = toks[0], toks[1], int(toks[2]), int(toks[3])
            op, rest = f"rlwinm{dot}", f"{a},{s_},{n},{b - n},{31 - n}"

    if op == "cror":
        rest = rest.replace("so", "un")
    if op in ("cmpwi", "cmplwi", "cmpw", "cmplw", "fcmpu", "fcmpo") and rest.startswith("cr0,"):
        rest = rest[4:]

    s = f"{op} {rest}" if rest else op

    if mode == "noreg":
        s = re.sub(r"\br([3-9]|[12]\d|3[01])\b", "R", s)
        s = re.sub(r"\bf\d+\b", "F", s)
        s = re.sub(r"\bcr[0-7]\b", "CR", s)
        return s

    if mode == "shape":
        s = re.sub(r"\br\d+\b", "R", s)
        s = re.sub(r"\bf\d+\b", "F", s)
        s = re.sub(r"\bcr[0-7]\b", "CR", s)
        s = re.sub(r"\bK\b", "N", s)
        s = re.sub(r"-?\b\d+\b", "N", s)
        if op in _ROTATE_OPS:
            return "rlwinm"
        if op in ("cror", "crclr", "crset", "crnot", "creqv", "crand", "crandc", "crnor", "crxor"):
            return op
        return s

    return s


def show_norm_diff(ours, theirs, mode, orig_offset=0, ours_offset=0):
    """Print difflib hunks for `mode` ('noreg' or 'shape') and return total differing lines."""
    c_norm = [_norm_insn(x, mode) for x in ours]
    o_norm = [_norm_insn(x, mode) for x in theirs]
    sm = difflib.SequenceMatcher(None, o_norm, c_norm, autojunk=False)
    total = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        total += max(i2 - i1, j2 - j1)
        print(f"--- {tag} orig[{orig_offset + i1}:{orig_offset + i2}] ours[{ours_offset + j1}:{ours_offset + j2}]")
        for k in range(i1, i2):
            print(f"  - [{orig_offset + k:4d}] {_raw_text(theirs[k])}")
        for k in range(j1, j2):
            print(f"  + [{ours_offset + k:4d}] {_raw_text(ours[k])}")
    print(f"{mode} diff: {total} ({len(ours)} vs {len(theirs)} insns)")
    return total


def _split_segments(items):
    """Split instruction list into [(start, end, call_label)] ending at each bl/blrl/bctrl."""
    segs = []
    start = 0
    for i, item in enumerate(items):
        lbl = _call_label(item)
        if lbl is not None:
            segs.append((start, i + 1, lbl))
            start = i + 1
    if start < len(items) or not segs:
        segs.append((start, len(items), "END"))
    return segs


def _parse_seg_range(spec, max_idx):
    m = re.fullmatch(r"(\d+)(?:(?:\.\.|-|:)(\d+))?", spec.strip())
    if not m:
        sys.exit(f"Invalid --seg spec {spec!r} (expected 'list', K, or K..K2)")
    lo = int(m.group(1))
    hi = int(m.group(2)) if m.group(2) is not None else lo
    if lo < 0 or hi < lo or lo >= max_idx:
        sys.exit(f"--seg range {lo}..{hi} out of bounds (0..{max_idx - 1})")
    return lo, min(hi, max_idx - 1)


def show_segments(ours, theirs, spec=None, view_mode=None):
    """Show call-segment summary table or diff of segment(s) K..K2."""
    c_segs = _split_segments(ours)
    o_segs = _split_segments(theirs)
    n_segs = max(len(c_segs), len(o_segs))
    if spec is None or spec == "list":
        print(f"{'seg':>3} {'ours':>5} {'orig':>5} {'nreg':>5}    {'ours_call':<34} orig_call")
        for i in range(n_segs):
            cs = c_segs[i] if i < len(c_segs) else None
            os_ = o_segs[i] if i < len(o_segs) else None
            c_sub = ours[cs[0]:cs[1]] if cs else []
            o_sub = theirs[os_[0]:os_[1]] if os_ else []
            cn = [_norm_insn(x, "noreg") for x in c_sub]
            on = [_norm_insn(x, "noreg") for x in o_sub]
            nd = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in difflib.SequenceMatcher(None, on, cn, autojunk=False).get_opcodes() if t != "equal")
            c_lbl = cs[2] if cs else ""
            o_lbl = os_[2] if os_ else ""
            c_addr = symbol_address(c_lbl) if c_lbl not in ("", "END", "blrl", "bctrl") else None
            o_addr = symbol_address(o_lbl) if o_lbl not in ("", "END", "blrl", "bctrl") else None
            same_call = (c_lbl == o_lbl) or (c_addr is not None and c_addr == o_addr)
            mark = "<<" if (len(c_sub) != len(o_sub) or nd > 0 or not same_call) else "  "
            print(f"{i:3d} {len(c_sub):5d} {len(o_sub):5d} {nd:5d} {mark} {c_lbl[:34]:<34} {o_lbl}")
        return

    lo, hi = _parse_seg_range(spec, n_segs)
    c_start = c_segs[lo][0] if lo < len(c_segs) else len(ours)
    c_end = c_segs[min(hi, len(c_segs) - 1)][1] if lo < len(c_segs) else len(ours)
    o_start = o_segs[lo][0] if lo < len(o_segs) else len(theirs)
    o_end = o_segs[min(hi, len(o_segs) - 1)][1] if lo < len(o_segs) else len(theirs)
    c_slice = ours[c_start:c_end]
    o_slice = theirs[o_start:o_end]
    print(f"=== Segment {lo}..{hi}: ours[{c_start}:{c_end}] ({len(c_slice)}) vs orig[{o_start}:{o_end}] ({len(o_slice)}) ===")
    if view_mode in ("noreg", "shape"):
        show_norm_diff(c_slice, o_slice, view_mode, orig_offset=o_start, ours_offset=c_start)
    else:
        c_lines = [f"[{c_start + k:4d}] {_raw_text(x)}" for k, x in enumerate(c_slice)]
        o_lines = [f"[{o_start + k:4d}] {_raw_text(x)}" for k, x in enumerate(o_slice)]
        for k in range(max(len(c_lines), len(o_lines))):
            a = c_lines[k] if k < len(c_lines) else ""
            b = o_lines[k] if k < len(o_lines) else ""
            an = _norm_insn(c_slice[k], "exact") if k < len(c_slice) else None
            bn = _norm_insn(o_slice[k], "exact") if k < len(o_slice) else None
            mark = "  " if an == bn else "!!"
            print(f"{mark} {a:<58} {b}")


def show_calls_diff(ours, theirs):
    """Print indirect/loop op counts and unified diff of bl/blrl/bctrl call sequence."""
    def op_counts(items):
        c = collections.Counter()
        for item in items:
            op = item[2].strip().split()[0] if item[2].strip() else ""
            c[op] += 1
        return c

    cc, oc = op_counts(ours), op_counts(theirs)
    keys = ["bl", "blrl", "bctrl", "bctr", "mtctr", "bdnz", "bdz"]
    parts = [f"{k}:{cc[k]}/{oc[k]}" + ("*" if cc[k] != oc[k] else "") for k in keys if cc[k] or oc[k]]
    print("Op counts (ours/orig): " + "  ".join(parts))

    def call_seq(items):
        out = []
        for i, item in enumerate(items):
            lbl = _call_label(item)
            if lbl is not None:
                addr = symbol_address(lbl) if lbl not in ("blrl", "bctrl") else None
                out.append(f"{lbl} (@{addr:08x})" if addr is not None else lbl)
        return out

    a, b = call_seq(ours), call_seq(theirs)
    diff = list(difflib.unified_diff(b, a, fromfile="orig_calls", tofile="ours_calls", n=int(os.environ.get("FNCMP_CALLS_CTX", "2")), lineterm=""))
    if diff:
        print("\n".join(diff))
    else:
        print(f"Call sequence matches ({len(a)} calls).")


def render_view(elf, ours, theirs, target, view_mode=None, seg_spec=None, show_calls=False, verbose=True):
    """Run standard compare() plus any requested alternative view."""
    use_default_listing = verbose and view_mode is None and seg_spec is None and not show_calls
    result, diffs, unverified = compare(elf, ours, theirs, verbose=use_default_listing, target=target)
    if verbose and not use_default_listing:
        if show_calls:
            show_calls_diff(ours, theirs)
        if seg_spec is not None:
            show_segments(ours, theirs, spec=seg_spec, view_mode=view_mode)
        elif view_mode in ("noreg", "shape"):
            show_norm_diff(ours, theirs, view_mode)
    return result, diffs, unverified


def find_unit_asm(src):
    """Locate the build/GNOE78/asm/<unit>.s file for `src`."""
    asm_root = ROOT / "build/GNOE78/asm"
    unit = source_unit(src)
    if unit:
        p = asm_root / (unit[:-4] + ".s")
        if p.is_file():
            return unit[:-4], p
    # If link.json already renamed the unit before ninja regenerated asm/, check both.
    lj = ROOT / "link.json"
    if lj.is_file():
        try:
            link = json.loads(lj.read_text())
            for key in ("name", "unit"):
                u = link.get(key)
                if u:
                    p = asm_root / (u[:-4] + ".s")
                    if p.is_file():
                        return u[:-4], p
        except Exception:
            pass
    sys.exit(f"Could not find build/GNOE78/asm/.s for {src}")


def run_batch_all(src, version, flags, quiet, show_pairs, deps_path=None, view_mode=None):
    """Compile `src` once and compare every function in its unit's .s file.

    With view_mode "noreg" or "shape", each differing function's line also
    gets that diff's count, as "(noreg N)" or "(shape N)".
    """
    global _symbol_reads
    _symbol_reads = set() if deps_path else None
    asm_unit, asm_path = find_unit_asm(src)
    asm_text = asm_path.read_text()
    theirs_map = functions_in_file(asm_path)
    m = re.search(r"GetClass__C(\w+)", asm_text)
    mangled = m.group(1) if m else None
    renames = {}
    lj = ROOT / "link.json"
    if lj.is_file():
        try:
            renames = json.loads(lj.read_text()).get("renames", {})
        except Exception:
            pass

    rank_of = {VERIFIED: 2, UNVERIFIED: 1, DIFFERS: 0}
    labels = {VERIFIED: "VERIFIED", UNVERIFIED: "UNVERIFIED", DIFFERS: "differs"}
    worst = VERIFIED

    with tempfile.TemporaryDirectory(dir=SHM_DIR) as tmp:
        obj = Path(tmp) / f"out_{version}.o"
        compile_src(src, version, flags, obj)
        elf = Elf(obj)
        compiled_fns = elf.defined_functions()
        compiled_set = set(compiled_fns)
        words_cache = {}

        def get_words(sym):
            if sym not in words_cache:
                words_cache[sym] = object_words(elf, obj, sym, need_text=False)
            return words_cache[sym]

        matched_entries = []  # (orig_name, sym, res, diffs, unv, pairing, ours_len, theirs_len)
        used_syms = set()
        unresolved = []

        for orig_name, theirs in theirs_map.items():
            cands = []
            if orig_name in compiled_set:
                cands.append(orig_name)
            if orig_name in renames and renames[orig_name] in compiled_set and renames[orig_name] not in cands:
                cands.append(renames[orig_name])
            if mangled:
                for special in (f"__{mangled}", f"_._{mangled}"):
                    if special in compiled_set and special not in cands:
                        cands.append(special)
            hm = re.fullmatch(r"fn_([0-9A-Fa-f]{8})", orig_name)
            if hm:
                hx = hm.group(1).upper()
                for sym in compiled_fns:
                    if f"UNK{hx}" in sym.upper() and sym not in cands:
                        cands.append(sym)
            # Evaluate candidates and pick the best match
            best = None
            for sym in cands:
                ours = get_words(sym)
                res, diffs, unv = compare(elf, ours, theirs, verbose=False, target=orig_name)
                cand = (rank_of[res], -diffs, sym, res, diffs, unv, dict(compare.pairing), len(ours))
                if best is None or cand[:2] > best[:2]:
                    best = cand
                if sym == orig_name or res == VERIFIED:
                    break
            if best is not None and (best[3] == VERIFIED or best[2] == orig_name or best[2] == renames.get(orig_name)):
                _, _, sym, res, diffs, unv, pairing, olen = best
                used_syms.add(sym)
                matched_entries.append([orig_name, sym, res, diffs, unv, pairing, olen, len(theirs)])
            else:
                unresolved.append((len(matched_entries), orig_name, theirs, best))
                matched_entries.append([orig_name, None, DIFFERS, len(theirs), 0, {}, 0, len(theirs)])

        # Second pass: try matching unresolved functions against remaining compiled symbols
        for idx, orig_name, theirs, fallback in unresolved:
            best = fallback
            if not orig_name.startswith(("__static", "_GLOBAL_")):
                for sym in compiled_fns:
                    if sym in used_syms:
                        continue
                    ours = get_words(sym)
                    res, diffs, unv = compare(elf, ours, theirs, verbose=False, target=orig_name)
                    cand = (rank_of[res], -diffs, sym, res, diffs, unv, dict(compare.pairing), len(ours))
                    if best is None or cand[:2] > best[:2]:
                        best = cand
                    if res == VERIFIED:
                        break
            if best is not None:
                _, _, sym, res, diffs, unv, pairing, olen = best
                used_syms.add(sym)
                matched_entries[idx] = [orig_name, sym, res, diffs, unv, pairing, olen, len(theirs)]

        # Print summary table
        n_ver = n_unv = n_diff = 0
        diff_items = []
        for orig_name, sym, res, diffs, unv, pairing, olen, tlen in matched_entries:
            worst = max(worst, res, key=[VERIFIED, UNVERIFIED, DIFFERS].index)
            if sym is None:
                n_diff += 1
                print(f"  {orig_name:<55} MISSING    (not found in compiled object)")
                continue
            if res == VERIFIED:
                n_ver += 1
            elif res == UNVERIFIED:
                n_unv += 1
            else:
                n_diff += 1
                diff_items.append((orig_name, sym))
            as_note = f" [as {sym}]" if sym != orig_name else ""
            unv_note = f", {unv} unverified" if unv else ""
            norm_note = ""
            if res == DIFFERS and view_mode in ("noreg", "shape"):
                cn = [_norm_insn(x, view_mode) for x in object_words(elf, obj, sym, need_text=True)]
                tn = [_norm_insn(x, view_mode) for x in theirs_map[orig_name]]
                nd = sum(
                    max(i2 - i1, j2 - j1)
                    for t, i1, i2, j1, j2 in difflib.SequenceMatcher(None, tn, cn, autojunk=False).get_opcodes()
                    if t != "equal"
                )
                norm_note = f" ({view_mode} {nd})"
            print(f"  {orig_name:<55} {labels[res]:<10} {olen} vs {tlen} insns, {diffs} differ{norm_note}{unv_note}{as_note}")
            if show_pairs and pairing:
                for o_n, t_n in sorted(pairing.items()):
                    print(f"    pair {o_n} {t_n}")

        print(f"ProDG {version} summary ({asm_unit}): {n_ver}/{len(matched_entries)} VERIFIED, {n_unv} UNVERIFIED, {n_diff} differ")

        if not quiet and diff_items:
            all_texts = disassemble_all(obj)
            for orig_name, sym in diff_items:
                print(f"\n=== {orig_name} (compiled as {sym}) ===")
                ours = object_words(elf, obj, sym, all_texts=all_texts, need_text=True)
                compare(elf, ours, theirs_map[orig_name], verbose=True, target=orig_name)

    if deps_path:
        Path(deps_path).write_text(json.dumps(sorted(_symbol_reads)))
    sys.exit(worst)


def run_batch_pairs(src, pair_specs, version, flags, quiet, show_pairs):
    """Compile `src` once and compare each SYM=TGT pair."""
    pairs = []
    for spec in pair_specs:
        sym, _, tgt = spec.partition("=")
        pairs.append((sym, tgt))
    hint_unit = source_unit(src)
    theirs_list = [target_words(tgt, hint_unit=hint_unit) for _, tgt in pairs]
    labels = {VERIFIED: "VERIFIED", UNVERIFIED: "UNVERIFIED", DIFFERS: "differs"}
    worst = VERIFIED
    with tempfile.TemporaryDirectory(dir=SHM_DIR) as tmp:
        obj = Path(tmp) / f"out_{version}.o"
        compile_src(src, version, flags, obj, symbol=[s for s, _ in pairs])
        elf = Elf(obj)
        diff_items = []
        for (sym, tgt), theirs in zip(pairs, theirs_list):
            if elf.function(sym) is None:
                worst = DIFFERS
                print(f"  {tgt:<55} MISSING    ({sym} not found in object)")
                continue
            ours = object_words(elf, obj, sym, need_text=False)
            res, diffs, unv = compare(elf, ours, theirs, verbose=False, target=tgt.rpartition(":")[2])
            worst = max(worst, res, key=[VERIFIED, UNVERIFIED, DIFFERS].index)
            unv_note = f", {unv} unverified" if unv else ""
            print(f"  {tgt:<55} {labels[res]:<10} {len(ours)} vs {len(theirs)} insns, {diffs} differ{unv_note}")
            if show_pairs:
                for o_n, t_n in sorted(compare.pairing.items()):
                    print(f"    pair {o_n} {t_n}")
            if res == DIFFERS:
                diff_items.append((sym, tgt, theirs))
        if not quiet and diff_items:
            all_texts = disassemble_all(obj)
            for sym, tgt, theirs in diff_items:
                print(f"\n=== {tgt} (compiled as {sym}) ===")
                ours = object_words(elf, obj, sym, all_texts=all_texts, need_text=True)
                compare(elf, ours, theirs, verbose=True, target=tgt.rpartition(":")[2])
    sys.exit(worst)


def _parse_variant_spec(spec):
    """Parse --variants SPEC into [(label, [extra_flags])].

    Supported formats:
      '0..15'                  -> VARIANT=0 .. VARIANT=15
      'NAME=0..15'             -> NAME=0 .. NAME=15
      '-DFOO=1,-DFOO=2,-DBAR'  -> arbitrary comma-separated flag groups
    """
    m = re.fullmatch(r"(?:([A-Za-z_][A-Za-z0-9_]*)=)?(-?\d+)\.\.(-?\d+)", spec.strip())
    if m:
        macro = m.group(1) or "VARIANT"
        lo, hi = int(m.group(2)), int(m.group(3))
        step = 1 if hi >= lo else -1
        return [(f"{macro}={v}", [f"-D{macro}={v}"]) for v in range(lo, hi + step, step)]
    out = []
    for item in spec.split(","):
        item = item.strip()
        if not item:
            continue
        out.append((item, item.split()))
    return out


def short_error(log):
    """The first line of compiler output that reports an error (else the first
    line), with folder names cut from paths so the message fits on one row."""
    lines = [l.strip() for l in log.splitlines() if l.strip()]
    line = next((l for l in lines if "error" in l.lower()), lines[0] if lines else "compile failed")
    return re.sub(r"\S*[/\\]", "", line)


def run_parallel_sweep(src, symbol, target, jobs_spec, version, base_flags, quiet, max_workers,
                       view_mode=None, seg_spec=None, show_calls=False):
    """Compile and compare many variants/candidate files in parallel in /dev/shm.

    `jobs_spec` is [(label, cand_src, extra_flags)]. With `version` "all",
    every job runs once per ProDG version.
    """
    from concurrent.futures import ThreadPoolExecutor

    if version == "all":
        versions = sorted(p.name for p in PRODG.iterdir())
        jobs_spec = [(f"{v} {label}", cand, fl, v) for v in versions for label, cand, fl in jobs_spec]
    else:
        jobs_spec = [(label, cand, fl, version) for label, cand, fl in jobs_spec]
    hint_unit = source_unit(src)
    theirs = target_words(target, hint_unit=hint_unit)
    # Warm shared caches before spawning worker threads
    symbols()
    original_bytes(0x80003100, 4)
    tgt_short = target.rpartition(":")[2]
    rank_of = {VERIFIED: 2, UNVERIFIED: 1, DIFFERS: 0}
    labels = {VERIFIED: "VERIFIED", UNVERIFIED: "UNVERIFIED", DIFFERS: "differs"}
    score_norm = view_mode in ("noreg", "shape")
    theirs_norm = [_norm_insn(x, view_mode) for x in theirs] if score_norm else None

    with tempfile.TemporaryDirectory(dir=SHM_DIR) as tmp:
        tmp_path = Path(tmp)

        def failed(idx, label, obj, message):
            return (-1, -10**9, -10**9, -10**9, idx, label, None, 0, 0, 0, None, obj, message)

        def worker(idx_item):
            idx, (label, cand_src, extra_flags, cand_version) = idx_item
            obj = tmp_path / f"cand_{idx}.o"
            try:
                ok, log = compile_src(
                    cand_src, cand_version, [*base_flags, *extra_flags], obj,
                    symbol=symbol, unit_override=hint_unit, allow_fail=True,
                )
            except SystemExit as e:
                # prodg_cc stops with sys.exit on some failures (an object with
                # no code, a timeout): report it for this candidate only.
                return failed(idx, label, obj, short_error(str(e.code)))
            if not ok:
                return failed(idx, label, obj, short_error(log))
            elf = Elf(obj)
            if elf.function(symbol) is None:
                return failed(idx, label, obj, f"{symbol} not found in object")
            ours = object_words(elf, obj, symbol, need_text=score_norm)
            res, diffs, unv = compare(elf, ours, theirs, verbose=False, target=tgt_short)
            nd = None
            if score_norm:
                cn = [_norm_insn(x, view_mode) for x in ours]
                nd = sum(
                    max(i2 - i1, j2 - j1)
                    for t, i1, i2, j1, j2 in difflib.SequenceMatcher(None, theirs_norm, cn, autojunk=False).get_opcodes()
                    if t != "equal"
                )
                primary = -nd
                secondary = -diffs
            else:
                primary = -diffs
                secondary = -abs(len(ours) - len(theirs))
            return (rank_of[res], primary, secondary, -abs(len(ours) - len(theirs)), idx, label, res, diffs, unv, len(ours), nd, obj, "")

        workers = max(1, min(max_workers or (os.cpu_count() or 16), len(jobs_spec)))
        with ThreadPoolExecutor(max_workers=workers) as ex:
            results = list(ex.map(worker, enumerate(jobs_spec)))

        ranked = sorted(results, key=lambda r: (r[0], r[1], r[2], r[3], -r[4]), reverse=True)
        for rank_val, _, _, _, idx, label, res, diffs, unv, olen, nd, obj, err in ranked:
            if res is None:
                print(f"  {label:<28} ERROR      {err[:100]}")
            else:
                unv_note = f", {unv} unverified" if unv else ""
                nd_note = f" ({view_mode} {nd})" if nd is not None else ""
                print(f"  {label:<28} {labels[res]:<10} {olen} vs {len(theirs)} insns, {diffs} differ{nd_note}{unv_note}")

        best = ranked[0] if ranked else None
        if best is None or best[6] is None:
            sys.exit(DIFFERS)
        best_res = best[6]
        if not quiet and best_res == DIFFERS:
            _, _, _, _, _, label, _, _, _, _, _, obj, _ = best
            print(f"\n=== Best variant: {label} ===")
            elf = Elf(obj)
            ours = object_words(elf, obj, symbol, need_text=True)
            render_view(elf, ours, theirs, tgt_short, view_mode=view_mode, seg_spec=seg_spec, show_calls=show_calls, verbose=True)
        sys.exit(best_res)


def main():
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)
    args = sys.argv[1:]
    flags = []
    if "--" in args:
        flags = args[args.index("--") + 1 :]
        args = args[: args.index("--")]
    version, quiet, workers = prodg_cc.game_version(), False, 0
    if "-v" in args:
        version = args[args.index("-v") + 1]
        del args[args.index("-v") : args.index("-v") + 2]
    if "-j" in args:
        workers = int(args[args.index("-j") + 1])
        del args[args.index("-j") : args.index("-j") + 2]
    if "-q" in args:
        quiet = True
        args.remove("-q")
    show_pairs = "--pairs" in args
    if show_pairs:
        args.remove("--pairs")
    view_mode = None
    if "--noreg" in args:
        view_mode = "noreg"
        args.remove("--noreg")
    if "--shape" in args:
        view_mode = "shape"
        args.remove("--shape")
    show_calls = "--calls" in args
    if show_calls:
        args.remove("--calls")
    seg_spec = None
    if "--seg" in args:
        si_seg = args.index("--seg")
        if si_seg + 1 < len(args) and (args[si_seg + 1] == "list" or re.fullmatch(r"\d+(?:(?:\.\.|-|:)\d+)?", args[si_seg + 1])):
            seg_spec = args[si_seg + 1]
            del args[si_seg : si_seg + 2]
        else:
            seg_spec = "list"
            del args[si_seg]
    if "--variants" in args:
        vi = args.index("--variants")
        spec = args[vi + 1]
        del args[vi : vi + 2]
        if len(args) != 3:
            sys.exit("Usage: tools/fncmp.py SRC SYMBOL TARGET --variants SPEC [-j N] [-v VERSION] [-q] [--noreg|--shape] [-- extra flags]")
        src, symbol, target = args
        variants = _parse_variant_spec(spec)
        if not variants:
            sys.exit(f"Empty --variants spec: {spec}")
        jobs_spec = [(lbl, src, vflags) for lbl, vflags in variants]
        run_parallel_sweep(src, symbol, target, jobs_spec, version, flags, quiet, workers,
                           view_mode=view_mode, seg_spec=seg_spec, show_calls=show_calls)
        return
    if "--sweep" in args:
        si = args.index("--sweep")
        cand_files = args[si + 1 :]
        args = args[:si]
        if len(args) != 3 or not cand_files:
            sys.exit("Usage: tools/fncmp.py SRC SYMBOL TARGET --sweep FILE1 [FILE2 ...] [-j N] [-v VERSION] [-q] [--noreg|--shape] [-- extra flags]")
        src, symbol, target = args
        # ProDG picks the language from the extension: a candidate not named
        # *.cpp would not compile as C++ (and its object would be missing).
        bad = [f for f in cand_files if not f.endswith(".cpp")]
        if bad:
            sys.exit(f"--sweep candidates must end in .cpp: {' '.join(bad)}")
        jobs_spec = [(Path(f).name, f, []) for f in cand_files]
        run_parallel_sweep(src, symbol, target, jobs_spec, version, flags, quiet, workers,
                           view_mode=view_mode, seg_spec=seg_spec, show_calls=show_calls)
        return
    batch_all = "--all" in args
    if batch_all:
        args.remove("--all")
        deps_path = None
        if "--symbol-deps" in args:
            i = args.index("--symbol-deps")
            if i + 1 >= len(args):
                sys.exit("--symbol-deps needs an output path")
            deps_path = args[i + 1]
            del args[i:i + 2]
        if len(args) != 1:
            sys.exit("Usage: tools/fncmp.py SRC --all [-v VERSION] [-q] [--pairs] [--symbol-deps FILE] [-- extra flags]")
        run_batch_all(args[0], version, flags, quiet, show_pairs, deps_path, view_mode=view_mode)
        return
    if len(args) >= 2 and all("=" in a for a in args[1:]):
        run_batch_pairs(args[0], args[1:], version, flags, quiet, show_pairs)
        return

    src, symbol, target = args
    versions = sorted(p.name for p in PRODG.iterdir()) if version == "all" else [version]
    theirs = target_words(target, hint_unit=source_unit(src))
    worst = VERIFIED
    verbose = not quiet and len(versions) == 1
    with tempfile.TemporaryDirectory(dir=SHM_DIR) as tmp:
        for v in versions:
            obj = Path(tmp) / f"out_{v}.o"
            compile_src(src, v, flags, obj, symbol)
            elf = Elf(obj)
            ours = object_words(elf, obj, symbol, need_text=verbose)
            result, diffs, unverified = render_view(
                elf, ours, theirs, target,
                view_mode=view_mode, seg_spec=seg_spec, show_calls=show_calls, verbose=verbose,
            )
            worst = max(worst, result, key=[VERIFIED, UNVERIFIED, DIFFERS].index)
            if show_pairs:
                for ours_name, theirs_name in sorted(compare.pairing.items()):
                    print(f"pair {ours_name} {theirs_name}")
            label = {VERIFIED: "VERIFIED", UNVERIFIED: "UNVERIFIED", DIFFERS: "differs"}[result]
            print(f"ProDG {v:8} {label}: {len(ours)} vs {len(theirs)} instructions, {diffs} differ"
                  + (f", {unverified} targets not checked" if unverified else ""))
    sys.exit(worst)


if __name__ == "__main__":
    main()
