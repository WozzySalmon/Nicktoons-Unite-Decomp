#!/usr/bin/env python3
"""Single-shot ProDG 3.9.3 RTL pass inspector for one function.

Replaces manual `-da` dumps + dozens of `sed`/`grep` turns with one fast call
isolated in /dev/shm (auto-applying the unit's configure.py flags such as
`-ffast-math` and `-fno-repo`).

Usage:
  tools/rtlinspect.py SRC FUNC [--pass PASS] [--grep RE] [--reg REG] [-C N]
                      [--regs] [--slots] [--notes] [--raw] [--range LO:HI]
                      [-- EXTRA_FLAGS...]
  tools/rtlinspect.py SRC FUNC --diff PASS_A PASS_B [--grep RE] [-- EXTRA_FLAGS...]
  tools/rtlinspect.py SRC FUNC --compare OTHER.cpp [--pass PASS] [--grep RE] [-- EXTRA_FLAGS...]

Passes:
  rtl, jump, cse, addressof, gcse, loop, cse2, bp, flow, combine, regmove,
  sched, lreg, greg, flow2, jump2, sched2, mach

Examples:
  # Show register-allocation summary & spill table from greg:
  tools/rtlinspect.py src/game/AVlad.cpp Unk7F0F0EF8 --pass greg --regs

  # Show flattened gcse insns touching pseudo 142 (with 2 insns context):
  tools/rtlinspect.py src/game/AVlad.cpp Unk7F0F0EF8 --pass gcse --reg 142 -C 2

  # Show every stack-frame offset accessed in rtl or greg (spot FRAMEGAPs):
  tools/rtlinspect.py src/game/Unk7F064A8C.cpp fn_7F065CCC --pass rtl --slots

  # Diff what GCSE changed on one function (single compile with -da):
  tools/rtlinspect.py src/toshi/TMath.cpp SweptSphereVsTriangle --diff cse gcse

  # Compare two candidate files at the lreg pass in parallel:
  tools/rtlinspect.py src/game/AVlad.cpp Unk7F0F0EF8 --compare /tmp/cand.cpp --pass lreg
"""

from concurrent.futures import ThreadPoolExecutor
import difflib
import os
import re
import signal
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))
import fncmp

PASS_FLAGS = {
    "rtl": "-dr",
    "jump": "-dj",
    "cse": "-ds",
    "addressof": "-da",
    "gcse": "-dG",
    "loop": "-dL",
    "cse2": "-dt",
    "bp": "-da",
    "flow": "-df",
    "combine": "-dc",
    "regmove": "-dN",
    "sched": "-dS",
    "lreg": "-dl",
    "greg": "-dg",
    "flow2": "-dw",
    "jump2": "-dJ",
    "sched2": "-dR",
    "mach": "-dM",
}

INSN_SPLIT_RE = re.compile(
    r"\n(?=\((?:insn|call_insn|jump_insn|code_label|note|barrier)(?:/[a-z]+)? )"
)


def unit_flags(src):
    flags = ["-O2", "-g", "-fno-weak", f"-I{ROOT / 'include'}", f"-I{ROOT / 'build/GNOE78/include'}"]
    unit = fncmp.source_unit(src)
    if unit and unit in fncmp.fastmath_units():
        flags.append("-ffast-math")
    if not (unit and unit in fncmp.norepo_units()):
        flags.append("-frepo")
    return flags


def compile_rtl(src, passes, extra_flags, base_src=None):
    """Compile `src` in /dev/shm with TMP isolated; return {pass_name: dump_text}."""
    need_all = len(passes) > 1 or any(PASS_FLAGS[p] == "-da" for p in passes)
    dflag = "-da" if need_all else PASS_FLAGS[passes[0]]
    base = unit_flags(base_src or src)
    extra = list(extra_flags)
    if "-fno-repo" in extra:
        extra = [f for f in extra if f != "-fno-repo"]
        base = [f for f in base if f != "-frepo"]

    with tempfile.TemporaryDirectory(dir="/dev/shm", prefix="rtlinspect.") as tmp:
        tmp_path = Path(tmp)
        cpp = tmp_path / "ri.cpp"
        cpp.write_text(Path(src).read_text())
        env = dict(
            os.environ,
            SN_NGC_PATH=str(ROOT / "build/compilers/ProDG/3.9.3"),
            TMP=tmp,
            TEMP=tmp,
            TMPDIR=tmp,
        )
        cmd = [
            str(ROOT / "build/tools/wibo"),
            str(ROOT / "build/compilers/ProDG/3.9.3/ngccc.exe"),
            *base,
            *extra,
            dflag,
            "-c",
            "ri.cpp",
            "-o",
            "ri.o",
        ]
        p = subprocess.run(cmd, cwd=tmp, env=env, capture_output=True, text=True, timeout=600)
        out = {}
        for pname in passes:
            hits = sorted(tmp_path.glob(f"*.{pname}"), key=lambda x: x.stat().st_mtime)
            if not hits:
                err = (p.stderr or p.stdout or "").strip()
                sys.exit(f"rtlinspect: no .{pname} dump written for {src}\n{err[:600]}")
            out[pname] = hits[-1].read_text(errors="replace")
        return out


