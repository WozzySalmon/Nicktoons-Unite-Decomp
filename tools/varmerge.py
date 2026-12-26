#!/usr/bin/env python3
"""Try one shared variable where a function declares the same one in several blocks.

Usage: tools/varmerge.py [--apply] [--rename | --reuse | --split | --dead | --together | --hoist] FILE...

ProDG gives every declaration its own pseudo register, so two sibling
blocks that each declare `TINT i` (or `TUnk *pProperty`) get two variables
that the register allocator places separately. When the original keeps
them in one register, the source declared one variable and reused it
(TUnk7F057970::Init: a vertex index and two material loops in one
`TINT i`; APropInteractable::Unk7F0828CC: one property pointer for five
lists, 155 -> 2 differing instructions).

For each function and each name declared two or more times with the same
scalar or pointer type (in `for` headers or as plain declarations, never
one inside the other's scope), this script declares the variable once at
the top of the function body, turns the declarations into assignments,
compiles the unit (`tools/fncmp.py FILE --all -q`) and reports the change
when a function got better and none got worse. With --apply the kept
changes stay in the file; without it the file is put back.

With --rename it tries pairs of sibling loops whose counters have the same
type but different names instead (`for (TINT i ...)`, later
`for (TINT j ...)`): the later counter is renamed to the earlier one and
declared once.

With --reuse it tries `TYPE b = <expression using a>;` where `a` (a local
or parameter of the same type) is not used after that statement: the
statement assigns to `a` and the rest of the function uses `a` for `b`
(TUnk7F1DFF10::Unk7F1E03A8: `fAlpha = fAlpha * (1.0f / 255.0f) * A`, a
variable assigned twice, so the global allocator places it).

With --split it tries `TYPE x = a OP b;` as `TYPE x = a; x OP= b;`
(the operator applied last is split off): one variable assigned twice, so
the loaded `a` and the result share a register (AAINodeHash::Hash:
`TFLOAT fYL = vPosition.z; fYL += m_fOffsetY;`, 9 -> 6 differing).

With --dead it tries `TYPE b = <expression>;` where an earlier variable
`a` of the same type is in scope and not used after that statement (and
not used around a loop the statement is in): the statement assigns to `a`
and the rest of `b`'s block uses `a` (TUnk7F21A4EC::Render: one
`TFLOAT *pFloats` for two objects' arrays, `pFloats = m_pUnk94->...` after
the first one's stores, 6 -> 0 differing).

With --together it merges every such name of a function at once (one
compile per function): the declarations at the top of the function, C
style, each one variable for all its blocks. Merging one name at a time
can be worse when the registers only come out right with all of them
(TSkeletonInstance::UpdateState: two loops' sequence, bone, key and
key-library pointers, 124 -> 0 differing only all together).

With --hoist it moves every scalar or pointer local declared inside a
nested block of a function to the top of the function (C style, in source
order; the initialiser stays where it was as an assignment), one compile
per function. That creates the pseudos earlier, which can decide
allocation ties. Names declared twice and `const` declarations are left
alone.

A change counts as better when neither a function's instruction-count gap
nor its register-blind diff (fncmp --noreg) got worse and one of them (or,
with both equal, the plain diff) went down: a plain diff can drop only
because the listings line up differently once the count changes.
Read each kept change: write the declaration where the first use is
before committing (the top of the body is only where the script puts it).
"""
import re
import subprocess
import sys

SCALARS = r"(?:TINT|TUINT|TUINT32|TINT32|TUINT16|TINT16|TUINT8|TINT8|TBOOL|TFLOAT|int|unsigned int|float|bool)"
# A scalar, or a (const) pointer to any type name.
TYPE = r"(?:const )?(?:" + SCALARS + r"|\w+(?:::\w+)*(?:<[^<>;()]*>)?) ?\*+ ?|" + SCALARS + r" "
DECL_RE = re.compile(r"(?<![\w.>:])(" + TYPE + r")(\w+)( = |;)")
FOR_RE = re.compile(r"for \((" + TYPE + r")(\w+) = ")


