#!/usr/bin/env python3
"""check_worker.py WORKTREE UNIT: check one swarm worker's result without trusting its report.

UNIT is the stub's name in splits.txt (game/Unk7F22E870.cpp). Prints a
summary and a last line `RESULT {json}`.

- Changed files: src/UNIT (moved to src/NAME by link_unit.py), new headers,
  link.json and notes.md are the worker's own. Config changes must stay
  inside the unit (its splits.txt block, its class_stubs.txt line, its
  configure.py line, symbols.txt lines at its addresses). Existing headers
  may gain lines; a removed or changed line is flagged for review.
  Anything else is forbidden.
- Banned in the worker's code: inline asm (other than name labels),
  volatile, extern "C", #pragma, __attribute__; a class defined in the .cpp
  is flagged for review.
- Build: configure.py + ninja must print both OKs; check_link.py must pass.
- fncmp on every function of the unit, the static initialiser included.
"""
import json
import re
import subprocess
import sys
from pathlib import Path


def run(cmd, cwd, timeout=1800):
    r = subprocess.run(cmd, cwd=cwd, shell=isinstance(cmd, str), capture_output=True, text=True, timeout=timeout)
    return r.returncode, r.stdout + r.stderr


def parse_splits(text):
    units = {}
    for m in re.finditer(r"^(\S+\.(?:cpp|c)):\n((?:\t.*\n)*)", text, re.M):
        units[m.group(1)] = {r.group(1): (int(r.group(2), 16), int(r.group(3), 16))
                             for r in re.finditer(r"\t(\S+)\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", m.group(2))}
    return units


