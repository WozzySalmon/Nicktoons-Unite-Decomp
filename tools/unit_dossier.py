#!/usr/bin/env python3
"""Print a compact one-shot dossier for a Nicktoons Unite! decomp unit.

Replaces dozens of serial grep/sed/find calls at the start of decompiling a unit:
  - splits.txt ranges, configure.py status, class_stubs.txt membership, src/include files
  - per-function address/size/match% table from build/GNOE78/report.json
  - strings referenced by each function (from orig/GNOE78/sys/main.dol)
  - Toshi class registration summary (when present)
  - external callees & data labels with any existing declarations in include/
  - matching files in OpenBarnyard / OpenJPOG / OpenToshi
  - per-unit notes from docs/units/<UNIT>.md (fallback: docs/archive/unit_notes.md)

Usage:
  python3 tools/unit_dossier.py UNIT [--no-notes] [--no-refs] [--max-callees N]
Examples:
  python3 tools/unit_dossier.py game/APlayerEntity.cpp
  python3 tools/unit_dossier.py Unk7F135708
"""
import argparse
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REF_REPOS = [
    ("OpenBarnyard", Path("/root/tools/OpenBarnyard")),
    ("OpenJPOG", Path("/root/tools/OpenJPOG")),
    ("OpenToshi", Path("/root/tools/OpenToshi")),
]


def resolve_unit(arg: str) -> str:
    """Normalize UNIT argument (e.g. 'Unk7F135708' or 'src/game/Foo.cpp') to 'game/Foo.cpp'."""
    u = arg.strip().removeprefix("src/").removeprefix("build/GNOE78/asm/")
    if u.endswith(".s"):
        u = u[:-2] + ".cpp"
    if "/" not in u:
        for prefix in ("game/", "toshi/", "lib/"):
            cand = prefix + (u if u.endswith((".cpp", ".c")) else u + ".cpp")
            if (ROOT / "build/GNOE78/asm" / (cand.rsplit(".", 1)[0] + ".s")).exists() or (ROOT / "src" / cand).exists():
                return cand
        u = "game/" + (u if u.endswith((".cpp", ".c")) else u + ".cpp")
    elif not u.endswith((".cpp", ".c")):
        u += ".cpp"
    return u


def parse_splits(unit: str) -> list[str]:
    splits_path = ROOT / "config/GNOE78/splits.txt"
    if not splits_path.exists():
        return []
    lines = []
    inside = False
    target = unit + ":"
    for line in splits_path.read_text(encoding="utf-8", errors="ignore").splitlines():
        if line and not line[0].isspace():
            if line.strip() == target:
                inside = True
            elif inside:
                break
        elif inside and line.strip():
            lines.append(line.strip())
    return lines


def check_configure(unit: str) -> str:
    cfg = ROOT / "configure.py"
    if not cfg.exists():
        return "unknown"
    pat = re.compile(r'Object\((\w+),\s*"' + re.escape(unit) + r'"')
    m = pat.search(cfg.read_text(encoding="utf-8", errors="ignore"))
    return m.group(1) if m else "not in configure.py"


def in_class_stubs(unit: str) -> bool:
    p = ROOT / "config/GNOE78/class_stubs.txt"
    if not p.exists():
        return False
    return any(line.strip() == unit for line in p.read_text(encoding="utf-8", errors="ignore").splitlines())


def load_symbols():
    by_name = {}
    sym_path = ROOT / "config/GNOE78/symbols.txt"
    if sym_path.exists():
        with open(sym_path, encoding="utf-8", errors="ignore") as f:
            for line in f:
                eq = line.find(" = ")
                if eq <= 0:
                    continue
                semi = line.find(";", eq + 3)
                if semi < 0:
                    continue
                rhs = line[eq + 3 : semi]
                colon = rhs.find(":0x")
                if colon > 0:
                    by_name[line[:eq]] = (rhs[:colon], int(rhs[colon + 3 :], 16))
    return by_name


def load_dol_reader():
    dol_path = ROOT / "orig/GNOE78/sys/main.dol"
    if not dol_path.exists():
        return lambda addr: None
    dol = dol_path.read_bytes()
    offs = struct.unpack(">18I", dol[0:72])
    addrs = struct.unpack(">18I", dol[72:144])
    sizes = struct.unpack(">18I", dol[144:216])

    def string_at(addr: int):
        for o, a, s in zip(offs, addrs, sizes):
            if s and a <= addr < a + s:
                b = dol[o + addr - a : o + addr - a + 256]
                end = b.find(b"\0")
                if end < 2:
                    return None
                chunk = b[:end]
                if all(32 <= c < 127 or c in (9, 10) for c in chunk):
                    return chunk.decode("latin-1")
                return None
        return None

    return string_at


