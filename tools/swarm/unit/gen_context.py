#!/usr/bin/env python3
"""gen_context.py WORKTREE UNIT [JOB_JSON]: pre-pack Step 1 discovery into build/context.md.

Generates strrefs, vtdiff/vtdecl (when a known parent class matches), existing
include/ header hits for all external fn_/lbl_ symbols referenced by the unit's
.s file, and m2c drafts for every non-boilerplate function.
"""
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

PARENT_VTABLES = {
    "ANTWorldEntity": ("lbl_80054DD8", ["include/game/ANTWorldEntity.h"]),
    "ANTWorldEntityAnimated": ("lbl_80055178", ["include/game/ANTWorldEntity.h", "include/game/ANTWorldEntityAnimated.h"]),
    "ANTCharEntity": ("lbl_800545E8", ["include/game/ANTWorldEntity.h", "include/game/ANTWorldEntityAnimated.h", "include/game/ANTCharEntity.h"]),
    "AEnemy": ("lbl_8005C838", ["include/game/ANTWorldEntity.h", "include/game/ANTWorldEntityAnimated.h", "include/game/ANTCharEntity.h", "include/game/AEnemy.h"]),
    "ANTWorldEntityStaticMesh": ("lbl_80055498", ["include/game/ANTWorldEntity.h", "include/game/ANTWorldEntityStaticMesh.h"]),
    "AWorldPropStatic": ("lbl_8007A528", ["include/game/ANTWorldEntity.h", "include/game/ANTWorldEntityStaticMesh.h", "include/game/AWorldPropStatic.h"]),
    "AWorldPropAnimated": ("lbl_8007A1A8", ["include/game/ANTWorldEntity.h", "include/game/ANTWorldEntityAnimated.h", "include/game/AWorldPropAnimated.h"]),
    "APropDoor": ("lbl_8007A940", ["include/game/ANTWorldEntity.h", "include/game/ANTWorldEntityAnimated.h", "include/game/AWorldPropAnimated.h", "include/game/APropDoor.h"]),
    "APickup2": ("lbl_8007C168", ["include/game/ANTWorldEntity.h", "include/game/ANTWorldEntityAnimated.h", "include/game/AWorldPropAnimated.h", "include/game/APickup2.h"]),
    "AAIBehaviour": ("lbl_800977B0", ["include/game/AAIBehaviour.h"]),
    "AAISchedule": ("lbl_80098010", ["include/game/AAISchedule.h"]),
}

BOILERPLATE_PREFIXES = (
    "GetClass__C",
    "CreateTObject__",
    "CreateTObjectInPlace__",
    "InitialiseClass__",
    "DeinitialiseClass__",
    "__static_initialization_and_destruction_0",
    "_GLOBAL_.I.",
    "_GLOBAL_.D.",
)


def parse_asm_functions(asm_text):
    """Return list of (name, block_text) for each .fn ... .endfn in asm_text."""
    out = []
    lines = asm_text.splitlines(keepends=True)
    i = 0
    while i < len(lines):
        m = re.match(r"^\.fn ([^,]+),", lines[i])
        if m:
            name = m.group(1)
            j = i + 1
            while j < len(lines) and not lines[j].startswith(".endfn"):
                j += 1
            if j < len(lines):
                j += 1
            out.append((name, "".join(lines[i:j])))
            i = j
        else:
            i += 1
    return out


def find_header_hits(wt, syms):
    """Scan wt/include/**/*.h once and map each symbol in `syms` to matching lines."""
    hits = {s: [] for s in syms}
    if not syms:
        return hits
    rx = re.compile(r"\b(" + "|".join(re.escape(s) for s in sorted(syms)) + r")\b")
    for hp in sorted((wt / "include").rglob("*.h")):
        rel = hp.relative_to(wt).as_posix()
        text = hp.read_text(errors="replace")
        if not rx.search(text):
            continue
        for lineno, line in enumerate(text.splitlines(), 1):
            for m in rx.finditer(line):
                sym = m.group(1)
                if len(hits[sym]) < 5:
                    hits[sym].append(f"{rel}:{lineno}: {line.strip()}")
    return hits


