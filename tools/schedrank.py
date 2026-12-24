#!/usr/bin/env python3
"""Why did the scheduler issue one insn before another?

Usage:
  tools/schedrank.py SRC FUNC_SUBSTR A B [--pass 1|2] [-- FLAGS...]
  tools/schedrank.py SRC FUNC_SUBSTR --table [--pass 1|2] [-- FLAGS...]
  tools/schedrank.py SRC FUNC_SUBSTR --find REGEX [--pass 1|2] [-- FLAGS...]

Compiles SRC with ProDG 3.9.3 (-O2, the game's flags) and -fsched-verbose-5,
which makes cc1plus print each region's dependence table: for every insn its
priority, its latency ("cost"), the number of insns it waits for and the
insns that wait for it. A and B are insn UIDs of the function whose name
contains FUNC_SUBSTR (`--table` lists them with the cycle each was issued
at; tools/scheddump.sh and `-dR` dumps show their RTL). --pass 2 (the
default) is the pass after register allocation, whose order is final;
--pass 1 is the one before it.

--find lists the insns whose RTL matches REGEX (e.g. 'reg:SF 33 f1'),
with block, issue cycle, priority and number of
dependents, to get the UIDs. For A and B it also prints their RTL and the dependents that only one of
them has (with RTL): that difference is often what decides key 4 below.

GCC 2.95's rank_for_schedule (haifa-sched.c) compares two ready insns by:
  1. priority: the longest latency path to the end of the block
     (higher first);
  2. pass 1 only: register weight (registers set minus registers that die
     there; smaller first);
  3. relation to the last insn scheduled (an insn that depends on it with
     a latency above 1 goes after one that doesn't);
  4. the number of insns that depend on it (more first);
  5. the order before the pass (earlier first).
This prints keys 1 and 4 from the compiler's own table, the cycle each insn
was issued at, and the key that separates them. ProDG's latencies are not
stock GCC 2.95.2's (fmuls costs 1, a float store 2), so read them from here
rather than from rs6000.md. See docs/prodg/loops_branches_sched.md.
"""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

ROW_RE = re.compile(r'^;;\s+(\+?)\s*(\d+)\s+(-?\d+)\s+(-?\d+)\s+(\d+)\s+(-?\d+)\s+(\d+)\s+(\d+) -\s*(\d+)\s+(\S*)\s*:\s*(.*)$')


def compile_dump(src, func, flags, which):
    d = tempfile.mkdtemp(dir="/dev/shm", prefix="schedrank.")
    Path(d, "sd.cpp").write_text(Path(src).read_text())
    suffix = "sched" if which == 1 else "sched2"
    for f in Path("/tmp").glob(f"sd*.{suffix}"):
        f.unlink()
    env = dict(os.environ, SN_NGC_PATH=str(ROOT / "build/compilers/ProDG/3.9.3"))
    # The verbosity flag goes last: a later -fsched-verbose-N overrides it.
    cmd = [str(ROOT / "build/tools/wibo"), str(ROOT / "build/compilers/ProDG/3.9.3/ngccc.exe"),
           "-O2", "-ffast-math", "-g", "-fno-weak", f"-I{ROOT}/include", f"-I{ROOT}/build/GNOE78/include",
           *flags, "-dS" if which == 1 else "-dR", "-fsched-verbose-5", "-c", "sd.cpp", "-o", "sd.o"]
    subprocess.run(cmd, cwd=d, env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=600)
    subprocess.run(["rm", "-rf", d])
    files = sorted(Path("/tmp").glob(f"sd*.{suffix}"), key=lambda p: p.stat().st_mtime)
    if not files:
        sys.exit("schedrank: no dump written (compile error?)")
    text = files[-1].read_text(errors="replace")
    files[-1].unlink()
    parts = re.split(r'(?=^;; Function )', text, flags=re.M)
    hits = [p for p in parts if p.startswith(";; Function ") and func in p.split("\n", 1)[0]]
    if not hits:
        sys.exit(f"schedrank: no function matching {func!r}")
    return hits[0]