def parse_asm(asm_path: Path, string_at):
    """Return (own_fns, fn_strings, ext_calls, data_refs)."""
    own_fns = []
    own_set = set()
    fn_strings = []
    ext_calls = {}  # name -> count
    data_refs = {}  # name -> count

    if not asm_path.exists():
        return own_fns, fn_strings, ext_calls, data_refs

    lines = asm_path.read_text(encoding="utf-8", errors="ignore").splitlines()
    for line in lines:
        if line.startswith(".fn "):
            nm = line.split()[1].rstrip(",")
            own_fns.append(nm)
            own_set.add(nm)

    cur_fn = None
    seen_str = set()
    for line in lines:
        if line.startswith(".fn "):
            cur_fn = line.split()[1].rstrip(",")
            continue
        # String refs
        for lbl, off in re.findall(r"lbl_(8[0-9A-F]{7})(\+0x[0-9A-Fa-f]+)?@(?:l|sda21)\b", line):
            addr = int(lbl, 16) + (int(off[1:], 16) if off else 0)
            s = string_at(addr)
            if s and (cur_fn, s) not in seen_str:
                seen_str.add((cur_fn, s))
                fn_strings.append((cur_fn, s))
        # Branch/call targets
        m_bl = re.search(r"\b(?:bl|b)\s+([A-Za-z_][A-Za-z0-9_.$]*)\b", line)
        if m_bl:
            tgt = m_bl.group(1)
            if not tgt.startswith(".L_") and tgt not in own_set:
                ext_calls[tgt] = ext_calls.get(tgt, 0) + 1
        # Data refs
        for sym in re.findall(r"\b((?:lbl_|_vt\.|_t10TSingleton)[A-Za-z0-9_.$]*)@(?:ha|l|sda21)\b", line):
            data_refs[sym] = data_refs.get(sym, 0) + 1

    return own_fns, fn_strings, ext_calls, data_refs


def load_report_unit(unit: str):
    rep_path = ROOT / "build/GNOE78/report.json"
    if not rep_path.exists():
        return None
    target_no_ext = unit.rsplit(".", 1)[0]
    rep = json.loads(rep_path.read_text(encoding="utf-8"))
    for u in rep.get("units", []):
        name = u.get("name", "")
        short = name.split("/", 1)[1] if name.startswith("main_vm/") else name
        if short == target_no_ext:
            return u
    return None


def index_header_mentions(symbols_of_interest: set[str]) -> dict[str, list[str]]:
    """Find which include/ headers mention each symbol/label."""
    hits = {s: [] for s in symbols_of_interest}
    if not symbols_of_interest:
        return hits
    inc_dir = ROOT / "include"
    if not inc_dir.exists():
        return hits
    import shutil
    rg = shutil.which("rg")
    if rg:
        r = subprocess.run(
            [rg, "-o", "-w", "-F", "--no-heading", "--no-line-number", "--with-filename",
             "--glob", "*.h", "-f", "-", "include"],
            input="\n".join(sorted(symbols_of_interest)) + "\n",
            cwd=ROOT, capture_output=True, text=True,
        )
        if r.returncode in (0, 1):
            for line in r.stdout.splitlines():
                path, _, sym = line.partition(":")
                lst = hits.get(sym)
                if lst is not None and len(lst) < 3 and path not in lst:
                    lst.append(path)
            return hits
    # Fallback: single combined regex pass in Python
    pat = re.compile(r"\b(" + "|".join(re.escape(s) for s in sorted(symbols_of_interest, key=len, reverse=True)) + r")\b")
    for hp in sorted(inc_dir.rglob("*.h")):
        rel = str(hp.relative_to(ROOT))
        txt = hp.read_text(encoding="utf-8", errors="ignore")
        found = set(pat.findall(txt))
        for sym in found:
            if len(hits[sym]) < 3:
                hits[sym].append(rel)
    return hits