def _mangled_class(s):
    """(class name, rest) for a GCC 2.95 class at the start of `s` ('5AVlad...' or
    'Q23Foo3Bar...' for Foo::Bar), or None."""
    names = []
    m = re.match(r"Q(?:(\d)|_(\d+)_)", s)
    count = int(m.group(1) or m.group(2)) if m else 1
    i = m.end() if m else 0
    for _ in range(count):
        n = re.match(r"\d+", s[i:])
        if not n:
            return None
        size = int(n.group())
        i += n.end()
        if size == 0 or i + size > len(s):
            return None
        names.append(s[i:i + size])
        i += size
    return "::".join(names), s[i:]


def readable_name(mangled):
    """'Class::method(' as in a ';; Function' line, for a GCC 2.95 mangled method,
    constructor or destructor name ('Unk7F0F0EF8__5AVlad' -> 'AVlad::Unk7F0F0EF8('),
    or None."""
    m = re.fullmatch(r"_\._(\w+)", mangled)  # destructor
    if m:
        cls = _mangled_class(m.group(1))
        return cls and f"{cls[0]}::~{cls[0].rpartition('::')[2]}("
    m = re.fullmatch(r"(\w*?)__C?((?:Q|\d)\w*)", mangled)  # method, or a constructor when the name is empty
    if not m:
        return None
    cls = _mangled_class(m.group(2))
    if not cls:
        return None
    method = m.group(1) or cls[0].rpartition("::")[2]
    return f"{cls[0]}::{method}("


def extract_function(dump_text, func_query, src=None):
    """Return the ';; Function ...' section matching `func_query` (mangled name,
    substring or regex of the ';; Function' line, or fn_HEX alias)."""
    parts = re.split(r"(?=^;; Function )", dump_text, flags=re.M)
    fn_parts = [p for p in parts if p.startswith(";; Function ")]
    queries = [func_query]
    readable = readable_name(func_query)
    if readable:
        queries.append(readable)
    # Also try UnkHEX when given fn_HEX, and check __asm__("...") in src
    m_fn = re.fullmatch(r"fn_([0-9A-Fa-f]{8})", func_query)
    if m_fn:
        queries.append(f"Unk{m_fn.group(1).upper()}")
    if src and Path(src).is_file():
        src_text = Path(src).read_text(errors="replace")
        m_asm = re.search(rf"([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{{}}]*\)\s*(?:const\s*)?__asm__\s*\(\s*\"{re.escape(func_query)}\"\s*\)", src_text)
        if m_asm and m_asm.group(1) not in queries:
            queries.append(m_asm.group(1))

    hits = []
    for q in queries:
        hits = [p for p in fn_parts if q in p.split("\n", 1)[0]]
        if hits:
            break
    if hits and q == readable and len(hits) > 1:
        # Overloads share Class::method: don't guess which one the mangled name means.
        names = [h.split("\n", 1)[0] for h in hits]
        sys.exit(f"rtlinspect: {func_query!r} matches {len(hits)} overloads; pass a longer part of one line:\n  "
                 + "\n  ".join(names))
    if not hits:
        try:
            rx = re.compile(func_query)
            hits = [p for p in fn_parts if rx.search(p.split("\n", 1)[0])]
        except re.error:
            pass  # not a regex either (e.g. 'Foo(int'): report no match below
    if not hits:
        avail = [p.split("\n", 1)[0] for p in fn_parts[-20:]]
        sys.exit(f"rtlinspect: no function matching {func_query!r}.\nLast functions in unit:\n  " + "\n  ".join(avail))
    if len(hits) > 1:
        names = [h.split("\n", 1)[0] for h in hits]
        print(f"rtlinspect: {len(hits)} matches for {func_query!r}, using first: {names[0]}", file=sys.stderr)
    return hits[0]


def split_header_and_insns(fn_text):
    """Split a function dump into (header_text, [flattened_insn_lines])."""
    m = re.search(r"\n(?=\((?:insn|call_insn|jump_insn|code_label|note|barrier)(?:/[a-z]+)? )", fn_text)
    if not m:
        return fn_text, []
    header = fn_text[: m.start()]
    body = fn_text[m.start() + 1 :]
    raw_items = INSN_SPLIT_RE.split(body)
    flat = [re.sub(r"\s+", " ", item.strip()) for item in raw_items if item.strip()]
    return header, flat