def generate(wt, unit, job=None):
    wt = Path(wt).resolve()
    asm_path = wt / "build/GNOE78/asm" / unit.replace(".cpp", ".s")
    if not asm_path.is_file():
        return None
    asm_text = asm_path.read_text(errors="replace")
    funcs = parse_asm_functions(asm_text)
    own_fns = {name for name, _ in funcs}

    parts = [f"# Pre-packed context for `{unit}`\n"]

    # 1. strrefs
    parts.append("## Strings (`tools/strrefs.py`)\n")
    try:
        r = subprocess.run(
            [sys.executable, str(wt / "tools/strrefs.py"), str(asm_path)],
            cwd=wt, capture_output=True, text=True, timeout=30,
        )
        txt = (r.stdout or "").strip()
        parts.append(f"```\n{txt}\n```\n" if txt else "_None._\n")
    except Exception as e:
        parts.append(f"_strrefs failed: {e}_\n")

    # 2. vtdiff / vtdecl (if job metadata gives vtables + known parent)
    if job:
        classes_txt = job.get("classes", "")
        family = job.get("family", "")
        vts = re.findall(r"vtable ((?:lbl_[0-9A-Fa-f]{8}|_vt\.\S+)) at", classes_txt)
        parent_match = re.search(r"parent (\w+)", classes_txt)
        parent_name = parent_match.group(1) if parent_match else family
        pv = PARENT_VTABLES.get(parent_name) or PARENT_VTABLES.get(family)
        if vts and pv:
            parent_vt, hdrs = pv
            existing_hdrs = [h for h in hdrs if (wt / h).is_file()]
            parts.append(f"## Vtable diff / declarations (parent `{parent_name}` = `{parent_vt}`)\n")
            parts.append("_Reminder: remove `__asm__(\"fn_...\")` from any function YOUR unit defines and add it to `link.json` renames._\n")
            for vt in vts[:2]:
                try:
                    if existing_hdrs:
                        r = subprocess.run(
                            [sys.executable, str(wt / "tools/vtdecl.py"), vt, parent_vt, *existing_hdrs],
                            cwd=wt, capture_output=True, text=True, timeout=30,
                        )
                        if r.returncode == 0 and r.stdout.strip():
                            parts.append(f"### `vtdecl.py {vt} {parent_vt}`\n```cpp\n{r.stdout.strip()}\n```\n")
                            continue
                    r = subprocess.run(
                        [sys.executable, str(wt / "tools/vtdiff.py"), vt, parent_vt],
                        cwd=wt, capture_output=True, text=True, timeout=30,
                    )
                    if r.returncode == 0 and r.stdout.strip():
                        parts.append(f"### `vtdiff.py {vt} {parent_vt}`\n```\n{r.stdout.strip()}\n```\n")
                except Exception as e:
                    parts.append(f"_vtdiff/vtdecl for {vt} failed: {e}_\n")

    # 3. Existing include/ hits for referenced external symbols
    ext_syms = sorted(
        {m.group(0) for m in re.finditer(r"\b(?:fn|lbl)_[0-9A-F]{8}\b", asm_text)} - own_fns
    )
    hits = find_header_hits(wt, ext_syms)
    found_syms = [s for s in ext_syms if hits[s]]
    missing_syms = [s for s in ext_syms if not hits[s]]
    parts.append("## Existing `include/` hits for referenced symbols\n")
    if found_syms:
        lines = []
        for s in found_syms:
            for loc in hits[s]:
                lines.append(f"- `{s}` -> `{loc}`")
        parts.append("\n".join(lines) + "\n")
    else:
        parts.append("_No existing header hits._\n")
    if missing_syms:
        parts.append(f"\nNot yet in any `include/` header ({len(missing_syms)}): "
                     + ", ".join(f"`{s}`" for s in missing_syms[:60])
                     + (" ..." if len(missing_syms) > 60 else "") + "\n")

    # 4. m2c drafts for non-boilerplate functions
    m2c_bin = wt / ".venv/bin/m2c"
    if m2c_bin.exists():
        parts.append("## `m2c` drafts\n")
        for name, block in funcs:
            if name.startswith(BOILERPLATE_PREFIXES):
                continue
            try:
                with tempfile.NamedTemporaryFile("w", suffix=".s", delete=False) as tf:
                    tf.write(block)
                    tmp_s = Path(tf.name)
                try:
                    r = subprocess.run(
                        [str(m2c_bin), "-t", "ppc-gcc-c++", str(tmp_s)],
                        cwd=wt, capture_output=True, text=True, timeout=15,
                    )
                    draft = (r.stdout or "").strip()
                    if draft:
                        parts.append(f"### `{name}`\n```cpp\n{draft}\n```\n")
                    else:
                        err = (r.stderr or "").strip().splitlines()[-1:] or ["empty output"]
                        parts.append(f"### `{name}`\n_m2c failed: {err[0]}_\n")
                finally:
                    tmp_s.unlink(missing_ok=True)
            except Exception as e:
                parts.append(f"### `{name}`\n_m2c error: {e}_\n")

    out_path = wt / "build/context.md"
    out_path.write_text("\n".join(parts))
    return out_path


def main():
    wt = Path(sys.argv[1])
    unit = sys.argv[2]
    job = json.loads(Path(sys.argv[3]).read_text()) if len(sys.argv) > 3 else None
    out = generate(wt, unit, job)
    print(f"gen_context: wrote {out}" if out else "gen_context: skipped (no asm)")


if __name__ == "__main__":
    main()