def find_ref_files(stem: str) -> list[str]:
    out = []
    if re.match(r"^Unk[0-9A-Fa-f]{6,8}$", stem):
        return out
    low = stem.lower()
    for label, base in REF_REPOS:
        if not base.exists():
            continue
        for root_dir, _dirs, files in os.walk(base):
            if "/.git" in root_dir:
                continue
            for fn in files:
                if low in fn.lower() and fn.endswith((".h", ".hpp", ".c", ".cpp")):
                    out.append(f"{label}: {Path(root_dir, fn).relative_to(base)}")
                    if len(out) >= 12:
                        return out
    return out


def read_unit_notes(unit: str, terms: list[str], max_lines: int = 35, archive_limit: int = 8) -> tuple[str | None, list[str]]:
    """Prefer the dedicated split file docs/units/<unit>.md; fall back to archive grep."""
    rel_no_ext = unit.rsplit(".", 1)[0]
    split_note = ROOT / "docs/units" / f"{rel_no_ext}.md"
    if split_note.exists():
        raw_lines = split_note.read_text(encoding="utf-8", errors="ignore").splitlines()
        # Filter out HTML archive-line comments and blank-line runs for compact output
        body = [l for l in raw_lines[3:] if not l.startswith("<!-- archive:")]
        preview = []
        for l in body:
            if not l.strip() and (not preview or not preview[-1].strip()):
                continue
            preview.append(l[:200] + ("..." if len(l) > 200 else ""))
            if len(preview) >= max_lines:
                break
        hdr = f"docs/units/{rel_no_ext}.md ({len(raw_lines)} lines, {split_note.stat().st_size} bytes)"
        if len(body) > max_lines:
            preview.append(f"... ({len(body) - max_lines} more lines; read docs/units/{rel_no_ext}.md directly)")
        return hdr, preview

    archive = ROOT / "docs/archive/unit_notes.md"
    if not archive.exists():
        archive = ROOT / "docs/unit_notes.md"
    if not archive.exists():
        return None, []
    pat = re.compile("|".join(re.escape(t) for t in terms if t))
    hits = []
    for i, line in enumerate(archive.read_text(encoding="utf-8", errors="ignore").splitlines(), 1):
        if pat.search(line):
            hits.append(f"L{i}: {line.strip()[:140]}")
            if len(hits) >= archive_limit:
                break
    if not hits:
        return None, []
    rel_arch = archive.relative_to(ROOT)
    return f"{rel_arch} archive hits (showing up to {archive_limit})", hits


