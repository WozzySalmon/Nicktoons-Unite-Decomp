#!/usr/bin/env python3
"""Split one unit's source into several units by original address.

Usage: tools/splitunit.py UNIT SPEC.json [--write]     (UNIT like game/AFoo)

SPEC.json:
  {"keep": "game/AFoo",          // piece that keeps .ctors/.dtors and the
                                 // unit's other data ranges
   "pieces": [{"name": "game/AFoo", "vm": "0x7F...",   // first code address
               "ro": ["0x8004....", "0x8004...."],    // its .rodata, or null
               "desc": "// one-line comment for the file's top"}, ...],
   "override": {"LINE": "game/X"},    // put the chunk starting at LINE in X
   "extra": {"LINE": ["game/Y"]}}     // also copy that chunk into Y

Pieces go in address order; piece i owns the code from its "vm" to the next
piece's "vm" (the last one to the unit's end). The source is cut into
top-level chunks (a definition with the comments above it). Each chunk that
defines a function goes to the piece holding that function's original
address; other chunks (declarations, statics) go with the next assigned chunk
unless "override" says otherwise. Inside a piece, definitions come in address
order. Every piece gets all of the unit's #include lines.

Without --write it prints the assignment only, so you can check it and add
overrides. With --write it writes the piece files and updates configure.py
(the pieces replace the unit, as NonMatching), splits.txt (one entry per
piece) and symbols.txt (a .rodata label crossing a piece's "ro" bounds is cut
in two). Then build, run `tools/fncmp.py src/PIECE.cpp --all -q` per piece
and `tools/trylink.py` on the fully matched ones. Usual fixes per piece are
in docs/prodg_notes.md (include set, TSTRIPPED stand-ins, _GLOBAL_ names).
"""
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from nulib import CONFIG, ROOT  # noqa: E402


# --- cutting the source into chunks --------------------------------------------

def strip_code(line):
    """The line without strings, character literals, one-line /* */ comments and // comments."""
    line = re.sub(r'"(\\.|[^"\\])*"', '""', line)
    line = re.sub(r"'(\\.|[^'\\])*'", "''", line)
    line = re.sub(r"/\*.*?\*/", " ", line)
    # a // comment, unless it is inside an open /* (chunks() handles that)
    i, j = line.find("//"), line.find("/*")
    return line[:i] if i >= 0 and (j < 0 or i < j) else line


def chunks(src, start):
    """Top-level chunks of `src` lines from index `start`: [{s, e (1-based), head}].
    Comments and blank lines before an item go with it."""
    out, depth, cs, code, incomment = [], 0, start, None, False
    for i in range(start, len(src)):
        s = strip_code(src[i])
        if incomment:
            if "*/" not in s:
                continue
            incomment = False
            s = s.split("*/", 1)[1]
        if "/*" in s:
            incomment = True
            s = s.split("/*")[0]
        if depth == 0 and code is None:
            if not s.strip():
                continue
            code = i
        depth += s.count("{") - s.count("}")
        if depth == 0 and code is not None:
            t = s.rstrip()
            if t.endswith("}") or t.endswith(";") or (t.endswith(")") and src[code].startswith("T")
                                                      and "DEFINE" in src[code]):
                if src[code].strip() == "template <>" and i == code:
                    continue  # template<> alone on its line: wait for the declaration
                out.append({"s": cs + 1, "e": i + 1, "head": src[code].strip()})
                cs, code = i + 1, None
    rest = [l for l in src[cs:] if l.strip()]
    if rest:
        out.append({"s": cs + 1, "e": len(src), "head": "REST:" + rest[0]})
    return out


# --- original addresses of the definitions ---------------------------------------

OPERATORS = {"eq": "==", "ne": "!=", "as": "=", "pl": "+", "mi": "-", "ml": "*", "dv": "/", "md": "%",
             "vc": "[]", "apl": "+=", "ami": "-=", "aml": "*=", "adv": "/=", "lt": "<", "gt": ">",
             "le": "<=", "ge": ">=", "nt": "!", "rf": "->", "ad": "&", "or": "|", "er": "^", "pp": "++",
             "mm": "--", "cl": "()", "aa": "&&", "oo": "||", "ls": "<<", "rs": ">>", "nw": " new",
             "dl": " delete", "vn": " new[]", "vd": " delete[]"}


