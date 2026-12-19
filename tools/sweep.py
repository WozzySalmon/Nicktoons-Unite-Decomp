#!/usr/bin/env python3
"""Try one source rewrite in every unit that still has differing functions.

Usage: tools/sweep.py PATTERN REPLACEMENT [-j JOBS] [--files FILE...] [--noreg] [--objdiff]

PATTERN and REPLACEMENT are as in tools/trysub.py (a Python regular
expression over the whole file, and its replacement). The script:

1. picks the units whose fncmp snapshot (build/GNOE78/fncmp/) has a
   differing function and whose source matches PATTERN (or takes --files);
2. runs tools/trysub.py on each file, JOBS at a time (default 10), which
   keeps a single change only when some function gets better and none worse
   (with --all: replaces every match in the file at once instead, for
   rewrites that only pay off together, since one extra instruction moves
   every later branch target and makes a single change look worse);
3. compares each changed file with its copy from before the run (so
   sweeps can be chained without committing in between) using
   `fncmp --all`, and puts that copy back unless a function
   became VERIFIED, or the file's total of differing instructions did not go
   up while the total instruction-count gap or the differing total went down.
   trysub ranks the count gap first, so a change can pass it while making
   many more instructions differ; this step drops those.

With --objdiff (after an up-to-date `ninja`), the kept files are then built
with ninja and checked against objdiff's report (build/GNOE78/report.json):
a file is put back when one of its unit's functions scores lower than
before (register-blind scores can rise while objdiff's falls), and the
build is run again.

With --noreg, trysub and this step score with the register-blind diff
(fncmp --noreg) in place of differing instructions, so a rewrite that
fixes the code's shape but renumbers registers is kept (TVector4::
DotProduct3 in Unk7F0A8010 fn_7F0A81DC: 93 -> 171 differing, but
register-blind 16 -> 1 and objdiff 98.6% -> 99.4%).

Don't build or edit the files while it runs.
Read the kept changes before committing: a rewrite can compile to the
same code for a different reason, or change behaviour. In particular, a
write through a getter that returns a copy (`GetPosition().y += f` with
`TVector3 GetPosition() const`) compiles, drops the store and so can look
"better"; check every kept getter used on the left of an assignment or
with a modifying call.

Rewrites that paid off in Nicktoons Unite: `a.Unk7F299154(b)` ->
`TVector4::DotProduct3(a, b)`, `v.Multiply(f);` -> `v *= f;`,
`v.Multiply(a, b);` -> `v = a * b;`, `TVector4 v = x;` <-> `TVector4 v; v = x;`,
bare `m_vTranslation` -> `GetTranslation()`,
`v = m.GetTranslation();` -> `m.GetTranslation(v);`,
`x = c ? a : b;` -> `if (c) x = a; else x = b;`,
`p->m_iUnk2C = a; p->m_iUnk30 = b;` -> `p->SetAttachment(a, b);`,
`p->m_iUnk5C = 1; p->m_fUnk54 = f;` -> `p->SetScale(f);` and
`p->m_iUnk5C = 1; p->m_pUnk4C = s;` -> `p->SetText(s);` (GUI elements and texts).
`T v = a; if (c) v = b;` -> `T v; if (c) v = b; else v = a;` (only where
neither `c` nor `b` reads `v`: a rewrite that leaves `v` unset there reads
garbage, and the compiler then drops code, which also looks "better").
"""
import argparse
import glob
import json
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor


def candidate_files(pattern):
    rx = re.compile(pattern)
    files = []
    for snap in sorted(glob.glob("build/GNOE78/fncmp/*.txt")):
        if " differs " not in open(snap).read():
            continue
        unit = os.path.basename(snap)[:-4].replace("_", "/", 1)
        src = f"src/{unit}.cpp"
        if os.path.exists(src) and rx.search(open(src).read()):
            files.append(src)
    return files


NOREG = False


def score(path):
    cmd = [sys.executable, "tools/fncmp.py", path, "--all", "-q"] + (["--noreg"] if NOREG else [])
    out = subprocess.run(cmd, capture_output=True, text=True).stdout
    verified = gap = differ = raw = 0
    for line in out.splitlines():
        if " VERIFIED " in line:
            verified += 1
        m = re.search(r"(\d+) vs (\d+) insns, (\d+) differ", line)
        if m and " differs " in line:
            gap += abs(int(m.group(1)) - int(m.group(2)))
            nm = re.search(r"\(noreg (\d+)\)", line)
            differ += int(nm.group(1)) if NOREG and nm else int(m.group(3))
            raw += int(m.group(3))
    # With --noreg the raw count breaks ties (same gap and register-blind
    # count, fewer differing instructions).
    return (verified, gap, differ, raw) if NOREG else (verified, gap, differ)