def print_slots(fn_text, pass_name="greg"):
    """Extract stack-slot offsets from r1, frame pointer (r31 pre-greg), or virtual-stack-vars (reg 78)."""
    _, flat = split_header_and_insns(fn_text)
    by_off = {}
    # Before greg, frame pointer is (reg:SI 31 r31) and in .rtl virtual-stack-vars is (reg:SI 78).
    # In greg/sched2, r31 is a normal callee-saved GPR and stack accesses use (reg:SI 1 r1).
    pre_reload = pass_name not in ("greg", "flow2", "jump2", "sched2", "mach")
    base_pat = r"1 r1|31 r31|78|67" if pre_reload else r"1 r1"
    plus_re = re.compile(rf"\(plus:SI \(reg(?:/[a-z]+)?:SI ({base_pat})\) \(const_int (-?\d+)(?: \[[^\]]+\])?\)\)")
    bare_re = re.compile(rf"\(mem(?:/[a-z]+)?:[A-Z0-9]+ \(reg(?:/[a-z]+)?:SI ({base_pat})\)")
    for line in flat:
        if line.startswith("(note"):
            continue
        m_uid = re.match(r"^\((\w+(?:/[a-z]+)?) (\d+)", line)
        uid = m_uid.group(2) if m_uid else "?"
        for base, off in plus_re.findall(line):
            bname = base.split()[-1]
            key = (bname, int(off))
            by_off.setdefault(key, []).append((uid, line))
        for base in bare_re.findall(line):
            bname = base.split()[-1]
            key = (bname, 0)
            by_off.setdefault(key, []).append((uid, line))

    if not by_off:
        print("No stack-slot references found in this pass.")
        return
    print(f"{'base':<6} {'offset':>8} {'hex':>8} {'uses':>5}  first_insn")
    prev_base = None
    prev_off = None
    for (base, off), uses in sorted(by_off.items()):
        gap = ""
        if prev_base == base and prev_off is not None and off - prev_off > 4:
            gap = f"  [+{off - prev_off} B from {prev_off}]"
        uid, sample = uses[0]
        print(f"{base:<6} {off:8d} {off:#8x} {len(uses):5d}  insn {uid}: {sample[:100]}{gap}")
        prev_base, prev_off = base, off


def filter_insns(flat, keep_notes, grep_re, reg_filter, context, line_range):
    items = flat if keep_notes else [l for l in flat if not l.startswith("(note")]
    if line_range:
        lo, hi = line_range
        items = items[lo:hi]
    if not grep_re and not reg_filter:
        return [(i, l) for i, l in enumerate(items)]

    rx = re.compile(grep_re) if grep_re else None
    reg_rx = None
    if reg_filter:
        rf = reg_filter.strip()
        if re.fullmatch(r"\d+", rf):
            reg_rx = re.compile(rf"\(reg(?:/[a-z]+)?:[A-Z0-9]+ {rf}\b")
        elif re.fullmatch(r"[rf]\d+", rf):
            reg_rx = re.compile(rf"\(reg(?:/[a-z]+)?:[A-Z0-9]+ \d+ {rf}\b")
        else:
            reg_rx = re.compile(re.escape(rf))

    matched_idx = set()
    for i, line in enumerate(items):
        ok = True
        if rx and not rx.search(line):
            ok = False
        if reg_rx and not reg_rx.search(line):
            ok = False
        if ok:
            for k in range(max(0, i - context), min(len(items), i + context + 1)):
                matched_idx.add(k)
    return [(i, items[i]) for i in sorted(matched_idx)]


def parse_args(argv):
    extra = []
    if "--" in argv:
        idx = argv.index("--")
        extra = argv[idx + 1 :]
        argv = argv[:idx]

    opts = {
        "pass": "greg",
        "grep": None,
        "reg": None,
        "context": 0,
        "regs": False,
        "slots": False,
        "notes": False,
        "raw": False,
        "range": None,
        "diff": None,
        "compare": None,
    }
    pos = []
    i = 0
    while i < len(argv):
        a = argv[i]
        if a in ("--pass", "-p"):
            opts["pass"] = argv[i + 1]
            i += 2
        elif a in ("--grep", "--find", "-g"):
            opts["grep"] = argv[i + 1]
            i += 2
        elif a == "--reg":
            opts["reg"] = argv[i + 1]
            i += 2
        elif a in ("-C", "--context"):
            opts["context"] = int(argv[i + 1])
            i += 2
        elif a == "--regs":
            opts["regs"] = True
            i += 1
        elif a == "--slots":
            opts["slots"] = True
            i += 1
        elif a == "--notes":
            opts["notes"] = True
            i += 1
        elif a == "--raw":
            opts["raw"] = True
            i += 1
        elif a == "--range":
            m = re.fullmatch(r"(\d*):(\d*)", argv[i + 1])
            if not m:
                sys.exit("--range expects LO:HI (e.g. 0:120)")
            lo = int(m.group(1)) if m.group(1) else 0
            hi = int(m.group(2)) if m.group(2) else None
            opts["range"] = (lo, hi)
            i += 2
        elif a == "--diff":
            opts["diff"] = (argv[i + 1], argv[i + 2])
            i += 3
        elif a == "--compare":
            opts["compare"] = argv[i + 1]
            i += 2
        elif a in ("-h", "--help"):
            print(__doc__)
            sys.exit(0)
        else:
            pos.append(a)
            i += 1

    if len(pos) != 2:
        sys.exit("Usage: tools/rtlinspect.py SRC FUNC [--pass PASS] [--grep RE] [--reg N] [--regs] [--slots] [--diff A B] [--compare OTHER.cpp] [-- FLAGS]")
    return pos[0], pos[1], opts, extra


