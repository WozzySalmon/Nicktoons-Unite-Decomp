#!/usr/bin/env python3
"""Give each class-registering unit a stub source file with its class registration.

496 units build a Toshi TClass object in their static initialiser (see
tools/class_units.py). Their GetClass, the two create functions and the two
empty Initialise/Deinitialise functions are the same boilerplate everywhere,
and TDEFINE_CLASS_NORUNTIME / TDEFINE_CLASS_EXTERN (include/toshi/TObject.h)
compile to it. For every such unit that has no source file yet, this script:

- renames those functions, the TClass object, the static initialiser and
  _GLOBAL_.I/.D in config/GNOE78/symbols.txt (each name follows from the
  function's role in the TClass constructor call, which class_units.py reads);
- writes src/<unit>.cpp, which declares the class as a stub (a vtable pointer
  and padding to the class's size, not its real layout) and defines the
  registration with the macro;
- lists the unit in config/GNOE78/class_stubs.txt, which configure.py adds as
  NonMatching objects.

A runtime class's create functions call its constructor. When they are
`new T()` and `new (p) T()` with an out-of-line constructor, the stub
declares that constructor under the original's name (__asm__) and writes
them; otherwise they are only declared (TDEFINE_CLASS_EXTERN) but renamed. The same
goes for an initialise function that isn't empty: the stub writes the macro
out and only declares that function. A unit that registers several classes
(all in one static initialiser) gets them all, in the order it builds them.

The rest of each unit stays the original's code. Replace a stub with the real
source once the unit is decompiled (and remove its line from class_stubs.txt).

Usage: tools/gen_class_stubs.py [--dry-run] [--regen] [UNIT ...]

--regen rewrites the existing stubs (all of class_stubs.txt, or the UNITs given).
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import class_units as cu  # noqa: E402

ROOT = cu.ROOT
SYMBOLS = ROOT / "config/GNOE78/symbols.txt"
STUBS = ROOT / "config/GNOE78/class_stubs.txt"
CONFIGURE = ROOT / "configure.py"


def mangled(name):
    return f"{len(name)}{name}"


def has_source(unit):
    return f'"{unit}"' in CONFIGURE.read_text() or unit in stub_units()


def stub_units():
    if not STUBS.exists():
        return []
    return [l.strip() for l in STUBS.read_text().splitlines() if l.strip() and not l.startswith("#")]


def simple_dtor(insns):
    """(vtable, called function) when a destructor is `T::~T() {}` of a class
    whose vtable pointer is at 0: it stores its own vtable and calls its
    parent's destructor, passing the in-charge flag on. Otherwise None."""
    m = [re.fullmatch(p, i) for p, i in zip(DTOR_SHAPE, insns)] if len(insns) == len(DTOR_SHAPE) else []
    if not m or not all(m):
        return None
    vt, vt2, callee = cu.target(m[3].group(1)), cu.target(m[5].group(1)), cu.target(m[7].group(1))
    if vt is None or vt != vt2 or callee is None:
        return None
    return vt, callee


DTOR_SHAPE = [
    r"stwu r1, -0x8\(r1\)", r"mflr r0", r"stw r0, 0xc\(r1\)", r"lis r9, (\S+)@ha",
    r"mr r11, r3", r"addi r9, r9, (\S+)@l", r"stw r9, 0x0\(r11\)", r"bl (\S+)",
    r"lwz r0, 0xc\(r1\)", r"mtlr r0", r"addi r1, r1, 0x8", r"blr",
]

# TClass object -> (destructor, vtable, simple_dtor() result or None, whether
# it is after the static initialiser) for
# every class whose destructor is found from its own code: a function in the
# class's unit that is in the destructor slot (2) of a vtable whose first slot
# is the class's GetClass, and that stores that vtable.
DTORS = {}


def build_dtor_map():
    for unit in cu.all_units():
        path = cu.asm_path(unit)
        if not path.exists():
            continue
        fns = cu.parse_unit(path)
        by_addr = {a: (n, ins) for n, a, ins in fns}
        for sinit, c in [(a, c) for n, a, ins in fns for c in cu.tclass_calls(ins)]:
            getclass = [a for n, a, ins in fns if cu.is_getclass(ins, c["obj"])]
            if len(getclass) != 1:
                continue
            hits = []
            for vt in cu.find_vtable(getclass[0]):
                if cu.word(vt) != 0:
                    continue  # a secondary vtable (TObject not at 0 in the object)
                slots = cu.vtable_slots(vt)
                d = slots[2] if len(slots) > 2 else None
                if d not in by_addr:
                    continue
                stores = any(re.fullmatch(r"addi (r\d+), \1, (\S+)@l", i)
                             and cu.target(i.split(", ")[2]) == vt for i in by_addr[d][1])
                if stores:
                    simple = simple_dtor(by_addr[d][1])
                    # One after the static initialiser is an inline function
                    # (`virtual ~T() {}` in the class).
                    hits.append((d, vt, simple if simple and simple[0] == vt else None, d > sinit))
            if len(hits) == 1:
                DTORS[c["obj"]] = hits[0]