def judge(path, before):
    new = score(path)
    cur = open(path).read()
    head = before
    open(path, "w").write(head)
    old = score(path)
    if new[0] + new[2] == 0:  # nothing compiled (a compile error): never keep
        keep = False
    else:
        keep = new[0] > old[0] or (new[2] <= old[2] and (new[1] < old[1] or new[2] < old[2]))
        if NOREG and not keep:
            keep = new[0] == old[0] and new[1] == old[1] and new[2] == old[2] and new[3] < old[3]
    open(path, "w").write(cur if keep else head)
    return path, keep, old, new


def fuzzy_scores():
    """objdiff's fuzzy match per (unit, function) from the last build."""
    try:
        report = json.load(open("build/GNOE78/report.json"))
    except (OSError, ValueError):
        return {}
    out = {}
    for unit in report.get("units", []):
        name = unit["name"].split("/", 1)[-1]
        for fn in unit.get("functions", []):
            out[(name, fn["name"])] = fn.get("fuzzy_match_percent", 0.0)
    return out


def objdiff_check(kept, before):
    """Build, then put back each kept file whose unit lost objdiff score."""
    base = fuzzy_scores()
    subprocess.run(["ninja"], capture_output=True, text=True)
    after = fuzzy_scores()
    reverted = []
    for path in kept:
        unit = path[len("src/"):-len(".cpp")]
        worse = [(fn, base[(u, fn)], sc) for (u, fn), sc in after.items()
                 if u == unit and (u, fn) in base and sc < base[(u, fn)] - 1e-6]
        better = [(fn, base[(u, fn)], sc) for (u, fn), sc in after.items()
                  if u == unit and (u, fn) in base and sc > base[(u, fn)] + 1e-6]
        if worse:
            open(path, "w").write(before[path])
            reverted.append(path)
        print(f"{path} objdiff {'REVERT' if worse else 'KEEP'} better={better} worse={worse}", flush=True)
    if reverted:
        subprocess.run(["ninja"], capture_output=True, text=True)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("pattern")
    ap.add_argument("replacement")
    ap.add_argument("-j", "--jobs", type=int, default=10)
    ap.add_argument("--files", nargs="*")
    ap.add_argument("--all", action="store_true",
                    help="replace every match in a file at once (no trysub), then judge the file")
    ap.add_argument("--noreg", action="store_true",
                    help="score with the register-blind diff instead of differing instructions")
    ap.add_argument("--objdiff", action="store_true",
                    help="build the kept files and put back those whose objdiff score fell")
    args = ap.parse_args()
    global NOREG
    NOREG = args.noreg

    files = args.files or candidate_files(args.pattern)
    print(f"sweep: {len(files)} files", flush=True)
    before = {path: open(path).read() for path in files}

    def run_all(path):
        text = open(path).read()
        new = re.sub(args.pattern, args.replacement, text)
        if new != text:
            open(path, "w").write(new)

    def run(path):
        if args.all:
            return run_all(path)
        cmd = ["nice", sys.executable, "tools/trysub.py"] + (["--noreg"] if args.noreg else [])
        out = subprocess.run(cmd + [args.pattern, args.replacement, path],
                             capture_output=True, text=True).stdout
        if out:
            print(out, end="", flush=True)

    with ThreadPoolExecutor(args.jobs) as ex:
        list(ex.map(run, files))

    changed = [path for path in files if open(path).read() != before[path]]
    kept = []
    with ThreadPoolExecutor(args.jobs) as ex:
        for path, keep, old, new in ex.map(lambda path: judge(path, before[path]), changed):
            print(f"{path} {'KEEP' if keep else 'REVERT'} (verified, gap, {'noreg, differ' if args.noreg else 'differ'}) {old} -> {new}", flush=True)
            if keep:
                kept.append(path)
    if args.objdiff and kept:
        objdiff_check(kept, before)


if __name__ == "__main__":
    main()
