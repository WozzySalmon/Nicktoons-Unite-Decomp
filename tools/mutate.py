#!/usr/bin/env python3
"""Try many small rewrites of one function, then pairs of the best ones.

Usage: tools/mutate.py UNIT FUNC ["FUNC_DEF_START("] [--top N] [-j JOBS]
                       [--pairs N] [--save DIR] [--list]
       (UNIT like game/ACrocker, FUNC the name in symbols.txt)

Each rewrite is one that has been the real answer for some function:
  share   sibling loops use one counter variable (fn_7F0A81DC)
  scope   a local's block ends right after its last use (fn_7F0777E4)
  move    a declaration or plain assignment stands earlier or later, or in
          the nested block that uses it (fn_7F0777E4's fSlope)
  split   `T x = e;` as `T x; x = e;`, and `join` the reverse (fn_7F078188)
  local   an argument, operand or returned value gets its own local
          (fn_7F078188's fPush), `inline` the reverse
  ref     a repeated `x[i]` through a reference, `unref` the reverse
  swap    `if (c) A else B` the other way round, `nest` for `a && b`
  comm    operands of + and * exchanged, comparisons turned round
  tail    the statement after an if/else written at the end of both branches
  chain   `else if` at the end of a loop as separate ifs with `continue`
          (ASSeqController)
  alias   a local used through a reference: an inline helper's parameter
          (AAIBehaviour's ClaimSlot)
  this    a `T *p = this;` local dropped (AWalker's and APopper's functions)
  init    `T x;` starting at zero, `T x = a; if (c) x = b;` as if/else
          (AMiniFleabot 0x7F0FD650, AFleabotBoss 0x7F080534)
  loop    a hand-made countdown (`do ... while (--n)`) as a plain `for`
          (Unk7F1F8870 0x7F1F8D28)
  setter  `x->m_p[i] = v;` through an inline setter, `x->m_p[i]` through an
          inline accessor (MutSetAt, MutAt: TUnk7F2220F8's SetColour)
  count   a `for` counter TUINT instead of TINT and the reverse
          (TVertexPoolResourceInterface::LockBuffer)
  guard   an `if` around nothing but a loop dropped (TUnk7F2220F8)
  member  a member object used more than once through a reference taken
          before its first use, or a base-class pointer's declaration moved
          behind that use (AWalker 0x7F0F4E30, AJellyFishHarvester
          0x7F0E6BAC: the reference is known to be a pointer, which frees
          later loads from earlier stack stores)
  early   `if (!c) { body } return x;` as `if (c) return x; body return x;`
          (or `continue` in a loop) and the reverse, `wrap` (Unk7F0B6614
          0x7F0BA764: the label it leaves keeps a register copy alive)
  spread  what follows an `if` written at the end of both its paths, also
          when it has no else (AEnemy 0x7F0C00D4: the compiler merges the
          copies late, after registers are chosen); `gather` the reverse
  twice   `TINT i = 0; for (i = 0; ...)`: the second zero becomes a copy of a
          register known to be 0 (AAINetwork 0x7F1AE040, AAIPathFinder's
          PathFindLocal_Imp); a DEADCODE, so it needs evidence
  orsplit `if (A || B) X` as `if (A) X else if (B) X`: the copies are merged
          after registers are chosen, which changes the saved registers'
          order (PathFindLocal_Imp)
  accum   `x = a + b - c;` as `x = a + b; x -= c;`
  null    `TPString8 strName;` built from an explicit null, `(TNULL)`: a zero
          stored after it is loaded again (Unk7F21C73C 0x7F21E01C)
  self    `T *p = this;` as a reference from an inline accessor, or every use
          through an inline of its own (AGoddardISD 0x7F0E966C: alias
          analysis then loses the pointer's origin; APopper 0x7F1041A0)
  ternary `T x = c ? a : b;` as if/else, also with the next statements in both
          arms (`arms`: APopper 0x7F1041A0, whose arms' tests branch in
          opposite directions)
  zero    a local set to 0 or TNULL before its real value or at the end
          (TSkeleton 0x7F2A247C, Unk7F2247B0's Unk14); needs evidence too
  dead    an unused local (16, 8 or 64 bytes) anywhere: a gap in the
          original's frame (AZombieSchedule 0x7F1C0EC0, AFloatHudElement
          0x7F01BE10); only as a marked DEADLOCAL
  oper    `v.Multiply(f)` as `v *= f` and the reverse, also Divide, Add
          and Substract (ACalamitous 0x7F119A98; Unk7F1DC898 the reverse)
  value   `T x = a; if (c) x = b; F(x);` worked out in F's argument: an
          inline helper that returns it (GetGruntType; `({ ... })` stands
          for it)
  getter  a member read or an array's address through an inline accessor
          (MutGet, MutRef and MutItems stand for them; fn_7F078188's
          GetVectors, TPlane's GetNormal), or
          all of an array's uses: the array is a T2Array (AEnemyTrigger)
  byref   a class member used once, through a reference taken just before
          (AProjectileAirBlast 0x7F1776BC: the pointer's origin is then
          known, so its loads needn't wait for earlier stack stores)
  copy    `a = b;` or `T a = b;` of a class object through a setter or an
          out-parameter getter (MutCopy, MutRead: AProjectileDoodleBob
          0x7F17D584, AProjectileGhostFist's Unk03), or by value (MutVal)
  narrow  a call's argument through an inline that converts it (MutU16,
          MutInt: Unk7F21C73C 0x7F21D8F0's pool sizes, TGUIFont's segments)
  wrap    a call statement inside an inline of its own, repeated arguments
          given once (AProjectileGhostFist: oQuat.RotateVector(oRot); the
          addresses are then formed at each use), or a test's call
          (AMiniFleabot 0x7F0FC574: more than 30 instructions before a
          `break` keep the loop from being turned round)
All are compiled with fncmp's --sweep. The singles that changed the code
without making it much worse are then tried in pairs, and while the best
result is better than the start, the search goes on from there (--rounds).

It writes nothing in the repo: --save keeps the best candidates' sources.
READ a match before using it: the rewrites are textual, so one can change
what the function does (a declaration moved across a store), `__typeof__`
stands for a type to write out, and vTmp/rTmp need real names. A local that
holds only a constant or that nothing reads falls under CLAUDE.md's rules.
"""
import argparse
import functools
import glob
import itertools
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
print = functools.partial(print, flush=True)
IDENT = r"[A-Za-z_]\w*"
TYPE = r"(?:const )?(?:unsigned )?" + IDENT + r"(?:::" + IDENT + r")*(?:<[^;=(){}]*>)?(?: const)?(?: ?[*&]+ ?| )"
DECL = re.compile(r"(" + TYPE + r")(" + IDENT + r")\s*(=\s*(.*)|\((.*)\)|(?:\[[^\]]*\])*)\s*;\s*\Z", re.S)
FOR = re.compile(r"for \((" + TYPE + r")(" + IDENT + r") = ")
KEYWORDS = {"return", "delete", "goto", "case", "else", "break", "continue", "throw", "new"}


def blank(text):
    """The text with comments and strings blanked, same length."""
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
                  lambda m: re.sub(r"[^\n]", " ", m[0]) if m[0][0] == "/" else "\"" + "_" * (len(m[0]) - 2) + "\"",
                  text, flags=re.S)


class Stmt:
    def __init__(self, kind, start, end):
        self.kind, self.start, self.end = kind, start, end
        self.blocks = []  # lists of statements (the braces' inside)
        self.spans = []  # each block's (start, end) including its braces
        self.head = None  # (start, end) of the condition


class Parser:
    def __init__(self, text):
        self.t = text
        self.bare = []  # bodies without braces

    def skip(self, i):
        while i < len(self.t) and self.t[i].isspace():
            i += 1
        return i

    def close(self, i):
        pair = {"(": ")", "{": "}", "[": "]"}
        want = [pair[self.t[i]]]
        while want:
            i += 1
            c = self.t[i]
            if c in pair:
                want.append(pair[c])
            elif c == want[-1]:
                want.pop()
        return i

    def block(self, i, end):
        out = []
        while (i := self.skip(i)) < end:
            s = self.stmt(i)
            out.append(s)
            i = s.end
        return out

    def body(self, s, i):
        i = self.skip(i)
        if self.t[i] == "{":
            e = self.close(i)
            s.blocks.append(self.block(i + 1, e))
            s.spans.append((i, e + 1))
            return e + 1
        inner = self.stmt(i)
        s.blocks.append([inner])
        self.bare.append(s.blocks[-1])
        s.spans.append((i, inner.end))
        return inner.end

    def stmt(self, i):
        t = self.t
        w = re.match(r"\w+", t[i:])
        w = w[0] if w else ""
        if t[i] == "{":
            s = Stmt("block", i, 0)
            s.end = self.body(s, i)
            return s
        if w in ("if", "for", "while", "switch"):
            s = Stmt(w, i, 0)
            p = t.index("(", i)
            e = self.close(p)
            s.head = (p + 1, e)
            s.end = self.body(s, e + 1)
            j = self.skip(s.end)
            if w == "if" and re.match(r"else\b", t[j:]):
                s.end = self.body(s, j + 4)
            return s
        if w == "do":
            s = Stmt("do", i, 0)
            e = self.body(s, i + 2)
            s.end = t.index(";", e) + 1
            return s
        m = re.match(r"(?:case\b[^:;]*(?:::[^:;]*)*|default|" + IDENT + r")\s*:(?!:)", t[i:])
        if m:
            return Stmt("label", i, i + m.end())
        j = i
        while t[j] != ";":
            j = self.close(j) + 1 if t[j] in "({[" else j + 1
        return Stmt("simple", i, j + 1)


