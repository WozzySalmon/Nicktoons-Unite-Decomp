#!/usr/bin/env python3
"""Where does a function's difference start? Try an empty loop at each statement.

Usage: tools/emptyloop.py SRC "FUNC_DEF_START(" MANGLED [TARGET]

Writes one copy of SRC per statement boundary in the function, with
`do {} while (0);` inserted there, compiles them all with fncmp's --sweep
and prints the best positions (TOPN=N in the environment for more).

An empty loop emits no code, but its loop notes end CSE's path and the
first scheduler's region there. A position that matches or gets much
closer shows where CSE carries a value too far (or scheduling crosses a
point) compared with the original. Diagnosis only: an empty loop is not
source to commit (this build's release TASSERT is `((void)(X))`, see
docs/prodg/loops_branches_sched.md); look for the natural form.
"""
import os
import re
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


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


def main():
    src, start_sub, mangled = sys.argv[1:4]
    target = sys.argv[4] if len(sys.argv) > 4 else mangled
    text = open(src).read()
    start, body, end = function_body(text, start_sub)
    # line starts inside the body
    first_nl = text.index("\n", body) + 1
    lines = []
    pos = first_nl
    while pos < end:
        nl = text.index("\n", pos)
        lines.append((pos, nl))
        pos = nl + 1
    outdir = tempfile.mkdtemp(prefix="emptyloop_", dir="/dev/shm")
    labels = {}
    n = 0
    in_comment = False
    for idx, (a, b) in enumerate(lines):
        s = text[a:b].strip()
        if s.startswith("/*"):
            in_comment = True
        if in_comment:
            if "*/" in s:
                in_comment = False
            continue
        if s.startswith("//") or not s:
            continue
        nxt = ""
        for a2, b2 in lines[idx + 1:]:
            t = text[a2:b2].strip()
            if t and not t.startswith("//"):
                nxt = t
                break
        if nxt.startswith("else") or nxt.startswith("while") and s == "}":
            continue
        code = s.split("//")[0].rstrip()
        if not (code.endswith(";") or code.endswith("{") or code.endswith("}") or code.endswith(":")):
            continue
        indent = re.match(r"\s*", nxt and text[a:b] or "").group(0)
        if code.endswith("{") or code.endswith(":"):
            indent += "    "
        ins = indent + "do {} while (0);\n"
        new = text[:b + 1] + ins + text[b + 1:]
        name = f"e{n:03d}.cpp"
        open(os.path.join(outdir, name), "w").write(new)
        line_no = text.count("\n", 0, b) + 1
        labels[name] = f"after line {line_no}: {s[:70]}"
        n += 1
    if not n:
        print("no positions")
        return 1
    files = sorted(os.path.join(outdir, f) for f in labels)
    r = subprocess.run(["python3", f"{ROOT}/tools/fncmp.py", src, mangled, target, "--sweep"] + files,
                       capture_output=True, text=True, cwd=ROOT)
    res = {}
    for line in r.stdout.splitlines():
        m = re.match(r"\s*(e\d+\.cpp)\s+(.*)$", line)
        if m:
            res[m.group(1)] = m.group(2).strip()
    def key(item):
        v = item[1]
        if v.startswith("VERIFIED"):
            return -1
        m = re.search(r"(\d+) differ", v)
        return int(m.group(1)) if m else 10**6
    base = subprocess.run(["python3", f"{ROOT}/tools/fncmp.py", src, mangled, target, "-q"],
                          capture_output=True, text=True, cwd=ROOT).stdout.strip().splitlines()
    print("base:", base[-1] if base else "?")
    for f, v in sorted(res.items(), key=key)[:int(os.environ.get("TOPN", "8"))]:
        print(f"  {v:50s} {labels[f]}")
    for f in files:
        os.unlink(f)
    os.rmdir(outdir)


main()
