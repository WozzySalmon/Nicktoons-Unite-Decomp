#!/usr/bin/env python3
"""List the units that register Toshi classes, and what each one holds.

Most small game units only define one class's TClass object (see CLAUDE.md,
"Many small units only register one class"). For each unit in
build/GNOE78/asm/game/ this prints every TClass constructor call
(fn_7F293FD8) in it: the class name, the parent class's name, the version,
size and alignment arguments, whether the two create functions return TNULL
(NORUNTIME) or build an object, and the class's vtable with each slot's
symbol. Slots: "own" = a function in this unit, "pure" = __pure_virtual,
otherwise the symbol of the function in another unit.

A unit is marked SIMPLE when TDEFINE_CLASS_NORUNTIME can write it: its
functions are exactly the 9 of one NORUNTIME class (GetClass, two create
functions, two empty static functions, the static initialiser, the
destructor, _GLOBAL_.I and _GLOBAL_.D), and no vtable slot after the
destructor is in this unit. "dtor=inline" means the destructor stores the
class's own vtable (an inline `virtual ~T() {}`), "dtor=implicit" that it
stores the parent's (no destructor declared).

Usage: tools/class_units.py [--simple] [UNIT ...]   (UNIT as in splits.txt, e.g. game/Unk7F2312C4.cpp)
"""
import hashlib
import os
import pickle
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))
import prodg_cc

ASM = ROOT / "build/GNOE78/asm"
dol = (ROOT / "orig/GNOE78/main_vm.dol").read_bytes()
_offs = struct.unpack(">18I", dol[0:72])
_addrs = struct.unpack(">18I", dol[72:144])
_sizes = struct.unpack(">18I", dol[144:216])
TCLASS_CTOR = 0x7F293FD8
PURE_VIRTUAL = 0x80012EBC


def read(addr, n):
    for o, a, s in zip(_offs, _addrs, _sizes):
        if s and a <= addr < a + s:
            return dol[o + addr - a : o + addr - a + n]
    return None


def word(addr):
    b = read(addr, 4)
    return struct.unpack(">I", b)[0] if b else None


def cstring(addr):
    b = read(addr, 256) or b""
    return b[: b.find(b"\0")].decode("latin-1")


def load_symbols():
    by_name, by_addr = {}, {}
    for name, entry in prodg_cc.symbols_map().items():
        if entry is not None:
            a = entry[0]
            by_name[name] = a
            by_addr.setdefault(a, name)
    return by_name, by_addr


SYM, NAME = load_symbols()


def target(tok):
    """Address of a symbol operand like lbl_8012D874 or GetClass__C20X."""
    tok = tok.split("@")[0]
    return SYM.get(tok)


def parse_unit(path):
    """[(name, address, [instruction text])] for each function in a unit's .s file."""
    fns, cur = [], None
    for line in open(path):
        if line.startswith(".fn "):
            cur = [line.split()[1].rstrip(","), None, []]
            fns.append(cur)
        elif line.startswith(".endfn"):
            cur = None
        elif cur is not None:
            m = re.match(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}  (?:[0-9A-F]{2} ){4}\*/\t(.*)", line)
            if m:
                if cur[1] is None:
                    cur[1] = int(m.group(1), 16)  # names like _GLOBAL_.I are not unique
                cur[2].append(m.group(2).strip())
    return [tuple(f) for f in fns]


def is_getclass(insns, obj):
    """Whether a function is `return &obj;` (GetClass)."""
    return (len(insns) == 3 and insns[2] == "blr"
            and re.fullmatch(r"lis r3, (\S+)@ha", insns[0]) is not None
            and re.fullmatch(r"addi r3, r3, (\S+)@l", insns[1]) is not None
            and target(insns[0].split(", ")[1]) == obj == target(insns[1].split(", ")[2]))