def scores(path):
    """{function: (instruction count gap, register-blind differ, differ)}."""
    out = subprocess.run([sys.executable, "tools/fncmp.py", path, "--all", "-q", "--noreg"],
                         capture_output=True, text=True).stdout
    result = {}
    for line in out.splitlines():
        parts = line.split()
        if not line.startswith("  ") or len(parts) < 2:
            continue
        m = re.search(r"(\d+) vs (\d+) insns, (\d+) differ", line)
        n = re.search(r"\(noreg (\d+)\)", line)
        if parts[1] in ("VERIFIED", "UNVERIFIED"):
            result[parts[0]] = (0, 0, 0)
        elif m:
            noreg = int(n.group(1)) if n else int(m.group(3))
            result[parts[0]] = (abs(int(m.group(1)) - int(m.group(2))), noreg, int(m.group(3)))
        else:
            result[parts[0]] = (999999, 999999, 999999)
    return result


MISSING = (999999, 999999, 999999)


def better_than(new, old):
    """Neither the count gap nor the register-blind diff got worse, and one
    of them (or, when both are equal, the plain diff) got better. A lower
    plain diff alone can come from the listing lining up differently once
    the instruction count changes, so it doesn't count when either of the
    first two got worse."""
    if new[0] > old[0] or new[1] > old[1]:
        return False
    return new < old


def worse_than(new, old):
    return new[0] > old[0] or new[1] > old[1] or (new[:2] == old[:2] and new[2] > old[2])


def functions(text):
    """(start, end) of each function body: '{' at column 0 to its '}'."""
    out = []
    for m in re.finditer(r"^\{\n", text, re.M):
        depth = 0
        for i in range(m.start(), len(text)):
            if text[i] == "{":
                depth += 1
            elif text[i] == "}":
                depth -= 1
                if depth == 0:
                    out.append((m.start(), i))
                    break
    return out


def scope_end(body, pos, is_for):
    """End of the scope of a declaration at pos: its for statement, or its block."""
    if is_for:
        i = body.index("(", pos)
        depth = 0
        while True:
            if body[i] == "(":
                depth += 1
            elif body[i] == ")":
                depth -= 1
                if depth == 0:
                    break
            i += 1
        j = i + 1
        while body[j] in " \n\t":
            j += 1
        if body[j] != "{":
            return body.index(";", j)
        pos = j + 1
    depth = 0
    for i in range(pos, len(body)):
        if body[i] == "{":
            depth += 1
        elif body[i] == "}":
            if depth == 0:
                return i
            depth -= 1
    return len(body)


def candidates(text):
    for start, end in functions(text):
        body = text[start:end]
        decls = {}
        for m in FOR_RE.finditer(body):
            decls.setdefault((m.group(1).strip(), m.group(2)), []).append((m.start(1), m.end(2), True, m))
        for m in DECL_RE.finditer(body):
            pre = body[max(0, m.start() - 5):m.start()]
            if pre.endswith("for (") or pre.endswith("("):
                continue  # for headers (above) and parameters
            line_start = body.rfind("\n", 0, m.start()) + 1
            if body[line_start:m.start()].strip():
                continue  # not at the start of a statement
            decls.setdefault((m.group(1).strip(), m.group(2)), []).append((m.start(1), m.end(2), False, m))
        for (typ, name), ds in decls.items():
            if len(ds) < 2:
                continue
            ds.sort()
            ends = [scope_end(body, d[3].start() if d[2] else d[0], d[2]) for d in ds]
            if any(ends[k] > ds[k + 1][0] for k in range(len(ds) - 1)):
                continue  # nested: one declaration inside the other's scope
            new = body
            for s0, e0, is_for, m in reversed(ds):
                if is_for or m.group(3) == " = ":
                    new = new[:s0] + name + new[e0:]
                else:
                    # `TYPE name;` on its own line: drop the line.
                    ls = new.rfind("\n", 0, s0)
                    le = new.index("\n", e0)
                    new = new[:ls] + new[le:]
            new = "{\n    " + typ + (" " if not typ.endswith("*") else "") + name + ";\n" + new[2:]
            yield (start, name, typ, text[:start] + new + text[end:])