PROLOGUE = r"stwu r1, -0x8\(r1\)\|mflr r0\|stw r0, 0xc\(r1\)\|"
EPILOGUE = r"lwz r0, 0xc\(r1\)\|mtlr r0\|addi r1, r1, 0x8\|blr"
CREATE_RE = re.compile(
    PROLOGUE + r"(?P<li>(?:li r[3-6], [^|]+\|){4})bl TMalloc__FUiPQ27TMemory8MemBlockPCci\|"
    r"(?P<arg>li r4, 0x0\|)?bl (?P<ctor>[^|]+)\|"
    r"(?:mr\. r3, r3\|li r0, 0x0\|beq [^|]+\|addi r0, r3, (?P<off>0x[0-9a-f]+)\|mr r3, r0\|)?" + EPILOGUE)
IN_PLACE_RE = re.compile(
    PROLOGUE + r"mr\. r3, r3\|beq [^|]+\|(?P<arg>li r4, 0x0\|)?bl (?P<ctor>[^|]+)\|"
    r"(?:cmpwi r3, 0x0\|li r0, 0x0\|beq [^|]+\|addi r0, r3, (?P<off>0x[0-9a-f]+)\|mr r3, r0\|)?" + EPILOGUE)


def create_ctor(create, in_place, size):
    """How a runtime class's create functions build the object, when they are
    `new T()` and `new (p) T()` with a constructor of their own (not inlined):
    {"name": the constructor's current name, "arg": whether it is passed a 0
    (a default argument), "offset": where TObject is in the class (after a
    base class with data, the result is adjusted)}. Otherwise None."""
    m1 = CREATE_RE.fullmatch("|".join(create))
    m2 = IN_PLACE_RE.fullmatch("|".join(in_place))
    if not m1 or not m2:
        return None
    if sorted(m1.group("li").split("|")[:-1]) != sorted(
            ["li r4, 0x0", "li r5, 0x0", "li r6, -0x1", f"li r3, {size:#x}"]):
        return None
    if (m1.group("ctor"), bool(m1.group("arg")), m1.group("off")) != (
            m2.group("ctor"), bool(m2.group("arg")), m2.group("off")):
        return None
    if cu.target(m1.group("ctor")) is None:
        return None
    off = int(m1.group("off"), 16) if m1.group("off") else 0
    if off % 4 or off + 4 > size:
        return None
    return {"name": m1.group("ctor"), "arg": bool(m1.group("arg")), "offset": off}


def plan_class(c, fns, by_addr):
    """One TClass constructor call's class, or (None, reason)."""
    if not all(isinstance(c[k], int) for k in ("obj", "name", "version", "size", "align",
                                                 "create", "create_in_place", "init", "deinit")):
        return None, "unknown arguments"
    name = cu.cstring(c["name"])
    if not re.fullmatch(r"[A-Za-z_]\w*", name):
        return None, f"name {name!r}"
    for k in ("create", "create_in_place", "init", "deinit"):
        if c[k] not in by_addr:
            return None, f"{k} not in the unit"
    if c["parent"]:
        parent = cu.CLASS_OF_TCLASS.get(c["parent"])
        if c["parent"] == cu.SYM.get("_7TObject.ms_oClass"):
            parent = "TObject"
        if not parent:
            return None, "parent unknown"
    else:
        parent = None
    getclass = [a for n, a, ins in fns if cu.is_getclass(ins, c["obj"])]
    if len(getclass) != 1:
        return None, f"{name}: GetClass not found"
    create, in_place = by_addr[c["create"]][1], by_addr[c["create_in_place"]][1]
    norun = cu.is_return_null(create) and cu.is_return_null(in_place)
    ctor = None if norun else create_ctor(create, in_place, c["size"])
    if c["size"] < 4 or c["size"] % 4:
        return None, f"{name}: size {c['size']:#x}"
    return {
        "name": name, "parent": parent, "parent_obj": c["parent"], "version": c["version"], "size": c["size"],
        "align": c["align"], "norun": norun, "obj": c["obj"], "getclass": getclass[0],
        "create": c["create"], "create_in_place": c["create_in_place"], "init": c["init"],
        "deinit": c["deinit"], "ctor": ctor,
        # A non-empty initialise function stays the original's code (only declared).
        "init_empty": by_addr[c["init"]][1] == ["blr"],
        "deinit_empty": by_addr[c["deinit"]][1] == ["blr"],
    }, None