def split_args(t, a, b):
    out, d, s = [], 0, a
    for i in range(a, b):
        if t[i] in "([{":
            d += 1
        elif t[i] in ")]}":
            d -= 1
        elif t[i] == "," and d == 0:
            out.append((s, i))
            s = i + 1
    out.append((s, b))
    return [(x + len(t[x:y]) - len(t[x:y].lstrip()), y - len(t[x:y]) + len(t[x:y].rstrip())) for x, y in out if t[x:y].strip()]


class Mutator:
    def __init__(self, body):
        self.src = body
        self.t = blank(body)
        self.p = Parser(self.t)
        self.top = self.p.block(0, len(self.t))
        self.out = []  # (label, [(start, end, text)])

    def add(self, label, *edits):
        self.out.append((label, sorted(edits)))

    def text(self, s):
        return self.src[s.start:s.end]

    def uses(self, name, a, b):
        return [a + m.start() for m in re.finditer(r"(?<![\w.])(?<!->)(?<!::)" + name + r"\b", self.t[a:b])]

    def decl(self, s):
        if s.kind != "simple":
            return None
        m = DECL.match(self.t[s.start:s.end])
        if not m or m[1].split()[0] in KEYWORDS:
            return None
        init = (s.start + m.start(4), s.start + m.end(4)) if m[4] is not None else None
        return m[1], m[2], init, m[5] is not None

    def lists(self, block=None):
        block = self.top if block is None else block
        yield block
        for s in block:
            for b in s.blocks:
                yield from self.lists(b)

    def owner(self, pos, block=None):
        """The chain of (list, index) from the top down to the statement at pos."""
        block = self.top if block is None else block
        for i, s in enumerate(block):
            if s.start <= pos < s.end:
                for b in s.blocks:
                    r = self.owner(pos, b)
                    if r:
                        return [(block, i)] + r
                return [(block, i)]
        return []

    def run(self):
        for f in ("share", "scope", "move", "split", "local", "inline", "ref", "swap", "comm", "tail", "chain", "alias", "getter", "value", "this", "self", "ternary", "oper", "init", "loop", "setter", "count", "guard", "early", "spread", "member", "twice", "orsplit", "accum", "zero", "null", "dead", "byref", "copy", "narrow", "wrap"):
            getattr(self, "do_" + f)()
        return self.out

    def do_twice(self):
        for block in self.lists():
            for s in block:
                m = re.match(r"for \((" + TYPE + r")(" + IDENT + r") = 0;", self.t[s.start:s.end]) if s.kind == "for" else None
                if m:
                    self.add(f"twice {m[2]}", (s.start, s.start + m.end(1), f"{m[1].rstrip()} {m[2]} = 0; for ("))

    def do_orsplit(self):
        for block in self.lists():
            for s in block:
                x = self.t[s.start:s.end]
                for m in re.finditer(r"\bif \(", x):
                    a = s.start + m.end()
                    d, i, ors = 1, a, []
                    while d and i < s.end:
                        c = self.t[i]
                        d += (c in "([{") - (c in ")]}")
                        if d == 1 and self.t.startswith("||", i):
                            ors.append(i)
                        i += 1
                    if not ors or self.t[i:i + 2] != " {":
                        continue
                    e = self.p.close(i + 1) + 1
                    body = self.src[i:e]
                    for o in ors:
                        left, right = self.src[a:o].strip(), self.src[o + 2:i - 1].strip()
                        for y in (0, 1):  # with and without the brackets each side had
                            if y and not (left.startswith("(") and left.endswith(")")):
                                continue
                            self.add(f"orsplit{y} {left[:24]}", (a, e, f"{left[1:-1] if y else left}){body} else if ({right}){body}"))

    def do_null(self):
        found = list(re.finditer(r"\b((?:TPString8|TPString16|TRef<\w+>) )(\w+);", self.t))
        edits = [(m.start(), m.end(), f"{m[1]}{m[2]}(TNULL);") for m in found]
        for m, e in zip(found, edits):
            self.add(f"null {m[2]}", e)
        if len(edits) > 1:
            self.add("null all", *edits)

    def do_zero(self):
        zeros = {"TFLOAT": "0.0f", "float": "0.0f"} | {t: "0" for t in ("TINT", "TUINT", "TUINT32", "TUINT8", "TUINT16", "TINT16", "TBOOL")}
        for block in self.lists():
            for s in block:
                d = self.decl(s)
                if not d or not d[2] or d[3]:
                    continue
                kind, name, (a, b) = d[0].strip(), d[1], d[2]
                z = "TNULL" if kind.endswith("*") else zeros.get(kind)
                if not z:
                    continue
                first, last, e = block[0].start, block[-1].end, self.src[a:b]
                self.add(f"zero {name}", (s.start, s.end, f"{d[0]}{name} = {z}; {name} = {e};"))
                if first < s.start:
                    self.add(f"zerotop {name}", (first, first, f"{d[0]}{name} = {z}; "), (s.start, s.end, f"{name} = {e};"))
                if last > s.end:
                    self.add(f"zeroend {name}", (last, last, f" {name} = {z};"))

    def do_dead(self):
        for block in self.lists():
            for s in block:
                if s.kind == "label":
                    continue
                for kind in ("TVector4", "TVector2", "TMatrix44"):
                    self.add(f"dead {kind}", (s.start, s.start, f"{kind} vDead{len(self.src)}_{s.start}; "))

    def do_accum(self):
        name = r"[A-Za-z_][\w.\->\[\]]*"
        for block in self.lists():
            for s in block:
                if s.kind != "simple":
                    continue
                m = re.match(r"((?:TFLOAT |TINT |TUINT |float )?)(" + name + r") = ([^;=?<>&|]+);\s*\Z", self.t[s.start:s.end])
                if not m or re.search(r"(?<![\w.>])" + re.escape(m[2]) + r"\b", m[3]):
                    continue
                e, d, ops = m[3], 0, []
                for i, c in enumerate(e):
                    d += (c in "([{") - (c in ")]}")
                    if d == 0 and 0 < i < len(e) - 1 and c in "+-" and e[i - 1] == e[i + 1] == " ":
                        ops.append(i)
                src = self.src[s.start + m.start(3):s.start + m.end(3)]
                for i in ops[-2:]:
                    if [o for o in ops if o > i]:
                        continue
                    self.add(f"accum {m[2]}", (s.start, s.end, f"{m[1]}{m[2]} = {src[:i].strip()}; {m[2]} {src[i]}= {src[i + 1:].strip()};"))

    def do_share(self):
        loops = []
        for block in self.lists():
            for s in block:
                m = FOR.match(self.t[s.start:s.end]) if s.kind == "for" else None
                if m:
                    loops.append((s, m))
        groups = {}
        for s, m in loops:
            groups.setdefault((m[1].strip(), m[2]), []).append((s, m))
        sets = [g for g in groups.values() if len(g) > 2]
        sets += [[a, b] for a, b in itertools.combinations(loops, 2) if a[1][1].strip() == b[1][1].strip()]
        sets += [[a] for a in loops]
        for g in sets:
            if any(x is not y and x.start < y.end and y.start < x.end for x, _ in g for y, _ in g):
                continue
            chains = [self.owner(s.start) for s, _ in g]
            depth = 0
            while all(len(c) > depth + 1 for c in chains) and len({(id(c[depth][0]), c[depth][1]) for c in chains}) == 1:
                depth += 1
            at = chains[0][depth][0][chains[0][depth][1]].start
            name = g[0][1][2]
            edits = [(at, at, f"{g[0][1][1].rstrip()} {name}; ")]
            for s, m in g:
                a = s.start + m.start(1)
                edits.append((a, s.start + m.end(2), name))
                if m[2] != name:
                    edits += [(u, u + len(m[2]), name) for u in self.uses(m[2], s.start + m.end(2), s.end)]
            self.add(f"share {name} ({'+'.join(m[2] for _, m in g)})", *edits)

    def do_scope(self):
        for block in self.lists():
            for a, s in enumerate(block):
                d = self.decl(s)
                if not d:
                    continue
                for b in range(a, len(block) - 1):
                    names = [self.decl(x)[1] for x in block[a:b + 1] if self.decl(x)]
                    if any(x.kind == "label" for x in block[a:b + 1]):
                        break
                    if any(self.uses(n, block[b].end, block[-1].end) for n in names):
                        continue
                    self.add(f"scope {d[1]}..{b - a}", (s.start, s.start, "{ "), (block[b].end, block[b].end, " }"))

    def writes(self, s):
        x = self.t[s.start:s.end]
        w = set(re.findall(r"(" + IDENT + r")(?:\.\w+|\[[^\]]*\])*\s*(?:[-+*/|&^]|<<|>>)?=(?!=)", x))
        w |= set(re.findall(r"(?:\+\+|--)\s*(" + IDENT + r")", x)) | set(re.findall(r"(" + IDENT + r")\s*(?:\+\+|--)", x))
        w |= set(re.findall(r"&\s*(" + IDENT + r")", x)) | set(re.findall(r"\b(" + IDENT + r")\.\w+\(", x))
        d = self.decl(s)
        return w | ({d[1]} if d else set())

    def do_move(self):
        for block in self.lists():
            for a, s in enumerate(block):
                if s.kind != "simple" or re.match(r"(?:return|break|continue|goto)\b", self.t[s.start:]):
                    continue
                txt = self.t[s.start:s.end]
                call = bool(re.search(r"\w\s*\((?!\s*T\w+\s*\))", txt))
                mem = "->" in txt or "m_" in txt or "[" in txt or "*" in txt
                names, mine = set(re.findall(IDENT, txt)), self.writes(s)
                d = self.decl(s)
                for step in (-1, 1):
                    b = a + step
                    while 0 <= b < len(block) and abs(b - a) < 12:
                        o = block[b]
                        ot = self.t[o.start:o.end]
                        if o.kind == "label" or mine & set(re.findall(IDENT, ot)) or names & self.writes(o):
                            break
                        ocall = bool(re.search(r"\w\s*\(", ot)) and not re.match(r"(?:if|for|while|switch)\s*\([^()]*\)\s*\w+ = \w+;$", ot)
                        if (call and ocall) or (mem and ocall) or (call and re.search(r"->|m_", ot)):
                            break
                        at = o.start if step < 0 else o.end
                        self.add(f"move {txt[:24]!r} {b - a:+d}", (s.start, s.end, ""), (at, at, " " + self.text(s) + " "))
                        b += step
                if d and (d[2] or not d[3]):
                    # into the one nested block that has all the uses
                    u = self.uses(d[1], s.end, block[-1].end)
                    chains = [self.owner(x) for x in u]
                    if not chains:
                        continue
                    depth = 0
                    while all(len(c) > depth + 1 for c in chains) and len({id(c[depth + 1][0]) for c in chains}) == 1:
                        depth += 1
                        inner, k = chains[0][depth]
                        if inner is not block and not any(z.kind == "label" for z in inner) and not any(x.kind in ("for", "while", "do") for c in chains[:1] for l, i in c[:depth] for x in [l[i]]):
                            for q in range(min(c[depth][1] for c in chains), -1, -1):
                                self.add(f"into {d[1]}", (s.start, s.end, ""), (inner[q].start, inner[q].start, self.text(s) + " "))

    def do_split(self):
        for block in self.lists():
            for a, s in enumerate(block):
                d = self.decl(s)
                if not d or "&" in d[0]:
                    continue
                ty, name, init, ctor = d
                if init and self.t[init[0]] != "{":
                    ty2 = ty.replace("const ", "") if "*" not in ty else ty
                    e = self.src[init[0]:init[1]]
                    self.add(f"split {name}", (s.start, s.end, f"{ty2}{name}; {name} = {e};"))
                    self.add(f"ctor {name}", (s.start, s.end, f"{ty}{name}({e});"))
                elif not init and not ctor:
                    for b in range(a + 1, len(block)):
                        o = block[b]
                        if self.uses(name, o.start, o.end):
                            m = re.match(name + r"\s*=(?!=)", self.t[o.start:o.end])
                            if o.kind == "simple" and m:
                                self.add(f"join {name}", (s.start, s.end, ""), (o.start, o.start, ty))
                            break

    def do_local(self):
        n = 0
        for block in self.lists():
            for s in block:
                if s.kind not in ("simple", "if", "switch"):
                    continue
                lo, hi = (s.start, s.end) if s.kind == "simple" else s.head
                spans = set()
                d = self.decl(s)
                for m in re.finditer(r"\(", self.t[lo:hi]):
                    p = lo + m.start()
                    before = self.t[max(lo, p - 1):p]
                    if not re.match(r"\w|>", before):
                        continue
                    spans |= set(split_args(self.t, p + 1, self.p.close(p)))
                x = self.t[lo:hi]
                for m in re.finditer(r"(?<![-<>=!])(==|!=|<=|>=| < | > )(?!=)", x):
                    for q, step in ((lo + m.start() - 1, -1), (lo + m.end(), 1)):
                        z, deep = q, 0
                        while lo <= z < hi:
                            c = self.t[z]
                            deep += step if c in "([" else -step if c in ")]" else 0
                            if deep < 0 or deep == 0 and (c in ",;?:=!" and self.t[z - 1:z + 1] != "::" and self.t[z:z + 2] != "::" or c in "&|" and self.t[z + step] == c):
                                break
                            z += step
                        u, v = (z + 1, q + 1) if step < 0 else (q, z)
                        if u < v and self.t[u:v].strip():
                            y = self.t[u:v]
                            spans.add((u + len(y) - len(y.lstrip()), v - len(y) + len(y.rstrip())))
                m = re.match(r"return\s+(.*);", x, re.S)
                if m:
                    spans.add((lo + m.start(1), lo + m.end(1)))
                m = re.match(r"[^=(]*[^=!<>+*/|&-]=\s*(.*);", x, re.S)
                if m and not d:
                    spans.add((lo + m.start(1), lo + m.end(1)))
                for a, b in sorted(spans):
                    e = self.src[a:b]
                    if not re.search(r"[A-Za-z]", e) or e.count("(") != e.count(")") or re.fullmatch(r"T(?:NULL|RUE|FALSE)|TTRUE|\"[^\"]*\"|T\w+ ?\*?", e):
                        continue
                    if re.fullmatch(r"&?\w+", e) and not e.startswith("m_") and not e.startswith("&"):
                        continue
                    n += 1
                    if d and any(z.kind == "label" for z in block):
                        continue
                    wrap = ("{ ", " }") if any(z.kind == "label" for z in block) or any(z is block for z in self.p.bare) else ("", "")
                    self.add(f"local {e[:30]}", (s.start, s.start, f"{wrap[0]}__typeof__({e}) vTmp{n} = {e}; "), (a, b, f"vTmp{n}"),
                             *([(s.end, s.end, wrap[1])] if wrap[1] else []))

    def do_inline(self):
        for block in self.lists():
            for s in block:
                d = self.decl(s)
                if not d or not d[2]:
                    continue
                u = self.uses(d[1], s.end, block[-1].end)
                e = self.src[d[2][0]:d[2][1]]
                if u and (len(u) == 1 or "&" in d[0]) and self.t[d[2][0]] != "{":
                    self.add(f"inline {d[1]}", (s.start, s.end, ""), *[(x, x + len(d[1]), f"({e})" if re.search(r"\W", e) else e) for x in u])

    def do_ref(self):
        n = 0
        for block in self.lists():
            found = {}
            for i, s in enumerate(block):
                for m in re.finditer(r"(?<![\w.>])(?:\w+(?:\.|->))*\w+\[\w+\](?:\.m_\w+)*|(?<![\w.>])(?:\w+(?:\.|->))+m_\w+(?=\.|->|\[)", self.t[s.start:s.end]):
                    found.setdefault(m[0], []).append((i, s.start + m.start(), s.start + m.end()))
            for e, at in found.items():
                if len(at) < 2 or self.decl(block[at[0][0]]) or any(z.kind == "label" for z in block):
                    continue
                n += 1
                first = block[at[0][0]].start
                self.add(f"ref {e}", (first, first, f"__typeof__({e}) &rTmp{n} = {e}; "), *[(a, b, f"rTmp{n}") for _, a, b in at])

    def do_swap(self):
        flip = {"==": "!=", "!=": "=="}
        for block in self.lists():
            for i, s in enumerate(block):
                if s.kind != "if":
                    continue
                c = self.src[s.head[0]:s.head[1]]
                m = re.fullmatch(r"([^&|=!<>]+)(==|!=)([^&|=!<>]+)", c)
                neg = m[1] + flip[m[2]] + m[3] if m else c[1:] if re.fullmatch(r"!\(.*\)", c) and self.p.close(s.head[0] + 1) == s.head[1] - 1 else f"!({c})"
                blk = lambda k: self.src[s.spans[k][0]:s.spans[k][1]]
                if len(s.blocks) == 2:
                    self.add(f"swap {c[:24]}", (s.start, s.end, f"if ({neg}) {blk(1)} else {blk(0)}"))
                    j = s.spans[0]
                elif i + 1 < len(block) and re.search(r"\b(?:return|continue|break)\b[^;{}]*;\s*\}?\s*\Z", blk(0)):
                    rest = self.src[block[i + 1].start:block[-1].end]
                    last = blk(0).strip().strip("{}").strip()
                    self.add(f"else {c[:24]}", (s.end, s.end, " else {"), (block[-1].end, block[-1].end, "}"))
                    if re.search(r"\breturn\b[^;]*;\s*\Z", rest):
                        self.add(f"flip {c[:24]}", (s.start, block[-1].end, f"if ({neg}) {{ {rest} }} {last}"))
                    if re.fullmatch(r"continue;", last):
                        self.add(f"wrap {c[:24]}", (s.start, block[-1].end, f"if ({neg}) {{ {rest} }}"))
                parts, d, k = [], 0, s.head[0]
                for q in range(*s.head):
                    d += self.t[q] in "([" 
                    d -= self.t[q] in ")]"
                    if d == 0 and self.t[q:q + 2] in ("&&", "||"):
                        parts.append((k, q, self.t[q:q + 2]))
                        k = q + 2
                parts.append((k, s.head[1], ""))
                ops = {x[2] for x in parts[:-1]}
                tx = [self.src[a:b].strip() for a, b, _ in parts]
                if ops == {"&&"} and len(s.blocks) == 1:
                    for z in range(1, len(tx)):
                        self.add(f"nest {c[:24]}", (s.start, s.end, f"if ({' && '.join(tx[:z])}) {{ if ({' && '.join(tx[z:])}) {blk(0)} }}"))
                if len(ops) == 1:
                    op = ops.pop()
                    for z in range(len(tx) - 1):
                        y = tx[:z] + [tx[z + 1], tx[z]] + tx[z + 2:]
                        self.add(f"order {c[:24]}", (*s.head, f" {op} ".join(y)))

    def do_comm(self):
        atom = r"(?:(?:\w+(?:\.|->|::))*\w+(?:\([^()]*\)|\[[^\[\]]*\])*|\d+\.\d*f)"
        turn = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}
        for m in re.finditer(r"(?<![\w.>)\]])(" + atom + r") ([+*]) (" + atom + r")(?![\w(\[.])", self.t):
            a, b = self.src[m.start(1):m.end(1)], self.src[m.start(3):m.end(3)]
            self.add(f"comm {m[0][:28]}", (m.start(), m.end(), f"{b} {m[2]} {a}"))
        for m in re.finditer(r"(?<![\w.>)\]])(" + atom + r") (<=|>=|==|!=|<|>) (" + atom + r")(?![\w(\[.])", self.t):
            a, b = self.src[m.start(1):m.end(1)], self.src[m.start(3):m.end(3)]
            self.add(f"turn {m[0][:28]}", (m.start(), m.end(), f"{b} {turn[m[2]]} {a}"))
        for m in re.finditer(r"(?<![\w.>)\]])(" + atom + r") ([-+*/|&])= ([^;=]+);", self.t):
            a = self.src[m.start(1):m.end(1)]
            self.add(f"long {m[0][:28]}", (m.start(), m.end(), f"{a} = {a} {m[2]} ({self.src[m.start(3):m.end(3)]});"))

    def do_tail(self):
        for block in self.lists():
            for i, s in enumerate(block[:-1]):
                n = block[i + 1]
                if s.kind != "if" or len(s.blocks) != 2 or n.kind != "simple" or self.decl(n):
                    continue
                x = self.text(n)
                e = [(n.start, n.end, "")]
                for a, b in s.spans:
                    e += [(b - 1, b - 1, f" {x} ")] if self.t[a] == "{" else [(a, a, "{ "), (b, b, f" {x} }}")]
                self.add(f"tail {x[:24]}", *e)


    def do_chain(self):
        # in a loop's or function's last statement: `else if` as separate ifs
        def last(block, word):
            for s in block[-1:]:
                if s.kind == "if" and len(s.blocks) == 2:
                    blk = lambda k: self.src[s.spans[k][0]:s.spans[k][1]].strip()
                    c = self.src[s.head[0]:s.head[1]]
                    inner = lambda b: b[1:-1] if b.startswith("{") else b
                    one = f"if ({c}) {{ {inner(blk(0))} {word} }} "
                    self.add(f"apart {c[:24]}", (s.start, s.end, one + inner(blk(1))))
                    rest, parts, t = s, [], ""
                    while rest.kind == "if" and len(rest.blocks) == 2:
                        a, b = rest.spans[0]
                        t += f"if ({self.src[rest.head[0]:rest.head[1]]}) {{ {inner(self.src[a:b].strip())} {word} }} "
                        nxt = rest.blocks[1]
                        if len(nxt) != 1 or self.t[rest.spans[1][0]] == "{":
                            a, b = rest.spans[1]
                            t += inner(self.src[a:b].strip())
                            rest = None
                            break
                        rest = nxt[0]
                    if rest is not None:
                        t += self.src[rest.start:rest.end]
                    self.add(f"apart all {c[:20]}", (s.start, s.end, t))
                if s.kind == "if":
                    for b in s.blocks:
                        last(b, word)
        for block in self.lists():
            for s in block:
                if s.kind in ("for", "while", "do"):
                    last(s.blocks[0], "continue;")
        last(self.top, "return;")

    def do_alias(self):
        # a local class object used through a reference (an inline's parameter)
        n = 0
        for block in self.lists():
            for i, s in enumerate(block):
                d = self.decl(s)
                if not d or "*" in d[0] or "&" in d[0] or not re.match(r"(?:const )?T(?:Vector|Matrix|Quat|Ref|PString|String|Unk)", d[0]):
                    continue
                for k in range(i + 1, len(block)):
                    u = self.uses(d[1], block[k].start, block[k].end)
                    if not u or self.decl(block[k]):
                        continue
                    n += 1
                    e = (block[k].start, block[k].start, f"__typeof__({d[1]}) &rTmp{900 + n} = {d[1]}; ")
                    self.add(f"alias {d[1]} once", e, *[(x, x + len(d[1]), f"rTmp{900 + n}") for x in u])
                    v = [x for x in self.uses(d[1], block[k].start, block[-1].end)]
                    if len(v) > len(u):
                        self.add(f"alias {d[1]} on", e, *[(x, x + len(d[1]), f"rTmp{900 + n}") for x in v])

    def do_getter(self):
        # a member read, or an array's address, through an inline accessor
        for m in re.finditer(r"(?<![\w.&>])(?:(?:\w+(?:->|\.))*m_\w+)(?!\w)(?!\s*(?:[-+*/|&^]|<<|>>)?=(?!=))(?!\s*(?:\+\+|--|\())", self.t):
            nxt = self.t[m.end():m.end() + 2]
            if nxt[:1] == "[" and nxt != "[]":
                z = self.p.close(m.end())
                self.add(f"At {m[0]}", (m.end(), m.end() + 1, ".At("), (z, z + 1, ")"))
            if nxt[:1] == ".":
                continue
            f = "MutItems" if nxt[:1] == "[" else "MutGet"
            if self.t[:m.start()].rstrip()[-2:] in ("++", "--"):
                continue
            self.add(f"{f} {m[0]}", (m.start(), m.end(), f"{f}({m[0]})"))
        refs = {}
        for m in re.finditer(r"(?<![\w.&>])(?:(?:\w+(?:->|\.))*m_[A-Za-z]\w*)(?=\s*[,.)])(?!\s*\.\w+\()", self.t):
            refs.setdefault(m[0], []).append((m.start(), m.end()))
        for x, at in refs.items():  # an accessor that returns a reference (TPlane::GetNormal)
            for a, b in at if len(at) > 1 else []:
                self.add(f"MutRef {x}", (a, b, f"MutRef({x})"))
            self.add(f"MutRef all {x}", *[(a, b, f"MutRef({x})") for a, b in at])
        arrays = {}
        for m in re.finditer(r"(?<![\w.&>])((?:\w+(?:->|\.))*\w+)\[", self.t):
            if m[1] not in ("delete", "new"):
                arrays.setdefault(m[1], []).append((m.start(1), m.end(1)))
        for x, at in arrays.items():  # a plain array that is a T2Array in the original
            self.add(f"T2Array {x}", *[(a, b, f"MutItems({x})") for a, b in at])
        if len(arrays) > 1:
            self.add("T2Array all", *[(a, b, f"MutItems({x})") for x, at in arrays.items() for a, b in at])
        for m in re.finditer(r"\.At\(", self.t):
            z = self.p.close(m.end() - 1)
            self.add(f"index {self.t[m.end():z][:20]}", (m.start(), m.end(), "["), (z, z + 1, "]"))


    def do_this(self):
        # `T *p = this;` dropped (AWalker 0x7F0F3AF4), or made in each block
        for block in self.lists():
            for i, s in enumerate(block):
                d = self.decl(s)
                if not d or not d[2] or not re.fullmatch(r"(?:static_cast<[^<>]*>\()?this\)?", self.t[d[2][0]:d[2][1]].strip()):
                    continue
                u = self.uses(d[1], s.end, block[-1].end)
                e = [(s.start, s.end, "")]
                for x in u:
                    y = x + len(d[1])
                    e.append((x, y + 2, "") if self.t[y:y + 2] == "->" else (x, y, "this"))
                self.add(f"this {d[1]}", *e)
                self.add(f"this-> {d[1]}", (s.start, s.end, ""), *[(x, x + len(d[1]), "this") for x in u])
                first = {}
                for k in range(i + 1, len(block)):
                    for b, sp in zip(block[k].blocks, block[k].spans):
                        if self.t[sp[0]] == "{" and self.uses(d[1], *sp):
                            first[sp[0]] = self.text(s)
                    if block[k].head and self.uses(d[1], *block[k].head) or not block[k].blocks and self.uses(d[1], block[k].start, block[k].end):
                        first = {}
                        break
                if first:
                    self.add(f"this in blocks {d[1]}", (s.start, s.end, ""), *[(a + 1, a + 1, " " + t) for a, t in first.items()])

    def do_self(self):
        # `T *p = this;` as a reference an inline accessor returns, or every
        # use of p through an inline of its own (a base class's getters)
        for block in self.lists():
            for s in block:
                d = self.decl(s)
                if not d or not d[2] or "*" not in d[0]:
                    continue
                if not re.fullmatch(r"(?:static_cast<[^<>]*>\()?this\)?", self.t[d[2][0]:d[2][1]].strip()):
                    continue
                ty = d[0].replace("*", "").strip()
                me = f"static_cast<{ty} *>(this)"
                u = self.uses(d[1], s.end, block[-1].end)
                ref, call = [], []
                for x in u:
                    y = x + len(d[1])
                    arrow = self.t[y:y + 2] == "->"
                    ref.append((x, y + 2, f"r{d[1]}.") if arrow else (x, y, f"(&r{d[1]})"))
                    call.append((x, y, f"MutSelfP<{ty}>({me})"))
                self.add(f"selfref {d[1]}", (s.start, s.end, f"{ty} &r{d[1]} = MutSelf<{ty}>(*{me});"), *ref)
                self.add(f"selfcalls {d[1]}", (s.start, s.end, ""), *call)
                for x, y, t in call:
                    self.add(f"selfcall {d[1]}@{x}", (x, y, t))

    def do_ternary(self):
        # `T x = c ? a : b;` as an if/else, also with the next statement (or
        # two) worked out in both arms (APopper 0x7F1041A0: each arm tests
        # its own result; the compiler merges the halves)
        for block in self.lists():
            for i, s in enumerate(block):
                d = self.decl(s)
                if d and d[2]:
                    e = self.src[d[2][0]:d[2][1]]
                    q = [k for k in self.top_level(self.t, d[2][0], d[2][1], "?")]
                    c = [k for k in self.top_level(self.t, d[2][0], d[2][1], ":")]
                    if len(q) != 1 or len(c) != 1:
                        continue
                    k, l = q[0], c[0]
                    cond, one, two = self.src[d[2][0]:k].strip(), self.src[k + 1:l].strip(), self.src[l + 1:d[2][1]].strip()
                    arms = [f"{d[1]} = {one};", f"{d[1]} = {two};"]
                    head = f"{d[0]}{d[1]}; "
                    ends = s
                elif s.kind == "if" and len(s.blocks) == 2 and len(s.blocks[1]) == 1 and s.blocks[1][0].kind != "if":
                    cond = self.src[s.head[0]:s.head[1]]
                    arms = [" ".join(self.text(x) for x in b) for b in s.blocks]
                    head = ""
                else:
                    continue
                if head:
                    self.add(f"ternary {d[1]}", (s.start, s.end, f"{head}if ({cond}) {arms[0]} else {arms[1]}"))
                for n in (1, 2, 3):
                    rest = block[i + 1:i + 1 + n]
                    if len(rest) < n or any(x.kind == "label" for x in rest):
                        break
                    # declarations the later code needs stay in front
                    decls = [x for x in rest if self.decl(x) and not self.decl(x)[2] and not self.decl(x)[3]]
                    code = [x for x in rest if x not in decls]
                    if not code or any(self.decl(x) for x in code):
                        continue
                    both = " ".join(self.text(x) for x in code)
                    pre = " ".join(self.text(x) for x in decls)
                    self.add(f"arms{n} {cond[:20]}", (s.start, rest[-1].end,
                             f"{head}{pre} if ({cond}) {{ {arms[0]} {both} }} else {{ {arms[1]} {both} }}"))

    @staticmethod
    def top_level(t, a, b, ch):
        d = 0
        for i in range(a, b):
            if t[i] in "([{":
                d += 1
            elif t[i] in ")]}":
                d -= 1
            elif t[i] == ch and d == 0 and t[i - 1:i + 1] != "::" and t[i:i + 2] != "::":
                yield i

    def do_loop(self):
        # `n = c; do { ... } while (--n);`, with or without `if (c > 0)` round
        # it, as `for (TINT j = 0; j < c; j++) { ... }` (Unk7F1F8870)
        for block in self.lists():
            for i, s in enumerate(block):
                if s.kind != "do" or not i:
                    continue
                w = re.search(r"while \((?:--(\w+)(?: != 0| > 0)?|(\w+) != 0)\);\Z", self.t[s.start:s.end])
                if not w:
                    continue
                n = w[1] or w[2]
                k = next((q for q in range(i - 1, -1, -1) if re.match(r"(?:\w+ )?" + n + r" = ", self.t[block[q].start:block[q].end])), None)
                if k is None:
                    continue
                c = re.search(r"= (.*);\Z", self.src[block[k].start:block[k].end], re.S)
                body = s.blocks[0]
                e = [(block[k].start, block[k].end, "")]
                if w[2]:  # `n--;` as the last statement of the body
                    if not body or not re.match(r"(?:" + n + r"--|--" + n + r");", self.t[body[-1].start:body[-1].end]):
                        continue
                    e.append((body[-1].start, body[-1].end, ""))
                a, b = s.spans[0]
                if any(a < u < b for u in self.uses(n, a, body[-1].start if w[2] else b)):
                    continue
                self.add(f"loop {n}", *e, (s.start, a, f"for (TINT jTmp = 0; jTmp < {c[1]}; jTmp++) "), (b, s.end, ""))

    def do_setter(self):
        # an element stored or read through an inline of its owner
        sets, gets = {}, {}
        for block in self.lists():
            for s in block:
                m = s.kind == "simple" and re.match(r"((?:\w+(?:->|\.))*\w+)\[", self.t[s.start:s.end])
                if not m or m[1] in ("delete", "new"):
                    continue
                z = self.p.close(s.start + m.end() - 1)
                r = re.match(r"\s*=\s*(?!=)", self.t[z + 1:s.end])
                if r:
                    sets.setdefault(m[1], []).append((s.start, s.end, f"MutSetAt({m[1]}, {self.src[s.start + m.end():z]}, {self.src[z + 1 + r.end():s.end - 1]});"))
        for x, e in sets.items():
            self.add(f"setter {x}", *e)
            for one in e if len(e) > 1 else []:
                self.add(f"setter one {x}", one)
        for m in re.finditer(r"(?<![\w.&>])((?:\w+(?:->|\.))+\w+)\[", self.t):
            z = self.p.close(m.end() - 1)
            gets.setdefault(m[1], []).append((m.start(), z + 1, f"MutAt({m[1]}, {self.src[m.end():z]})"))
        for x, e in gets.items():
            self.add(f"setter get {x}", *e)
            for one in e if 1 < len(e) < 12 else []:
                self.add(f"setter get one {x}", one)

    def do_count(self):
        found = []
        for m in re.finditer(r"\bfor \((TINT|TUINT|int|TINT32|TUINT32) ", self.t):
            new = {"TINT": "TUINT", "int": "TUINT", "TINT32": "TUINT", "TUINT": "TINT", "TUINT32": "TINT"}[m[1]]
            found.append((m.start(1), m.end(1), new))
            self.add(f"count {self.src[m.end():m.end() + 12]}", found[-1])
        if len(found) > 1:
            self.add("count all", *found)

    def do_guard(self):
        for block in self.lists():
            for s in block:
                m = re.match(r"if \(", self.t[s.start:s.end])
                if not m or len(s.blocks) != 1 or len(s.blocks[0]) != 1 or s.blocks[0][0].kind not in ("for", "while"):
                    continue
                b = s.blocks[0][0]
                self.add(f"guard {self.src[s.start:s.start + 24]}", (s.start, b.start, ""), (b.end, s.end, ""))

    def do_init(self):
        # `T x;` starting at zero (AMiniFleabot's fAlpha), and
        # `T x = a; if (c) x = b;` as an if/else (AFleabotBoss's fSpeed)
        zero = {"TFLOAT": "0.0f", "TINT": "0", "TUINT": "0", "TBOOL": "TFALSE"}
        for block in self.lists():
            for i, s in enumerate(block):
                d = self.decl(s)
                if not d or d[3]:
                    continue
                ty = d[0].strip()
                if not d[2] and "[" not in self.t[s.start:s.end] and (ty in zero or ty.endswith("*")):
                    self.add(f"init {d[1]}", (s.end - 1, s.end, f" = {zero.get(ty, 'TNULL')};"))
                n = block[i + 1] if i + 1 < len(block) else None
                if not d[2] or not n or n.kind != "if" or len(n.blocks) != 1 or len(n.blocks[0]) != 1 or self.uses(d[1], *n.head):
                    continue
                x = n.blocks[0][0]
                if x.kind == "simple" and re.match(d[1] + r"\s*=(?!=)", self.t[x.start:x.end]):
                    e = self.src[d[2][0]:d[2][1]]
                    self.add(f"ifelse {d[1]}", (s.start, s.end, f"{d[0].replace('const ', '')}{d[1]};"), (n.end, n.end, f" else {d[1]} = {e};"))
        for m in re.finditer(r"\?", self.t):  # f(c ? -x : x) with x changed in an if
            q = re.match(r"\? -(\w+) : (\w+)\)", self.t[m.start():])
            if q and q[1] == q[2]:
                o = self.owner(m.start())[-1]
                st = o[0][o[1]]
                k = max(self.t.rfind("(", 0, m.start()), self.t.rfind(",", 0, m.start())) + 1
                self.add(f"negate {q[1]}", (st.start, st.start, f"if ({self.src[k:m.start()].strip()}) {q[1]} = -{q[1]}; "), (k, m.start() + q.end() - 1, q[1]))

    def do_member(self):
        # `m_x.F() ... m_x.G()` as `T &r = m_x; r.F() ... r.G()`, the reference
        # standing before the first use or up to three statements earlier
        names = {}
        for m in re.finditer(r"(?<![\w.>:])((?:\w+->)?m_\w+)(?=\.\w)", self.t):
            names.setdefault(m[1], []).append(m)
        for n, (name, hits) in enumerate(names.items()):
            if len(hits) < 2:
                continue
            base = name.split("->")[0] if "->" in name else None
            for first in range(min(len(hits) - 1, 4)):
                use = hits[first:]
                chain = self.owner(use[0].start())
                for block, i in chain:
                    st = block[i]
                    inside = [m for m in use if m.start() < block[-1].end]
                    if len(inside) < 2 or st.kind == "label":
                        continue
                    for back in range(0, 4):
                        if i - back < 0 or any(x.kind == "label" for x in block[i - back:i]):
                            break
                        if base and any(self.decl(x) and self.decl(x)[1] == base for x in block[i - back:i]):
                            break
                        at = block[i - back].start
                        self.add(f"member {name} {first}-{back}", (at, at, f"__typeof__({name}) &rMember{n} = {name}; "),
                                 *[(m.start(1), m.end(1), f"rMember{n}") for m in inside])

    def do_early(self):
        def neg(c):
            c = c.strip()
            if c.startswith("!(") and self_close(c, 1) == len(c) - 1:
                return c[2:-1]
            return f"!({c})"

        def self_close(c, i):
            depth = 0
            for k in range(i, len(c)):
                depth += (c[k] == "(") - (c[k] == ")")
                if depth == 0:
                    return k
            return -1

        def inner(span):
            x = self.src[span[0]:span[1]].strip()
            return x[1:-1] if x.startswith("{") else x

        def visit(block, end, word):
            # end: control reaches the function's or loop body's end after it
            for i, s in enumerate(block):
                if s.kind != "if" or len(s.blocks) != 1:
                    continue
                c, rest = self.src[s.head[0]:s.head[1]], block[i + 1:]
                x = self.text(rest[0]) if rest else word if end else ""
                if len(rest) <= 1 and re.match(r"(return|continue|break)\b", x) and len(s.blocks[0]) > 0 \
                        and not re.match(r"(return|continue|break)\b", self.text(s.blocks[0][0])):
                    self.add(f"early {c[:24]}", (s.start, s.end, f"if ({neg(c)}) {x} {inner(s.spans[0])}"))
                b = s.blocks[0]
                if len(b) == 1 and rest and re.match(r"(return|continue)\b", self.text(b[0])):
                    x = self.text(b[0])
                    last = self.text(rest[-1])
                    if last == x and len(rest) > 1:
                        self.add(f"wrap {c[:24]}", (s.start, rest[0].start, f"if ({neg(c)}) {{ "), (rest[-1].start, rest[-1].start, "} "))
                    elif end and x == word and not re.match(r"(return|continue)\b", last):
                        self.add(f"wrap {c[:24]}", (s.start, rest[0].start, f"if ({neg(c)}) {{ "), (rest[-1].end, rest[-1].end, " }"))
            for i, s in enumerate(block):
                for b in s.blocks:
                    if s.kind in ("for", "while", "do"):
                        visit(b, True, "continue;")
                    else:
                        visit(b, end and i == len(block) - 1 and s.kind == "if", word)

        visit(self.top, True, "return;")

    def do_spread(self):
        for block in self.lists():
            for i, s in enumerate(block):
                if s.kind != "if":
                    continue
                for n in range(1, 5):
                    rest = block[i + 1:i + 1 + n]
                    if len(rest) < n:
                        break
                    if n < 4 and i + 1 + n != len(block) and (n > 1 or any(self.decl(x) for x in rest)):
                        continue
                    if len(s.blocks) == 2 and n == 1 and rest[0].kind == "simple":
                        continue  # do_tail's
                    if any(x.kind in ("for", "while", "do", "switch") for x in rest):
                        break
                    x = self.src[rest[0].start:rest[-1].end]
                    e = [(rest[0].start, rest[-1].end, "")]
                    for a, b in s.spans:
                        e += [(b - 1, b - 1, f" {x} ")] if self.t[a] == "{" else [(a, a, "{ "), (b, b, f" {x} }}")]
                    if len(s.blocks) == 1:
                        a, b = s.spans[0]
                        e = e[:1] + [(s.end - 1, s.end, f" {x} }} else {{ {x} }}") if self.t[a] == "{" else (b, b, f" {x} }} else {{ {x} }}")]
                        if self.t[a] != "{":
                            e.append((a, a, "{ "))
                    self.add(f"spread{n} {self.src[s.head[0]:s.head[1]][:20]}", *e)
                if len(s.blocks) == 2 and all(s.blocks) and all(b[-1].kind == "simple" for b in s.blocks):
                    x, y = (b[-1] for b in s.blocks)
                    if self.text(x) == self.text(y) and all(len(b) > 1 for b in s.blocks):
                        self.add(f"gather {self.text(x)[:24]}", (x.start, x.end, ""), (y.start, y.end, ""), (s.end, s.end, " " + self.text(x)))

    def do_oper(self):
        # an engine vector's named function against its operator, both ways
        ops = {"Multiply": "*=", "Divide": "/=", "Add": "+=", "Substract": "-="}
        found = []
        for m in re.finditer(r"(?<![\w.>])((?:\w+(?:->|\.))*\w+)\.(Multiply|Divide|Add|Substract)\(", self.t):
            z = self.p.close(m.end() - 1)
            if len(split_args(self.t, m.end(), z)) == 1 and self.t[z + 1:z + 2] == ";":
                found.append([(m.end(1), m.end(), f" {ops[m[2]]} "), (z, z + 1, "")])
        for m in re.finditer(r"(?<![\w.>)\]])((?:\w+(?:->|\.))*v[A-Z]\w*) ([-+*/])= ([^;=]+);", self.t):
            name = {b[0]: a for a, b in ops.items()}[m[2]]
            found.append([(m.end(1), m.start(3), f".{name}("), (m.end(3), m.end(3), ")")])
        for e in found:
            self.add(f"oper {self.t[e[0][0]:e[0][1]].strip()}", *e)
        if len(found) > 1:
            self.add("oper all", *[x for e in found for x in e])

    def do_byref(self):
        n = 0
        for block in self.lists():
            for i, s in enumerate(block):
                if s.kind not in ("simple", "if"):
                    continue
                lo, hi = (s.start, s.end) if s.kind == "simple" else s.head
                for m in re.finditer(r"(?<![\w.&>])((?:\w+(?:->|\.))*m_[voq][A-Z]\w*|(?:\w+(?:->|\.))*m_mtx\w*)(?!\s*=[^=])(?![\w\[(])", self.t[lo:hi]):
                    for back in range(0, 3):
                        if i - back < 0 or any(x.kind == "label" for x in block[i - back:i + 1]):
                            break
                        n += 1
                        at = block[i - back].start
                        self.add(f"byref {m[1]} -{back}", (at, at, f"const __typeof__({m[1]}) &rRef{n} = {m[1]}; "),
                                 (lo + m.start(1), lo + m.end(1), f"rRef{n}"))

    def do_copy(self):
        for block in self.lists():
            for s in block:
                if s.kind != "simple":
                    continue
                d = self.decl(s)
                if d and d[2] and re.match(r"(?:const )?T(?:Vector|Matrix|Quat|Plane|PString)", d[0]) and "&" not in d[0] and "*" not in d[0]:
                    b, e = d[2]
                    t = d[0].replace("const ", "").strip()
                    r = self.src[b:e]
                    self.add(f"copy set {d[1]}", (s.start, s.end, f"{t} {d[1]}; MutCopy({d[1]}, {r});"))
                    self.add(f"copy read {d[1]}", (s.start, s.end, f"{t} {d[1]}; MutRead({r}, {d[1]});"))
                    self.add(f"copy val {d[1]}", (b, e, f"MutVal({r})"))
                    continue
                m = re.match(r"((?:\w+(?:->|\.))*(?:m_)?[voq][A-Z]\w*) = (.*);\Z", self.t[s.start:s.end], re.S)
                if m and not d:
                    r = self.src[s.start + m.start(2):s.start + m.end(2)]
                    self.add(f"copy set {m[1]}", (s.start, s.end, f"MutCopy({m[1]}, {r});"))
                    self.add(f"copy read {m[1]}", (s.start, s.end, f"MutRead({r}, {m[1]});"))
                    self.add(f"copy val {m[1]}", (s.start + m.start(2), s.start + m.end(2), f"MutVal({r})"))

    def calls(self, lo, hi):
        for m in re.finditer(r"(?<![\w])((?:\w+(?:->|\.|::)|\w+\(\)(?:->|\.))*)(\w+)\(", self.t[lo:hi]):
            if m[2] in KEYWORDS or m[2] in ("if", "while", "for", "switch", "sizeof", "__typeof__") or m[2].startswith("Mut") or re.match(r"T[A-Z]\w+\Z|T[A-Z]+\Z", m[2]) and not m[1]:
                continue
            p = lo + m.end() - 1
            yield lo + m.start(), p, self.p.close(p), m[1], m[2]

    def do_narrow(self):
        for block in self.lists():
            for s in block:
                if s.kind not in ("simple", "if"):
                    continue
                lo, hi = (s.start, s.end) if s.kind == "simple" else s.head
                for a, p, z, obj, fn in self.calls(lo, hi):
                    if z <= p + 1:
                        continue
                    for u, v in split_args(self.t, p + 1, z):
                        e = self.src[u:v]
                        if not e.strip() or re.match(r'[&"*]|T(?:NULL|TRUE|FALSE)\b|-?[\d.]+f\Z', e):
                            continue
                        for f in ("MutU16", "MutInt", "MutVal"):
                            self.add(f"narrow {f} {e[:20]}", (u, v, f"{f}({e})"))

    def do_wrap(self):
        n = 0
        for block in self.lists():
            for s in block:
                if s.kind not in ("simple", "if"):
                    continue
                lo, hi = (s.start, s.end) if s.kind == "simple" else s.head
                for a, p, z, obj, fn in self.calls(lo, hi):
                    whole = s.kind == "simple" and a == s.start and self.t[z + 1:s.end].strip() == ";"
                    names, ps, args, call = {}, [], [], []
                    for u, v in split_args(self.t, p + 1, z) if z > p + 1 else []:
                        e = self.src[u:v]
                        if re.match(r'-?[\d.]+f?\Z|0x\w+\Z|T(?:NULL|TRUE|FALSE)\Z|"', e.strip()):
                            call.append(e)
                            continue
                        if e not in names:
                            k = len(names)
                            names[e] = f"a{k}"
                            # an lvalue goes by reference, a value by copy
                            ref = bool(re.fullmatch(r"(?:\w+(?:->|\.))*\w+", e.strip()))
                            ps.append((f"class A{k}", f"A{k} {'&' if ref else ''}a{k}"))
                            args.append(e)
                        call.append(names[e])
                    static = obj.endswith("::")
                    if not static and obj:
                        o = self.src[a:a + len(obj)].rstrip(".->")
                        arrow = obj.endswith("->")
                        if arrow:
                            ps.insert(0, ("class O", "O *a_pObj"))
                        else:
                            ps.insert(0, ("class O", "O &a_rObj"))
                        args.insert(0, o)
                        head = "a_pObj->" if arrow else "a_rObj."
                    elif static:
                        head = obj
                    else:
                        ps.insert(0, ("class O", "O *a_pObj"))
                        args.insert(0, "this")
                        head = "a_pObj->"
                    if not ps:
                        continue
                    n += 1
                    ret = "void" if whole else "TINT"
                    kinds = ("void",) if whole else ("TINT",) if s.kind == "if" else ()
                    for ret in kinds:
                        h = f"template <{', '.join(x for x, _ in ps)}> static inline {ret} MutWrap{n}({', '.join(y for _, y in ps)}) {{ {'' if whole else 'return '}{head}{fn}({', '.join(call)}); }}"
                        self.add(f"wrap {fn}", (0, 0, f"/*@HELP {h} HELP@*/"), (a, z + 1, f"MutWrap{n}({', '.join(args)})"))

    def do_value(self):
        # `T x = a; if (c) x = b; F(x);` as F(({ ...; x; })): an inline helper
        # that works the value out
        for block in self.lists():
            for i, s in enumerate(block):
                d = self.decl(s)
                if not d or "&" in d[0] or d[3]:
                    continue
                for k in range(i + 1, min(i + 5, len(block))):
                    o = block[k]
                    mid = block[i + 1:k]
                    if any(x.kind not in ("simple", "if") or not self.uses(d[1], x.start, x.end) for x in mid):
                        break
                    lo, hi = s.start, o.start
                    zone = (o.start, o.end) if o.kind == "simple" else o.head if o.head and o.kind in ("if", "switch") else None
                    u = self.uses(d[1], o.start, o.end)
                    if not zone or len(u) != 1 or self.uses(d[1], o.end, block[-1].end) or not zone[0] <= u[0] < zone[1]:
                        continue
                    if re.match(r"\s*(?:[-+*/|&]?=(?!=)|\+\+|--)", self.t[u[0] + len(d[1]):]):
                        continue
                    self.add(f"value {d[1]}", (lo, hi, ""), (u[0], u[0] + len(d[1]), "({ " + self.src[lo:hi].strip() + f" {d[1]}; }})"))


