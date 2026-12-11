#!/usr/bin/env python3
"""fix_labels.py ID: give the functions a job's unit defines their mangled names.

Agents often declare a function their own unit defines with the original's
`__asm__("fn_...")` label. The rule is a plain declaration plus a rename in
symbols.txt (objdiff pairs functions by name). This removes such labels from
the job's new or changed headers and its source (only labels of functions
inside the unit's own .vmtext range), compiles the unit, pairs the original's
functions with the compiled ones in address order, renames the original's
fn_ names to the compiled names (tools/rename.py) and adds them to
link.json's "renames". Prints what it did; the caller rebuilds and checks.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

S = Path("/root/projects/nu-swarm")


def run(wt, *args):
    return subprocess.run(args, cwd=wt, capture_output=True, text=True)


def main():
    jid = sys.argv[1]
    wt = S / "wt" / jid
    link = json.loads((wt / "link.json").read_text())
    name = link["name"]
    splits = (wt / "config/GNOE78/splits.txt").read_text()
    m = re.search(r"^" + re.escape(name) + r":\n((?:\t.*\n)*)", splits, re.M)
    rng = re.search(r"\.vmtext\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", m.group(1))
    lo, hi = int(rng.group(1), 16), int(rng.group(2), 16)

    # Files the job added or changed (headers and its source).
    st = run(wt, "git", "status", "--porcelain", "--untracked-files=all").stdout.splitlines()
    files = [l[3:].split(" -> ")[-1] for l in st]
    files = [f for f in files if f.endswith((".h", ".cpp")) and f.startswith(("include/", "src/"))
             and (wt / f).is_file()]
    removed = []
    for f in files:
        t = (wt / f).read_text()

        def repl(mm):
            a = int(mm.group(1), 16)
            if lo <= a < hi:
                removed.append((f, mm.group(0)))
                return ""
            return mm.group(0)
        t2 = re.sub(r'\s*__asm__\("fn_([0-9A-F]{8})"\)', repl, t)
        if t2 != t:
            (wt / f).write_text(t2)
    for f, lab in removed:
        print(f"fix_labels: {f}: removed{lab}")

    obj = f"build/GNOE78/src/{name[:-4]}.o"
    r = run(wt, "ninja", obj)
    if r.returncode:
        sys.exit("fix_labels: the unit doesn't compile now:\n" + r.stdout[-2000:])
    syms = run(wt, "build/binutils/powerpc-eabi-objdump", "-t", obj).stdout
    comp = []
    for l in syms.splitlines():
        p = l.split()
        if len(p) >= 6 and p[2] == "F" and p[3] == ".vmtext":
            comp.append((int(p[0], 16), p[-1]))
    comp = [n for _, n in sorted(comp)]
    asm = (wt / "build/GNOE78/asm" / (name[:-4] + ".s")).read_text()
    orig = re.findall(r"^\.fn (\S+), \w+", asm, re.M)
    if len(orig) != len(comp):
        sys.exit(f"fix_labels: {len(orig)} original functions but {len(comp)} compiled ones")
    def stem(n):
        """The function and class part of a mangled name, without the
        argument list: a shared slot's new argument types change only that."""
        m = re.match(r"(.+?__C?)(\d+)", n)
        if not m:
            return None
        k = int(m.group(2))
        return m.group(0) + n[m.end():m.end() + k]

    renames = link.setdefault("renames", {})
    for o, c in zip(orig, comp):
        stale = not o.startswith(("fn_", "_GLOBAL_", "__static")) and stem(o) is not None and stem(o) == stem(c)
        if o != c and (o.startswith("fn_") or stale) and not c.startswith(("fn_", "_GLOBAL_", "__static")):
            r = run(wt, "python3", "tools/rename.py", o, c)
            print("fix_labels:", (r.stdout + r.stderr).strip())
            if r.returncode == 0:
                renames[o] = c
    (wt / "link.json").write_text(json.dumps(link, indent=1) + "\n")


if __name__ == "__main__":
    main()