def rename_candidates(text):
    """Two sibling loops whose counters have the same type but different names:
    the later loop's counter renamed to the earlier one's, both declared once."""
    for start, end in functions(text):
        body = text[start:end]
        loops = []
        for m in FOR_RE.finditer(body):
            loops.append((m.group(1).strip(), m.group(2), m, scope_end(body, m.start(), True)))
        for a in range(len(loops)):
            for b in range(a + 1, len(loops)):
                typ, name_a, ma, end_a = loops[a]
                typ_b, name_b, mb, end_b = loops[b]
                if typ != typ_b or name_a == name_b or end_a > mb.start():
                    continue
                word_b = re.compile(r"\b" + re.escape(name_b) + r"\b")
                word_a = re.compile(r"\b" + re.escape(name_a) + r"\b")
                inside = body[mb.start():end_b + 1]
                outside = body[:mb.start()] + body[end_b + 1:]
                if word_b.search(outside) or word_a.search(inside):
                    continue  # the names are used elsewhere: not a plain rename
                if any(l[1] == name_a for l in loops if l[2].start() > ma.start() and l[2] is not mb):
                    continue  # keep it to one pair at a time
                inside = word_b.sub(name_a, inside)
                inside = inside.replace("for (" + mb.group(1) + name_a + " = ", "for (" + name_a + " = ", 1)
                new = body[:mb.start()] + inside + body[end_b + 1:]
                new = new[:ma.start()] + new[ma.start():].replace(ma.group(0), "for (" + name_a + " = ", 1)
                new = "{\n    " + typ + (" " if not typ.endswith("*") else "") + name_a + ";\n" + new[2:]
                yield (start, name_a + "/" + name_b, typ, text[:start] + new + text[end:])


def reuse_candidates(text):
    """`TYPE b = <expression using a>;` where `a` has the same type and is not
    used after it: assign to `a` instead and use `a` for `b` from then on."""
    for start, end in functions(text):
        body = text[start:end]
        sig_start = text.rfind("\n", 0, text.rfind("(", 0, start)) + 1
        sig = text[sig_start:start]
        types = {}
        for m in re.finditer(r"(" + TYPE + r")(\w+)\s*[,)=]", sig):
            types[m.group(2)] = m.group(1).strip()
        for m in DECL_RE.finditer(body):
            line_start = body.rfind("\n", 0, m.start()) + 1
            if body[line_start:m.start()].strip():
                continue
            types.setdefault(m.group(2), m.group(1).strip())
        for m in DECL_RE.finditer(body):
            if m.group(3) != " = ":
                continue
            line_start = body.rfind("\n", 0, m.start()) + 1
            if body[line_start:m.start()].strip():
                continue
            typ, new_name = m.group(1).strip(), m.group(2)
            stmt_end = body.find(";\n", m.end())
            if stmt_end < 0:
                continue
            expr = body[m.end():stmt_end]
            rest = body[stmt_end:]
            if len(re.findall(r"\b" + re.escape(new_name) + r"\b", body)) != \
                    1 + len(re.findall(r"\b" + re.escape(new_name) + r"\b", rest)):
                continue  # the new name is used before its declaration
            for old in sorted(set(re.findall(r"\b([a-z]_?\w+)\b", expr))):
                if old == new_name or types.get(old) != typ:
                    continue
                if re.search(r"\b" + re.escape(old) + r"\b", rest):
                    continue  # still used later
                if re.search(r"&\s*" + re.escape(old) + r"\b", body):
                    continue  # its address is taken
                new_rest = re.sub(r"\b" + re.escape(new_name) + r"\b", old, rest)
                new = body[:m.start()] + old + " = " + expr + new_rest
                yield (start, old + "<-" + new_name, typ, text[:start] + new + text[end:])


LOOP_RE = re.compile(r"\b(for|while) \(|\bdo\b\s*\{")


def loops(body):
    """(start, end) of each loop statement in a function body."""
    out = []
    for m in LOOP_RE.finditer(body):
        if m.group(1):
            out.append((m.start(), scope_end(body, m.start(), True)))
        else:
            brace = body.index("{", m.start())
            out.append((m.start(), scope_end(body, brace + 1, False)))
    return out