def main():
    p = argparse.ArgumentParser(description="Compact one-shot dossier for a decomp unit.")
    p.add_argument("unit", help="Unit path or basename (e.g. game/APlayerEntity.cpp or Unk7F135708)")
    p.add_argument("--no-notes", action="store_true", help="Skip docs/units/ notes lookup")
    p.add_argument("--no-refs", action="store_true", help="Skip OpenBarnyard/OpenJPOG/OpenToshi search")
    p.add_argument("--max-callees", type=int, default=35, help="Max external callees to list (default 35)")
    args = p.parse_args()

    unit = resolve_unit(args.unit)
    stem = Path(unit).stem
    asm_path = ROOT / "build/GNOE78/asm" / (unit.rsplit(".", 1)[0] + ".s")
    src_path = ROOT / "src" / unit
    hdr_cand = ROOT / "include" / (unit.rsplit(".", 1)[0] + ".h")

    print(f"=== UNIT DOSSIER: {unit} ===")
    print(f"configure.py : {check_configure(unit)}")
    print(f"class_stub   : {'YES (in config/GNOE78/class_stubs.txt)' if in_class_stubs(unit) else 'no'}")
    if src_path.exists():
        print(f"src file     : src/{unit} ({sum(1 for _ in open(src_path, errors='ignore'))} lines)")
    else:
        print(f"src file     : (none yet)")
    if hdr_cand.exists():
        print(f"header file  : include/{unit.rsplit('.', 1)[0]}.h ({sum(1 for _ in open(hdr_cand, errors='ignore'))} lines)")
    print(f"asm file     : {asm_path.relative_to(ROOT) if asm_path.exists() else '(missing)'}")

    splits = parse_splits(unit)
    base_vaddr = 0
    if splits:
        print("\n--- splits.txt ---")
        for s in splits:
            print(f"  {s}")
            if not base_vaddr:
                m_va = re.match(r"\.(?:vmtext|text|init)\s+start:0x([0-9A-Fa-f]+)", s)
                if m_va:
                    base_vaddr = int(m_va.group(1), 16)

    # Report functions
    rep_u = load_report_unit(unit)
    if rep_u:
        m = rep_u.get("measures") or {}
        print(
            f"\n--- report.json ({m.get('matched_functions', 0)}/{m.get('total_functions', 0)} fns, "
            f"{m.get('matched_code_percent', 0):.1f}% code) ---"
        )
        for fn in rep_u.get("functions") or []:
            meta = fn.get("metadata") or {}
            pct = float(fn.get("fuzzy_match_percent") or 0.0)
            tag = "MATCH" if pct >= 100.0 else (f"{pct:5.1f}%" if pct > 0 else "   0%")
            off = int(fn.get("address") or 0)
            addr = (base_vaddr + off) if (base_vaddr and off < 0x10000000) else off
            size = int(fn.get("size") or 0)
            nm = fn.get("name", "")
            dm = meta.get("demangled_name") or ""
            extra = f"  [{dm}]" if dm and dm != nm else ""
            print(f"  {tag:6s}  0x{addr:08X}  {size:5d} B  {nm}{extra}")

    # Parse ASM
    syms = load_symbols()
    string_at = load_dol_reader()
    own_fns, fn_strings, ext_calls, data_refs = parse_asm(asm_path, string_at)

    if fn_strings:
        print(f"\n--- String refs ({len(fn_strings)}) ---")
        for fn, s in fn_strings[:40]:
            print(f"  {fn}: {s!r}")
        if len(fn_strings) > 40:
            print(f"  ... (+{len(fn_strings) - 40} more)")

    # TClass summary via class_units.py (in-process, cached TClass map in /dev/shm)
    if "fn_7F293FD8" in ext_calls or any("TClass" in k for k in ext_calls):
        if str(ROOT / "tools") not in sys.path:
            sys.path.insert(0, str(ROOT / "tools"))
        import class_units
        class_units.build_class_map()
        if class_units.asm_path(unit).exists():
            res = class_units.describe(unit)
            if res is not None and res[1].strip():
                print("\n--- TClass registration (class_units.py) ---")
                for line in res[1].strip().splitlines()[:35]:
                    print(f"  {line}")

    # Callees & data refs annotated with include/ hits (prioritize non-.rodata globals & vtables)
    top_calls = sorted(ext_calls.items(), key=lambda kv: (-kv[1], kv[0]))[: args.max_callees]
    def data_sort_key(kv):
        nm, cnt = kv
        sec = (syms.get(nm) or ("", 0))[0]
        is_vt = nm.startswith("_vt.") or nm.startswith("_t10TSingleton")
        prio = 0 if (is_vt or sec not in (".rodata", "")) else 1
        return (prio, -cnt, nm)
    top_data = sorted(data_refs.items(), key=data_sort_key)[:25]
    to_lookup = {k for k, _ in top_calls} | {k for k, _ in top_data}
    hdr_hits = index_header_mentions(to_lookup)

    if top_calls:
        print(f"\n--- External callees ({len(ext_calls)} unique; showing top {len(top_calls)}) ---")
        for nm, cnt in top_calls:
            sec_addr = syms.get(nm)
            addr_s = f"0x{sec_addr[1]:08X}" if sec_addr else "          "
            hh = ", ".join(hdr_hits.get(nm) or [])
            h_s = f"  <- {hh}" if hh else ""
            print(f"  {cnt:3d}x  {addr_s}  {nm}{h_s}")

    if top_data:
        print(f"\n--- Data / vtable refs ({len(data_refs)} unique; showing top {len(top_data)}) ---")
        for nm, cnt in top_data:
            sec_addr = syms.get(nm)
            addr_s = f"{sec_addr[0]}:0x{sec_addr[1]:08X}" if sec_addr else ""
            hh = ", ".join(hdr_hits.get(nm) or [])
            h_s = f"  <- {hh}" if hh else ""
            print(f"  {cnt:3d}x  {addr_s:18s}  {nm}{h_s}")

    if not args.no_refs:
        refs = find_ref_files(stem)
        if refs:
            print(f"\n--- Reference Toshi repos ({len(refs)} matches for '{stem}') ---")
            for r in refs:
                print(f"  {r}")

    if not args.no_notes:
        terms = [unit, stem]
        nhdr, nlines = read_unit_notes(unit, terms)
        if nhdr and nlines:
            print(f"\n--- {nhdr} ---")
            for l in nlines:
                print(f"  {l}")


if __name__ == "__main__":
    main()
