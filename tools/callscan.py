#!/usr/bin/env python3
"""Scan non-matching functions for call-target or indirect/loop-op mismatches.

Compares compiled objects (build/GNOE78/src/*.o) against original objects
(build/GNOE78/obj/*.o) using build/GNOE78/report.json.

Usage:
  tools/callscan.py [--top N] [--min-size BYTES]    # all funcs with differing bl call multisets
  tools/callscan.py --ops [--top N]                 # all funcs with differing blrl/bctrl/bctr/bdnz/bl counts
  tools/callscan.py UNIT                            # all non-matching funcs in one unit (e.g. game/APropBomb)
  tools/callscan.py UNIT FUNC                       # unified call-sequence diff for one function
"""

import collections
from concurrent.futures import ThreadPoolExecutor
import difflib
import json
import os
import re
import signal
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OBJDUMP = str(ROOT / "build/binutils/powerpc-eabi-objdump")
REPORT = ROOT / "build/GNOE78/report.json"

OP_KEYS = ("bl", "blrl", "bctrl", "bctr", "mtctr", "bdnz", "bdz")
SYM_LINE_RE = re.compile(r"^([0-9a-f]{8})\s.{7}\s(\S+)\s+([0-9a-f]{8})\s+(.*)$")
FN_HDR_RE = re.compile(r"^[0-9a-f]+ <(.+)>:$")
INSN_LINE_RE = re.compile(r"^ +[0-9a-f]+:\t(?:[0-9a-f]{2} ){4}\t(\S+)")
REL24_RE = re.compile(r"R_PPC_REL24\s+(\S+)")
SEC_OFF_RE = re.compile(r"^(\.[\w.]+)(?:\+0x([0-9a-f]+))?$")


def _obj_syms(path):
    out = subprocess.run([OBJDUMP, "-t", path], capture_output=True, text=True).stdout
    m = {}
    for ln in out.splitlines():
        mm = SYM_LINE_RE.match(ln)
        if mm and mm.group(2) != "*UND*":
            m[(mm.group(2), int(mm.group(1), 16))] = mm.group(4).strip()
    return m


def analyze_obj(path):
    """Return ({fn: [call_targets...]}, {fn: Counter(ops)}) for an ELF object."""
    sm = _obj_syms(path)
    out = subprocess.run([OBJDUMP, "-dr", path], capture_output=True, text=True).stdout
    calls = {}
    ops = {}
    cur = None
    last_op = ""
    for ln in out.splitlines():
        m = FN_HDR_RE.match(ln)
        if m:
            cur = m.group(1)
            calls[cur] = []
            ops[cur] = collections.Counter()
            last_op = ""
            continue
        if cur is None:
            continue
        mi = INSN_LINE_RE.match(ln)
        if mi:
            last_op = mi.group(1)
            if last_op in OP_KEYS:
                ops[cur][last_op] += 1
            if last_op in ("blrl", "bctrl"):
                calls[cur].append(last_op)
            continue
        if last_op == "bl":
            mr = REL24_RE.search(ln)
            if mr:
                t = mr.group(1)
                ms = SEC_OFF_RE.match(t)
                if ms:
                    t = sm.get((ms.group(1), int(ms.group(2) or "0", 16)), t)
                calls[cur].append(t)
    return calls, ops


def normalize_unit(u):
    u = u.strip()
    if u.startswith("src/"):
        u = u[4:]
    if u.startswith("main_vm/"):
        u = u[len("main_vm/"):]
    if u.endswith(".cpp"):
        u = u[:-4]
    elif u.endswith(".c"):
        u = u[:-2]
    return u


def inspect_unit(rel, target_fn=None):
    ours = ROOT / f"build/GNOE78/src/{rel}.o"
    orig = ROOT / f"build/GNOE78/obj/{rel}.o"
    if not ours.is_file() or not orig.is_file():
        sys.exit(f"Missing object(s): {ours} / {orig}")
    c_calls, c_ops = analyze_obj(str(ours))
    o_calls, o_ops = analyze_obj(str(orig))

    if target_fn:
        if target_fn not in c_calls:
            sys.exit(f"{target_fn} not found in {ours}")
        if target_fn not in o_calls:
            sys.exit(f"{target_fn} not found in {orig}")
        co, oo = c_ops[target_fn], o_ops[target_fn]
        parts = [f"{k}:{co[k]}/{oo[k]}" + ("*" if co[k] != oo[k] else "") for k in OP_KEYS if co[k] or oo[k]]
        print(f"=== {rel} :: {target_fn} ===")
        print("Ops (ours/orig): " + "  ".join(parts))
        diff = list(difflib.unified_diff(o_calls[target_fn], c_calls[target_fn], fromfile="orig", tofile="ours", n=2, lineterm=""))
        print("\n".join(diff) if diff else f"Call sequence matches ({len(c_calls[target_fn])} calls).")
        return

    rep = json.loads(REPORT.read_text())
    unit_entry = next((u for u in rep["units"] if u["name"] in (f"main_vm/{rel}", rel)), None)
    fns = [f["name"] for f in unit_entry.get("functions", []) if f.get("fuzzy_match_percent", 0) < 100] if unit_entry else sorted(set(c_calls) & set(o_calls))
    found = 0
    for fn in fns:
        if fn not in c_calls or fn not in o_calls:
            continue
        ca, cb = collections.Counter(c_calls[fn]), collections.Counter(o_calls[fn])
        od = {k: (c_ops[fn][k], o_ops[fn][k]) for k in OP_KEYS if c_ops[fn][k] != o_ops[fn][k]}
        if ca != cb or od:
            found += 1
            extra = dict(ca - cb)
            missing = dict(cb - ca)
            print(f"{fn}")
            if od:
                print(f"  ops(ours,orig): {od}")
            if extra:
                print(f"  +ours_only:     {extra}")
            if missing:
                print(f"  -orig_only:     {missing}")
    if not found:
        print(f"{rel}: all non-matching functions have identical call multisets and op counts.")


