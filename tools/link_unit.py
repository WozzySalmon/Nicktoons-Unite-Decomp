#!/usr/bin/env python3
"""Rename and link one unit from a small JSON file, with checks.

Usage: tools/link_unit.py LINK.json [--dry-run]

LINK.json:
  {
    "unit": "game/Unk7F22E870.cpp",        // its name in splits.txt now
    "name": "game/AParticleGravity.cpp",   // new name (game/ or toshi/), or the same
    "matching": true,                      // Object(Matching) or Object(NonMatching)
    "ranges": {".rodata": ["0x800A69D8", "0x800A6AB8"],
               ".bss":    ["0x8012D724", "0x8012D754"]},
    "renames": {"fn_7F22E8E0": "__16AParticleGravity"},
    "split_labels": ["0x800A7850"]         // start a label here, shrinking the one around it
                                           // (the ranges' own ends are split by themselves)
  }

Run it again after editing LINK.json (say "matching": false, or a range) to
update the link. What it does: moves src/UNIT to src/NAME (git mv), renames the unit's
block in splits.txt and adds the ranges, drops the unit from
class_stubs.txt, lists it in configure.py (or changes its line), splits
labels and renames symbols (through tools/rename.py, which refuses names
in rejected_renames.tsv). Then run `python3 configure.py && ninja`.

It refuses: a range that overlaps another unit's or leaves its section, a
rename or split outside the unit's own ranges, a new name that isn't a
plain file name, and a unit that isn't in splits.txt.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CFG = ROOT / "config/GNOE78"
SPLITS = CFG / "splits.txt"
SYMBOLS = CFG / "symbols.txt"
STUBS = CFG / "class_stubs.txt"
CONFIGURE = ROOT / "configure.py"

# Section bounds (CLAUDE.md, "Layout of the binary"): end is the next section's start.
SECTIONS = {
    ".rodata": (0x80042480, 0x800B6F40),
    ".data": (0x800B6F40, 0x800E8500),
    ".bss": (0x800E8500, 0x80195620),
    ".sdata": (0x80195620, 0x80196B40),
    ".sbss": (0x80196B40, 0x80197C40),
    ".sdata2": (0x80197C40, 0x80199A20),
}
GAME_ANCHOR = "            # Stub sources with only the class registration (tools/gen_class_stubs.py).\n"
TOSHI_ANCHOR = '            Object(Matching, "toshi/TObject.cpp"),\n'


def die(msg):
    sys.exit(f"link_unit: {msg}")


def parse_splits(text):
    """unit -> {section: (start, end)}, and the text of each unit's block."""
    units, blocks = {}, {}
    for m in re.finditer(r"^(\S+\.(?:cpp|c)):\n((?:\t.*\n)*)", text, re.M):
        ranges = {}
        for r in re.finditer(r"\t(\S+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", m.group(2)):
            ranges[r.group(1)] = (int(r.group(2), 16), int(r.group(3), 16))
        units[m.group(1)] = ranges
        blocks[m.group(1)] = m.group(0)
    return units, blocks


