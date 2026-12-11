#!/usr/bin/env python3
"""check_nm_regress.py ID [--jobs N]: does a job make another unit's matched
functions worse?

The OK check only covers linked units. A job that changes a shared header
(or another unit's source) can turn a VERIFIED function of a NonMatching unit
into "differs" without any gate noticing (TGUIIconComponent's TGUIColour
constructor did that to ALetterBoxHudElement). This script:

1. lists the headers and sources the job changed (git diff HEAD in its
   worktree);
2. finds, from the worktree's ninja dependency records (main's go stale when
   main is fast-forwarded without a build), every other unit whose object
   depends on one of them;
3. runs `tools/fncmp.py SRC --all -q` on each such unit in main and in the
   worktree, and reports every function that is VERIFIED in main but not in
   the worktree.

Exit 0: nothing got worse. Exit 1: regressions (listed). Main's results are
cached per main commit in tmp/nm_baseline/<commit>/.

Both trees are built first (configure.py + ninja), so neither the worktree's
dependency records nor main's original-asm symbol names can be stale: the
baseline in main is only meaningful once main's build/GNOE78/asm matches
main's symbols.txt.
"""
import concurrent.futures
import hashlib
import os
import re
import subprocess
import sys
from pathlib import Path

SWARM = Path(__file__).resolve().parent
MAIN = Path("/root/projects/Nicktoons_Unite_Decomp")


def sh(args, cwd, check=True):
    return subprocess.run(args, cwd=cwd, capture_output=True, text=True, check=check).stdout


def own_unit(wt):
    import json
    link = json.loads((wt / "link.json").read_text())
    return link.get("name"), link.get("unit")


def changed_paths(wt):
    out = sh(["git", "diff", "--name-only", "HEAD", "--", "include", "src"], wt)
    return {p for p in out.split() if p}


def build(root, tmpname):
    """configure.py + ninja in `root`; a no-op when it is up to date. Main is
    built once per commit (stamp file), the worktree every time."""
    head = sh(["git", "rev-parse", "HEAD"], root).strip()
    stamp = root / "build" / ".nm_regress_built"
    if root == MAIN and stamp.exists() and stamp.read_text().strip() == head:
        return
    tmp = SWARM / "tmp" / tmpname
    tmp.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, TMP=str(tmp), TEMP=str(tmp), TMPDIR=str(tmp))
    subprocess.run(["python3", "configure.py"], cwd=root, env=env, capture_output=True, check=True)
    r = subprocess.run(["ninja"], cwd=root, env=env, capture_output=True, text=True)
    if r.returncode and "OK" not in r.stdout:
        print(r.stdout[-2000:])
        sys.exit(f"build failed in {root}")
    if root == MAIN:
        stamp.write_text(head + "\n")


def deps_by_object(root):
    """object path -> set of the files it was compiled from (root's ninja log)."""
    out = sh(["ninja", "-t", "deps"], root, check=False)
    deps, cur = {}, None
    for line in out.splitlines():
        if not line.startswith(" ") and ": #deps" in line:
            cur = line.split(":")[0]
            deps[cur] = set()
        elif cur and line.strip():
            deps[cur].add(line.strip())
    return deps


def unit_of_object(obj):
    m = re.match(r"build/GNOE78/src/(.+)\.o$", obj)
    return m.group(1) + ".cpp" if m else None


def fncmp(root, src):
    r = subprocess.run(["python3", "tools/fncmp.py", "src/" + src, "--all", "-q"], cwd=root,
                       capture_output=True, text=True, timeout=900)
    res = {}
    for line in r.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 2 and parts[1] in ("VERIFIED", "UNVERIFIED", "differs"):
            res[parts[0]] = parts[1]
    return res


def baseline(head, src):
    d = SWARM / "tmp" / "nm_baseline" / head
    d.mkdir(parents=True, exist_ok=True)
    f = d / (hashlib.md5(src.encode()).hexdigest() + ".txt")
    if f.exists():
        return dict(l.split("\t") for l in f.read_text().splitlines() if "\t" in l)
    res = fncmp(MAIN, src)
    f.write_text("".join(f"{k}\t{v}\n" for k, v in res.items()))
    return res


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    jobs = 12
    if "--jobs" in sys.argv:
        jobs = int(sys.argv[sys.argv.index("--jobs") + 1])
    jid = args[0]
    wt = SWARM / "wt" / jid
    name, unit = own_unit(wt)
    changed = changed_paths(wt)
    head = sh(["git", "rev-parse", "HEAD"], wt).strip()
    if sh(["git", "rev-parse", "HEAD"], MAIN).strip() != head:
        print(f"{jid}: worktree is not on main's commit; rebase it first")
        return 2
    build(MAIN, "main")
    build(wt, jid)
    deps = deps_by_object(wt)
    configure = (MAIN / "configure.py").read_text()
    units = set()
    for obj, files in deps.items():
        src = unit_of_object(obj)
        if not src or src in (name, unit):
            continue
        if f'Object(NonMatching, "{src}")' not in configure:
            continue
        if files & changed:
            units.add(src)
    units = sorted(u for u in units if (wt / "src" / u).exists())
    print(f"{jid}: {len(changed)} changed paths, {len(units)} NonMatching units depend on them")
    bad = []

    def one(src):
        before = baseline(head, src)
        after = fncmp(wt, src)
        lost = [f for f, st in before.items() if st == "VERIFIED" and after.get(f) != "VERIFIED"]
        return src, before, after, lost

    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for src, before, after, lost in ex.map(one, units):
            nb = sum(1 for v in before.values() if v == "VERIFIED")
            na = sum(1 for v in after.values() if v == "VERIFIED")
            # A function missing under its old name may have been renamed by
            # the job (the count then stays): only a present function that no
            # longer verifies, or a lower count, is a regression.
            worse = [f for f in lost if f in after]
            if worse or na < nb:
                bad.append(src)
                print(f"  {src}: {nb} -> {na} VERIFIED; lost: " +
                      ", ".join(f"{f} ({after.get(f, 'missing')})" for f in lost))
            elif na != nb or lost:
                print(f"  {src}: {nb} -> {na} VERIFIED" + (f" (renamed? {', '.join(lost)})" if lost else ""))
    if bad:
        print(f"{jid}: {len(bad)} units lose matched functions")
        return 1
    print(f"{jid}: no NonMatching unit got worse")
    return 0


if __name__ == "__main__":
    sys.exit(main())