HELPERS = """template <class T> static inline T *MutItems(T *a_p) { return a_p; }
template <class T> static inline T &MutSelf(T &a_r) { return a_r; }
template <class T> static inline T *MutSelfP(T *a_p) { return a_p; }
template <class T> static inline const T &MutRef(const T &a_r) { return a_r; }
template <class T> static inline T &MutRef(T &a_r) { return a_r; }
template <class T> static inline T MutGet(const T &a_r) { return a_r; }
template <class T, class U> static inline void MutSetAt(T *const &a_r, int a_i, U a_v) { a_r[a_i] = a_v; }
template <class T> static inline T &MutAt(T *const &a_r, int a_i) { return a_r[a_i]; }
template <class T, class U> static inline void MutSetAt(T &a_r, int a_i, U a_v) { a_r[a_i] = a_v; }
template <class T, class U> static inline void MutCopy(T &a_rOut, const U &a_rcIn) { a_rOut = a_rcIn; }
template <class T, class U> static inline void MutRead(const U &a_rcIn, T &a_rOut) { a_rOut = a_rcIn; }
template <class T> static inline T MutVal(T a_v) { return a_v; }
static inline unsigned short MutU16(int a_i) { return (unsigned short)a_i; }
static inline int MutInt(int a_i) { return a_i; }
"""
USES_HELPERS = re.compile(r"\bMut[A-Z]\w*\(|/\*@HELP ")


