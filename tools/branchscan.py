#!/usr/bin/env python3
"""Find branches that go somewhere else than the original's.

Usage:
  tools/branchscan.py                 # every function below 100% (after ninja)
  tools/branchscan.py UNIT [FUNC]     # one unit (game/AEnemy) or function
  tools/branchscan.py --src FILE UNIT FUNC   # a candidate source instead of the built object

Lines the compiled function up with the original (registers ignored) and lists
the branches of matching instructions whose targets aren't matching
instructions. The compiler moves and merges code but never changes where a path
ends up, so such a branch usually means the source's logic differs: a missing
`else`, a store that happens on both paths, two returns written as one. Found
AParticleEffectTrigger's missing `else m_fUnkD4 = -1.0f;` (its `beq` landed on
the store after the random number, not after the `if`).

A target beside a merged (cross-jumped) tail can be a false alarm: read both.
"""
import argparse
import difflib
import json
import re
import sys
import tempfile
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fncmp as F  # noqa: E402

ROOT = F.ROOT


def local_target(item, index):
    """The instruction index a branch inside the function goes to, or None."""
    word, kind = item[0], item[1]
    if kind is not None:
        return None
    op = word >> 26
    if op == 18 and not word & 3:
        d = word & 0x03FFFFFC
        return index + ((d - 0x04000000 if d & 0x02000000 else d) >> 2)
    if op == 16 and not word & 3:
        d = word & 0xFFFC
        return index + ((d - 0x10000 if d & 0x8000 else d) >> 2)
    return None


def scan(ours, theirs):
    a = [F._norm_insn(x) for x in ours]
    b = [F._norm_insn(x) for x in theirs]
    a2b = {}
    for tag, i1, i2, j1, _ in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if tag == "equal":
            for k in range(i2 - i1):
                a2b[i1 + k] = j1 + k
    b2a = {v: k for k, v in a2b.items()}
    out = []
    for i, j in sorted(a2b.items()):
        ta, tb = local_target(ours[i], i), local_target(theirs[j], j)
        if ta is None or tb is None:
            continue
        if a2b.get(ta) == tb:
            continue
        # Both targets inside the same differing stretch: can't tell.
        if ta not in a2b and tb not in b2a:
            lo = max((k for k in a2b if k < ta), default=-1)
            hi = min((k for k in a2b if k > ta), default=len(ours))
            if a2b.get(lo, -1) < tb < a2b.get(hi, len(theirs)):
                continue
        out.append((i, j, ta, tb))
    return out


def text(items, i):
    return re.sub(r"\s+", " ", items[i][2]) if 0 <= i < len(items) else "(end)"


def report(unit, func, ours, theirs):
    hits = scan(ours, theirs)
    if not hits:
        return ""
    lines = [f"{unit} {func}: {len(hits)}"]
    for i, j, ta, tb in hits:
        lines.append(f"  +{j * 4:#x} {theirs[j][2].split()[0]:<5} original -> +{tb * 4:#x} {text(theirs, tb)}")
        lines.append(f"  {'':12}   ours -> +{ta * 4:#x} {text(ours, ta)}")
    return "\n".join(lines)


def job(args):
    unit, func, src = args
    try:
        if src:
            obj = Path(tempfile.mkdtemp(dir="/dev/shm")) / "x.o"
            F.compile_src(Path(src), F.prodg_cc.game_version(), F.prodg_cc.game_flags(), obj, func, unit)
        else:
            obj = ROOT / f"build/GNOE78/src/{unit}.o"
        elf = F.Elf(obj)
        if elf.function(func) is None:
            return f"{unit} {func}: not in the compiled object"
        return report(unit, func, F.object_words(elf, obj, func), F.target_words(f"{unit}:{func}"))
    except SystemExit as e:
        return f"{unit} {func}: {e}"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit", nargs="?")
    ap.add_argument("func", nargs="?")
    ap.add_argument("--src")
    a = ap.parse_args()
    todo = []
    if a.unit and a.func:
        todo = [(a.unit, a.func, a.src)]
    else:
        for u in json.load(open(ROOT / "build/GNOE78/report.json"))["units"]:
            unit = u["name"].split("/", 1)[1]
            if a.unit and unit != a.unit:
                continue
            for f in u.get("functions", []):
                if 0 < float(f.get("fuzzy_match_percent", 0) or 0) < 100:
                    todo.append((unit, f["name"], None))
    with ProcessPoolExecutor(12) as ex:
        for r in ex.map(job, todo):
            if r:
                print(r)


if __name__ == "__main__":
    main()
