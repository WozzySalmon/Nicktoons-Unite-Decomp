#!/usr/bin/env python3
"""check_result.py CLASS: check one swarm worker's result without trusting its report.

- Changed files: only src/game/STUB.cpp and include/game/CLASS.h may change
  freely; any other tracked file may only gain lines (no line removed).
- No inline assembly: every asm/__asm__ must be a bare name label.
- fncmp on every function of the unit (except the static initialiser).
- python3 configure.py && ninja must still print both OKs.
"""
import re
import subprocess
import sys
from pathlib import Path

S = Path("/root/projects/nu-swarm")
JOBS = {
    "AParticleGravity": "Unk7F22E870",
    "AParticleAttractor": "Unk7F22D7C4",
    "AParticleColour": "Unk7F22DEA4",
    "AParticleFractionTest": "Unk7F238270",
}


def run(cmd, cwd, **kw):
    return subprocess.run(cmd, cwd=cwd, shell=isinstance(cmd, str), capture_output=True, text=True, **kw)


def main():
    cls = sys.argv[1]
    stub = JOBS[cls]
    w = Path(sys.argv[2]) if len(sys.argv) > 2 and not sys.argv[2].startswith("-") else S / cls
    build = "--no-build" not in sys.argv
    own = {f"src/game/{stub}.cpp", f"include/game/{cls}.h"}
    problems = []

    status = run(["git", "status", "--porcelain", "--untracked-files=all"], w).stdout.splitlines()
    changed = [l[3:] for l in status if l[3:] != ".venv"]
    print("changed:", ", ".join(changed) or "(none)")
    for path in changed:
        if path in own:
            continue
        if path.startswith(("config/", "tools/", "docs/", "configure.py", "src/")):
            problems.append(f"forbidden file changed: {path}")
            continue
        diff = run(["git", "diff", "-U0", "--", path], w).stdout
        removed = [l for l in diff.splitlines() if l.startswith("-") and not l.startswith("---")]
        if removed:
            problems.append(f"{path}: {len(removed)} existing lines changed or removed")
        if not diff and not path.startswith("include/"):
            problems.append(f"new file outside include/: {path}")
        added = [l for l in diff.splitlines() if l.startswith("+") and not l.startswith("+++")]
        print(f"  {path}: +{len(added)} lines")

    label = re.compile(r'^\s*\(\s*"[A-Za-z_.$][\w.$]*"\s*\)')
    for path in changed:
        p = w / path
        if not p.is_file() or not path.endswith((".cpp", ".h", ".c")):
            continue
        text = p.read_text(errors="replace")
        for m in re.finditer(r"\b(?:__asm__|__asm|asm)\b(?:\s+volatile|\s+__volatile__)?", text):
            if not label.match(text[m.end():]):
                line = text.count("\n", 0, m.start()) + 1
                problems.append(f"inline asm in {path}:{line}")

    asm = (w / f"build/GNOE78/asm/game/{stub}.s").read_text()
    funcs = [f for f in re.findall(r"^\.fn (\S+),", asm, re.M)
             if f != "__static_initialization_and_destruction_0"]
    mangled = re.search(r"GetClass__C(\w+)", asm).group(1)
    results = {}
    for f in funcs:
        # The compiled name is the target's when the declaration has an
        # __asm__ label; otherwise try the constructor's and destructor's.
        for sym in (f, f"__{mangled}", f"_._{mangled}"):
            r = run(["python3", "tools/fncmp.py", f"src/game/{stub}.cpp", sym, f, "-q"], w)
            if "not found in" not in r.stdout + r.stderr:
                break
        out = (r.stdout + r.stderr).strip().splitlines()
        if sym != f:
            out[-1:] = [f"(as {sym}) " + (out[-1] if out else "")]
        results[f] = {0: "VERIFIED", 3: "UNVERIFIED"}.get(r.returncode, "differs")
        print(f"  {f:55} {results[f]:10} {out[-1] if out else ''}")

    if build:
        r = run("python3 configure.py >/dev/null && rm -f build/GNOE78/ok && ninja 2>&1 | grep -E ': OK|FAIL|error|Error' | head -5", w)
        print("ninja:", r.stdout.strip().replace("\n", " | ") or "(no output)")
        if r.stdout.count(": OK") != 2:
            problems.append("build check did not print both OKs")

    n_ok = sum(v == "VERIFIED" for v in results.values())
    print(f"RESULT {cls}: {n_ok}/{len(results)} VERIFIED; problems: {problems or 'none'}")


if __name__ == "__main__":
    main()