def apply(body, edits):
    out, at = [], 0
    for a, b, x in sorted(edits, key=lambda e: (e[0], e[1])):
        if a < at:
            return None
        out += [body[at:a], x]
        at = b
    return "".join(out) + body[at:]


def with_helpers(text, begin):
    """Puts HELPERS in front of the definition whose body starts at begin."""
    at = text.rfind("\n\n", 0, begin) + 2
    own = re.findall(r"/\*@HELP (.*?) HELP@\*/", text[at:], re.S)
    rest = re.sub(r"/\*@HELP .*? HELP@\*/", "", text[at:], flags=re.S)
    return text[:at] + HELPERS + "".join(h + "\n" for h in own) + rest


def find_start(unit, func):
    text = (ROOT / f"src/{unit}.cpp").read_text()
    name = None
    for f in glob.glob(str(ROOT / "include/*/*.h")) + [str(ROOT / f"src/{unit}.cpp")]:
        m = re.search(r"([~\w]+)\([^;{]*?\)[\w\s]*__asm__\(\"" + re.escape(func) + r"\"\)", re.sub(r"//[^\n]*", "", open(f).read()))
        if m:
            name = m[1]
    if name is None:
        if m := re.match(r"_(_|\._)(\d+)(\w+)", func):
            c = m[3][: int(m[2])]
            name = ("~" if m[1] == "._" else "") + c
        else:
            name = func.split("__")[0]
    hits = [m for m in re.finditer(r"^(?![\s/#}])[^\n;]*?(?:::|\b)" + re.escape(name) + r"\(", text, re.M)
            if 0 <= text.find("{", m.end()) and not 0 <= text.find(";", m.end()) < text.find("{", m.end())]
    if m := re.search(r"__(?:C)?(\d+)(\w+)", func):  # the class, when the name says it
        c = m[2][: int(m[1])]
        hits = [h for h in hits if c + "::" in h[0]] or hits
    if len(hits) > 1:  # overloads: the one whose body the symbol's code comes from
        code = blank(text)
        cut = []
        for h in hits:
            i = code.index("{", h.start())
            cut.append(text[:i] + "{ ((void (*)())0)(); " + text[i + 1:])
        res = sweep(unit, func, [text, *cut], 8)
        hits = [h for h, r in zip(hits, res[1:]) if r != res[0]]
    return hits[0].start() if len(hits) == 1 else None