def tclass_calls(insns):
    """The argument values of each call to the TClass constructor in a function."""
    regs, stack, calls = {}, {}, []
    for ins in insns:
        op, _, rest = ins.partition(" ")
        a = [x.strip() for x in rest.split(",")]
        if op == "li":
            try:
                regs[a[0]] = int(a[1], 0) & 0xFFFFFFFF
            except ValueError:
                regs[a[0]] = target(a[1])
        elif op == "lis":
            if "@ha" in a[1]:
                regs[a[0]] = ("ha", a[1])
            else:
                regs[a[0]] = (int(a[1], 0) << 16) & 0xFFFFFFFF
        elif op == "ori" and isinstance(regs.get(a[1]), int):
            regs[a[0]] = regs[a[1]] | int(a[2], 0)
        elif op == "addi" and "@l" in a[2]:
            ha = regs.get(a[1])
            ok = isinstance(ha, tuple) and ha[1].split("@")[0] == a[2].split("@")[0]
            regs[a[0]] = target(a[2]) if ok else None
        elif op == "stw" and a[1].endswith("(r1)"):
            stack[int(a[1][:-4], 0)] = regs.get(a[0])
        elif op == "mr":
            regs[a[0]] = regs.get(a[1])
        elif op == "lmw":
            for r in range(int(a[0][1:]), 32):
                regs.pop(f"r{r}", None)
        elif re.fullmatch(r"r\d+", a[0] if a else "") and not op.startswith(("st", "cmp", "b", "mt")):
            regs.pop(a[0], None)  # any other instruction that writes a register
        elif op == "bl":
            if target(a[0]) == TCLASS_CTOR:
                calls.append({"obj": regs.get("r3"), "name": regs.get("r4"), "parent": regs.get("r5"),
                              "create": regs.get("r6"), "create_in_place": regs.get("r7"),
                              "init": regs.get("r8"), "deinit": regs.get("r9"),
                              "version": regs.get("r10"), "size": stack.get(8), "align": stack.get(12)})
            # A call keeps only the non-volatile registers (r14-r31): a static
            # initialiser that builds several TClass objects loads a shared
            # argument once into one of them.
            regs = {r: v for r, v in regs.items() if re.fullmatch(r"r(1[4-9]|2\d|3[01])", r)}
            stack = {}
    return calls


def all_units():
    units = []
    for line in open(ROOT / "config/GNOE78/splits.txt"):
        if line.strip() and not line[0].isspace() and line.strip().endswith(".cpp:"):
            units.append(line.strip()[:-1])
    return units


def asm_path(unit):
    return ASM / (unit[: -len(".cpp")] + ".s")


RODATA = (0x80042480, 0x800B6F40)


def find_vtable(getclass):
    """Address of the vtable whose first slot is `getclass` (slot at vtable+0xC)."""
    o = None
    for oo, a, s in zip(_offs, _addrs, _sizes):
        if a == RODATA[0]:
            o, base, size = oo, a, s
    blob = dol[o : o + size]
    needle = struct.pack(">I", getclass)
    hits = []
    i = blob.find(needle)
    while i >= 0:
        if i % 4 == 0:
            vt = base + i - 0xC
            # The header and each slot start with the offset of the vtable
            # pointer in the object (negated, 0xFFE80000 for one at 0x18), so
            # only the RTTI word (0, no RTTI) and the match of those offsets are checked.
            if word(vt + 4) == 0 and word(vt) == word(vt + 8):
                hits.append(vt)
        i = blob.find(needle, i + 1)
    return hits


def vtable_slots(vt):
    slots, a = [], vt + 0xC
    while True:
        f = word(a)
        if not f:
            break
        slots.append(f)
        a += 8
    return slots


def is_return_null(insns):
    return insns == ["li r3, 0x0", "blr"]


def stored_vtable(insns):
    for i, ins in enumerate(insns):
        m = re.match(r"addi r9, r9, (\S+)@l", ins)
        if m:
            return target(m.group(1))
    return None


CLASS_OF_TCLASS = {}


def build_class_map():
    if CLASS_OF_TCLASS:
        return
    key = prodg_cc._config_stat_key()
    tag = hashlib.sha1(str(ROOT).encode()).hexdigest()[:12]
    cache_path = prodg_cc.SHM_ROOT / f"nu_class_map_{tag}.pkl"
    try:
        with open(cache_path, "rb") as f:
            cached_key, data = pickle.load(f)
        if cached_key == key:
            CLASS_OF_TCLASS.update(data)
            return
    except Exception:
        pass
    for unit in all_units():
        p = asm_path(unit)
        if not p.exists():
            continue
        for name, addr, insns in parse_unit(p):
            for c in tclass_calls(insns):
                if isinstance(c["obj"], int) and isinstance(c["name"], int):
                    CLASS_OF_TCLASS[c["obj"]] = cstring(c["name"])
    try:
        tmp = prodg_cc.SHM_ROOT / f".nu_class_map_{tag}.{os.getpid()}.tmp"
        with open(tmp, "wb") as f:
            pickle.dump((key, dict(CLASS_OF_TCLASS)), f, protocol=pickle.HIGHEST_PROTOCOL)
        os.replace(tmp, cache_path)
    except Exception:
        pass


