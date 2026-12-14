#!/usr/bin/env python3
"""autofeedback.py ID: review feedback for a finished job, from its check.txt and its code.

Prints nothing when there is nothing to fix. The checks are the rule
violations agents kept making; each maps to a fixed instruction. The
swarm sends the text back to the agent (revise.py) before a person looks
at the result.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

S = Path("/root/projects/nu-swarm")


def strip_code(text):
    """Remove comments and string literals (labels are strings too)."""
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return re.sub(r'"(?:\\.|[^"\\\n])*"', '""', text)


def own_code(wt):
    """The worker's own files, and only the added lines of changed shared ones."""
    st = subprocess.run(["git", "status", "--porcelain", "--untracked-files=all"], cwd=wt,
                        capture_output=True, text=True).stdout.splitlines()
    out = {}
    for l in st:
        path = l[3:].split(" -> ")[-1]
        if not path.startswith(("src/", "include/")) or not path.endswith((".cpp", ".h")):
            continue
        if not (wt / path).is_file():
            continue
        if l[:2].strip() in ("M",) and not path.startswith("src/game/A") and not path.startswith("src/toshi/T"):
            diff = subprocess.run(["git", "diff", "-U0", "--", path], cwd=wt, capture_output=True,
                                  text=True).stdout
            out[path] = "\n".join(d[1:] for d in diff.splitlines() if d.startswith("+") and not d.startswith("+++"))
        else:
            out[path] = (wt / path).read_text(errors="replace")
    return out


