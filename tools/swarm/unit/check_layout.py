#!/usr/bin/env python3
"""check_layout.py [REPO] [HEADER...]: compare each data member's real offset
with the offset its comment gives (`TYPE m_x; // 0x44C ...`), with ProDG.

A shared header's layout can drift without any check failing: a member
added or resized above others moves them, and the NonMatching units that
read them only get worse. For every header (default: include/game and
include/toshi), this compiles one file that asks the compiler for each
commented member's offset (`Chk<actual, expected, line>`: a mismatch is a
compile error naming both numbers) and prints one line per mismatch:
`include/game/X.h:92 APlayerEntity::m_pUnk44C is at 0x540, comment says 0x44C`.
Headers that don't compile alone are reported once and skipped.
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(sys.argv[1]) if len(sys.argv) > 1 and Path(sys.argv[1]).is_dir() else Path("/root/projects/Nicktoons_Unite_Decomp")
args = [a for a in sys.argv[1:] if not Path(a).is_dir()]
headers = [REPO / a for a in args] if args else sorted((REPO / "include/game").glob("*.h")) + sorted((REPO / "include/toshi").glob("*.h"))

MEMBER = re.compile(r"^\s+(?!return|typedef|static|virtual|friend|using)[\w:<>,\s\*&]+?\b(m_\w+)(\[[^\]]*\])?\s*;\s*//\s*(?:\+)?(0x[0-9A-Fa-f]+)")
CLASS = re.compile(r"^(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(\w+)\b[^;]*$")


def members(path):
    """(line, class, member, expected offset) for each commented member of a
    top-level, non-template class."""
    out, stack, depth = [], [], 0
    lines = path.read_text(errors="replace").splitlines()
    pending = None
    for n, l in enumerate(lines, 1):
        code = l.split("//")[0]
        m = CLASS.match(l)
        if m and depth == 0:
            pending = (m.group(1), l.lstrip().startswith("template"))
        for ch in code:
            if ch == "{":
                depth += 1
                if pending is not None and depth == 1:
                    stack.append(pending)
                    pending = None
            elif ch == "}":
                depth -= 1
                if depth == 0 and stack:
                    stack.pop()
        if depth == 1 and stack and not stack[-1][1]:
            mm = MEMBER.match(l)
            if mm:
                out.append((n, stack[-1][0], mm.group(1), int(mm.group(3), 16)))
    return out


def check(path):
    ms = members(path)
    if not ms:
        return []
    rel = path.relative_to(REPO)
    src = ["#include <new>", "#define private public", "#define protected public",
           f'#include "{rel.relative_to("include")}"',
           "template <int A, int E, int L> struct Chk;",
           "template <int A, int L> struct Chk<A, A, L> { int x; };",
           "#define OFF(C, M) ((int)&((C *)0x1000)->M - 0x1000)"]
    for n, c, m, e in ms:
        src.append(f"Chk<OFF({c}, {m}), {e}, {n}> chk_{n};")
    with tempfile.TemporaryDirectory() as d:
        f = Path(d) / "layout.cpp"
        f.write_text("\n".join(src) + "\n")
        r = subprocess.run([str(REPO / "build/tools/wibo"), str(REPO / "build/compilers/ProDG/3.9.3/ngccc.exe"),
                            "-O2", "-ffast-math", "-fno-weak", "-I" + str(REPO / "include"), "-I" + str(REPO / "build/GNOE78/include"),
                            "-c", str(f), "-o", str(Path(d) / "layout.o")],
                           capture_output=True, text=True, cwd=REPO,
                           env={"SN_NGC_PATH": str(REPO / "build/compilers/ProDG/3.9.3"), "PATH": "/usr/bin:/bin",
                                "TMP": d, "TEMP": d, "TMPDIR": d})
    err = r.stdout + r.stderr
    found = {}
    for a, e, n in re.findall(r"Chk<(-?\d+),(-?\d+),(\d+)>", err.replace(" ", "")):
        found[int(n)] = (int(a), int(e))
    res = []
    by_line = {n: (c, m) for n, c, m, _ in ms}
    for n, (a, e) in sorted(found.items()):
        if a != e and n in by_line:
            c, m = by_line[n]
            res.append(f"{rel}:{n} {c}::{m} is at 0x{a:X}, comment says 0x{e:X}")
    if r.returncode and not found:
        first = next((l for l in err.splitlines() if ": " in l), err[:200])
        res.append(f"{rel}: does not compile alone ({first.strip()[:150]})")
    return res


if __name__ == "__main__":
    bad = 0
    for h in headers:
        for line in check(h):
            print(line)
            bad += "is at" in line
    print(f"layout: {bad} members away from their comments")