def c_parent_obj(k):
    return k["parent_obj"]


def plan(unit):
    """The class registrations of `unit`, or (None, reason). All of the unit's
    TClass objects must be built by one static initialiser (one source file)."""
    p = cu.asm_path(unit)
    if not p.exists():
        return None, "no asm"
    fns = cu.parse_unit(p)
    calls = [(a, c) for n, a, ins in fns for c in cu.tclass_calls(ins)]
    if not calls:
        return None, "0 TClass calls"
    sinits = {a for a, c in calls}
    if len(sinits) != 1:
        return None, f"{len(sinits)} static initialisers build TClass objects"
    sinit = calls[0][0]
    by_addr = {a: (n, ins) for n, a, ins in fns}
    classes = []
    for _, c in calls:
        k, why = plan_class(c, fns, by_addr)
        if k is None:
            return None, why
        classes.append(k)
    names = {k["name"] for k in classes}
    if len(names) != len(classes):
        return None, "a class name repeats"
    # The destructors that can be written: the parent's destructor must be
    # TObject's or one found the same way. The class then derives from its
    # parent (a stub with the parent's GetClass, Delete and destructor, or the
    # class itself when it is in this unit), so its size must allow it.
    by_name = {k["name"]: k for k in classes}
    tobject_dtor = cu.SYM.get("_._7TObject")
    for k in classes:
        k["dtor"] = None
        d = DTORS.get(k["obj"])
        if k["ctor"] and k["ctor"]["offset"]:
            continue
        if not d or not d[2] or not k["parent"]:
            continue
        callee = d[2][1]
        if k["parent"] == "TObject":
            if callee != tobject_dtor:
                continue
            base_size = 4
        else:
            pd = DTORS.get(c_parent_obj(k))
            if not pd or pd[0] != callee:
                continue
            base = by_name.get(k["parent"])
            if base is not None and not base.get("dtor"):
                continue
            base_size = base["size"] if base is not None else 4
        if k["size"] < base_size or (k["size"] - base_size) % 4:
            continue
        k["dtor"], k["vtable"], k["parent_dtor"], k["base_size"] = d[0], d[1], callee, base_size
        k["dtor_inline"] = d[3]
    # _GLOBAL_.I/.D: the functions that call the static initialiser.
    sinit_name = by_addr[sinit][0]
    # _GLOBAL_.I passes 1 (initialise), _GLOBAL_.D 0 (destroy), with 0xFFFF as
    # the priority. Calls are matched by address: after renaming, every unit's
    # static initialiser has the same name.
    def calls_sinit(ins):
        return any(i.startswith("bl ") and by_name_addr.get(i[3:]) == sinit for i in ins)
    by_name_addr = {n: a for n, a, ins in fns}
    by_name_addr[sinit_name] = sinit
    callers = [(a, ins) for n, a, ins in fns if a != sinit and calls_sinit(ins)]
    gi = [a for a, ins in callers if "li r3, 0x1" in ins]
    gd = [a for a, ins in callers if "li r3, 0x0" in ins]
    if len(callers) != 2 or len(gi) != 1 or len(gd) != 1:
        return None, f"{len(callers)} callers of the static initialiser"
    return {"unit": unit, "classes": classes, "sinit": sinit, "gi": gi[0], "gd": gd[0]}, None


def renames(p):
    local = "scope:local"
    out = []
    for k in p["classes"]:
        m = mangled(k["name"])
        out += [
            (k["obj"], f"_{m}.ms_oClass", None),
            (k["getclass"], f"GetClass__C{m}", None),
            (k["create"], f"CreateTObject__{m}", None),
            (k["create_in_place"], f"CreateTObjectInPlace__{m}Pv", None),
            (k["init"], f"InitialiseClass__{m}", None),
            (k["deinit"], f"DeinitialiseClass__{m}", None),
        ]
        if k["dtor"]:
            out += [(k["dtor"], f"_._{m}", None), (k["vtable"], f"_vt.{m}", None)]
            if k["parent"] != "TObject":
                out += [(k["parent_dtor"], f"_._{mangled(k['parent'])}", None)]
    # The first global symbol the stub defines is the first class's GetClass.
    m = mangled(p["classes"][0]["name"])
    out += [
        (p["sinit"], "__static_initialization_and_destruction_0", local),
        (p["gi"], f"_GLOBAL_.I.GetClass__C{m}", local),
        (p["gd"], f"_GLOBAL_.D.GetClass__C{m}", local),
    ]
    return out


