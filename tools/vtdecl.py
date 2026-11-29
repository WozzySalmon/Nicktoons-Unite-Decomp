#!/usr/bin/env python3
"""tools/vtdecl.py CHILD_VT PARENT_VT HEADER... : the slot declarations of a derived class.

Compares the child's original vtable with the parent's (tools/vtdiff.py)
and prints, for each slot that differs, the declaration to put in the
child class: an override copies the parent's declaration of that slot
(found in the HEADERs by its "// slot N" comment; a later header wins)
with the child's function as its label; a new slot is named after its
function, void with no arguments (a new pure slot is UnkN() = 0). The destructor (slot 1, or a `_._` name)
and GetClass are left out: declare them yourself. Example, AEnemy's main vtable against ANTCharEntity's:

    python3 tools/vtdecl.py lbl_8005C838 lbl_800545E8 include/game/ANTWorldEntity.h \\
        include/game/ANTWorldEntityAnimated.h include/game/ANTCharEntity.h
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RX = re.compile(r'^\s*virtual (.+?)(\w+)\((.*?)\)(?:\s*__asm__\("\w+"\))?(\s*=\s*0)?;\s*// slot (\d+)(.*)$')


def main():
    child, parent, headers = sys.argv[1], sys.argv[2], sys.argv[3:]
    decl = {}
    for h in headers:
        for line in (ROOT / h).read_text().splitlines():
            m = RX.match(line)
            if m:
                ret, name, args, _pure, slot, _ = m.groups()
                decl[int(slot)] = (ret.strip(), name, args)
    out = subprocess.run([sys.executable, str(ROOT / "tools/vtdiff.py"), child, parent],
                         capture_output=True, text=True, check=True).stdout
    for line in out.splitlines():
        p = line.split()
        slot, delta, fn, kind = int(p[0]), p[1], p[2], p[3]
        if slot == 1 or fn.startswith(("_._", "GetClass__")):
            continue  # the destructor and TObject's GetClass: declared by hand
        if fn == "__pure_virtual" and kind == "new":
            print(f"    virtual void Unk{slot}() = 0; // slot {slot}: pure")
            continue
        if not fn.startswith("fn_"):
            print(f"    // slot {slot}: {fn} (delta {delta}): declare by hand")
            continue
        if kind == "new":
            print(f'    virtual void Unk{fn[3:]}() __asm__("{fn}"); // slot {slot}')
        elif slot in decl:
            ret, name, args = decl[slot]
            sep = "" if ret.endswith("*") else " "
            print(f'    virtual {ret}{sep}{name}({args}) __asm__("{fn}"); // slot {slot}')
        else:
            print(f"    // slot {slot}: {fn} overrides a slot the headers don't declare")


if __name__ == "__main__":
    main()
