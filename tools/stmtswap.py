#!/usr/bin/env python3
"""Hill-climb the order of simple statements in one function.

Usage: tools/stmtswap.py SRC FUNC SYMBOL [TARGET] [--rounds N] [--apply]

FUNC is text on the function's definition line (for example
"TGUIFrameComponent::Paint("): the first unindented line that contains it
and doesn't end with ';'. SYMBOL and TARGET are passed to
tools/fncmp.py (TARGET defaults to SYMBOL).

Each round writes one candidate file per move of a single statement: a
one-line statement that ends with ';' (no braces, no return/break/continue,
no preprocessor line) is moved to every other position in its run of such
statements at the same indentation (with --loose, blank lines and comment
lines don't end a run, so a declaration can move past a paragraph break:
AAINetwork fn_7F1B002C matched when its two counters' constant
initialisations swapped order). All candidates are compiled in parallel
with `fncmp.py --sweep`; the best one that lowers the score (instruction-count
difference first, then differing instructions) becomes the new base. Rounds
stop when nothing improves. The source file is only changed with --apply.

The register allocator follows the order of independent statements even when
the scheduler hides it, so this finds orders a person would not try by hand.
A move can put a statement before the declaration it uses; such candidates
fail to compile and are dropped. A move can also change what the code does
(two statements that write the same variable): read the result before
keeping it.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CHUNK = 1500


def find_body(lines, func):
    start = None
    for i, l in enumerate(lines):
        if l.startswith(func) or (func in l and l[:1] not in (" ", "\t", "/") and not l.rstrip().endswith(";")):
            start = i
            break
    if start is None:
        sys.exit(f"stmtswap: no line starts with {func!r}")
    depth = 0
    seen = False
    for j in range(start, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        if "{" in lines[j]:
            seen = True
        if seen and depth == 0:
            return start, j
    sys.exit("stmtswap: unbalanced braces")


def is_stmt(l):
    s = l.strip()
    if not s.endswith(";") or "{" in s or "}" in s or s.startswith("#"):
        return False
    if re.match(r"(return|break|continue|goto)\b", s):
        return False
    return True


def runs(lines, a, b, loose=False):
    out = []
    cur = []
    for i in range(a + 1, b):
        l = lines[i]
        if loose and (not l.strip() or l.strip().startswith("//")):
            continue
        ind = len(l) - len(l.lstrip())
        if is_stmt(l) and (not cur or ind == cur[0][1]):
            cur.append((i, ind))
        else:
            if len(cur) > 1:
                out.append([i for i, _ in cur])
            cur = [(i, ind)] if is_stmt(l) else []
    if len(cur) > 1:
        out.append([i for i, _ in cur])
    return out


def score_line(line):
    m = re.search(r"(\d+) vs (\d+) (?:insns|instructions), (\d+) differ", line)
    if "VERIFIED" in line and "UNVERIFIED" not in line:
        return (0, 0)
    if m:
        return (abs(int(m.group(1)) - int(m.group(2))), int(m.group(3)))
    if "UNVERIFIED" in line:
        return (0, 0)
    return None


def sweep(src, sym, target, files):
    results = {}
    for k in range(0, len(files), CHUNK):
        chunk = files[k:k + CHUNK]
        p = subprocess.run([sys.executable, str(ROOT / "tools/fncmp.py"), src, sym, target, "--sweep", *chunk],
                           capture_output=True, text=True, cwd=ROOT)
        for line in p.stdout.splitlines():
            m = re.match(r"\s+(\S+\.cpp)\s+(.*)", line)
            if m:
                sc = score_line(m.group(2))
                if sc is not None:
                    results[m.group(1)] = sc
    return results


def current_score(src, sym, target):
    p = subprocess.run([sys.executable, str(ROOT / "tools/fncmp.py"), src, sym, target, "-q"],
                       capture_output=True, text=True, cwd=ROOT)
    for line in p.stdout.splitlines():
        sc = score_line(line)
        if sc is not None:
            return sc
    sys.exit("stmtswap: could not score the base file:\n" + p.stdout + p.stderr)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("func")
    ap.add_argument("symbol")
    ap.add_argument("target", nargs="?")
    ap.add_argument("--rounds", type=int, default=6)
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--loose", action="store_true",
                    help="blank lines and // comment lines don't end a run")
    a = ap.parse_args()
    target = a.target or a.symbol
    text = Path(a.src).read_text()
    best = current_score(a.src, a.symbol, target)
    print(f"base: {best[0]} insns off, {best[1]} differ")
    work = Path(tempfile.mkdtemp(prefix="stmtswap_", dir="/dev/shm"))
    try:
        for rnd in range(a.rounds):
            if best == (0, 0):
                break
            lines = text.split("\n")
            s, e = find_body(lines, a.func)
            cands = {}
            for run in runs(lines, s, e, a.loose):
                for i in run:
                    for j in run:
                        if i == j:
                            continue
                        new = lines[:]
                        l = new.pop(i)
                        new.insert(j, l)
                        name = f"m_{i}_{j}.cpp"
                        cands[name] = "\n".join(new)
            if not cands:
                print("no movable statements")
                break
            for f in work.glob("*.cpp"):
                f.unlink()
            for n, t in cands.items():
                (work / n).write_text(t)
            res = sweep(a.src, a.symbol, target, [str(work / n) for n in cands])
            if not res:
                print("no candidate compiled")
                break
            name, sc = min(res.items(), key=lambda kv: kv[1])
            print(f"round {rnd + 1}: {len(cands)} moves, best {name} -> {sc[0]} insns off, {sc[1]} differ")
            if sc >= best:
                break
            best = sc
            text = cands[name]
        print(f"final: {best[0]} insns off, {best[1]} differ")
        out = work.parent / (Path(a.src).stem + ".stmtswap.cpp")
        if a.apply:
            Path(a.src).write_text(text)
            print(f"applied to {a.src}")
        else:
            Path(out).write_text(text)
            print(f"result written to {out} (use --apply to change {a.src})")
    finally:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    main()
