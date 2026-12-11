#!/usr/bin/env python3
"""Find data labels that only need a name for objdiff to count matching code.

Usage: tools/labelsweep.py [--apply] [UNIT ...]     (UNIT like game/AFoo)

For every unit that objdiff doesn't count as fully matched (or the UNITs
given), runs objdiff in strict mode and collects relocation mismatches where
the original uses an address label (`lbl_...`) and the compiled object a
real name that `symbols.txt` doesn't have yet: a vtable (`_vt.5AFoo`), a
static (`s_aTable`, `s_fSpeed.1234`), a singleton. A function whose code
matches stores the same object, so the label is that object.

A pair is kept only when it is one-to-one (one label, one name, in all
units) and the compiled symbol's size equals the label's size in
`symbols.txt`; the others are listed as `skip` with the reason (a label
covering several objects needs splitting first). `--apply` renames the kept
pairs with tools/rename.py. `--split` also takes the pairs whose label is
longer than the object: the label is cut in two at the object's end (the
rest keeps an address name) before the rename. Statics without a size in the
object (`.sbss` locals) get the distance to the next symbol of their
section. Run `ninja` before, and the usual checks after (both `OK`s,
tools/check_link.py, tools/report_diff.py).
"""
import collections
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJDIFF = ROOT / "build/tools/objdiff-cli"
OBJDUMP = ROOT / "build/binutils/powerpc-eabi-objdump"
SYMBOLS = ROOT / "config/GNOE78/symbols.txt"
REF = re.compile(r"([\w.$]+)(?:\+0x[0-9a-f]+)?@")


def units_to_check(args):
    if args:
        return args
    rep = json.loads((ROOT / "build/GNOE78/report.json").read_text())
    out = []
    for u in rep["units"]:
        name = u["name"]
        if not (name.startswith("main_vm/game/") or name.startswith("main_vm/toshi/")):
            continue
        m = u.get("measures", {})
        if int(m.get("matched_code", 0) or 0) < int(m.get("total_code", 0) or 0):
            out.append(name[len("main_vm/"):])
    return out


def pairs_of(unit, known):
    out = f"/dev/shm/labelsweep_{os.getpid()}_{unit.replace('/', '_')}.json"
    subprocess.run([str(OBJDIFF), "diff", "-p", str(ROOT), "-u", f"main_vm/{unit}",
                    "-c", "functionRelocDiffs=all", "-o", out, "GetClass"],
                   cwd=ROOT, capture_output=True)
    try:
        d = json.loads(Path(out).read_text())
        os.unlink(out)
    except (OSError, ValueError):
        return {}
    if "left" not in d or "right" not in d:
        return {}
    left, right = d["left"]["symbols"], d["right"]["symbols"]
    pairs = collections.Counter()
    for s in left:
        if "instructions" not in s or s.get("match_percent", 100) >= 100:
            continue
        t = s.get("target_symbol")
        if t is None:
            continue
        for a, b in zip(s["instructions"], right[int(t)].get("instructions", [])):
            if a.get("diff_kind") != "DIFF_ARG_MISMATCH":
                continue
            ma = REF.findall(a["instruction"]["formatted"])
            mb = REF.findall(b["instruction"]["formatted"])
            if (ma and mb and ma[0].startswith("lbl_") and not mb[0].startswith(("lbl_", "."))
                    and not mb[0].startswith("0x") and mb[0] not in known):
                pairs[(ma[0], mb[0])] += 1
    return pairs