def dead_candidates(text):
    """`TYPE b = <expression>;` where an earlier `TYPE a` in scope is not
    used after it: assign to `a` and use `a` for `b` in the rest of b's block."""
    for start, end in functions(text):
        body = text[start:end]
        sig_start = text.rfind("\n", 0, text.rfind("(", 0, start)) + 1
        sig = text[sig_start:start]
        decls = []
        for m in re.finditer(r"(" + TYPE + r")(\w+)\s*[,)=]", sig):
            decls.append((-1, m.group(1).strip(), m.group(2), len(body), None))
        for m in DECL_RE.finditer(body):
            line_start = body.rfind("\n", 0, m.start()) + 1
            if body[line_start:m.start()].strip():
                continue
            decls.append((m.start(), m.group(1).strip(), m.group(2), scope_end(body, m.start(), False), m))
        loop_list = loops(body)
        for pb, typ, nb, eb, mb in decls:
            if mb is None or mb.group(3) != " = ":
                continue
            stmt_end = body.find(";\n", mb.end())
            if stmt_end < 0 or stmt_end > eb:
                continue
            expr = body[mb.end():stmt_end]
            word_b = re.compile(r"\b" + re.escape(nb) + r"\b")
            for pa, ta, na, ea, ma in decls:
                if pa >= pb or ta != typ or na == nb or ea < pb:
                    continue
                word_a = re.compile(r"\b" + re.escape(na) + r"\b")
                if word_a.search(body[stmt_end:]):
                    continue  # a is still used later
                if re.search(r"&\s*" + re.escape(na) + r"\b", body):
                    continue  # its address is taken
                unsafe = False
                for ls, le in loop_list:
                    if ls < pb < le and pa < ls and word_a.search(body[ls:pb]):
                        unsafe = True  # a is used before b inside a loop around both
                if unsafe:
                    continue
                seg = word_b.sub(na, body[stmt_end:eb])
                new = body[:mb.start()] + na + " = " + expr + seg + body[eb:]
                yield (start, na + "<=" + nb, typ, text[:start] + new + text[end:])


PRECEDENCE = {"|": 1, "^": 2, "&": 3, "<<": 4, ">>": 4, "+": 5, "-": 5, "*": 6, "/": 6}


def split_point(expr):
    """(position, operator) of the top-level binary operator that is applied
    last in expr (the last one of the lowest precedence), or None when expr
    has none or has a top-level operator this doesn't split (?:, ==, && ...)."""
    depth = 0
    best = None
    i = 0
    prev = ""  # last non-space character outside brackets
    while i < len(expr):
        c = expr[i]
        two = expr[i:i + 2]
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif depth == 0:
            if two in ("&&", "||", "==", "!=", "<=", ">=", "->") or c in "?:<>=!,":
                if two == "->":
                    i += 2
                    prev = ">"
                    continue
                if two not in ("<<", ">>"):
                    return None
            op = two if two in ("<<", ">>") else c
            if op in PRECEDENCE and prev and (prev.isalnum() or prev in "_)]."):
                if best is None or PRECEDENCE[op] <= PRECEDENCE[best[1]]:
                    best = (i, op)
                i += len(op)
                prev = ""
                continue
        if not c.isspace():
            prev = c
        i += 1
    return best


def split_candidates(text):
    """`TYPE x = a OP b;` written as `TYPE x = a; x OP= b;`: the variable is
    assigned twice, so the global allocator places it and the loaded `a`
    shares its register (AAINodeHash::Hash: `fYL = vPosition.z;
    fYL += m_fOffsetY;`)."""
    for start, end in functions(text):
        body = text[start:end]
        for m in DECL_RE.finditer(body):
            if m.group(3) != " = ":
                continue
            line_start = body.rfind("\n", 0, m.start()) + 1
            indent = body[line_start:m.start()]
            if indent.strip():
                continue
            stmt_end = body.find(";\n", m.end())
            if stmt_end < 0:
                continue
            expr = body[m.end():stmt_end]
            sp = split_point(expr)
            if sp is None:
                continue
            pos, op = sp
            left, right = expr[:pos].rstrip(), expr[pos + len(op):].strip()
            if not left or not right:
                continue
            name = m.group(2)
            new = (body[:m.end()] + left + ";\n" + indent + name + " " + op + "= " + right
                   + body[stmt_end:])
            yield (start, name + " " + op + "=", m.group(1).strip(), text[:start] + new + text[end:])