def class_key(mangled):
    """'Class::Method' (or 'Class::Class', 'Class::~Class', 'Class::operator==', 'func')
    from a ProDG (GCC 2.95) mangled name."""
    m = re.match(r"__([a-z]{2,3})__C?(\d+)(\w+)", mangled)
    if m and m.group(1) in OPERATORS:
        c = m.group(3)[:int(m.group(2))]
        return f"{c}::operator{OPERATORS[m.group(1)]}"
    m = re.match(r"__([a-z]{2,3})__F", mangled)  # a free operator: operator+(const TVector &, ...)
    if m and m.group(1) in OPERATORS:
        return f"operator{OPERATORS[m.group(1)]}"
    if mangled.startswith("_._"):
        m = re.match(r"_\._(\d+)(\w+)", mangled)
        if not m:
            return mangled
        c = m.group(2)[:int(m.group(1))]
        return f"{c}::~{c}"
    m = re.match(r"__(\d+)(\w+)", mangled)
    if m:
        c = m.group(2)[:int(m.group(1))]
        return f"{c}::{c}"
    m = re.match(r"(\w+?)__C?(\d+)([A-Za-z]\w*)", mangled)
    if m:
        c = m.group(3)[:int(m.group(2))]
        return f"{c}::{m.group(1)}"
    m = re.match(r"(\w+?)__F", mangled)
    return m.group(1) if m else mangled


def original_functions(unit):
    """[(address, mangled name)] from build/GNOE78/asm/UNIT.s."""
    fns = []
    for line in open(ROOT / "build/GNOE78/asm" / f"{unit}.s"):
        m = re.match(r"/\* ([0-9A-F]{8}) ", line)
        if m and fns and fns[-1][0] is None:
            fns[-1][0] = int(m.group(1), 16)
        m = re.match(r"\.fn (\S+),", line)
        if m:
            fns.append([None, m.group(1)])
    return [(a, n) for a, n in fns if a is not None]


# --- config files ------------------------------------------------------------------

def plan_config(unit, spec):
    """New configure.py and splits.txt texts for the split, or exit with the reason
    (checked before any file is written)."""
    pieces = spec["pieces"]
    cfg = (ROOT / "configure.py").read_text()
    m = re.search(r'^( +)Object\(NonMatching, "' + re.escape(unit) + r'\.cpp"((?:, [^)]*)?)\),\n', cfg, re.M)
    if not m:
        sys.exit(f"{unit} is not Object(NonMatching, ...) in configure.py")
    indent, opts = m.group(1), m.group(2)  # keep options like cflags=cflags_game_norepo
    new_cfg = cfg[:m.start()] + "".join(f'{indent}Object(NonMatching, "{p["name"]}.cpp"{opts}),\n'
                                        for p in pieces) + cfg[m.end():]

    sp = (CONFIG / "splits.txt").read_text()
    m = re.search(r"^" + re.escape(unit) + r"\.cpp:\n((?:\t.*\n)+)", sp, re.M)
    if not m:
        sys.exit(f"{unit} not in splits.txt")
    block = m.group(1)
    code = re.search(r"\t(\.vmtext|\.text)\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)\n", block)
    if not code:
        sys.exit(f"{unit} has no .vmtext/.text range in splits.txt")
    sec, vend = code.group(1), code.group(3)
    any_ro = any(p.get("ro") for p in pieces)
    # the pieces' own .rodata ranges replace the unit's (no overlapping ranges)
    others = [l for l in block.split("\n") if l and sec not in l and (".rodata" not in l or not any_ro)]
    out = []
    for k, p in enumerate(pieces):
        e = pieces[k + 1]["vm"] if k + 1 < len(pieces) else vend
        t = f"{p['name']}.cpp:\n\t{sec:<11} start:{p['vm']} end:{e}\n"
        if p["name"] == spec["keep"]:
            t += "".join(l + "\n" for l in others if ".ctors" in l or ".dtors" in l)
        if p.get("ro"):
            t += f"\t.rodata     start:{p['ro'][0]} end:{p['ro'][1]}\n"
        if p["name"] == spec["keep"]:
            t += "".join(l + "\n" for l in others if ".ctors" not in l and ".dtors" not in l)
        out.append(t)
    return new_cfg, sp[:m.start()] + "\n".join(out) + sp[m.end():]