def object_sizes(unit, cache):
    """Symbol sizes of UNIT's object; a symbol of size 0 gets the distance to
    the next symbol of its section (or the section's end)."""
    if unit not in cache:
        obj = str(ROOT / f"build/GNOE78/src/{unit}.o")
        text = subprocess.run([str(OBJDUMP), "-t", obj], capture_output=True, text=True).stdout
        heads = subprocess.run([str(OBJDUMP), "-h", obj], capture_output=True, text=True).stdout
        sec_size = {}
        for line in heads.splitlines():
            p = line.split()
            if len(p) >= 3 and p[0].isdigit():
                sec_size[p[1]] = int(p[2], 16)
        sizes, by_sec = {}, collections.defaultdict(list)
        for line in text.splitlines():
            p = line.split()
            if len(p) < 5 or p[-3] == "*UND*" or p[-3] == p[-1]:
                continue
            try:
                addr, size = int(p[0], 16), int(p[-2], 16)
            except ValueError:
                continue
            sizes[p[-1]] = size
            by_sec[p[-3]].append((addr, p[-1]))
        for sec, items in by_sec.items():
            items.sort()
            for i, (addr, name) in enumerate(items):
                if sizes.get(name) == 0:
                    nxt = next((a for a, _ in items[i + 1:] if a > addr), sec_size.get(sec, addr))
                    sizes[name] = nxt - addr
        cache[unit] = sizes
    return cache[unit]


def split_label(syms, label, size):
    """Cut LABEL's line in symbols.txt at SIZE: the rest becomes lbl_<end>."""
    m = re.search(rf"^{label} = (\S+):0x([0-9A-Fa-f]+); // (.*?)size:0x([0-9A-Fa-f]+)(.*)$", syms, re.M)
    sec, addr, pre, old, post = m.group(1), int(m.group(2), 16), m.group(3), int(m.group(4), 16), m.group(5)
    rest = f"lbl_{addr + size:08X}"
    if re.search(rf"^{rest} =", syms, re.M):
        return None
    line1 = f"{label} = {sec}:0x{addr:08X}; // {pre}size:0x{size:X}{post}"
    line2 = f"{rest} = {sec}:0x{addr + size:08X}; // {pre}size:0x{old - size:X}{post}"
    return syms[:m.start()] + line1 + "\n" + line2 + syms[m.end():]


def main():
    apply = "--apply" in sys.argv
    split = "--split" in sys.argv
    args = [a for a in sys.argv[1:] if a not in ("--apply", "--split")]
    syms = SYMBOLS.read_text()
    known = set(re.findall(r"^(\S+) =", syms, re.M))
    label_size = {m.group(1): int(m.group(2), 16)
                  for m in re.finditer(r"^(lbl_\w+) = .*?size:0x([0-9A-Fa-f]+)", syms, re.M)}

    by_label = collections.defaultdict(set)
    by_name = collections.defaultdict(set)
    unit_of = {}
    with ThreadPoolExecutor(12) as ex:
        units = units_to_check(args)
        for unit, pairs in zip(units, ex.map(lambda u: pairs_of(u, known), units)):
            for label, name in pairs:
                by_label[label].add(name)
                by_name[name].add(label)
                unit_of[(label, name)] = unit

    cache = {}
    keep = []
    for label, names in sorted(by_label.items()):
        if len(names) != 1:
            print(f"skip {label}: several names {sorted(names)}")
            continue
        name = next(iter(names))
        if len(by_name[name]) != 1:
            print(f"skip {name}: several labels {sorted(by_name[name])}")
            continue
        unit = unit_of[(label, name)]
        want, have = label_size.get(label), object_sizes(unit, cache).get(name)
        if want is None or not have or want < have or (want > have and not split):
            print(f"skip {unit} {label} -> {name}: label size {want}, compiled size {have}")
            continue
        keep.append((unit, label, name, have if want > have else None))
    for unit, label, name, cut in keep:
        print(f"ok   {unit} {label} -> {name}" + (f" (label cut at 0x{cut:X})" if cut else ""))
    if apply:
        for _, label, name, cut in keep:
            if cut:
                text = split_label(SYMBOLS.read_text(), label, cut)
                if text is None:
                    print(f"cannot cut {label}: the rest's name exists")
                    continue
                SYMBOLS.write_text(text)
            r = subprocess.run([sys.executable, str(ROOT / "tools/rename.py"), label, name],
                               cwd=ROOT, capture_output=True, text=True)
            if r.returncode:
                print(f"rename failed: {label} -> {name}: {r.stdout.strip()} {r.stderr.strip()}")
    print(f"{len(keep)} to rename" + ("" if apply else " (run with --apply)"))


if __name__ == "__main__":
    main()