def in_ranges(addr, ranges, end_ok=False):
    return any(s <= addr < e or (end_ok and addr == e) for s, e in ranges.values())


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    dry = "--dry-run" in sys.argv
    if len(args) != 1:
        die(__doc__)
    spec = json.loads(Path(args[0]).read_text())
    unit, name = spec["unit"], spec.get("name", spec["unit"])
    matching = bool(spec.get("matching", False))
    new_ranges = {k: (int(v[0], 16), int(v[1], 16)) for k, v in spec.get("ranges", {}).items()}

    if not re.fullmatch(r"(game|toshi)/[A-Za-z_][A-Za-z0-9_]*\.cpp", name):
        die(f"bad new name {name!r} (want game/Name.cpp or toshi/Name.cpp)")
    splits = SPLITS.read_text()
    units, blocks = parse_splits(splits)
    # Run again after a first link (to change "matching" or a range): the
    # unit already has its new name.
    again = unit not in units and name in units
    if again:
        unit = name
    if unit not in units:
        die(f"{unit} is not in splits.txt")
    if name != unit and name in units:
        die(f"{name} already exists in splits.txt")

    # Ranges: inside their section, not overlapping any other unit's.
    for sec, (s, e) in new_ranges.items():
        if sec not in SECTIONS:
            die(f"unknown section {sec}")
        lo, hi = SECTIONS[sec]
        if not (lo <= s < e <= hi):
            die(f"{sec} 0x{s:08X}-0x{e:08X} is outside the section or empty")
        if sec in units[unit] and units[unit][sec] != (s, e) and not again:
            die(f"{unit} already has a different {sec} range")
        for other, ranges in units.items():
            if other != unit and sec in ranges:
                os_, oe = ranges[sec]
                if s < oe and os_ < e:
                    die(f"{sec} 0x{s:08X}-0x{e:08X} overlaps {other} (0x{os_:08X}-0x{oe:08X})")
    all_ranges = dict(units[unit])
    all_ranges.update(new_ranges)

    # Symbols to rename and labels to split must be the unit's own.
    sym_text = SYMBOLS.read_text()
    sym_addr = {m.group(1): int(m.group(2), 16)
                for m in re.finditer(r"^(\S+) = \.\w+:0x([0-9A-Fa-f]+);", sym_text, re.M)}
    renames = spec.get("renames", {})
    renames = {o: n for o, n in renames.items() if not (again and o not in sym_addr and n in sym_addr)}
    for old, new in renames.items():
        if old not in sym_addr:
            die(f"rename: {old} is not in symbols.txt")
        if not in_ranges(sym_addr[old], all_ranges):
            die(f"rename: {old} (0x{sym_addr[old]:08X}) is outside {unit}'s ranges")
        if not re.fullmatch(r"[A-Za-z_][\w.$]*", new) or new.startswith(("fn_", "lbl_")):
            die(f"rename: bad new name {new!r}")
    splits_at = [int(a, 16) for a in spec.get("split_labels", [])]
    for a in splits_at:
        if not in_ranges(a, all_ranges, end_ok=True):
            die(f"split: 0x{a:08X} is outside {unit}'s ranges")
    # A label that crosses a new range's start or end is always split there
    # (dtk refuses a label that runs out of its unit).
    for sec, (s, e) in new_ranges.items():
        for b in (s, e):
            if b not in splits_at:
                splits_at.append(b)

    if dry:
        print("link_unit: checks passed (dry run)")
        return

    # splits.txt
    block = blocks[unit]
    new_block = block.replace(f"{unit}:\n", f"{name}:\n", 1)
    for sec, (s, e) in new_ranges.items():
        line = f"\t{sec:<11} start:0x{s:08X} end:0x{e:08X}\n"
        if sec not in units[unit]:
            new_block += line
        else:
            new_block = re.sub(rf"\t{re.escape(sec)}\s+start:\S+ end:\S+\n", line, new_block, count=1)
    SPLITS.write_text(splits.replace(block, new_block, 1))

    # class_stubs.txt
    stubs = STUBS.read_text().splitlines(keepends=True)
    was_stub = f"{unit}\n" in stubs
    STUBS.write_text("".join(l for l in stubs if l != f"{unit}\n"))

    # configure.py
    conf = CONFIGURE.read_text()
    kind = "Matching" if matching else "NonMatching"
    line = f'            Object({kind}, "{name}"),\n'
    old_line = re.search(rf'^\s*Object\((?:Matching|NonMatching), "{re.escape(unit)}"\),\n', conf, re.M)
    if old_line:
        conf = conf.replace(old_line.group(0), line, 1)
    elif was_stub:
        anchor = GAME_ANCHOR if name.startswith("game/") else TOSHI_ANCHOR
        if anchor not in conf:
            die("configure.py anchor not found")
        conf = conf.replace(anchor, line + anchor if anchor == GAME_ANCHOR else anchor + line, 1)
    else:
        die(f"{unit} is neither listed in configure.py nor a class stub")
    CONFIGURE.write_text(conf)

    # Label splits.
    lines = SYMBOLS.read_text().splitlines(keepends=True)
    for a in splits_at:
        for i, l in enumerate(lines):
            m = re.match(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+); // type:object size:0x([0-9A-Fa-f]+)(.*)", l)
            if not m:
                continue
            start, size = int(m.group(3), 16), int(m.group(4), 16)
            if start == a:
                break  # already starts here
            if start < a < start + size:
                rest = m.group(5)
                head = re.sub(r"size:0x[0-9A-Fa-f]+", f"size:0x{a - start:X}", l, count=1)
                tail = f"lbl_{a:08X} = {m.group(2)}:0x{a:08X}; // type:object size:0x{start + size - a:X}\n"
                lines[i:i + 1] = [head, tail]
                break
        else:
            pass  # nothing crosses it
    SYMBOLS.write_text("".join(lines))

    for old, new in renames.items():
        r = subprocess.run([sys.executable, str(ROOT / "tools/rename.py"), old, new], capture_output=True, text=True)
        print(r.stdout.strip() or r.stderr.strip())
        if r.returncode:
            die(f"rename {old} -> {new} failed")

    # The source file and dtk's stale assembly.
    if name != unit:
        src_old, src_new = ROOT / "src" / unit, ROOT / "src" / name
        if src_old.exists():
            subprocess.run(["git", "mv", str(src_old), str(src_new)], cwd=ROOT, check=True)
        stale = ROOT / "build/GNOE78/asm" / unit.replace(".cpp", ".s")
        stale.unlink(missing_ok=True)
    print(f"link_unit: {unit} -> {name} ({kind}); now run: python3 configure.py && ninja")


if __name__ == "__main__":
    main()