def update_config(unit, spec, plan):
    pieces = spec["pieces"]
    (ROOT / "configure.py").write_text(plan[0])
    (CONFIG / "splits.txt").write_text(plan[1])

    bounds = {int(x, 16) for p in pieces if p.get("ro") for x in p["ro"]}
    sym_path = CONFIG / "symbols.txt"
    lines = []
    for l in open(sym_path):
        mm = re.match(r"(\S+) = \.rodata:0x([0-9A-F]+); // type:object size:0x([0-9A-F]+)(.*)", l.rstrip("\n"))
        if mm:
            a, n = int(mm.group(2), 16), int(mm.group(3), 16)
            cuts = sorted(b for b in bounds if a < b < a + n)
            if cuts:
                pts = [a] + cuts + [a + n]
                for i in range(len(pts) - 1):
                    nm = mm.group(1) if i == 0 else f"lbl_{pts[i]:08X}"
                    extra = mm.group(4) if i == 0 else ""
                    lines.append(f"{nm} = .rodata:0x{pts[i]:08X}; // type:object size:0x{pts[i + 1] - pts[i]:X}{extra}\n")
                    print("split label", nm, hex(pts[i]), hex(pts[i + 1] - pts[i]))
                continue
        lines.append(l)
    sym_path.write_text("".join(lines))


# --- main ------------------------------------------------------------------------------

