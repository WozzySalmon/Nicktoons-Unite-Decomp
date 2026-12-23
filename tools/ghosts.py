#!/usr/bin/env python3
"""Where did an operation vanish late? Try a cancelling pair at each statement.

Usage: tools/ghosts.py UNIT FUNC "FUNC_DEF_START(" [--ints] [--top N] [-j JOBS]
       (UNIT like game/ACrocker, FUNC the name in symbols.txt)

When the original skips a register (its next float is in f11 where ours is in
f12) or keeps a value out of its usual one, something held that register and
left no instruction. One cause: a value stored and then its original stored
back (`w = -w; w = -w;`). GCC removes the first store early and the second,
which stores what is already there, only after registers are given out.

For each local vector, quaternion and float (each float member it
names, and with --ints the others, with ++ and --), this inserts such a pair after each
statement, compiles all of them with fncmp's --sweep and prints the best.
Diagnosis only: look for the real code at that spot. It found
TVector4::Negate3 and TQuaternion::SetConjugate, which negate all four
components and then w again (ACrocker, AParticleEmitLine, two RotateVectors).
"""
import argparse
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("func")
    ap.add_argument("start")
    ap.add_argument("--ints", action="store_true")
    ap.add_argument("--top", type=int, default=5)
    ap.add_argument("-j", type=int, default=20)
    a = ap.parse_args()
    text = (ROOT / f"src/{a.unit}.cpp").read_text()
    begin = text.index(a.start)
    begin = text.index("{", begin) + 1
    end = text.index("\n}\n", begin)
    body = text[begin:end]
    pairs = []
    for kind, names in re.findall(r"^\s+(TVector[34]|TQuaternion|TFLOAT) ([A-Za-z_][\w, ]*)[;=(]", body, re.M):
        for name in names.split(","):
            name = name.strip()
            fields = [""] if kind == "TFLOAT" else [".x", ".y", ".z"] + ([".w"] if kind != "TVector3" else [])
            pairs += [(name, f"{name}{f} = -{name}{f}; {name}{f} = -{name}{f};") for f in fields]
    if a.ints:
        for name in sorted(set(re.findall(r"(?<![\w.>])(m_[ip]\w+)\b(?!\()", body))):
            pairs.append((name, f"{name}++; {name}--;"))
    for name in sorted(set(re.findall(r"(?<![\w.>])(m_f\w+)\b(?!\()", body))):
        pairs.append((name, f"{name} = -{name}; {name} = -{name};"))
    lines = body.split("\n")
    tries = []
    for i, line in enumerate(lines):
        if not re.search(r"[;{}]\s*$", line) or re.match(r"\s*//", line):
            continue
        if i + 1 < len(lines) and re.match(r"\s*else\b", lines[i + 1]):
            continue
        for name, pair in dict.fromkeys(pairs):
            if name.startswith("m_") or re.search(rf"\b{name}\b", "\n".join(lines[: i + 1])):
                tries.append((i, pair))
    print(f"{a.func}: {len(tries)} tries")
    with tempfile.TemporaryDirectory(dir="/dev/shm", prefix="ghosts.") as d:
        files = []
        for n, (i, pair) in enumerate(tries):
            new = "\n".join(lines[: i + 1] + [pair] + lines[i + 1:])
            path = Path(d) / f"g{n:05d}.cpp"
            path.write_text(text[:begin] + new + text[end:])
            files.append(str(path))
        rows = []
        for k in range(0, len(files), 400):
            out = subprocess.run(["python3", str(ROOT / "tools/fncmp.py"), f"src/{a.unit}.cpp", a.func, a.func,
                                  "--sweep", *files[k:k + 400], "-j", str(a.j), "-q"],
                                 cwd=ROOT, capture_output=True, text=True).stdout
            for n, state, ours, orig, diff in re.findall(
                    r"g(\d{5})\.cpp\s+(\w+)\s+(\d+) vs (\d+) insns, (\d+) differ", out):
                rows.append((abs(int(ours) - int(orig)), int(diff), int(n), state))
    for gap, diff, n, state in sorted(rows)[: a.top]:
        i, pair = tries[n]
        print(f"  {state} {diff} differ (count {gap} off): {pair}  after `{lines[i].strip()[:70]}`")


if __name__ == "__main__":
    main()