def parse(dump):
    rows = {}
    issued = {}
    block = None
    t = None
    for line in dump.split("\n"):
        m = re.match(r';;\s+-- basic block (\d+)', line)
        if m:
            block = int(m.group(1))
            continue
        m = ROW_RE.match(line)
        if m:
            grp, uid, code, bb, dep, prio, cost, bmin, bmax, unit, fwd = m.groups()
            rows[int(uid)] = dict(block=block, code=int(code), dep=int(dep), prio=int(prio),
                                  cost=int(cost), unit=unit, group=bool(grp),
                                  fwd=[int(x) for x in fwd.split()])
            continue
        m = re.match(r';;\tReady list \(t =\s*(\d+)\)', line)
        if m:
            t = int(m.group(1))
            continue
        m = re.match(r';;\t\t--> scheduling insn <<<(\d+)>>>', line)
        if m:
            issued[int(m.group(1))] = (block, t)
    return rows, issued


def rtl_lines(dump):
    """Map each insn UID to its RTL from the dump, squeezed onto one line."""
    out = {}
    for m in re.finditer(r'^\((?:insn|call_insn|jump_insn)\S* (\d+) .*?(?=^\(|^;|^\s*$)', dump, re.M | re.S):
        text = re.sub(r'\s+', ' ', m.group(0)).strip()
        text = re.sub(r'^\((\w+)\S* (\d+) \d+ \d+ ', r'\1 \2: ', text)
        out[int(m.group(1))] = text[:160]
    return out


def main():
    args = sys.argv[1:]
    flags = []
    if "--" in args:
        i = args.index("--")
        flags = args[i + 1:]
        args = args[:i]
    which = 2
    if "--pass" in args:
        i = args.index("--pass")
        which = int(args[i + 1])
        del args[i:i + 2]
    table = "--table" in args
    args = [a for a in args if a != "--table"]
    find = None
    if "--find" in args:
        i = args.index("--find")
        find = args[i + 1]
        del args[i:i + 2]
    if not (((table or find) and len(args) == 2) or (not table and not find and len(args) == 4)):
        sys.exit(__doc__)
    dump = compile_dump(args[0], args[1], flags, which)
    rows, issued = parse(dump)
    if not rows:
        sys.exit("schedrank: no dependence table in the dump")
    if find:
        rtl = rtl_lines(dump)
        for uid, r in sorted(rows.items(), key=lambda kv: (issued.get(kv[0], (0, 0)), kv[0])):
            if uid in rtl and re.search(find, rtl[uid]):
                blk, t = issued.get(uid, ("?", "?"))
                print(f"block {blk} t={t:>4}  prio {r['prio']:4d}  dependents {len(r['fwd']):3d}  {rtl[uid][:130]}")
        return
    if table:
        for uid, r in sorted(rows.items(), key=lambda kv: (issued.get(kv[0], (0, 0)), kv[0])):
            blk, t = issued.get(uid, ("?", "?"))
            print(f"block {blk} t={t:>4}  {uid:6d}  prio {r['prio']:4d}  cost {r['cost']}  "
                  f"{r['unit']:6s} dependents {len(r['fwd']):3d}")
        return
    a, b = int(args[2]), int(args[3])
    rtl = rtl_lines(dump)
    for u in (a, b):
        if u not in rows:
            sys.exit(f"schedrank: insn {u} not in the table (pass {which})")
        r = rows[u]
        blk, t = issued.get(u, ("?", "?"))
        print(f"{u}: block {blk}, issued at t={t}, priority {r['prio']}, cost {r['cost']}, "
              f"unit {r['unit']}, waits for {r['dep']}, {len(r['fwd'])} dependents: "
              f"{' '.join(map(str, r['fwd']))}")
        top = sorted(((rows[n]['prio'], n) for n in r['fwd'] if n in rows), reverse=True)[:3]
        print(f"    highest-priority dependents: {', '.join(f'{n} (prio {p})' for p, n in top)}")
        if u in rtl:
            print(f"    {rtl[u]}")
    only = lambda x, y: [n for n in rows[x]['fwd'] if n not in rows[y]['fwd']]
    for x, y in ((a, b), (b, a)):
        for n in only(x, y):
            print(f"  only {x} has dependent {rtl.get(n, n)}")
    ra, rb = rows[a], rows[b]
    if ra['prio'] != rb['prio']:
        hi = a if ra['prio'] > rb['prio'] else b
        print(f"key 1 decides: {hi} has the higher priority")
    else:
        print("key 1 ties (same priority)" + ("; key 2 (register weight) comes next in pass 1" if which == 1 else ""))
        if len(ra['fwd']) != len(rb['fwd']):
            hi = a if len(ra['fwd']) > len(rb['fwd']) else b
            print(f"unless key 3 decides, key 4 prefers {hi} (more dependents)")
        else:
            print("key 4 ties too: unless key 3 decides, the insn earlier before the pass goes first")


if __name__ == "__main__":
    main()
