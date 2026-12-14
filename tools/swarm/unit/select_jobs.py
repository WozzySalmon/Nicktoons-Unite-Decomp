#!/usr/bin/env python3
"""select_jobs.py [--max-size 0x1000] [--limit N]: build jobs/queue.jsonl from the stub units.

Order: units whose parent class has a header first, smallest first; then
one unit per parent family that has no header yet (the first unit of a
family makes the parent's placeholder header; the others wait for it to be
merged, so they are left out of this queue).
"""
import json
import re
import subprocess
import sys
from pathlib import Path

REPO = Path("/root/projects/Nicktoons_Unite_Decomp")
S = Path("/root/projects/nu-swarm")
sys.path.insert(0, str(REPO / "tools"))
import fncmp  # noqa: E402

BAD = b"bad_alloc\x00"


def class_units(units):
    out = subprocess.run(["python3", "tools/class_units.py", *units], cwd=REPO, capture_output=True, text=True).stdout
    res = {}
    for m in re.finditer(r"^(\S+\.cpp): (\d+) functions, 0x([0-9a-f]+) bytes.*\n((?:  .*\n)*)", out, re.M):
        body = m.group(4)
        classes = []
        for c in re.finditer(r"^  (\w+): parent (\w+), version (\w+), size 0x([0-9a-f]+), align 0x([0-9a-f]+), (\w+)\n"
                             r"    vtable (\S+) at 0x([0-9a-f]+).*\n(?:      .*\n)?    TClass (\S+), name (\S+)", body, re.M):
            classes.append(dict(name=c.group(1), parent=c.group(2), vtable=int(c.group(8), 16),
                                vtable_label=c.group(7), tclass=c.group(9), name_label=c.group(10)))
        res[m.group(1)] = dict(nfuncs=int(m.group(2)), size=int(m.group(3), 16), text=m.group(0), classes=classes)
    return res