def describe(unit):
    p = asm_path(unit)
    fns = parse_unit(p)
    if not any(a for _, a, _ in fns):
        return None  # a data-only unit
    by_addr = {a: (n, ins) for n, a, ins in fns}
    lo = min(a for _, a, _ in fns if a)
    hi = max(a + 4 * len(ins) for _, a, ins in fns if a)
    out, explained, simple = [], set(), True
    calls = [(a, c) for n, a, ins in fns for c in tclass_calls(ins)]
    if not calls:
        return None
    for sinit, c in calls:
        cname = cstring(c["name"]) if isinstance(c["name"], int) else "?"
        parent = CLASS_OF_TCLASS.get(c["parent"], NAME.get(c["parent"], "?")) if c["parent"] else "none"
        create = by_addr.get(c["create"], (None, None))[1]
        in_place = by_addr.get(c["create_in_place"], (None, None))[1]
        kind = "NORUNTIME" if create and in_place and is_return_null(create) and is_return_null(in_place) else "runtime"
        if kind != "NORUNTIME":
            simple = False
        getclass = None
        for n, a, ins in fns:
            if is_getclass(ins, c["obj"]):
                getclass = a
        vts = find_vtable(getclass) if getclass else []
        line = (f"  {cname}: parent {parent}, version {c['version']:#x}, size {c['size']:#x}, "
                f"align {c['align']:#x}, {kind}" if all(isinstance(c[k], int) for k in ("version", "size", "align"))
                else f"  {cname}: parent {parent}, args {c}")
        out.append(line)
        explained |= {getclass, c["create"], c["create_in_place"], c["init"], c["deinit"], sinit}
        if len(vts) != 1:
            out.append(f"    vtable: {len(vts)} candidates")
            simple = False
            continue
        vt = vts[0]
        slots = vtable_slots(vt)
        desc = []
        for i, f in enumerate(slots):
            if lo <= f < hi:
                tag = "own"
                if i >= 3:
                    simple = False
            elif f == PURE_VIRTUAL:
                tag = "pure"
            else:
                tag = NAME.get(f, hex(f))
            desc.append(tag)
        dtor = slots[2] if len(slots) > 2 else None
        dkind = ""
        if dtor in by_addr:
            explained.add(dtor)
            sv = stored_vtable(by_addr[dtor][1])
            dkind = "inline" if sv == vt else f"implicit (stores {NAME.get(sv, sv)})"
        else:
            simple = False
        out.append(f"    vtable {NAME.get(vt, hex(vt))} at {vt:#x}: {len(slots)} slots, dtor={dkind}")
        out.append(f"      {' '.join(desc)}")
        out.append(f"    TClass {NAME.get(c['obj'], c['obj'])}, name {NAME.get(c['name'], c['name'])}")
    rest = [n for n, a, ins in fns if a not in explained]
    # _GLOBAL_.I and _GLOBAL_.D: the last two functions, each calling the static initialiser.
    if len(rest) == 2 and len(calls) == 1:
        rest = []
    if rest or len(calls) != 1 or len(fns) != 9:
        simple = False
    head = f"{unit}: {len(fns)} functions, {hi - lo:#x} bytes{'  SIMPLE' if simple else ''}"
    if rest:
        out.append(f"  other functions: {' '.join(rest)}")
    return simple, "\n".join([head] + out)


def main():
    args = sys.argv[1:]
    only_simple = "--simple" in args
    args = [a for a in args if a != "--simple"]
    build_class_map()
    units = args or [u for u in all_units() if u.startswith(("game/", "toshi/"))]
    n = 0
    for unit in units:
        if not asm_path(unit).exists():
            continue
        r = describe(unit)
        if r is None:
            continue
        simple, text = r
        if only_simple and not simple:
            continue
        n += 1
        print(text)
    print(f"{n} units")


if __name__ == "__main__":
    main()