def trim(text, start, stop):
    """The source without the other functions' bodies, to compile faster.

    Definitions at the start of a line that aren't inline or templates go
    (static ones become declarations); what comes after the function too."""
    t = blank(text)
    out, at = [], 0
    for m in re.finditer(r"^(?!inline|template|static inline|extern|class|struct|enum|union|typedef|namespace|#|\s|[{}])[^\n;{}=]*\([^;{}]*\)[^;{}()]*\{", t, re.M):
        if m.start() < at or m.start() <= start < m.end() + 1 or "=" in m[0].rsplit(")", 1)[1]:
            continue
        e = Parser(t).close(m.end() - 1) + 1
        if m.start() < start < e or re.search(r"template\s*<[^\n]*>\s*\Z", t[:m.start()][-200:]):
            continue
        head = text[m.start():m.end() - 1]
        plain = "::" not in re.sub(r"\([^()]*\)", "", head) and "\n:" not in head
        out += [text[at:m.start()], head.rstrip() + ";\n" if plain and "__asm__" not in head else ""]
        at = e
    return "".join(out) + text[at:]


def sweep(unit, func, sources, jobs):
    """[(gap, noreg, differ, verified)] or None for each source."""
    res = [None] * len(sources)
    with tempfile.TemporaryDirectory(dir="/dev/shm") as d:
        files = []
        for i, s in enumerate(sources):
            f = Path(d) / f"m{i:05d}.cpp"
            f.write_text(s)
            files.append(str(f))
        for k in range(0, len(files), 400):
            o = subprocess.run(["python3", "tools/fncmp.py", f"src/{unit}.cpp", func, func, "--sweep", *files[k:k + 400],
                                "-j", str(jobs), "-q", "--noreg"], cwd=ROOT, capture_output=True, text=True).stdout
            for m in re.finditer(r"m(\d{5})\.cpp\s+(VERIFIED|UNVERIFIED|differs)\s+(\d+) vs (\d+) insns, (\d+) differ \(noreg (\d+)\)", o):
                res[int(m[1])] = (abs(int(m[3]) - int(m[4])), int(m[6]), int(m[5]), m[2] == "VERIFIED")
    return res


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("unit")
    ap.add_argument("func")
    ap.add_argument("start", nargs="?")
    ap.add_argument("--top", type=int, default=6)
    ap.add_argument("--pairs", type=int, default=600, help="most pairs to try (0: none)")
    ap.add_argument("--rounds", type=int, default=4, help="start again from the best result this often")
    ap.add_argument("--save")
    ap.add_argument("--list", action="store_true", help="print the rewrites and stop")
    ap.add_argument("-j", type=int, default=20)
    a = ap.parse_args()
    text = (ROOT / f"src/{a.unit}.cpp").read_text()
    start = text.find(a.start) if a.start else find_start(a.unit, a.func)
    if start is None or start < 0:
        sys.exit(f"{a.func}: give the start of its definition")
    begin = blank(text).index("{", start) + 1
    end = text.index("\n}\n", begin)
    body = text[begin:end]
    if a.list:
        for label, edits in Mutator(body).run():
            print(label, edits)
        return
    past = []
    for turn in range(a.rounds):
        best = search(a, text, begin, end, body, past)
        if not best:
            break
        text, end = text[:begin] + best[1] + text[end:], begin + len(best[1])
        body = best[1]
        past.append(best[0])


