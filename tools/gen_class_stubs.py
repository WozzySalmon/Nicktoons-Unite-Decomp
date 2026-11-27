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

A runtime class's create functions call its constructor, so they aren't
written (TDEFINE_CLASS_EXTERN only declares them) but are renamed. The same
goes for an initialise function that isn't empty: the stub writes the macro
out and only declares that function. A unit that registers several classes
(all in one static initialiser) gets them all, in the order it builds them.

The rest of each unit stays the original's code. Replace a stub with the real
source once the unit is decompiled (and remove its line from class_stubs.txt).

Usage: tools/gen_class_stubs.py [--dry-run] [UNIT ...]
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
    getclass = [a for n, a, ins in fns
                if len(ins) == 3 and ins[2] == "blr" and ins[0].startswith("lis r3,")
                and cu.target(ins[0].split(", ")[1]) == c["obj"]]
    if len(getclass) != 1:
        return None, f"{name}: GetClass not found"
    create, in_place = by_addr[c["create"]][1], by_addr[c["create_in_place"]][1]
    norun = cu.is_return_null(create) and cu.is_return_null(in_place)
    if c["size"] < 4 or c["size"] % 4:
        return None, f"{name}: size {c['size']:#x}"
    return {
        "name": name, "parent": parent, "version": c["version"], "size": c["size"],
        "align": c["align"], "norun": norun, "obj": c["obj"], "getclass": getclass[0],
        "create": c["create"], "create_in_place": c["create_in_place"], "init": c["init"],
        "deinit": c["deinit"],
        # A non-empty initialise function stays the original's code (only declared).
        "init_empty": by_addr[c["init"]][1] == ["blr"],
        "deinit_empty": by_addr[c["deinit"]][1] == ["blr"],
    }, None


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
    # A parent defined in the same unit must come first (it does: the static
    # initialiser builds the TClass objects in source order).
    # _GLOBAL_.I/.D: the functions that call the static initialiser.
    sinit_name = by_addr[sinit][0]
    callers = [a for n, a, ins in fns if any(i == f"bl {sinit_name}" for i in ins)]
    if len(callers) != 2:
        return None, f"{len(callers)} callers of the static initialiser"
    return {"unit": unit, "classes": classes, "sinit": sinit, "gi": callers[0], "gd": callers[1]}, None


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
    if k["init_empty"] and k["deinit_empty"]:
        macro = "TDEFINE_CLASS_NORUNTIME" if k["norun"] else "TDEFINE_CLASS_EXTERN"
        if not parent:
            return [f"{macro}_NOPARENT({n}, {k['version']:#x}, {k['align']});"]
        return [f"{macro}({n}, {parent}, {k['version']:#x}, {k['align']});"]
    lines = [f"TClass *{n}::GetClass() const {{ return &ms_oClass; }}"]
    if k["norun"]:
        lines += [f"TObject *{n}::CreateTObject() {{ return TNULL; }}",
                  f"TObject *{n}::CreateTObjectInPlace(void *a_pPtr) {{ return TNULL; }}"]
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
    lines = [
        "// Stub written by tools/gen_class_stubs.py: only the registration of",
        f"// {what}: the TClass object, GetClass and the functions",
        "// the TClass is built from (a non-empty initialise function stays the",
        "// original's code). The class layout is a placeholder of the",
        "// right size, not the real one. The rest of the unit is still the",
        "// original's code.",
        "#include <new>",
        '#include "toshi/TObject.h"',
        "",
    ]
    seen = set()
    for k in classes:
        parent = k["parent"]
        if parent and parent != "TObject" and parent not in names and parent not in seen:
            seen.add(parent)
            lines += [f"class {parent} {{", "public:", "    static TClass ms_oClass;", "};", ""]
    for k in classes:
        lines += [f"class {k['name']} {{", "    TDECLARE_CLASS();", ""]
        if k["size"] > 4:
            lines += [f"    TUINT8 m_aUnk[{k['size'] - 4:#x}];"]
        lines += ["};", ""]
    for k in classes:
        lines += class_definition(k) + [""]
    return "\n".join(lines)


def main():
    args = sys.argv[1:]
    dry = "--dry-run" in args
    args = [a for a in args if a != "--dry-run"]
    cu.build_class_map()
    units = args or [u for u in cu.all_units() if u.startswith("game/")]
    sym_text = SYMBOLS.read_text()
    names_in_use = set(re.findall(r"^(\S+) = ", sym_text, re.M))
    done, skipped = [], {}
    for unit in units:
        if has_source(unit):
            continue
        p, why = plan(unit)
        if p is None:
            if why != "0 TClass calls":
                skipped[unit] = why
            continue
        rn = renames(p)
        clash = [new for addr, new, scope in rn if scope is None and new in names_in_use
                 and cu.SYM.get(new) != addr]
        if clash:
            skipped[unit] = f"name in use: {clash}"
            continue
        for addr, new, scope in rn:
            old = cu.NAME.get(addr)
            line_re = re.compile(rf"^{re.escape(old)} = (\.\w+):0x{addr:08X}; // (.*)$", re.M)
            m = line_re.search(sym_text)
            if not m:
                raise SystemExit(f"{unit}: symbol {old} at {addr:#x} not found")
            attrs = m.group(2)
            if scope and scope not in attrs:
                attrs += f" {scope}"
            sym_text = sym_text[:m.start()] + f"{new} = {m.group(1)}:0x{addr:08X}; // {attrs}" + sym_text[m.end():]
            names_in_use.add(new)
        out = ROOT / "src" / unit
        if not dry:
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_text(source(p))
        done.append(unit)
    if not dry:
        SYMBOLS.write_text(sym_text)
        existing = stub_units()
        with open(STUBS, "w") as f:
            f.write("# Units with a stub source from tools/gen_class_stubs.py (NonMatching).\n")
            for u in existing + done:
                f.write(u + "\n")
    print(f"{len(done)} units written, {len(skipped)} skipped")
    for u, why in skipped.items():
        print(f"  skipped {u}: {why}")


if __name__ == "__main__":
    main()