def main():
    wt, unit = Path(sys.argv[1]).resolve(), sys.argv[2]
    base = run(["git", "rev-parse", "HEAD"], wt)[1].strip()
    problems, review = [], []

    link = {}
    if (wt / "link.json").exists():
        try:
            link = json.loads((wt / "link.json").read_text())
        except Exception as e:
            problems.append(f"link.json unreadable: {e}")
    else:
        review.append("no link.json (unit not linked)")
    name = link.get("name", unit)

    # Splits as the worker left them, and the unit's ranges there.
    units_now = parse_splits((wt / "config/GNOE78/splits.txt").read_text())
    units_base = parse_splits(run(["git", "show", f"{base}:config/GNOE78/splits.txt"], wt)[1])
    my_ranges = units_now.get(name) or units_now.get(unit) or {}
    for u, r in units_base.items():
        if u == unit:
            continue
        if units_now.get(u) != r:
            problems.append(f"splits.txt: another unit changed: {u}")
    cuts = [int(a, 16) for a in link.get("split_labels", [])] + [b for r in my_ranges.values() for b in r]
    def mine(addr, size=0):
        # In the unit's ranges, or a label that a cut at one of its edges shrinks.
        return (any(s <= addr < e or addr == e for s, e in my_ranges.values())
                or any(addr < c < addr + size for c in cuts))

    # The .rodata range must run from this file's "bad_alloc" to the next one
    # (or to the next unit's range): an agent's range that takes in a
    # neighbour's strings still passes the OK check when it is NonMatching.
    if ".rodata" in my_ranges:
        sys.path.insert(0, str(wt / "tools"))
        import fncmp
        bad = b"bad_alloc\x00"
        s, e = my_ranges[".rodata"]
        b = fncmp.original_bytes(s, e - s + len(bad))
        starts = {r[".rodata"][0] for r in units_now.values() if ".rodata" in r}
        if not b.startswith(bad):
            problems.append(f".rodata 0x{s:08X} does not start at a \"bad_alloc\"")
        if b[e - s:] != bad and e not in starts:
            problems.append(f".rodata end 0x{e:08X} is not the next \"bad_alloc\" or unit")
        inside = [s + i for i in range(4, e - s, 4) if b[i:i + len(bad)] == bad]
        if inside:
            problems.append(".rodata takes in the next file's \"bad_alloc\" at " +
                            ", ".join(f"0x{a:08X}" for a in inside) + ": end the range there")

    own_src = {f"src/{unit}", f"src/{name}"}
    status = run(["git", "status", "--porcelain", "--untracked-files=all"], wt)[1].splitlines()
    changed = []
    for l in status:
        path = l[3:].split(" -> ")[-1]
        if path in (".venv",) or path.startswith(("build", "orig/")):
            continue
        changed.append((l[:2], path))
    own_files, shared = [], []
    for st, path in changed:
        if path in own_src or path in ("link.json", "notes.md"):
            own_files.append(path)
        elif path.startswith("include/") and st.strip() in ("??", "A"):
            own_files.append(path)
            review.append(f"new header {path}")
        elif path.startswith("include/"):
            shared.append(path)
        elif path == "config/GNOE78/symbols.txt":
            diff = run(["git", "diff", "-U0", "--", path], wt)[1]
            old_size = {}
            for d in diff.splitlines():
                m = re.match(r"-(\S+) = \.\w+:0x([0-9A-Fa-f]{8});.*?size:0x([0-9A-Fa-f]+)", d)
                if m:
                    old_size[(m.group(1), m.group(2))] = int(m.group(3), 16)
            for d in diff.splitlines():
                m = re.match(r"[+-](\S+) = \.\w+:0x([0-9A-Fa-f]{8});", d)
                if m and (m.group(1), m.group(2)) in old_size and mine(int(m.group(2), 16), old_size[(m.group(1), m.group(2))]):
                    continue
                if d[:1] in "+-" and not d.startswith(("+++", "---")):
                    m = re.search(r":0x([0-9A-Fa-f]{8});.*?size:0x([0-9A-Fa-f]+)", d) or re.search(r":0x([0-9A-Fa-f]{8});()", d)
                    if not m or not mine(int(m.group(1), 16), int(m.group(2) or "0", 16)):
                        # A function of another unit renamed to a destructor's
                        # mangled name: the allowed way to call an undecompiled
                        # destructor (an asm label on one drops the call).
                        if re.match(r"[+-](_\._\w+|fn_[0-9A-F]{8}) = \.vmtext:", d):
                            review.append(f"destructor rename outside the unit: {d[:90]}")
                            continue
                        problems.append(f"symbols.txt line outside the unit: {d[:90]}")
        elif path == "config/GNOE78/class_stubs.txt":
            diff = run(["git", "diff", "-U0", "--", path], wt)[1]
            for d in diff.splitlines():
                if d[:1] in "+-" and not d.startswith(("+++", "---")) and d != f"-{unit}":
                    problems.append(f"class_stubs.txt: unexpected change {d}")
        elif path == "configure.py":
            diff = run(["git", "diff", "-U0", "--", path], wt)[1]
            for d in diff.splitlines():
                if d[:1] in "+-" and not d.startswith(("+++", "---")) and name not in d and unit not in d:
                    problems.append(f"configure.py: unexpected change {d.strip()}")
        elif path == "config/GNOE78/splits.txt":
            pass  # checked above
        else:
            problems.append(f"forbidden file changed: {path}")

    # Shared headers: added lines are fine, removed ones need a look.
    added_text = {}
    for path in shared:
        diff = run(["git", "diff", "-U0", "--", path], wt)[1]
        plus = [d[1:] for d in diff.splitlines() if d.startswith("+") and not d.startswith("+++")]
        minus = [d[1:] for d in diff.splitlines() if d.startswith("-") and not d.startswith("---")]
        added_text[path] = "\n".join(plus)
        if minus:
            review.append(f"{path}: {len(minus)} existing lines changed (+{len(plus)})")
        else:
            review.append(f"{path}: +{len(plus)} lines")

    # Banned constructs.
    label = re.compile(r'^\s*\(\s*"[A-Za-z_.$][\w.$]*"\s*\)')
    texts = {p: (wt / p).read_text(errors="replace") for p in own_files
             if p.endswith((".cpp", ".h", ".c")) and (wt / p).is_file()}
    texts.update(added_text)
    for p, text in texts.items():
        code = re.sub(r"//.*", "", text)
        for m in re.finditer(r"\b(?:__asm__|__asm|asm)\b(?:\s+volatile|\s+__volatile__)?", code):
            if not label.match(code[m.end():]):
                problems.append(f"inline asm in {p}")
                break
        for pat, what in ((r"\bvolatile\b", "volatile"), (r'extern\s+"C"', 'extern "C"'),
                          (r"#\s*pragma", "#pragma"), (r"__attribute__", "__attribute__")):
            if re.search(pat, code):
                problems.append(f"{what} in {p}")
        if re.search(r'"[^"\n]*(?:\\(?:x[0-9A-Fa-f]{2}|[0-7]{1,3})[^"\n]*){4}', code):
            problems.append(f"string literal of raw bytes in {p} (data written as a string)")
        if re.search(r"\bm_pV[Tt]able\b|\bm_pfn\w+\s*\(|\bm_iAdjust\b", code):
            problems.append(f"hand-made vtable pointer in {p}")
        if re.search(r"\bIsaac\(\)|\bm_uiRndCnt\b", code) and not p.endswith("TRandom.h"):
            problems.append(f"hand-copied TRandom code in {p}")
        if re.search(r"\bpublic\s+T2Generic\w+", code) and not re.search(r"include/toshi/T2\w+\.h$", p):
            problems.append(f"{p} derives a class from a T2Generic* container base: use the "
                            "template (T2DynamicVector<T>, T2Map<K, V, C>, T2DList<T>...) and rename "
                            "the template copies GCC writes to their mangled names")
        if (re.search(r"--\s*\w+(?:->|\.)m_iRefCount\b|\bm_iRefCount\s*--", code)
                and not p.endswith(("TRef.h", "TRefCounted.h", "TPString8.h", "AModelInstance.h"))):
            problems.append(f"hand-written reference counting in {p}: use TRef<T> "
                            "(include/toshi/TRef.h) or the class's own IncRefCount/DecRefCount")
        own_seen = set()
        for m in re.finditer(r'\blbl_([0-9A-Fa-f]{8})\b', code):
            a = int(m.group(1), 16)
            # A .rodata label that no unit owns, right before this unit's
            # range: the data of an earlier source file in the same unit.
            if (a not in own_seen and ".rodata" in my_ranges and 0x80042480 <= a < my_ranges[".rodata"][0]
                    and not any(".rodata" in r and r[".rodata"][0] <= a < r[".rodata"][1]
                                for r in units_now.values())):
                own_seen.add(a)
                review.append(f"{p} uses lbl_{m.group(1)}, .rodata that no unit owns, before this "
                              "unit's range: the unit may hold several source files (the code "
                              "using it belongs to the earlier one); split the unit, don't "
                              "reach the data through an extern label")
                continue
            if a not in own_seen and any(s <= a < e for s, e in my_ranges.values()):
                own_seen.add(a)
                problems.append(f"{p} uses the name lbl_{m.group(1)}, but it is in this unit's own "
                                "data: write the constant itself (a float or string literal in the "
                                "code; GCC places each function's constants itself), or define the "
                                "object under its real name")
        if p.endswith(".cpp"):
            for m in re.finditer(r"^(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?\{", code, re.M):
                review.append(f"class {m.group(1)} defined in {p}")

    # Build.
    rc, out = run("python3 configure.py >/dev/null && rm -f build/GNOE78/ok && ninja 2>&1 | tail -400", wt)
    oks = out.count(": OK")
    built = oks == 2
    if not built:
        problems.append("build check did not print both OKs")
    rc, out2 = run(["python3", "tools/check_link.py"], wt)
    if rc:
        problems.append("check_link.py: " + out2.strip().splitlines()[-1][:100])

    # fncmp on every function. Use single-compile --all mode when available.
    src = f"src/{name}" if (wt / f"src/{name}").exists() else f"src/{unit}"
    asm_unit = name[:-4] if (wt / f"build/GNOE78/asm/{name[:-4]}.s").exists() else unit[:-4]
    asm = (wt / f"build/GNOE78/asm/{asm_unit}.s").read_text()
    funcs = re.findall(r"^\.fn (\S+),", asm, re.M)
    mangled = re.search(r"GetClass__C(\w+)", asm)
    mangled = mangled.group(1) if mangled else None
    results = {}
    suggest = {}
    fncmp_py = wt / "tools/fncmp.py"
    use_batch = fncmp_py.is_file() and "--all" in fncmp_py.read_text(errors="replace")
    if use_batch:
        rc_b, out_b = run(["python3", "tools/fncmp.py", src, "--all", "-q"], wt, timeout=300)
        for line in out_b.splitlines():
            m = re.match(r"^\s{2}(\S+)\s+(VERIFIED|UNVERIFIED|differs|MISSING)\s+(.*)$", line)
            if not m:
                continue
            f, res, detail = m.group(1), m.group(2), m.group(3).strip()
            am = re.search(r"\[as (\S+)\]$", detail)
            if res == "MISSING":
                results[f] = ("differs", detail)
            elif am and res == "VERIFIED" and not f.startswith(("__static", "_GLOBAL_")):
                sym = am.group(1)
                if sym not in {f, f"__{mangled}", f"_._{mangled}"}:
                    suggest[f] = sym
                    results[f] = ("VERIFIED", f"as {sym} (needs the rename)")
                else:
                    results[f] = (res, detail)
            else:
                results[f] = (res, detail)
        if len(results) < len(funcs):
            # Fall back for any function not parsed (e.g. compile failure).
            for f in funcs:
                results.setdefault(f, ("differs", (out_b.strip().splitlines() or ["compile failed"])[-1]))
    else:
        for f in funcs:
            target = f"{asm_unit}:{f}" if f.startswith("__static_initialization") else f
            cands = [f] + ([f"__{mangled}", f"_._{mangled}"] if mangled else [])
            best = None  # the best result among the names the object has
            for sym in cands:
                rc, o = run(["python3", "tools/fncmp.py", src, sym, target, "-q"], wt, timeout=300)
                if "not found in" in o:
                    continue
                rank = {0: 2, 3: 1}.get(rc, 0)
                if best is None or rank > best[0]:
                    best = (rank, rc, o)
                if sym == f or rank == 2:
                    break
            rc, o = (best[1], best[2]) if best else (1, o)
            res = {0: "VERIFIED", 3: "UNVERIFIED"}.get(rc, "differs")
            last = o.strip().splitlines()[-1] if o.strip() else ""
            results[f] = (res, re.sub(r"ProDG [\d.b]+", "", last).strip(), best is not None and sym == f)
        obj = wt / "build/GNOE78/src" / (name[:-4] + ".o")
        if not obj.exists():
            obj = wt / "build/GNOE78/src" / (unit[:-4] + ".o")
        nm = run(["build/binutils/powerpc-eabi-nm", "--defined-only", str(obj)], wt)[1] if obj.exists() else ""
        compiled = [l.split()[-1] for l in nm.splitlines() if len(l.split()) == 3 and l.split()[1] in "Tt"]
        used = set(funcs) | {f"__{mangled}", f"_._{mangled}"}
        for f, (r, l, by_name) in list(results.items()):
            if r == "VERIFIED" or by_name or f.startswith(("__static", "_GLOBAL_")):
                continue
            for sym in compiled:
                if sym in used or sym in suggest.values():
                    continue
                rc, o = run(["python3", "tools/fncmp.py", src, sym, f, "-q"], wt, timeout=300)
                if rc == 0:
                    suggest[f] = sym
                    results[f] = ("VERIFIED", f"as {sym} (needs the rename)", False)
                    break
        results = {f: (r, l) for f, (r, l, _) in results.items()}
    if suggest:
        review.append("renames to add: " + " ".join(f"--rename {a}={b}" for a, b in suggest.items()))
    n_ver = sum(r == "VERIFIED" for r, _ in results.values())

    linked = built and link.get("matching") is True
    for f, (r, l) in results.items():
        print(f"  {f:55} {r:10} {l}")
    print("changed:", ", ".join(p for _, p in changed))
    for r in review:
        print("  REVIEW:", r)
    for p in problems:
        print("  PROBLEM:", p)
    summary = {"unit": unit, "name": name, "linked": linked, "built_ok": built, "renames": suggest,
               "verified": n_ver, "functions": len(results), "problems": problems, "review": review}
    print("RESULT " + json.dumps(summary))


if __name__ == "__main__":
    main()