def search(a, text, begin, end, body, past):
    """One round: prints it; returns (label, body) of a strictly better, unfinished result."""
    muts = Mutator(body).run()
    helped = lambda src, at, b: with_helpers(src, at) if USES_HELPERS.search(b) else src
    make = lambda b: helped(text[:begin] + b + text[end:], begin, b)
    seen, todo = {body}, []
    for label, edits in muts:
        b = apply(body, edits)
        if b and b not in seen:
            seen.add(b)
            todo.append((label, edits, b))
    small = trim(text, begin, end)
    k = small.find(text[begin - 1:end])
    helped = lambda src, at, b: with_helpers(src, at) if USES_HELPERS.search(b) else src
    full, base = sweep(a.unit, a.func, [helped(text, begin, body), helped(small, k + 1, body) if k >= 0 else text], a.j)
    if k >= 0 and full and base == full:
        make_try = lambda b: helped(small[:k + 1] + b + small[k + 1 + end - begin:], k + 1, b)
    else:
        make_try, base = make, full
    res = sweep(a.unit, a.func, [make_try(b) for _, _, b in todo], a.j)
    if base is None:
        sys.exit(f"{a.func}: the unit doesn't compile")
    done = [(r, l, e, b) for r, (l, e, b) in zip(res, todo) if r]
    bad = sum(r is None for r in res)
    live = sorted((x for x in done if x[0] != base and x[0][0] <= base[0] + 2), key=lambda x: (x[0][0] + x[0][1], x[0][2]))
    n = len(done)
    if not any(x[0][3] for x in done) and a.pairs:
        pairs = []
        for (i, x), (j, y) in itertools.combinations(enumerate(live), 2):
            pairs.append((i + j, i, x, y))
        pairs.sort(key=lambda p: p[:2])
        two = []
        for _, _, x, y in pairs:
            b = apply(body, x[2] + y[2])
            if b and b not in seen:
                seen.add(b)
                two.append((f"{x[1]} + {y[1]}", x[2] + y[2], b))
                if len(two) >= a.pairs:
                    break
        for r, (l, e, b) in zip(sweep(a.unit, a.func, [make_try(b) for _, _, b in two], a.j), two):
            if r:
                done.append((r, l, e, b))
    done.sort(key=lambda x: (not x[0][3], x[0][0] + x[0][1], x[0][2]))
    if make_try is not make and done:  # the whole file decides
        head = done[: a.top]
        done[: a.top] = [(r or x[0], *x[1:]) for r, x in zip(sweep(a.unit, a.func, [make(x[3]) for x in head], a.j), head)]
    win = "MATCH " if done and done[0][0][3] else "better" if done and (sum(done[0][0][:2]), done[0][0][2]) < (sum(base[:2]), base[2]) else "same  "
    if past and win == "same  ":
        return None
    if past:
        print("  after: " + " + ".join(past))
    print(f"{win} {a.unit} {a.func}: gap {base[0]} noreg {base[1]} differ {base[2]}; {n} rewrites, {bad} don't compile, {len(done) - n} pairs{'' if make_try is not make else ' (whole file)'}")
    for k, (r, l, _, b) in enumerate(done[: a.top]):
        print(f"    {'VERIFIED' if r[3] else 'gap %d noreg %d differ %d' % r[:3]}: {l}")
        if a.save:
            Path(a.save).mkdir(parents=True, exist_ok=True)
            (Path(a.save) / f"{re.sub(r'[^A-Za-z0-9_]', '_', a.func)[:40]}_{k}.cpp").write_text(make(b))
    r, l, _, b = done[0] if done else (base, "", None, body)
    return (l, b) if win == "better" else None


if __name__ == "__main__":
    main()