def class_definition(k):
    """The definitions of one class's registration: the TDEFINE_ macro when it
    fits, otherwise the macro written out with only the functions it can define."""
    n, parent = k["name"], k["parent"]
    if k["init_empty"] and k["deinit_empty"] and not k["ctor"]:
        macro = "TDEFINE_CLASS_NORUNTIME" if k["norun"] else "TDEFINE_CLASS_EXTERN"
        if not parent:
            return [f"{macro}_NOPARENT({n}, {k['version']:#x}, {k['align']});"]
        return [f"{macro}({n}, {parent}, {k['version']:#x}, {k['align']});"]
    lines = [f"TClass *{n}::GetClass() const {{ return &ms_oClass; }}"]
    if k["norun"]:
        lines += [f"TObject *{n}::CreateTObject() {{ return TNULL; }}",
                  f"TObject *{n}::CreateTObjectInPlace(void *a_pPtr) {{ return TNULL; }}"]
    elif k["ctor"] and k["ctor"]["offset"]:
        lines += [f"TObject *{n}::CreateTObject() {{ return new {n}(); }}",
                  f"TObject *{n}::CreateTObjectInPlace(void *a_pPtr) {{ return new (a_pPtr) {n}(); }}"]
    elif k["ctor"]:
        # The stub class doesn't derive from TObject: hence the casts.
        lines += [f"TObject *{n}::CreateTObject() {{ return (TObject *)new {n}(); }}",
                  f"TObject *{n}::CreateTObjectInPlace(void *a_pPtr) {{ return (TObject *)new (a_pPtr) {n}(); }}"]
    if k["init_empty"]:
        lines += [f"void {n}::InitialiseClass() {{}}"]
    if k["deinit_empty"]:
        lines += [f"void {n}::DeinitialiseClass() {{}}"]
    par = f"&{parent}::ms_oClass" if parent else "TNULL"
    lines += [f"TClass {n}::ms_oClass(\"{n}\", {par}, {n}::CreateTObject, {n}::CreateTObjectInPlace,",
              f"                       {n}::InitialiseClass, {n}::DeinitialiseClass, {k['version']:#x},",
              f"                       sizeof({n}), {k['align']});"]
    return lines


def source(p):
    classes = p["classes"]
    names = [k["name"] for k in classes]
    what = (f"class {names[0]}" if len(names) == 1
            else "classes " + ", ".join(names[:-1]) + f" and {names[-1]}")
    dtor = " and the destructor" if any(k["dtor"] for k in classes) else ""
    lines = [
        "// Stub written by tools/gen_class_stubs.py: only the registration of",
        f"// {what}: the TClass object, GetClass, the functions",
        f"// the TClass is built from{dtor} (a non-empty initialise function stays",
        "// the original's code). The class layout is a placeholder of the",
        "// right size, not the real one. The rest of the unit is still the",
        "// original's code.",
        "#include <new>",
        '#include "toshi/TObject.h"',
        "",
    ]
    stubs = {}
    for k in classes:
        parent = k["parent"]
        if parent and parent != "TObject" and parent not in names:
            stubs[parent] = stubs.get(parent) or bool(k["dtor"])
    for parent, with_dtor in stubs.items():
        if with_dtor:
            # GetClass and Delete come from TObject, as in the real class.
            lines += [f"class {parent} : public TObject {{", "public:", f"    virtual ~{parent}();"]
        else:
            lines += [f"class {parent} {{", "public:"]
        lines += ["    static TClass ms_oClass;", "};", ""]
    offsets = sorted({k["ctor"]["offset"] for k in classes if k["ctor"] and k["ctor"]["offset"]})
    for off in offsets:
        lines += [f"// A base class with {off:#x} bytes of data before TObject.",
                  f"class TStubBase{off:X} {{", f"    TUINT8 m_aUnk[{off:#x}];", "};", ""]
    for k in classes:
        n = k["name"]
        off = k["ctor"]["offset"] if k["ctor"] else 0
        if off:
            # The destructor is only declared: an implicit one would be
            # emitted here under the real destructor's name.
            lines += [f"class {n} : public TStubBase{off:X}, public TObject {{", "    TDECLARE_CLASS();", "",
                      "public:", f"    virtual ~{n}();", ""]
            pad = k["size"] - off - 4
        elif k["dtor"]:
            lines += [f"class {n} : public {k['parent']} {{", "    TDECLARE_CLASS();", "",
                      "public:", f"    virtual ~{n}(){' {}' if k['dtor_inline'] else ''};", ""]
            pad = k["size"] - k["base_size"]
        else:
            lines += [f"class {n} {{", "    TDECLARE_CLASS();", ""]
            pad = k["size"] - 4
        if k["ctor"]:
            if not k["dtor"] and not off:
                lines += ["public:"]
            # (the default argument is the 0 the create functions pass)
            arg = "TINT a_iUnk = 0" if k["ctor"]["arg"] else ""
            lines += [f'    {n}({arg}) __asm__("{k["ctor"]["name"]}");', ""]
        if pad > 0:
            lines += [f"    TUINT8 m_aUnk[{pad:#x}];"]
        lines += ["};", ""]
    for k in classes:
        lines += class_definition(k) + [""]
        if k["dtor"] and not k["dtor_inline"]:
            lines += [f"{k['name']}::~{k['name']}() {{}}", ""]
    return "\n".join(lines)


