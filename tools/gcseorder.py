#!/usr/bin/env python3
"""The order in which GCSE (PRE) creates pseudos for hoisted expressions.

Usage:
  tools/gcseorder.py SRC FUNC_SUBSTR [CANDIDATE.cpp ...]

Compiles SRC (and each candidate) with ProDG 3.9.3 (-O2, the game's flags,
-dG) and prints, for the function whose name contains FUNC_SUBSTR, the size
of GCSE's expression hash table and the pseudos PRE made, in the order it
made them, with their expressions.

Why it matters: GCC 2.95's PRE walks its hash table bucket by bucket and
creates each hoisted expression's pseudo ("reaching reg") as it goes.
The table has (number of real insns at GCSE time / 2) | 1 buckets
(gcse.c alloc_expr_hash_table, compute_cuids: only insns, jumps and calls
count, not notes or labels), and an address `(plus (reg) (const_int N))`
hashes linearly in N. Pseudos that get no hard register are given stack
slots in pseudo-number order. So when the original spills hoisted
addresses to slots in a different order, the original had a few more or
fewer insns at GCSE time, which later passes removed: a reference or
pointer local, a named temporary (TGUIFrameComponent::CalculateDimensions:
`Cache &rCache = *a_pCache` makes 71 buckets instead of 69).
See docs/prodg/stack_frames_temps.md.
"""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def gcse_dump(src, func):
    d = tempfile.mkdtemp(dir="/dev/shm", prefix="gcseorder.")
    Path(d, "sd.cpp").write_text(Path(src).read_text())
    for f in Path("/tmp").glob("sd*.gcse"):
        f.unlink()
    env = dict(os.environ, SN_NGC_PATH=str(ROOT / "build/compilers/ProDG/3.9.3"))
    cmd = [str(ROOT / "build/tools/wibo"), str(ROOT / "build/compilers/ProDG/3.9.3/ngccc.exe"),
           "-O2", "-ffast-math", "-g", "-fno-weak", f"-I{ROOT}/include", f"-I{ROOT}/build/GNOE78/include",
           "-dG", "-c", "sd.cpp", "-o", "sd.o"]
    subprocess.run(cmd, cwd=d, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=600)
    subprocess.run(["rm", "-rf", d])
    files = sorted(Path("/tmp").glob("sd*.gcse"), key=lambda p: p.stat().st_mtime)
    if not files:
        return None
    text = files[-1].read_text(errors="replace")
    files[-1].unlink()
    parts = re.split(r'(?=^;; Function )', text, flags=re.M)
    hits = [p for p in parts if p.startswith(";; Function ") and func in p.split("\n", 1)[0]]
    return hits[0] if hits else None


def report(label, dump):
    if dump is None:
        print(f"{label}: no GCSE dump for the function (compile error?)")
        return
    m = re.search(r'Expression hash table \((\d+) buckets, (\d+) entries\)', dump)
    print(f"{label}: {m.group(1)} buckets, {m.group(2)} entries" if m else f"{label}: no PRE table")
    if not m:
        return
    table = dump[m.start():]
    end = min([i for i in (table.find("\nPRE"), table.find("SET hash table", 10)) if i > 0] or [len(table)])
    table = table[:end]
    exprs = {}
    for e in re.finditer(r'Index (\d+) \(hash value (\d+)\)\n(.*?)(?=\nIndex |\n\n)', table, re.S):
        exprs[int(e.group(1))] = (int(e.group(2)), " ".join(e.group(3).split()))
    seen = {}
    for r in re.finditer(r'PRE: redundant insn \d+ \(expression (\d+)\) in bb \d+, reaching reg is (\d+)', dump):
        seen.setdefault(int(r.group(1)), int(r.group(2)))
    for e, reg in sorted(seen.items(), key=lambda kv: kv[1]):
        bucket, text = exprs.get(e, ("?", "?"))
        print(f"    pseudo {reg}  bucket {bucket:>4}  {text[:90]}")


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    src, func = sys.argv[1], sys.argv[2]
    for path in [src] + sys.argv[3:]:
        report(path, gcse_dump(path, func))


if __name__ == "__main__":
    main()