def main():
    max_size = int(sys.argv[sys.argv.index("--max-size") + 1], 16) if "--max-size" in sys.argv else 0x1000
    limit = int(sys.argv[sys.argv.index("--limit") + 1]) if "--limit" in sys.argv else 10 ** 9
    stubs = [l.strip() for l in open(REPO / "config/GNOE78/class_stubs.txt") if l.strip() and not l.startswith("#")]
    info = class_units([])  # all units
    sym = {}
    for line in open(REPO / "config/GNOE78/symbols.txt"):
        m = re.match(r"(\S+) = (\.\w+):0x([0-9A-Fa-f]+);(?:.*size:0x([0-9A-Fa-f]+))?", line)
        if m:
            sym[m.group(1)] = (m.group(2), int(m.group(3), 16), int(m.group(4) or "0", 16))
    splits = open(REPO / "config/GNOE78/splits.txt").read()
    rodata_starts = sorted(int(x, 16) for x in re.findall(r"\t\.rodata\s+start:0x([0-9A-Fa-f]+)", splits))

    # Finished classes by parent, for examples.
    done_by_parent = {}
    for u, d in info.items():
        if u in stubs or not (REPO / "src" / u).exists():
            continue
        for c in d["classes"]:
            done_by_parent.setdefault(c["parent"], []).append((c["name"], u))

    def header_of(cls):
        for d in ("include/game", "include/toshi"):
            p = REPO / d / f"{cls}.h"
            if p.exists() and re.search(rf"class {cls}\b[^;]*\{{", p.read_text()):
                return f"{d}/{cls}.h"
        return None

    jobs, seen_families = [], set()
    cands = [u for u in stubs if u in info and info[u]["classes"] and info[u]["size"] <= max_size]
    cands.sort(key=lambda u: (header_of(info[u]["classes"][0]["parent"]) is None, info[u]["size"]))
    for u in cands:
        d = info[u]
        c0 = d["classes"][0]
        parent_h = header_of(c0["parent"])
        if not parent_h:
            if c0["parent"] in seen_families:
                continue
            seen_families.add(c0["parent"])

        # .rodata hint: the "bad_alloc" block before the first vtable, to
        # the next one after the last class name (or the next unit's range).
        vt = min(c["vtable"] for c in d["classes"])
        names = [sym[c["name_label"]] for c in d["classes"] if c["name_label"] in sym]
        # The name label's size can't be trusted (dtk merges it with the
        # next unit's strings when no code points there): use the string's
        # own length.
        last_name = max((a + fncmp.original_bytes(a, 0x100).index(b"\0") + 1 for _, a, s in names),
                        default=vt + 0x40)
        back = fncmp.original_bytes(vt - 0x400, 0x400)
        i = back.rfind(BAD)
        start = vt - 0x400 + i if i >= 0 else None
        fwd = fncmp.original_bytes(last_name, 0x800)
        j = -1
        k = fwd.find(BAD)
        while k >= 0:
            if (last_name + k) % 4 == 0:
                j = k
                break
            k = fwd.find(BAD, k + 1)
        end = last_name + j if j >= 0 else None
        nxt = [r for r in rodata_starts if r > vt]
        if nxt and (end is None or nxt[0] < end):
            end = nxt[0]
        rodata_hint = (f"0x{start:08X}-0x{end:08X}" if start and end else
                       "not found (no \"bad_alloc\" block near the vtable: the unit may not include <new>)")
        tcls = [sym[c["tclass"]] for c in d["classes"] if c["tclass"] in sym]
        bss = [(a, s) for sec, a, s in tcls if sec == ".bss"]
        bss_hint = ", ".join(f"0x{a:08X}-0x{a + s:08X}" + ("" if s == 0x30 else f" (label is 0x{s:X} bytes: split it at +0x30)")
                             for a, s in bss) or "no TClass in .bss found"

        asm = (REPO / "build/GNOE78/asm" / u.replace(".cpp", ".s")).read_text()
        fl, after = [], False
        for m in re.finditer(r"^\.fn (\S+), \w+\n((?:.*\n)*?)\.endfn", asm, re.M):
            f = m.group(1)
            n = len(re.findall(r"^/\*", m.group(2), re.M)) * 4
            if f.startswith("__static_initialization"):
                fl.append(f"- {f} ({n} bytes): the static initialiser")
                after = True
                continue
            fl.append(f"- {f} ({n} bytes)" + (", after the static initialiser" if after else ""))

        sib = done_by_parent.get(c0["parent"], [])[:3]
        if sib:
            ex = "Finished classes with the same parent, to copy the style from: " + ", ".join(
                f"{n} (`src/{uu}`)" for n, uu in sib) + ". `git log -1 -- src/FILE` and `git show` on that commit show what a finished unit changed."
        else:
            ex = ("Finished units to copy the style from: `src/game/AParticleGravity.cpp` (`git show 995378b`) "
                  "and `src/game/AParticleFractionTest.cpp` (`git show 2eb7620`) show everything a finished unit changes.")
        cls_lines = []
        for c in d["classes"]:
            ph = header_of(c["parent"])
            cls_lines.append(f"Class {c['name']}, parent {c['parent']} " +
                             (f"(header `{ph}`)." if ph else
                              f"(no header yet: create a placeholder `include/game/{c['parent']}.h` with only what "
                              f"this code shows, deriving from the parent's parent as the stub does)."))
        cls_lines.append("class_units.py says:\n```\n" + d["text"].rstrip() + "\n```")
        jobs.append(dict(id=c0["name"], unit=u, size=f"0x{d['size']:X}", family=c0["parent"],
                         parent_header=parent_h, mangled=f"{len(c0['name'])}{c0['name']}",
                         classes="\n".join(cls_lines), funcs="\n".join(fl), examples=ex,
                         rodata_hint=rodata_hint, bss_hint=bss_hint))
        if len(jobs) >= limit:
            break
    (S / "jobs").mkdir(exist_ok=True)
    with open(S / "jobs/queue.jsonl", "w") as f:
        for j in jobs:
            f.write(json.dumps(j) + "\n")
    print(f"{len(jobs)} jobs; first: {[j['id'] for j in jobs[:8]]}")


if __name__ == "__main__":
    main()
