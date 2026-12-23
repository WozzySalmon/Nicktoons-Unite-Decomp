#!/usr/bin/env python3
"""Does a function match with one of its constants in a local?

Usage: tools/constlocals.py UNIT FUNC "FUNC_DEF_START(" [--top N] [-j JOBS]
       (UNIT like game/ACrocker, FUNC the name in symbols.txt)

For each number in the function (and TNULL, TTRUE, TFALSE passed or stored),
declares a local with that value before each earlier statement whose block
is still open at the use, uses it there, compiles all of them with fncmp's
--sweep and prints the best. A match shows that the original had the value in
a variable, or in an inline function's parameter: look for that first. Rules for
keeping one: CLAUDE.md, "Constants in locals only as marked `CONSTLOCAL`s".
"""
import argparse
import re
import subprocess
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NUMBER = re.compile(r"(?<![\w.\"])(-?(?:0x[0-9A-Fa-f]+|\d+\.\d*f|\d+)|TNULL|TTRUE|TFALSE)(?![\w.\"\]])")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("func")
    ap.add_argument("start")
    ap.add_argument("--top", type=int, default=5)
    ap.add_argument("-j", type=int, default=20)
    a = ap.parse_args()
    text = (ROOT / f"src/{a.unit}.cpp").read_text()
    begin = text.index("{", text.index(a.start)) + 1
    end = text.index("\n}\n", begin)
    lines = text[begin:end].split("\n")
    depth, d = [], 0
    for line in lines:
        depth.append(d)
        code = re.sub(r"//.*|\"[^\"]*\"", "", line)
        d += code.count("{") - code.count("}")
    starts = [i for i, l in enumerate(lines) if i and re.search(r"[;{}]\s*$|^\s*$|:\s*$", lines[i - 1])
              and l.strip() and not re.match(r"\s*(//|\}|else|case|default)", l)]
    tries = []
    for i, line in enumerate(lines):
        if re.match(r"\s*(//|case|static|const T\w+ s_)", line) or '"' in line and "(" not in line:
            continue
        code = line.split("//")[0]
        for m in NUMBER.finditer(code):
            if code[: m.start()].count('"') % 2 or re.search(r"for \(", code) and m.start() < code.find(";"):
                continue
            value = m[1]
            kind = "TFLOAT" if value.endswith("f") and "x" not in value else "TINT"
            low = depth[i] + 1
            for k in range(i, -1, -1):
                low = min(low, depth[k])
                if k in starts and depth[k] <= low:
                    tries.append((k, i, m.start(), m.end(), kind, value))
                    if kind == "TFLOAT":  # a const float is folded, but later than the literal
                        tries.append((k, i, m.start(), m.end(), "const TFLOAT", value))
    print(f"{a.func}: {len(tries)} tries")
    rows = []
    with tempfile.TemporaryDirectory(dir="/dev/shm", prefix="constlocals.") as tmp:
        files = []
        for n, (k, i, x, y, kind, value) in enumerate(tries):
            new = list(lines)
            new[i] = new[i][:x] + "kLocal" + new[i][y:]
            new.insert(k, f"{kind} kLocal = {value};")
            path = Path(tmp) / f"c{n:05d}.cpp"
            path.write_text(text[:begin] + "\n".join(new) + text[end:])
            files.append(str(path))
        for q in range(0, len(files), 400):
            out = subprocess.run(["python3", str(ROOT / "tools/fncmp.py"), f"src/{a.unit}.cpp", a.func, a.func,
                                  "--sweep", *files[q:q + 400], "-j", str(a.j), "-q"],
                                 cwd=ROOT, capture_output=True, text=True).stdout
            for n, state, ours, orig, diff in re.findall(
                    r"c(\d{5})\.cpp\s+(\w+)\s+(\d+) vs (\d+) insns, (\d+) differ", out):
                rows.append((abs(int(ours) - int(orig)), int(diff), int(n), state))
    for gap, diff, n, state in sorted(rows)[: a.top]:
        k, i, _, _, kind, value = tries[n]
        print(f"  {state} {diff} differ (count {gap} off): {kind} {value} of `{lines[i].strip()[:60]}` before `{lines[k].strip()[:50]}`")


if __name__ == "__main__":
    main()