def main():
    args = sys.argv[1:]
    check_file = None
    wt_override = None
    while "--check-file" in args or "--wt" in args:
        if "--check-file" in args:
            i = args.index("--check-file")
            check_file = Path(args[i + 1])
            del args[i : i + 2]
        if "--wt" in args:
            i = args.index("--wt")
            wt_override = Path(args[i + 1])
            del args[i : i + 2]
    jid = args[0] if args else (wt_override.name if wt_override else "")
    wt = wt_override if wt_override is not None else (S / "wt" / jid)
    d = S / "jobs" / jid
    cf = check_file if check_file is not None else (d / "check.txt")
    check = cf.read_text() if cf.exists() else ""
    res = {}
    for l in check.splitlines():
        if l.startswith("RESULT "):
            res = json.loads(l[7:])
    points = []

    for p in res.get("problems", []):
        if p.startswith("symbols.txt line outside the unit") or p.startswith("configure.py: unexpected"):
            points.append(f"The checker found a config change outside your unit: `{p}`. Undo it "
                          "unless the brief or a review told you to make it.")
        elif "forbidden file changed" in p:
            points.append(f"`{p}`: you may not change that file. Undo the change, or say in the "
                          "report why the original's code proves it is needed.")
        elif ".rodata" in p:
            points.append(f"`{p}`. Fix the range in link.json and rerun tools/link_unit.py.")
        elif "raw bytes" in p:
            points.append(f"`{p}`. Write data as what it is (floats, ints, structs, string "
                          "literals), never as a string of escaped bytes.")
        elif "vtable" in p:
            points.append(f"`{p}`. A call through a vtable is a virtual call: declare the class "
                          "with virtual functions in the right slots; no struct of function "
                          "pointers, this-delta or hand-stored vtable pointer.")
        elif "TRandom" in p:
            points.append(f"`{p}`. Use TRandom's own functions (GetFloat, GetInt).")
        elif "extern" in p and "own" in p:
            points.append(f"`{p}`.")
        elif "build check" in p:
            points.append("The full build no longer prints both OKs. Fix that first.")
        else:
            points.append(f"`{p}`.")
    for r in res.get("review", []):
        if r.startswith("renames to add"):
            # Pairs link.json already renames (fix_labels.py did it after the
            # check ran) need nothing from the agent.
            try:
                done = json.loads((S / "wt" / jid / "link.json").read_text()).get("renames", {})
            except Exception:
                done = {}
            pairs = re.findall(r"--rename (\w+)=(\S+?)(?=\)|,|\s|$)", r)
            if pairs and all(o in done for o, _ in pairs):
                continue
            points.append(f"The checker paired some original functions with your compiled ones "
                          f"({r[len('renames to add: '):]}): if they are right, add them to link.json's "
                          "\"renames\" (original name -> your mangled name) and rerun link_unit.py.")
        elif "no unit owns" in r:
            points.append(f"{r}. Say in notes.md which functions belong to the earlier file; "
                          "a person will split the unit.")
        elif r.startswith("class ") and "defined in" in r:
            points.append(f"{r}: a class belongs in a header (its own include/game/TUnk<ADDRESS>.h "
                          "for another unit's object), not in the .cpp.")

    # A static initialiser that differs: usually its name, which GCC takes
    # from the file's first global function.
    for l in check.splitlines():
        m = re.match(r"\s+(_GLOBAL_\.I\.(\S+))\s+differs", l)
        if m:
            points.append(f"`{m.group(1)}` differs. GCC names the static initialiser after the first "
                          "global function of the file. Put your functions in the original's address "
                          "order (the unit's first address is its first function). If that first "
                          "function is not GetClass, look up the compiled names with "
                          "`build/binutils/powerpc-eabi-objdump -t` on your object and add "
                          f"`\"{m.group(1)}\": \"_GLOBAL_.I.<that name>\"` and the same for "
                          f"`_GLOBAL_.D.{m.group(2)}` to link.json's \"renames\", then rerun "
                          "link_unit.py. If the names already agree, your file has static objects "
                          "with constructors that the original's doesn't (or the reverse).")
            break

    # Classes main's headers already define (by name, with the header).
    existing = {}
    for h in (Path("/root/projects/Nicktoons_Unite_Decomp") / "include").rglob("*.h"):
        for m in re.finditer(r"^(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?\{", strip_code(h.read_text(errors="replace")), re.M):
            existing.setdefault(m.group(1), str(h.relative_to(h.parents[2])))
    seen = set()
    own = own_code(wt)
    for path, text in own.items():
        for m in re.finditer(r"^(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?\{", strip_code(text), re.M):
            name = m.group(1)
            if name in existing and existing[name] != path:
                points.append(f"{path} defines `{name}` again, but main already has it in "
                              f"{existing[name]}: include that header and use it (add members there "
                              "if you need more).")
                continue
            base = re.match(r"(TUnk[0-9A-F]{8})(?=[A-Za-z])", name)
            if base and base.group(1) in existing:
                points.append(f"{path}: `{name}` looks like a copy of `{base.group(1)}` "
                              f"({existing[base.group(1)]}): use that class instead.")
    for path, text in own.items():
        code = strip_code(text)
        for m in re.finditer(r"\bfn_[0-9A-F]{8}\b", code):
            key = ("fn", m.group(0))
            if key not in seen:
                seen.add(key)
                points.append(f"{path}: `{m.group(0)}` is used as a C++ name. C++ names never start "
                              f"with fn_: call it `Unk{m.group(0)[3:]}` with the "
                              f"`__asm__(\"{m.group(0)}\")` label, as a member of the class its r3 "
                              "is when it has one.")
        for m in re.finditer(r'__asm__\("((?!fn_|lbl_)[^"]+)"\)', text):
            key = ("lab", m.group(1))
            if key not in seen:
                seen.add(key)
                points.append(f"{path}: `__asm__(\"{m.group(1)}\")` labels a declaration with a "
                              "mangled name. Declare the real thing instead (the class with its "
                              "member, e.g. a placeholder class with `static TClass ms_oClass;`), or "
                              "use the original's fn_/lbl_ name.")
        # A class named after its constructor whose constructor is written as
        # an ordinary member function of the same address.
        for m in re.finditer(r"\bclass\s+TUnk([0-9A-F]{8})\b[^{;]*\{(.*?)\n\};", code, re.S):
            # A header comment can say the function is "not a constructor"
            # (it reads the object's fields before writing any).
            if re.search(r"\bvoid\s+Unk" + m.group(1) + r"\s*\(", m.group(2)) and \
                    not re.search(r"fn_" + m.group(1) + r"[^\n]*not a constructor|not a constructor[^\n]*fn_" + m.group(1), text):
                key = ("ctor", m.group(1))
                if key not in seen:
                    seen.add(key)
                    points.append(f"{path}: `TUnk{m.group(1)}::Unk{m.group(1)}` is the class's "
                                  "constructor (the class is named after it): declare it as "
                                  f"`TUnk{m.group(1)}(...) __asm__(\"fn_{m.group(1)}\");` and construct "
                                  "the object normally. If a member function with a flag argument "
                                  "frees the object, it is the destructor: declare `~TUnk...();` "
                                  "without a label and rename the original's function to "
                                  "`_._<length>TUnk...` with tools/rename.py.")
        for m in re.finditer(r"\b(?:class|struct)\s+(TUnk(?![0-9A-F]{8})[A-Za-z]\w*)", code):
            key = ("name", m.group(1))
            if key not in seen:
                seen.add(key)
                points.append(f"{path}: `{m.group(1)}` is a descriptive name. Unknown classes are "
                              "named after their constructor's address or their pointer's "
                              "(TUnk7F123456, TUnk80195C20), in their own header.")

    for path, text in own.items():
        code = strip_code(text)
        if re.search(r"\bstatic\s+TSTRIPPED\b|\bTSTRIPPED\s+static\b", code) and path.endswith(".cpp"):
            points.append(f"{path}: a `static TSTRIPPED` free function that only exists to make GCC emit "
                          "something (vtables, inline functions) is a stand-in, not the original's code. "
                          "Remove it and check that everything still matches: a constructor already "
                          "needs its vtables, and a vtable makes GCC write the inline functions it "
                          "points at. TSTRIPPED is for inline members of a class whose strings stay in "
                          ".rodata.")
        for m in re.finditer(r"^TSTRIPPED\s+[^;(]*?\b([\w:]+)\s*\(", code, re.M):
            if "::" not in m.group(1) and path.endswith(".cpp"):
                points.append(f"{path}: `{m.group(1)}` is a free TSTRIPPED function written only to leave "
                              "constants or strings in .rodata. Such leftovers come from inline member "
                              "functions of a class in the unit's headers: declare it `TSTRIPPED` in that "
                              "class (`UnkStripped1()`...) and define it `inline` after the class, with "
                              "the smallest body that gives the original's bytes.")
                break
        if re.search(r"\bgoto\b", code) and path.endswith(".cpp"):
            points.append(f"{path} uses `goto`. Write the control flow the way a person would "
                          "(a switch with `break` and one shared `return`, if/else, an early "
                          "return); try the natural forms until one matches.")
        if re.search(r"\bTUnk7F083F24\b", code):
            points.append(f"{path} uses `TUnk7F083F24`, which main has removed: it was a TMatrix44. "
                          "Entity slot 12 is now `virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform)` "
                          "(copy that declaration for an override), `ANTWorldEntity::Unk7F083F24()` "
                          "returns the entity's transform as a `TMatrix44` by value, and TMatrix44 has "
                          "`AsBasisVector4(BASISVECTOR_...)` / `GetTranslation()` for its rows "
                          "(include/toshi/TMatrix44.h). Never cast between the two.")
        if re.search(r"\boperator\s+new\s*\(", code) and path.startswith("include/game/"):
            points.append(f"{path} defines an `operator new`: include <new> first in the unit instead.")

    # A "view" class: a TUnk class that starts with a big padding array and
    # has a few members after it, cast from another object's pointer. (A
    # typed pointer member to a block of unknown layout is not one.)
    all_code = "\n".join(strip_code(t) for t in own.values())
    for path, text in own.items():
        if not path.startswith("include/"):
            continue
        code = strip_code(text)
        for m in re.finditer(r"\bclass\s+(TUnk\w+)\s*\{(.*?)\n\};", code, re.S):
            pad = re.search(r"TUINT8\s+m_aUnk00\[\s*(0x[0-9A-Fa-f]+|\d+)\s*\]", m.group(2))
            cast = re.search(r"(?:_cast\s*<\s*|\(\s*)(?:const\s+)?" + m.group(1) + r"\s*\*\s*[>)]", all_code)
            if pad and int(pad.group(1), 0) >= 0x40 and "virtual" not in m.group(2) and cast:
                points.append(f"{path}: `{m.group(1)}` starts with 0x{int(pad.group(1), 0):X} bytes of padding "
                              "and only names a few members after it: that is a view of another object. "
                              "Find what the pointer really is (a component's owner at 0xC is the entity: "
                              "ANTCharEntity, APlayerEntity...; a singleton's class...) and add the members "
                              "to that class's header instead.")

    # A function the unit defines, declared with its original label.
    try:
        name = json.loads((wt / "link.json").read_text())["name"]
        blk = re.search(r"^" + re.escape(name) + r":\n((?:\t.*\n)*)",
                        (wt / "config/GNOE78/splits.txt").read_text(), re.M)
        rng = re.search(r"\.vmtext\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", blk.group(1))
        lo, hi = int(rng.group(1), 16), int(rng.group(2), 16)
    except Exception:
        lo = hi = 0
    own_labels = sorted({m.group(1) for text in own.values()
                         for m in re.finditer(r'__asm__\("(fn_([0-9A-F]{8}))"\)', text)
                         if lo <= int(m.group(2), 16) < hi})
    if own_labels:
        points.append("These functions are in your own unit but declared with their original label: "
                      + ", ".join(f"`{l}`" for l in own_labels) + ". Declare them without `__asm__` "
                      "and add each to link.json's \"renames\" (original name -> the mangled name "
                      "`build/binutils/powerpc-eabi-objdump -t` shows for your object) and rename each "
                      "with `python3 tools/rename.py fn_... MANGLED`. Labels are only for other units' "
                      "functions.")

    # A new class whose constructor has the same original label as a class
    # main already declares: a duplicate of that class.
    main_ctors = {}
    for h in (Path("/root/projects/Nicktoons_Unite_Decomp") / "include").rglob("*.h"):
        for m in re.finditer(r'\b(\w+)\s*\(([^;{)]*)\)\s*__asm__\("(fn_[0-9A-F]{8})"\)', h.read_text(errors="replace")):
            main_ctors.setdefault(m.group(3), set()).add(m.group(1))
    for path, text in own.items():
        if not path.startswith("include/"):
            continue
        for cm in re.finditer(r"\bclass\s+(\w+)\b[^;{]*\{", text):
            cls = cm.group(1)
            for m in re.finditer(r'\b' + cls + r'\s*\([^;{)]*\)\s*__asm__\("(fn_[0-9A-F]{8})"\)', text):
                other = {n for n in main_ctors.get(m.group(1), ()) if n != cls and n[:1] in "AT"}
                others = sorted(n for n in other if re.search(r"\bclass\s+" + n + r"\b", "".join(
                    p.read_text(errors="replace") for p in (Path("/root/projects/Nicktoons_Unite_Decomp") / "include").rglob("*.h")
                    if m.group(1) in p.read_text(errors="replace"))))
                if others:
                    points.append(f"{path}: `{cls}`'s constructor is {m.group(1)}, the constructor of main's "
                                  f"`{others[0]}`: it is a copy of that class. Include main's header and use "
                                  f"`{others[0]}` (if its header brings strings your unit doesn't have, say so "
                                  "in your report instead of copying the class).")

    # Two declarations bound to one original label (an override with no
    # arguments plus a member with the real ones, say).
    labels, own_labels = {}, set()
    decl_rx = r'(\w+)\s*\([^;{]*?\)\s*(?:const\s*)?__asm__\("(fn_[0-9A-F]{8})"\)'
    for path, text in own.items():
        for m in re.finditer(decl_rx, re.sub(r"//[^\n]*", "", text)):
            labels.setdefault(m.group(2), set()).add(m.group(1))
            own_labels.add(m.group(2))
    # The same label under another name in a header the worker didn't
    # write (a shared slot and the worker's alias for it).
    for hp in (wt / "include").rglob("*.h"):
        rel = str(hp.relative_to(wt))
        if rel in own:
            continue
        text = hp.read_text(errors="replace")
        if not any(l in text for l in own_labels):
            continue
        for m in re.finditer(decl_rx, re.sub(r"//[^\n]*", "", text)):
            if m.group(2) in own_labels:
                labels[m.group(2)].add(m.group(1))
    two = {l: n for l, n in labels.items() if len(n) > 1}
    if two:
        points.append("One original function is declared twice under different names: "
                      + "; ".join(f"`{l}` as {', '.join(sorted(n))}" for l, n in sorted(two.items()))
                      + ". Keep one declaration. If it is a shared slot whose original reads an argument "
                      "main's declaration lacks, give the slot that argument in the shared header (and in "
                      "every override) instead.")

    # An override of a shared slot with a different argument list makes a new
    # slot instead (the shared headers' types changed after the job started).
    def arg_types(args):
        out = []
        for a in args.split(","):
            a = re.sub(r"=.*", "", a).replace("class ", "").strip()
            if not a or a == "void":
                continue
            toks = re.findall(r"[A-Za-z_]\w*|[*&]|::|[<>]", a)
            ids = [t for t in toks if re.match(r"[A-Za-z_]", t) and t not in ("const", "unsigned", "signed", "volatile")]
            if len(ids) >= 2 and re.match(r"[A-Za-z_]", toks[-1]):
                toks = toks[:-1]
            out.append("".join(toks))
        return tuple(out)
    shared_slots = {}
    for h in (Path("/root/projects/Nicktoons_Unite_Decomp") / "include/game").glob("*.h"):
        # The job's own copy of a shared header wins: a job may change a
        # base slot's arguments together with every override.
        htext = own.get("include/game/" + h.name) or h.read_text(errors="replace")
        for m in re.finditer(r"\bvirtual\s+[\w:<>*& ]+?\b(Unk[0-9A-F]{8})\s*\(([^)]*)\)", strip_code(htext)):
            shared_slots.setdefault(m.group(1), (arg_types(m.group(2)), m.group(0), h.name))
    for path, text in own.items():
        if not path.startswith("include/"):
            continue
        for m in re.finditer(r"\bvirtual\s+[\w:<>*& ]+?\b(Unk[0-9A-F]{8})\s*\(([^)]*)\)", strip_code(text)):
            s = shared_slots.get(m.group(1))
            if s and s[0] != arg_types(m.group(2)) and s[2] != Path(path).name:
                key = ("sig", m.group(1))
                if key not in seen:
                    seen.add(key)
                    points.append(f"{path}: `{m.group(0)}` overrides a shared slot with other argument "
                                  f"types than main's {s[2]} (`{s[1]}`): that makes a new slot and "
                                  "shifts the vtable. Copy main's argument list (pass the arguments "
                                  "on when you call the base).")

    # A flat placeholder of an entity parent: a class with dozens of labelled
    # virtual functions that doesn't derive from the shared entity classes.
    shared = ("ANTWorldEntity", "ANTWorldEntityAnimated", "ANTCharEntity", "AEnemy", "APlayerEntity")
    flat = []
    for path, text in own.items():
        if not path.startswith("include/"):
            continue
        code = strip_code(text)
        for m in re.finditer(r"\bclass\s+(\w+)\s*(:[^{;]*)?\{(.*?)\n\};", code, re.S):
            n = len(re.findall(r"\bvirtual\b[^;]*__asm__", m.group(3)))
            bases = m.group(2) or ""
            if n >= 60 and not any(re.search(r"\b" + b + r"\b", bases) for b in shared):
                flat.append(f"`{m.group(1)}` ({path}, {n} slots)")
    if flat:
        points.append("Flat placeholder classes copy an entity ancestor's slots: " + ", ".join(flat)
                      + ". Follow these instructions:\n\n"
                      + (S / "feedback/entity_parent.md").read_text().split("\n", 2)[2])

    # Short guesses: a function compiled to a third of the original's
    # instructions or less is a placeholder body, not the function (beam's
    # AGhostSchedule: 13 vs 429, 8 vs 207, 8 vs 344). "[as X]" lines are
    # pairing slips of --all, not the worker's function.
    short = []
    for m in re.finditer(r"^\s+(\S+)\s+differs\s+(\d+) vs (\d+) insns[^\n\[]*$", check, re.M):
        ours, orig = int(m.group(2)), int(m.group(3))
        if orig >= 40 and ours * 3 <= orig:
            short.append(f"`{m.group(1)}` ({ours} vs {orig})")
    if short:
        points.append("These functions are far shorter than the original's: " + ", ".join(short)
                      + ". A short guess is not the function. Write each one completely from the "
                      "original's asm and its m2c draft (`tools/m2c.sh fn_ADDRESS`): every branch, "
                      "call and store. If you can't finish one, don't leave a body that does "
                      "something else: declare it only, with its original label, and say in "
                      "notes.md that it is not written yet.")

    # Constants and strings the code loads with another value than the
    # original's (fncmp's $$ on an lfs/lfd or a string's addi).
    unit = next((u for u in (res.get("name"), res.get("unit")) if u and (wt / "src" / u).exists()), None)
    if unit and wt.is_dir():
        r = subprocess.run(["python3", str(S / "check_consts.py"), str(wt), unit], capture_output=True, text=True)
        vals = [l for l in r.stdout.splitlines() if " in the original, " in l]
        if vals:
            points.append("These values differ from the original's: " + "; ".join(vals) + ". Read the "
                          "original's bytes at each label (`fncmp.original_bytes`) and use exactly that "
                          "value; if the value is right, the constant only moved because the code around "
                          "it differs.")

    if points:
        print("Automatic review of your result (the checker's findings). Fix each point:\n")
        for i, p in enumerate(points, 1):
            print(f"{i}. {p}")
        print("\nKeep everything that already verifies. Rerun fncmp on every function, then "
              "`python3 configure.py && rm -f build/GNOE78/ok && ninja` (both OKs) and "
              "`python3 tools/check_link.py`. Update notes.md and end with the final report.")


if __name__ == "__main__":
    main()
