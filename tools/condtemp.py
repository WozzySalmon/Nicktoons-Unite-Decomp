#!/usr/bin/env python3
"""Find where a function's untouched stack slot (FRAMEGAP) is busy.

Usage: tools/condtemp.py SRC "FUNC_DEF_START(" MANGLED_NAME [TARGET]

For each `if (` in the function, writes a copy of SRC whose condition gets
`&& CondTempW(TVector4())`: a 16-byte temporary made with the empty
constructor, which no instruction writes and which stays busy until the end
of that `if` statement (docs/prodg/stack_frames_temps.md). All copies are
compiled with fncmp's --sweep, and each `if` is printed with its result.

This is a diagnosis only: the helper is a padding trick and must not be
committed. A copy that VERIFIES shows where the original had 16 untouched
bytes busy; look there for the real source (an inline's dead local, a
debug object, a temporary of a type with an empty constructor).
"""

import os
import re
import subprocess
import sys
import tempfile

HELPER = "static inline TBOOL CondTempW(const TVector4 &) { return TTRUE; }\n"


def function_body(text, start_sub):
    start = text.index(start_sub)
    brace = text.index("{", start)
    depth = 0
    for i in range(brace, len(text)):
        if text[i] == "{":
            depth += 1
        elif text[i] == "}":
            depth -= 1
            if depth == 0:
                return start, brace, i
    raise ValueError("unbalanced braces")


def close_paren(text, open_pos):
    depth = 0
    for i in range(open_pos, len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return i
    raise ValueError("unbalanced parentheses")


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        return 2
    src, start_sub, mangled = sys.argv[1], sys.argv[2], sys.argv[3]
    target = sys.argv[4] if len(sys.argv) > 4 else mangled
    text = open(src).read()
    start, body, end = function_body(text, start_sub)
    line_start = text.rfind("\n", 0, start) + 1
    outdir = tempfile.mkdtemp(prefix="condtemp_", dir="/dev/shm")
    labels = {}
    for n, m in enumerate(re.finditer(r"\bif \(", text[body:end])):
        p = body + m.end() - 1
        q = close_paren(text, p)
        cond = text[p + 1:q]
        new = text[:p + 1] + "(" + cond + ") && CondTempW(TVector4())" + text[q:]
        new = new[:line_start] + HELPER + new[line_start:]
        name = "v%02d.cpp" % n
        open(os.path.join(outdir, name), "w").write(new)
        line = text.count("\n", 0, p) + 1
        labels[name] = "%s:%d  if (%s)" % (os.path.basename(src), line, " ".join(cond.split())[:70])
    if not labels:
        print("no if statements in the function")
        return 1
    out = subprocess.run(
        ["python3", "tools/fncmp.py", src, mangled, target, "--sweep"]
        + [os.path.join(outdir, k) for k in sorted(labels)],
        capture_output=True, text=True).stdout
    for line in out.splitlines():
        m = re.match(r"\s*(v\d\d\.cpp)\s+(.*)", line)
        if m:
            print("%-14s %s\n    %s" % (m.group(2).split()[0], " ".join(m.group(2).split()[1:]), labels[m.group(1)]))
    base = subprocess.run(["python3", "tools/fncmp.py", src, mangled, target, "-q"],
                          capture_output=True, text=True).stdout.strip().splitlines()
    print("without:", base[-1] if base else "?")
    return 0


if __name__ == "__main__":
    sys.exit(main())