def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    unit = sys.argv[1][:-4] if sys.argv[1].endswith(".cpp") else sys.argv[1]
    spec = json.load(open(sys.argv[2]))
    write = "--write" in sys.argv[3:]
    src_path = ROOT / "src" / f"{unit}.cpp"
    L = src_path.read_text().split("\n")
    pieces = spec["pieces"]
    names = [p["name"] for p in pieces]
    bad = ([f'keep "{spec.get("keep")}"'] if spec.get("keep") not in names else []) + \
          [f'{k} "{x}"' for k in ("override", "extra") for v in spec.get(k, {}).values()
           for x in ([v] if isinstance(v, str) else v) if x not in names]
    if bad:
        sys.exit("spec names pieces that aren't in \"pieces\": " + ", ".join(bad))
    vms = [int(p["vm"], 16) for p in pieces]
    fns = original_functions(unit)

    addr = {}
    for a, mn in fns:
        addr.setdefault(class_key(mn), []).append(a)
    # definitions bound to an original label with __asm__("fn_XXXXXXXX")
    grep = subprocess.run(["grep", "-rhoE", r'(~?\w+)\s*\([^;]*\)[^;]*__asm__\("fn_[0-9A-F]{8}"\)',
                           str(ROOT / "include"), str(src_path)], capture_output=True, text=True).stdout
    for h in grep.split("\n"):
        m = re.match(r'(~?\w+)\s*\(.*__asm__\("fn_([0-9A-F]{8})"\)', h)
        if m:
            addr.setdefault("ASM:" + m.group(1), []).append(int(m.group(2), 16))

    first, incomment = 0, False
    for i, l in enumerate(L):
        t = l.strip()
        if incomment or t.startswith("/*"):
            incomment = "*/" not in t  # the file's top comment (copied to the first piece below)
            continue
        if t.startswith("#include"):
            first = i + 1  # chunks() skips blank lines itself
        elif t and not t.startswith("//") and not t.startswith("#"):
            break
    ch = chunks(L, first)
    asg, ckey = [None] * len(ch), [None] * len(ch)
    ov = {int(k): v for k, v in spec.get("override", {}).items()}
    lo_u, hi_u = vms[0], max(a for a, _ in fns) + 4
    for i, c in enumerate(ch):
        txt = "\n".join(L[c["s"] - 1:c["e"]])
        if c["s"] in ov:
            asg[i] = names.index(ov[c["s"]])
            continue
        if txt.rstrip().endswith(";") and "{" not in txt:
            continue
        m = re.search(r"^(?=[^/\s#])(?:.*?[\s*&])??((?:\w+::)?(?:operator\s*(?:\(\)|\[\]|[^\s(]+)|~?\w+))\s*\(", txt, re.M)
        if not m:
            continue
        k = re.sub(r"operator\s+(?=new|delete)", "operator ", re.sub(r"operator\s*(?!new|delete)", "operator", m.group(1)))
        a = addr.get(k)
        if not a and "::" in k:
            a = addr.get("ASM:" + k.split("::")[1])
        if not a and "::" not in k:
            a = addr.get("ASM:" + k)
        if not a:
            mu = re.search(r"Unk(7F[0-9A-F]{6})$", k)
            if mu and int(mu.group(1), 16) in {x for x, _ in fns}:
                a = [int(mu.group(1), 16)]
        a = [x for x in (a or []) if lo_u <= x < hi_u]
        if a:
            ps = {max(j for j, v in enumerate(vms) if v <= x) for x in a}
            if len(ps) > 1:
                print("AMBIGUOUS", c["s"], k, [names[p] for p in ps])
            asg[i], ckey[i] = min(ps), min(a)
    nxt = None
    for i in range(len(ch) - 1, -1, -1):
        if asg[i] is None:
            asg[i] = nxt
            ch[i]["auto"] = True
        else:
            nxt = asg[i]
    # chunks after the last definition (class registration, constants) go with the
    # piece before them, or the piece that keeps the unit's data
    prev = names.index(spec["keep"]) if spec["keep"] in names else len(names) - 1
    for i in range(len(ch)):
        if asg[i] is None:
            asg[i] = prev
            ch[i]["auto"] = True
        else:
            prev = asg[i]
    extra = {int(k): [names.index(x) for x in v] for k, v in spec.get("extra", {}).items()}
    for i, c in enumerate(ch):
        tag = "auto" if c.get("auto") else (f"fn {ckey[i]:08X}" if ckey[i] else "override")
        print(f"{c['s']:5d}-{c['e']:5d} {names[asg[i]] if asg[i] is not None else 'NONE':28s} {tag:12s} {c['head'][:70]}")
    if not write:
        return
    plan = plan_config(unit, spec)  # exits before anything is written if config doesn't fit

    # the include block as written (comments between #include lines kept), plus any
    # #include further down the file
    first_inc = next((i for i, l in enumerate(L) if l.startswith("#")), None)
    block = L[first_inc:first] if first_inc is not None else []
    while block and not block[-1].strip():
        block.pop()
    incs = block + [l for l in dict.fromkeys(l for l in L[first:] if l.startswith("#include"))
                    if l not in block]
    top_comment = []
    for l in L:
        if l.startswith("#"):
            break
        top_comment.append(l)
    while top_comment and not top_comment[-1].strip():
        top_comment.pop()
    for pi, p in enumerate(pieces):
        mine = [i for i in range(len(ch)) if asg[i] == pi or pi in extra.get(ch[i]["s"], [])]
        seq = [i for i in mine if ckey[i] is None] + sorted((i for i in mine if ckey[i] is not None),
                                                           key=lambda i: ckey[i])
        body = "\n\n".join("\n".join(x for x in L[ch[i]["s"] - 1:ch[i]["e"]] if not x.startswith("#include")).strip("\n")
                           for i in seq)
        end = f"0x{vms[pi + 1]:08X}" if pi + 1 < len(pieces) else "END"
        head = p.get("desc") or f"// Unit {p['vm']}-{end}: {p['name'].split('/')[-1]}."
        if pi == 0 and not p.get("desc") and top_comment:
            head = "\n".join(top_comment)  # the unit's own description stays with its first piece
        (ROOT / "src" / f"{p['name']}.cpp").write_text(head + "\n" + "\n".join(incs) + "\n\n" + body + "\n")
    if unit not in names:
        src_path.unlink()
    update_config(unit, spec, plan)
    print("ok")


if __name__ == "__main__":
    main()