def hoist_candidate(body):
    """The body with nested scalar/pointer declarations moved to the top."""
    seen = {}
    for m in DECL_RE.finditer(body):
        pre = body[max(0, m.start() - 5):m.start()]
        if pre.endswith("for (") or pre.endswith("("):
            continue
        line_start = body.rfind("\n", 0, m.start()) + 1
        if body[line_start:m.start()].strip():
            continue
        seen.setdefault(m.group(2), []).append(m)
    moves = []
    for name, ms in seen.items():
        if len(ms) != 1:
            continue
        m = ms[0]
        typ = m.group(1).strip()
        if typ.startswith("const ") and not typ.endswith("*"):
            continue
        # Nested: the block depth at the declaration is more than 1.
        depth = body[:m.start()].count("{") - body[:m.start()].count("}")
        if depth <= 1:
            continue
        moves.append(m)
    if not moves:
        return None, []
    new = body
    for m in sorted(moves, key=lambda m: m.start(), reverse=True):
        if m.group(3) == " = ":
            new = new[:m.start(1)] + m.group(2) + " = " + new[m.end():]
        else:
            ls = new.rfind("\n", 0, m.start(1))
            le = new.index("\n", m.end(2))
            new = new[:ls] + new[le:]
    decls = "".join("    " + m.group(1).strip() + (" " if not m.group(1).strip().endswith("*") else "") + m.group(2) + ";\n"
                    for m in sorted(moves, key=lambda m: m.start()))
    new = "{\n" + decls + new[2:]
    return new, [m.group(2) for m in sorted(moves, key=lambda m: m.start())]


def hoist_all(path, apply):
    original = open(path).read()
    base = scores(path)
    kept = original
    for fi in range(len(functions(kept))):
        start, end = functions(kept)[fi]
        new_body, names = hoist_candidate(kept[start:end])
        if not names:
            continue
        new = kept[:start] + new_body + kept[end:]
        open(path, "w").write(new)
        sc = scores(path)
        better = [(f, base.get(f), sc[f]) for f in sc if f in base and better_than(sc[f], base[f])]
        worse = [f for f in base if worse_than(sc.get(f, MISSING), base[f])]
        if better and not worse:
            print(path, "hoist:", " ".join(names), "BETTER", better, flush=True)
            kept = new
            base = sc
        else:
            print(path, "hoist:", " ".join(names), "no", flush=True)
    open(path, "w").write(kept if apply else original)


def merge_together(path, apply):
    """Every mergeable name of each function merged at once."""
    original = open(path).read()
    if not list(candidates(original)):
        return
    base = scores(path)
    kept = original
    for fi in range(len(functions(kept))):
        fstart = functions(kept)[fi][0]
        new = kept
        names = []
        while True:
            cs = [c for c in candidates(new) if c[0] == fstart]
            if not cs:
                break
            names.append(cs[0][1])
            new = cs[0][3]
        if len(names) < 2:
            continue  # one name: the default mode tries it
        open(path, "w").write(new)
        sc = scores(path)
        better = [(f, base.get(f), sc[f]) for f in sc if f in base and better_than(sc[f], base[f])]
        worse = [f for f in base if worse_than(sc.get(f, MISSING), base[f])]
        if better and not worse:
            print(path, "together:", " ".join(names), "BETTER", better, flush=True)
            kept = new
            base = sc
        else:
            print(path, "together:", " ".join(names), "no", flush=True)
    open(path, "w").write(kept if apply else original)


def main():
    args = sys.argv[1:]
    apply = "--apply" in args
    rename = "--rename" in args
    reuse = "--reuse" in args
    split = "--split" in args
    dead = "--dead" in args
    together = "--together" in args
    hoist = "--hoist" in args
    files = [a for a in args if a not in ("--apply", "--rename", "--reuse", "--split", "--dead", "--together", "--hoist")]
    if not files:
        sys.exit(__doc__)
    global candidates
    if rename:
        candidates = rename_candidates
    if reuse:
        candidates = reuse_candidates
    if split:
        candidates = split_candidates
    if dead:
        candidates = dead_candidates
    if together:
        for path in files:
            merge_together(path, apply)
        return
    if hoist:
        for path in files:
            hoist_all(path, apply)
        return
    for path in files:
        original = open(path).read()
        if not list(candidates(original)):
            continue
        base = scores(path)
        kept = original
        done = set()
        while True:
            todo = [c for c in candidates(kept) if (c[0], c[1], c[2]) not in done]
            if not todo:
                break
            start, name, typ, new = todo[0]
            done.add((start, name, typ))
            open(path, "w").write(new)
            sc = scores(path)
            better = [(f, base.get(f), sc[f]) for f in sc if f in base and better_than(sc[f], base[f])]
            worse = [f for f in base if worse_than(sc.get(f, MISSING), base[f])]
            if better and not worse:
                print(path, typ, name, "BETTER", better, flush=True)
                kept = new
                base = sc
                # Function offsets after this one moved: forget them.
                done = {d for d in done if d[0] <= start}
            else:
                print(path, typ, name, "no", flush=True)
        open(path, "w").write(kept if apply else original)


if __name__ == "__main__":
    main()
