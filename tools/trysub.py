#!/usr/bin/env python3
"""Try a source rewrite at every place it applies, one place at a time.

Usage: tools/trysub.py [--noreg] PATTERN REPLACEMENT FILE...

PATTERN is a Python regular expression and REPLACEMENT its replacement
(with \\1-style groups). For each match in each FILE, the script writes the
file with only that match replaced, runs `tools/fncmp.py FILE --all -q`,
and keeps the change when at least one function's score got better and none
got worse (score: instruction-count difference, then differing
instructions). Otherwise the match is put back. With --noreg the score is
the instruction-count difference, then the register-blind diff (fncmp
--noreg), then differing instructions: a change that fixes the code's
shape but renumbers registers (more raw differences) is kept. Kept changes are printed as
"FILE BETTER [(function, old, new)]".

Example (field writes as an existing inline setter, which reads its
argument before the store):
  tools/trysub.py '(->)m_vPosition = ([^;]+);' '\\1SetPosition(\\2);' src/game/*.cpp

The files are edited in place: don't build or commit while it runs. Read
each kept change; a replacement can compile to the same code for a
different reason, or change what the code does (a write through a getter
that returns a copy is lost, and fewer stores can look "better").
"""
import re
import subprocess
import sys


NOREG = False


def scores(path):
    cmd = [sys.executable, "tools/fncmp.py", path, "--all", "-q"] + (["--noreg"] if NOREG else [])
    out = subprocess.run(cmd, capture_output=True, text=True).stdout
    result = {}
    for line in out.splitlines():
        parts = line.split()
        if not line.startswith("  ") or len(parts) < 2:
            continue
        m = re.search(r"(\d+) vs (\d+) insns, (\d+) differ", line)
        nm = re.search(r"\(noreg (\d+)\)", line)
        if parts[1] in ("VERIFIED", "UNVERIFIED"):
            result[parts[0]] = (0, 0, 0) if NOREG else (0, 0)
        elif m:
            gap = abs(int(m.group(1)) - int(m.group(2)))
            if NOREG:
                result[parts[0]] = (gap, int(nm.group(1)) if nm else 999999, int(m.group(3)))
            else:
                result[parts[0]] = (gap, int(m.group(3)))
        else:
            result[parts[0]] = (999999, 999999, 999999) if NOREG else (999999, 999999)
    return result


def main():
    global NOREG
    argv = sys.argv[1:]
    if "--noreg" in argv:
        NOREG = True
        argv.remove("--noreg")
    if len(argv) < 3:
        sys.exit(__doc__)
    pattern = re.compile(argv[0])
    replacement = argv[1]
    for path in argv[2:]:
        text = open(path).read()
        matches = list(pattern.finditer(text))
        if not matches:
            continue
        base = scores(path)
        for m in reversed(matches):
            cur = open(path).read()
            new = cur[:m.start()] + m.expand(replacement) + cur[m.end():]
            open(path, "w").write(new)
            after = scores(path)
            better = [k for k in after if k in base and after[k] < base[k]]
            worse = len(after) < len(base) or any(k in base and after[k] > base[k] for k in after)
            if better and not worse:
                print(path, "BETTER", [(k, base[k], after[k]) for k in better], flush=True)
                base = after
            else:
                open(path, "w").write(cur)


if __name__ == "__main__":
    main()