def scan_all(ops_mode, top_n, min_size):
    rep = json.loads(REPORT.read_text())
    work = []
    for u in rep["units"]:
        name = u["name"]
        if not name.startswith("main_vm/"):
            continue
        rel = name[len("main_vm/"):]
        ours = ROOT / f"build/GNOE78/src/{rel}.o"
        orig = ROOT / f"build/GNOE78/obj/{rel}.o"
        if not (ours.is_file() and orig.is_file()):
            continue
        fs = [f for f in u.get("functions", []) if f.get("fuzzy_match_percent", 0) < 100 and int(f.get("size", 0)) >= min_size]
        if fs:
            work.append((rel, str(ours), str(orig), fs))

    def process_unit(item):
        rel, ours, orig, fs = item
        c_calls, c_ops = analyze_obj(ours)
        o_calls, o_ops = analyze_obj(orig)
        hits = []
        for f in fs:
            fn = f["name"]
            if fn not in c_calls or fn not in o_calls:
                continue
            size = int(f.get("size", 0))
            pct = round(f.get("fuzzy_match_percent", 0), 1)
            if ops_mode:
                d = {k: (c_ops[fn][k], o_ops[fn][k]) for k in OP_KEYS if c_ops[fn][k] != o_ops[fn][k]}
                if d:
                    hits.append((size, rel, fn, pct, d))
            else:
                # Compare direct bl calls only (excluding blrl/bctrl which ops_mode tracks)
                a = collections.Counter(x for x in c_calls[fn] if x not in ("blrl", "bctrl"))
                b = collections.Counter(x for x in o_calls[fn] if x not in ("blrl", "bctrl"))
                if a != b:
                    hits.append((size, rel, fn, pct, dict(a - b), dict(b - a)))
        return hits

    results = []
    with ThreadPoolExecutor(max_workers=min(16, os.cpu_count() or 8)) as ex:
        for chunk in ex.map(process_unit, work):
            results.extend(chunk)

    results.sort(reverse=True)
    shown = results[:top_n] if top_n else results
    if ops_mode:
        print(f"Found {len(results)} non-matching functions with differing call/loop ops (showing {len(shown)}):")
        for size, rel, fn, pct, d in shown:
            print(f"  {size:5d} B {pct:5.1f}%  {rel:<30} {fn:<42} {d}")
    else:
        print(f"Found {len(results)} non-matching functions with differing bl call targets (showing {len(shown)}):")
        for size, rel, fn, pct, extra, missing in shown:
            print(f"  {size:5d} B {pct:5.1f}%  {rel:<30} {fn}")
            if extra:
                print(f"      +ours: {extra}")
            if missing:
                print(f"      -orig: {missing}")


def main():
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)
    args = sys.argv[1:]
    ops_mode = False
    top_n = 40
    min_size = 0
    pos = []
    i = 0
    while i < len(args):
        a = args[i]
        if a == "--ops":
            ops_mode = True
            i += 1
        elif a == "--top":
            top_n = int(args[i + 1])
            i += 2
        elif a == "--all":
            top_n = 0
            i += 1
        elif a == "--min-size":
            min_size = int(args[i + 1])
            i += 2
        elif a in ("-h", "--help"):
            print(__doc__)
            return
        else:
            pos.append(a)
            i += 1

    if len(pos) == 0:
        scan_all(ops_mode, top_n, min_size)
    elif len(pos) == 1:
        inspect_unit(normalize_unit(pos[0]))
    elif len(pos) == 2:
        inspect_unit(normalize_unit(pos[0]), pos[1])
    else:
        sys.exit("Usage: tools/callscan.py [--ops] [--top N] | UNIT [FUNC]")


if __name__ == "__main__":
    main()