def main():
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)
    src, func, opts, extra = parse_args(sys.argv[1:])

    if opts["diff"]:
        pa, pb = opts["diff"]
        for p in (pa, pb):
            if p not in PASS_FLAGS:
                sys.exit(f"Unknown pass {p!r}; choose from: {', '.join(PASS_FLAGS)}")
        dumps = compile_rtl(src, [pa, pb], extra)
        fa = extract_function(dumps[pa], func, src=src)
        fb = extract_function(dumps[pb], func, src=src)
        _, insns_a = split_header_and_insns(fa)
        _, insns_b = split_header_and_insns(fb)
        if not opts["notes"]:
            insns_a = [l for l in insns_a if not l.startswith("(note")]
            insns_b = [l for l in insns_b if not l.startswith("(note")]
        if opts["grep"]:
            rx = re.compile(opts["grep"])
            insns_a = [l for l in insns_a if rx.search(l)]
            insns_b = [l for l in insns_b if rx.search(l)]
        print(f"=== {fa.splitlines()[0]}: {pa} ({len(insns_a)}) -> {pb} ({len(insns_b)}) ===")
        diff = list(difflib.unified_diff(insns_a, insns_b, fromfile=pa, tofile=pb, n=2, lineterm=""))
        print("\n".join(diff) if diff else "(no differences)")
        return

    pname = opts["pass"]
    if pname not in PASS_FLAGS:
        sys.exit(f"Unknown pass {pname!r}; choose from: {', '.join(PASS_FLAGS)}")

    if opts["compare"]:
        other = opts["compare"]
        with ThreadPoolExecutor(max_workers=2) as ex:
            f1 = ex.submit(compile_rtl, src, [pname], extra, src)
            f2 = ex.submit(compile_rtl, other, [pname], extra, src)
            d1, d2 = f1.result()[pname], f2.result()[pname]
        fa = extract_function(d1, func, src=src)
        fb = extract_function(d2, func, src=other)
        ha, insns_a = split_header_and_insns(fa)
        hb, insns_b = split_header_and_insns(fb)
        if opts["regs"]:
            diff = list(difflib.unified_diff(ha.splitlines(), hb.splitlines(), fromfile=src, tofile=other, n=2, lineterm=""))
            print("\n".join(diff) if diff else "(register headers identical)")
            return
        if not opts["notes"]:
            insns_a = [l for l in insns_a if not l.startswith("(note")]
            insns_b = [l for l in insns_b if not l.startswith("(note")]
        if opts["grep"]:
            rx = re.compile(opts["grep"])
            insns_a = [l for l in insns_a if rx.search(l)]
            insns_b = [l for l in insns_b if rx.search(l)]
        print(f"=== {fa.splitlines()[0]} ({pname}): {src} vs {other} ===")
        diff = list(difflib.unified_diff(insns_a, insns_b, fromfile=src, tofile=other, n=2, lineterm=""))
        print("\n".join(diff) if diff else "(no differences)")
        return

    dump = compile_rtl(src, [pname], extra)[pname]
    fn_text = extract_function(dump, func, src=src)
    if opts["raw"]:
        print(fn_text)
        return
    header, flat = split_header_and_insns(fn_text)
    if opts["regs"]:
        print(header.strip())
        return
    if opts["slots"]:
        print(header.splitlines()[0])
        print_slots(fn_text, pass_name=pname)
        return

    print(f"{header.splitlines()[0]}  [{pname}: {len(flat)} items]")
    rows = filter_insns(flat, opts["notes"], opts["grep"], opts["reg"], opts["context"], opts["range"])
    prev_i = None
    for i, line in rows:
        if prev_i is not None and i > prev_i + 1:
            print("  ...")
        print(f"{i:4d}: {line}")
        prev_i = i


if __name__ == "__main__":
    main()