def main():
    args = sys.argv[1:]
    dry = "--dry-run" in args
    regen = "--regen" in args
    args = [a for a in args if a not in ("--dry-run", "--regen")]
    cu.build_class_map()
    build_dtor_map()
    existing = stub_units()
    if regen:
        units = args or existing
    else:
        units = args or [u for u in cu.all_units() if u.startswith("game/")]
    sym_text = SYMBOLS.read_text()
    # The current name of each address and address of each name, kept up to
    # date as this run renames (several units can rename the same parent
    # destructor).
    name_of = dict(cu.NAME)
    addr_of = {n: int(a, 16) for n, a in re.findall(r"^(\S+) = \.\w+:0x([0-9A-Fa-f]+);", sym_text, re.M)}
    rejected = set()
    for line in (ROOT / "config/GNOE78/rejected_renames.tsv").read_text().splitlines():
        f = line.split("\t")
        if len(f) >= 2 and not line.startswith("#"):
            rejected.add((int(f[0], 16), f[1]))
    done, skipped, dtors = [], {}, 0
    for unit in units:
        if regen:
            if unit not in existing:
                skipped[unit] = "not a stub"
                continue
        elif has_source(unit):
            continue
        p, why = plan(unit)
        if p is None:
            if why != "0 TClass calls":
                skipped[unit] = why
            continue
        rn = list(dict.fromkeys(renames(p)))  # a parent in the same unit is renamed twice
        missing = [f"{a:#x}" for a, new, scope in rn if a not in name_of]
        if missing:
            skipped[unit] = f"no symbol at {missing}"
            continue
        bad = [new for a, new, scope in rn if (a, new) in rejected]
        news = [new for a, new, scope in rn if scope is None]  # one name per address
        if bad or len(set(news)) != len(news):
            skipped[unit] = f"rejected or repeated names: {bad or news}"
            continue
        clash = [new for addr, new, scope in rn if scope is None and new in addr_of
                 and addr_of[new] != addr]
        clash += [f"{name_of[addr]} -> {new}" for addr, new, scope in rn
                  if not re.match(r"(fn|lbl)_[0-9A-F]{8}$", name_of[addr]) and name_of[addr] != new
                  and scope is None]
        if clash:
            skipped[unit] = f"name in use: {clash}"
            continue
        for addr, new, scope in rn:
            old = name_of[addr]
            line_re = re.compile(rf"^{re.escape(old)} = (\.\w+):0x{addr:08X}; // (.*)$", re.M)
            m = line_re.search(sym_text)
            if not m:
                raise SystemExit(f"{unit}: symbol {old} at {addr:#x} not found")
            attrs = m.group(2)
            if scope and scope not in attrs:
                attrs += f" {scope}"
            sym_text = sym_text[:m.start()] + f"{new} = {m.group(1)}:0x{addr:08X}; // {attrs}" + sym_text[m.end():]
            name_of[addr] = new
            addr_of.pop(old, None)
            addr_of[new] = addr
        dtors += sum(1 for k in p["classes"] if k["dtor"])
        out = ROOT / "src" / unit
        if not dry:
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(source(p))
        done.append(unit)
    if not dry:
        SYMBOLS.write_text(sym_text)
        with open(STUBS, "w") as f:
            f.write("# Units with a stub source from tools/gen_class_stubs.py (NonMatching).\n")
            for u in existing + [u for u in done if u not in existing]:
                f.write(u + "\n")
    print(f"{len(done)} units written ({dtors} destructors), {len(skipped)} skipped")
    for u, why in skipped.items():
        print(f"  skipped {u}: {why}")


if __name__ == "__main__":
    main()
