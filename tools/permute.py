#!/usr/bin/env python3
"""Run decomp-permuter on one C++ function of this game.

The permuter (/root/tools/decomp-permuter) changes a function's code at random
(a temporary for an expression, two statements swapped, a type changed ...),
compiles each try and keeps the ones whose instructions come closer to the
original's. It reads only C (pycparser), so this script hands it the C++ unit
in three parts:

- the unit before and after the function, preprocessed, inside PERM_IGNORE
  (passed to the compiler untouched, never parsed);
- every class, struct, enum and typedef name as `typedef int NAME;` inside
  PERM_PRETEND (seen by the C parser only, so it can tell types from values);
- the function itself under the name PERMUTED_FN, with a C version of its
  first line (`A::B(T &x)` becomes `PERMUTED_FN(T *x)`). Before each compile,
  compile.sh puts the real C++ line (and a constructor's initialiser list) back.

Each try compiles the whole unit with the unit's own ProDG flags (native gcc -E
is skipped: base.c is already preprocessed), and the try's object for the
permuter holds only the function's words, with the fields a relocation fills
zeroed and branches inside the function resolved, as fncmp compares them. The
target object holds the original's words the same way. A score of 0 means every
instruction matches; `judge` then puts each try's code back into a copy of the
source file and runs `fncmp --sweep` on them, which also checks call and data
targets. Only fncmp's VERIFIED counts.

A qualified name in the body (`ANTWorldEntity::Unk5(...)`, `TMath::PI`) reaches
the permuter as one identifier (`ANTWorldEntity__nuq__Unk5`) and is turned back
before each compile; `delete X;` goes through as `__nudelete__(X);` the same way,
and `static_cast<T *>(x)` (or `reinterpret_cast`, `const_cast`) becomes a C
cast (same code). Functions the C parser
still can't read (templates, `new`, references, other C++ casts, a qualified type
in a declaration) are refused at `setup`.

Operators are found by their source name (`__aml__11TQuaternion...` and an
`__asm__`-labelled `operator*=` are `TQuaternion::operator*=`). When a name has
overloads, the `__asm__` declaration's parameter types, or the const in the
mangled name (`__vc__C8TString8i`), pick the definition.

Usage:
  tools/permute.py setup SRC SYMBOL TARGET        make build/permuter/TARGET/
  tools/permute.py run SRC SYMBOL TARGET [-s SECONDS] [--patience SECONDS] [-j THREADS] [--legacy] [--no-cache]
                                                  setup, permute (nice 19), judge
  tools/permute.py judge SRC SYMBOL TARGET        fncmp the best tries of a run
  tools/permute.py compile DIR IN.c OUT.o         (compile.sh's step)

Runs stop after 45 seconds without a strictly better score. An improvement
restarts that timer, up to the -s limit (600 seconds by default). Set
--patience 0 to use only the time limit and the existing zero-score stop.

SRC, SYMBOL and TARGET are fncmp's (src/game/X.cpp, the mangled name, the
original's name in symbols.txt).
"""
import json
import os
import re
import shlex
import shutil
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import prodg_cc  # noqa: E402

PERMUTER = Path(os.environ.get("PERMUTER", "/root/tools/decomp-permuter"))
PERMUTER_PY = PERMUTER / ".venv/bin/python"
WORK = ROOT / "build/permuter"
BIN = ROOT / "build/binutils"
FN = "PERMUTED_FN"
QUAL = "__nuq__"  # stands for `::` inside an identifier the C parser reads
DELETE = "__nudelete__"  # `delete X;` reaches the C parser as `__nudelete__(X);`
REF_PFX = "__nuref__"
REFPTR_PFX = "__nurefptr__"
NEW_PFX = "__nunew__"
NEW0_PFX = "__nunew0__"
CTOR_PFX = "__nuctor__"
CTORI = "__nuctori__"
TPL_PFX = "__nutpl_"
TOP = 8  # best tries judged

C_KEYWORDS = {
    "auto", "break", "case", "char", "const", "continue", "default", "do", "double", "else", "enum",
    "extern", "float", "for", "goto", "if", "int", "long", "register", "return", "short", "signed",
    "sizeof", "static", "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while",
}


# --- finding the function --------------------------------------------------------


# GCC 2.95's operator codes (`__aml__11TQuaternion...` is `TQuaternion::operator*=`).
OPERATOR_CODES = {
    "aml": "*=", "apl": "+=", "ami": "-=", "adv": "/=", "amd": "%=", "aer": "^=",
    "aad": "&=", "aor": "|=", "als": "<<=", "ars": ">>=", "as": "=", "eq": "==",
    "ne": "!=", "lt": "<", "gt": ">", "le": "<=", "ge": ">=", "pl": "+", "mi": "-",
    "ml": "*", "dv": "/", "md": "%", "er": "^", "ad": "&", "or": "|", "co": "~",
    "nt": "!", "aa": "&&", "oo": "||", "pp": "++", "mm": "--", "ls": "<<", "rs": ">>",
    "vc": "[]", "rf": "->", "cm": ",",
}
OPERATOR_RE = r"operator\s*(?:\[\]|->|[-+*/%^&|~!=<>,]+)"


def qualified_name(symbol):
    """`Class::Name` (or a free function's name) for a GCC 2.95 mangled name, or None."""
    m = re.fullmatch(r"__([a-z]{2,3})__(C?)(\d+)(\w+)", symbol)
    if m and m.group(1) in OPERATOR_CODES:
        n = int(m.group(3))
        return f"{m.group(4)[:n]}::operator{OPERATOR_CODES[m.group(1)]}"
    m = re.fullmatch(r"__([a-z]{2,3})__F\w*", symbol)
    if m and m.group(1) in OPERATOR_CODES:
        return f"operator{OPERATOR_CODES[m.group(1)]}"
    m = re.fullmatch(r"_\._(\d+)(\w+)", symbol)
    if m and len(m.group(2)) == int(m.group(1)):
        return f"{m.group(2)}::~{m.group(2)}"
    m = re.fullmatch(r"__(\d+)(\w+)", symbol)
    if m:
        n = int(m.group(1))
        cls = m.group(2)[:n]
        return f"{cls}::{cls}"
    m = re.fullmatch(r"(\w+?)__(C?)(\d+)(\w+)", symbol)
    if m:
        n = int(m.group(3))
        return f"{m.group(4)[:n]}::{m.group(1)}"
    m = re.fullmatch(r"(\w+?)__F\w*", symbol)
    if m:
        return m.group(1)
    if re.fullmatch(r"\w+", symbol) and "__" not in symbol:
        return symbol
    return None


def param_types(params):
    """The parameter types of a parameter list's text, without names, defaults or
    spaces (`const TQuaternion &a_rcQuat` -> `constTQuaternion&`), to tell overloads apart."""
    out, depth, cur = [], 0, ""
    for c in params + ",":
        if c == "," and depth == 0:
            p = cur.split("=")[0].strip()
            p = re.sub(r"(?<=[\w&*\s])\b[a-zA-Z_]\w*$", "", p) if re.search(r"[\s&*]\w+$", p) else p
            out.append(re.sub(r"\s+", "", p))
            cur = ""
            continue
        depth += c in "(<"
        depth -= c in ")>"
        cur += c
    return tuple(p for p in out if p and p != "void")


def labelled_params(text, symbol):
    """param_types of the declaration `Name(...) __asm__("SYMBOL")` in TEXT, or None."""
    m = re.search(rf"(?:{OPERATOR_RE}|~?\w+)\s*\(([^;{{}}]*)\)\s*(?:const\s*)?__asm__\s*\(\s*\"{re.escape(symbol)}\"\s*\)", text)
    return param_types(m.group(1)) if m else None


def labelled_name(text, symbol):
    """`Class::Name` of a function declared `Name(...) __asm__("SYMBOL")` in TEXT (the
    class or namespace is the nearest one opened before the declaration), or None."""
    m = re.search(rf"({OPERATOR_RE}|~?\w+)\s*\([^;{{}}]*\)\s*(?:const\s*)?__asm__\s*\(\s*\"{re.escape(symbol)}\"\s*\)", text)
    if not m:
        return None
    cls = None
    for c in re.finditer(r"\b(?:class|struct|namespace)\s+(\w+)[^;{]*\{", text[: m.start()]):
        # Only a class whose body is still open at the declaration encloses it.
        try:
            end = matching(text, c.end() - 1, "{", "}")
        except ValueError:
            end = len(text)
        if end > m.start():
            cls = c.group(1)
    return f"{cls}::{m.group(1)}" if cls else m.group(1)


def skip_string(text, i):
    """Index after the string or character literal starting at text[i]."""
    quote = text[i]
    i += 1
    while i < len(text) and text[i] != quote:
        i += 2 if text[i] == "\\" else 1
    return i + 1


def matching(text, i, open_c, close_c):
    """Index after the bracket that closes the one at text[i]."""
    depth = 0
    while i < len(text):
        c = text[i]
        if c in "\"'":
            i = skip_string(text, i)
            continue
        # Comments: an apostrophe in one ("the motor's vector") is not a
        # character literal.
        if text.startswith("//", i):
            end = text.find("\n", i)
            i = len(text) if end < 0 else end
            continue
        if text.startswith("/*", i):
            end = text.find("*/", i + 2)
            i = len(text) if end < 0 else end + 2
            continue
        if c == open_c:
            depth += 1
        elif c == close_c:
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise ValueError("unbalanced brackets")


def find_definition(text, qname, const=None, params=None):
    """(start of the header's line, start of the body's `{`, end of the body) of the
    one definition of QNAME in TEXT, or a reason it can't be used. CONST (True or
    False) picks between a const and a non-const overload."""
    name = re.escape(qname)
    op = re.search(r"operator\s*(.+)$", qname)
    if op:  # `operator *=` and `operator*=` are both the same name
        name = re.escape(qname[: op.start()]) + r"operator\s*" + re.escape(op.group(1))
    pat = re.compile(rf"(?m)^[^;{{}}#\n]*?(?<![\w:~]){name}\s*\(")
    hits = []
    for m in pat.finditer(text):
        try:
            after_params = matching(text, m.end() - 1, "(", ")")
        except ValueError:
            continue
        j = after_params
        # const, an initialiser list: up to the body's `{` (none before a `;`: a declaration)
        while j < len(text) and text[j] not in "{;":
            if text[j] == "(":
                j = matching(text, j, "(", ")")
                continue
            j += 1
        if j < len(text) and text[j] == "{":
            is_const = re.match(r"\s*const\b", text[after_params:j]) is not None
            if (const is None or is_const == const) and (
                    params is None or param_types(text[m.end():after_params - 1]) == params):
                hits.append((m.start(), j))
    if len(hits) != 1:
        return f"{len(hits)} definitions of {qname}"
    start, brace = hits[0]
    return start, brace, matching(text, brace, "{", "}")


def find_symbol_definition(text, qname, symbol):
    """find_definition, picking the const or non-const overload the mangled SYMBOL names
    (`__vc__C8TString8i` is the const `TString8::operator[]`)."""
    found = find_definition(text, qname)
    if isinstance(found, str) and not found.startswith("0 "):
        params = labelled_params(text, symbol)
        if params is not None:
            # Overloads: the __asm__ declaration's parameter types say which.
            found = find_definition(text, qname, params=params)
        elif found.startswith("2 "):
            # A const and a non-const overload: the mangled name says which (`__C8Class`).
            m = re.search(r"__(C?)\d", symbol)
            if m:
                found = find_definition(text, qname, const=bool(m.group(1)))
    return found


# --- turning it into the permuter's base.c -----------------------------------------


def type_names(text):
    # A struct can carry an attribute before its name: struct __attribute__((aligned(16))) X.
    names = set(re.findall(r"\b(?:class|struct|union|enum)\s+(?:__attribute__\s*\(\(.*?\)\)\s*)?(\w+)", text))
    for td in re.findall(r"\btypedef\b([^;]*);", text):
        m = re.search(r"\(\s*\*\s*(\w+)\s*\)", td) or re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", td)
        if m:
            names.add(m.group(1))
    names |= {"bool", "wchar_t"}
    return sorted(names - C_KEYWORDS)


def c_header(header, qname):
    """The C parser's version of a C++ function header: `RET PERMUTED_FN(PARAMS)`."""
    i = header.index(qname)
    ret = header[:i]
    p0 = header.index("(", i)
    params = header[p0 + 1 : matching(header, p0, "(", ")") - 1]
    ret = re.sub(r"\b(virtual|static|inline|explicit)\b", "", ret).replace("&", "*").strip()
    if not ret or "~" in qname or qname.split("::")[-1] == qname.split("::")[0]:
        ret = "void"  # constructor, destructor
    if "<" in ret or "::" in ret:
        ret = "int"
    out = []
    depth, cur = 0, ""
    for c in params + ",":
        if c == "," and depth == 0:
            out.append(cur)
            cur = ""
            continue
        depth += c in "(<"
        depth -= c in ")>"
        cur += c
    cparams = []
    for p in out:
        p = p.split("=")[0].strip()
        if not p:
            continue
        p = p.replace("&", "*")
        p = re.sub(r"\b\w+::", "", p)
        if "<" in p or p == "...":
            return f"{ret} {FN}(void)"
        cparams.append(p)
    return f"{ret} {FN}({', '.join(cparams) or 'void'})"


def from_c(text):
    """Undo setup's stand-ins for C++ the C parser can't read."""
    if CTORI in text:
        text = re.sub(rf"\s*=\s*{CTORI}\s*\(", "(", text)
    if CTOR_PFX in text:
        text = re.sub(rf"\b{CTOR_PFX}(\w+)\s*\(", r"\1(", text)
    if NEW0_PFX in text:
        text = re.sub(rf"\b{NEW0_PFX}(\w+)\s*\(\s*\)", r"(new \1)", text)
    if NEW_PFX in text:
        text = re.sub(rf"\b{NEW_PFX}(\w+)\s*\(", r"new \1(", text)
    if REFPTR_PFX in text:
        text = re.sub(rf"\b{REFPTR_PFX}(\w+)\b", r"\1 *&", text)
    if REF_PFX in text:
        text = re.sub(rf"\b{REF_PFX}(\w+)\b", r"\1 &", text)
    if TPL_PFX in text:
        text = re.sub(rf"{TPL_PFX}([0-9a-f]+)__", lambda m: bytes.fromhex(m.group(1)).decode(), text)
    if QUAL in text:
        text = text.replace(QUAL, "::")
    while (i := text.find(DELETE + "(")) >= 0:
        open_i = i + len(DELETE)
        close_i = matching(text, open_i, "(", ")") - 1
        text = text[:i] + "delete " + text[open_i + 1 : close_i] + text[close_i + 1 :]
    return text


def balance_comment_free(text):
    """TEXT with `#pragma` lines added so its parentheses balance outside string
    literals, which the permuter's PERM_IGNORE( ... ) needs. ProDG ignores them."""
    depth, low, i = 0, 0, 0
    while i < len(text):
        c = text[i]
        if c in "\"'":
            i = skip_string(text, i)
            continue
        depth += c == "("
        depth -= c == ")"
        low = min(low, depth)
        i += 1
    head = f"#pragma nu_permute {'(' * -low}\n" if low < 0 else ""
    tail = f"\n#pragma nu_permute {')' * (depth - low)}\n" if depth - low > 0 else ""
    return head + text + tail


def unit_command(src):
    """The ProDG command ninja compiles SRC's unit with, parsed by prodg_cc."""
    rel = Path(src).resolve().relative_to(ROOT / "src").with_suffix(".o")
    out = subprocess.run(["ninja", "-t", "commands", f"build/GNOE78/src/{rel}"], cwd=ROOT,
                         capture_output=True, text=True, check=True).stdout.strip().splitlines()[-1]
    cmd = shlex.split(out)
    cmd = cmd[cmd.index("--") + 1 :]
    if "&&" in cmd:  # the .vmtext rename after it
        cmd = cmd[: cmd.index("&&")]
    info = prodg_cc._parse_direct_pipeline(cmd)
    if info is None:
        sys.exit("permute.py: needs prodg_cc's fast path (native gcc, cc1plus.exe, NgcAs.exe)")
    return info


def work_dir(target):
    return WORK / target.rpartition(":")[2]



def c_casts(body):
    """Rewrite static_cast<T *>(x) as ((T *)(x)) and static_cast<T &>(x) as
    (*(T *)&(x)), with the outer parentheses so a following -> or . still
    applies to the cast result. reinterpret_cast and const_cast the same way
    (for pointers and integers a C cast gives the same code)."""
    pattern = re.compile(r"\b(?:static|reinterpret|const)_cast<([\w\s*&]+)>\(")
    while True:
        m = pattern.search(body)
        if not m:
            return body
        depth, i = 1, m.end()
        while depth and i < len(body):
            depth += {"(": 1, ")": -1}.get(body[i], 0)
            i += 1
        inner = body[m.end():i - 1]
        ctype = m.group(1).strip()
        if ctype.endswith("&"):
            cast = f"(*({ctype[:-1].strip()} *)&({inner}))"
        else:
            cast = f"(({ctype})({inner}))"
        body = body[:m.start()] + cast + body[i:]


_PRIM_TYPES = {"void", "char", "short", "int", "long", "float", "double", "bool", "signed", "unsigned", "const"}


def _encode_templates(body, type_set, extra_types):
    """Encode template types/calls (`TArray<T>::Iterator`, `FindComponent<T>()`) as `__nutpl_<hex>__`."""
    out = []
    i, n = 0, len(body)
    while i < n:
        c = body[i]
        if c in "\"'":
            j = skip_string(body, i)
            out.append(body[i:j])
            i = j
            continue
        if c.isalpha() or c == "_":
            j = i + 1
            while j < n and (body[j].isalnum() or body[j] == "_"):
                j += 1
            name = body[i:j]
            if j < n and body[j] == "<" and name not in C_KEYWORDS and not name.endswith("_cast"):
                # Scan balanced <...>
                depth, k = 1, j + 1
                valid = True
                while k < n and depth > 0:
                    ch = body[k]
                    if ch == "<":
                        depth += 1
                    elif ch == ">":
                        depth -= 1
                    elif ch in ";{}()=!?|+-%\"'\n":
                        valid = False
                        break
                    k += 1
                if valid and depth == 0:
                    inner = body[j + 1 : k - 1].strip()
                    first_tok = re.match(r"^(?:const\s+|struct\s+|class\s+)?(\w+)", inner)
                    first_name = first_tok.group(1) if first_tok else ""
                    if inner and "&&" not in inner and "||" not in inner and (
                        name in type_set or first_name in type_set or first_name in _PRIM_TYPES
                    ):
                        # Include trailing ::Nested(::Nested)*
                        end_k = k
                        while end_k < n:
                            m_sub = re.match(r"::(\w+)", body[end_k:])
                            if not m_sub:
                                break
                            end_k += m_sub.end()
                        raw = body[i:end_k]
                        tok = f"{TPL_PFX}{raw.encode().hex()}__"
                        # Check if followed by '(' (template function call) or not (template type)
                        rest = body[end_k:].lstrip()
                        if not rest.startswith("("):
                            extra_types.add(tok)
                            type_set.add(tok)
                        out.append(tok)
                        i = end_k
                        continue
            out.append(name)
            i = j
            continue
        out.append(c)
        i += 1
    return "".join(out)


def _rewrite_ctor_decls(body, type_set):
    """Rewrite `TYPE var(args);` declarations into `TYPE var = __nuctori__(args);`."""
    out = []
    i, n = 0, len(body)
    # Track whether we are at a statement boundary
    at_stmt = True
    while i < n:
        c = body[i]
        if c in "\"'":
            j = skip_string(body, i)
            out.append(body[i:j])
            i = j
            at_stmt = False
            continue
        if c in "{};":
            out.append(c)
            i += 1
            at_stmt = True
            continue
        if c.isspace():
            out.append(c)
            i += 1
            continue
        if at_stmt:
            m = re.match(r"((?:(?:const|static|register)\s+)*)(\w+)\s+(\w+)\s*\(", body[i:])
            if m and m.group(2) in type_set and m.group(3) not in C_KEYWORDS:
                paren_open = i + m.end() - 1
                paren_after = matching(body, paren_open, "(", ")")
                inner = body[paren_open + 1 : paren_after - 1].strip()
                after = body[paren_after:].lstrip()
                if inner and after.startswith(";"):
                    out.append(f"{m.group(1)}{m.group(2)} {m.group(3)} = {CTORI}({body[paren_open + 1 : paren_after - 1]})")
                    i = paren_after
                    at_stmt = False
                    continue
        out.append(c)
        i += 1
        at_stmt = False
    return "".join(out)


def _rewrite_ctor_temps(body, type_set):
    """Rewrite `TYPE(args)` expression temporaries into `__nuctor__TYPE(args)`."""
    out = []
    i, n = 0, len(body)
    while i < n:
        c = body[i]
        if c in "\"'":
            j = skip_string(body, i)
            out.append(body[i:j])
            i = j
            continue
        if c.isalpha() or c == "_":
            j = i + 1
            while j < n and (body[j].isalnum() or body[j] == "_"):
                j += 1
            name = body[i:j]
            if name in type_set and j < n and body[j] == "(":
                prev = "".join(out).rstrip()
                if not prev.endswith((".", "->", "~", ":")):
                    out.append(f"{CTOR_PFX}{name}")
                    i = j
                    continue
            out.append(name)
            i = j
            continue
        out.append(c)
        i += 1
    return "".join(out)


def cxx_to_c(body, all_types):
    """Rewrite common C++ body constructs into reversible C stand-ins for pycparser."""
    type_set = set(all_types)
    extra_types = set()

    # 1. C++ casts -> C casts (already handled first)
    body = c_casts(body)
    # 2. Templates (`TArray<T>::Iterator`, `FindComponent<T>()`) -> `__nutpl_<hex>__`
    body = _encode_templates(body, type_set, extra_types)
    # 3. Qualified names (`A::B` -> `A__nuq__B`) and `delete X;`
    body = re.sub(r"\b(\w+)::(?=\w)", rf"\1{QUAL}", body)
    body = re.sub(r"\bdelete\s+([^;]+);", rf"{DELETE}(\1);", body)
    # Qualified nested types in declarations (e.g. `TMemory__nuq__MemNode *p`)
    for m in re.finditer(rf"(?:^|[;{{}}\n]\s*)(?:(?:const|static|register)\s+)*(\w+{QUAL}\w+)\s+(?:[*&]+\s*)?\w+\s*[=;(]", body):
        extra_types.add(m.group(1))
        type_set.add(m.group(1))
    # 4. `new Type(args)` and bare `new Type` (not array `new Type[n]`)
    body = re.sub(r"\bnew\s+(\w+)\s*\(", rf"{NEW_PFX}\1(", body)
    body = re.sub(r"\bnew\s+(\w+)\b(?!\s*[\(\[])", rf"{NEW0_PFX}\1()", body)
    # 5. Local references: `TYPE &var = ...` / `TYPE *&var = ...`
    def _ref_sub(m):
        prefix, tname, ptr, vname = m.group(1), m.group(2), m.group(3), m.group(4)
        if tname not in type_set:
            return m.group(0)
        tok = (REFPTR_PFX if ptr else REF_PFX) + tname
        extra_types.add(tok)
        type_set.add(tok)
        return f"{prefix}{tok} {vname} ="

    body = re.sub(
        r"((?:^|[;{}\n]\s*)(?:(?:const|static|register)\s+)*)(\w+)\s*(\*)?\s*&\s*(\w+)\s*=",
        _ref_sub,
        body,
    )
    # 6. Constructor-style local declarations (`TVector4 oVec(x);`) and expression temps (`TString8("x")`)
    body = _rewrite_ctor_decls(body, type_set)
    body = _rewrite_ctor_temps(body, type_set)
    return body, sorted(set(all_types) | extra_types)


def setup(src, symbol, target):
    """build/permuter/TARGET/ for the permuter; exits with the reason if the function can't be used."""
    import fncmp

    qname = qualified_name(symbol)
    if qname is None:
        sys.exit(f"permute.py: can't tell the source name of {symbol}")
    info = unit_command(src)
    d = work_dir(target)
    if d.exists():
        shutil.rmtree(d)
    d.mkdir(parents=True)
    pre = subprocess.run([*prodg_cc.preprocess_command(info), "-P", str(Path(src).resolve())],
                         cwd=ROOT, capture_output=True, text=True)
    if pre.returncode:
        sys.exit(f"permute.py: {src} doesn't preprocess:\n{pre.stderr[-500:]}")
    text = pre.stdout
    qname = labelled_name(text, symbol) or qname
    found = find_symbol_definition(text, qname, symbol)
    if isinstance(found, str):
        sys.exit(f"permute.py: {found}")
    start, brace, end = found
    header, body = text[start:brace], text[brace:end]
    if QUAL in text or DELETE in text or TPL_PFX in text:
        sys.exit(f"permute.py: {src} already holds permute placeholder tokens")
    all_types = type_names(text[:start])
    body, all_types = cxx_to_c(body, all_types)
    if re.search(r"\bnew\b|\bdelete\b|::|\bstatic_cast\b|\breinterpret_cast\b|\bconst_cast\b", body):
        sys.exit(f"permute.py: {qname}'s body is C++ the C parser can't read (new/delete, ::, casts)")
    (d / "header.txt").write_text(header.rstrip() + "\n")
    c_hdr = c_header(header, qname)
    base = (
        f"PERM_IGNORE({balance_comment_free(text[:start])})\n"
        f"PERM_PRETEND({' '.join(f'typedef int {n};' for n in all_types)})\n"
        f"{c_hdr}\n{body}\n"
        f"PERM_IGNORE({balance_comment_free(text[end:])})\n"
    )
    (d / "base.c").write_text(base)
    (d / "symbol.txt").write_text(symbol + "\n")
    (d / "qname.txt").write_text(qname + "\n")
    # The overload's parameter types, so that judge() finds the same definition in
    # the unpreprocessed source (where the __asm__ declaration isn't).
    last = qname.split("::")[-1]
    op = re.match(r"operator\s*(.+)$", last)
    name = r"operator\s*" + re.escape(op.group(1)) if op else re.escape(last)
    p0 = re.search(rf"{name}\s*\(", header).end() - 1
    (d / "params.json").write_text(json.dumps(param_types(header[p0 + 1 : matching(header, p0, "(", ")") - 1])) + "\n")
    (d / "flags.txt").write_text(shlex.join([str(info["cc_dir"]), *info["cc1_flags"], "--", *info["as_flags"]]) + "\n")
    theirs = fncmp.target_words(target, hint_unit=fncmp.source_unit(src))
    target_masked = [masked(w, k) for w, k, _, _ in theirs]
    write_words_object(target_masked, symbol, d / "target.o")
    (d / "compile.sh").write_text(f"#!/bin/bash\nexec python3 {ROOT / 'tools/permute.py'} compile {d} \"$1\" \"$3\"\n")
    os.chmod(d / "compile.sh", 0o755)
    (d / "settings.toml").write_text(
        f'func_name = "{FN}"\ncompiler_type = "gcc"\n'
        f'objdump_command = "{BIN / "powerpc-eabi-objdump"} -drz -M gekko"\n'
    )
    # The permuter's own reading of base.c (its --debug run writes the text it
    # compiles) must give the words fncmp gets from the source.
    r = subprocess.run([PERMUTER_PY, PERMUTER / "permuter.py", "--debug", str(d)], cwd=d,
                       capture_output=True, text=True)
    m = re.search(r"base score = (\d+)", r.stdout + r.stderr, re.I)
    if r.returncode or not m or not (d / "debug_source.c").exists():
        (d / "debug.log").write_text(r.stdout + r.stderr)
        sys.exit(f"permute.py: the permuter can't take base.c ({d / 'debug.log'}):\n{(r.stdout + r.stderr)[-600:]}")
    compile_try(d, d / "debug_source.c", d / "base.o")
    with tempfile.TemporaryDirectory(dir=prodg_cc.SHM_ROOT) as tmp:
        obj = Path(tmp) / "src.o"
        fncmp.compile_src(src, fncmp.prodg_cc.game_version(), [], obj, symbol)
        elf = fncmp.Elf(obj)
        ours = [masked(w, k) for w, k, _, _, _ in fncmp.object_words(elf, obj, symbol, need_text=False)]
    if text_words(d / "base.o") != ours:
        sys.exit("permute.py: the permuter's base.c compiles to other words than the source does")
    py_base_score = int(m.group(1))
    (d / "base_score.txt").write_text(f"{py_base_score}\n")
    if os.environ.get("NU_PERMUTE_LEGACY") != "1":
        try:
            import permute_fast
            permute_fast.prepare_fast_workspace(
                d, src, symbol, qname, info, header, body, c_hdr, all_types,
                ours, target_masked, py_base_score,
            )
        except Exception as exc:
            (d / "fast_setup.err").write_text(f"{type(exc).__name__}: {exc}\n")
    return d


def text_words(obj):
    import fncmp
    import struct
    elf = fncmp.Elf(obj)
    for i, sec in enumerate(elf.sections):
        if sec["name"] == ".text":
            data = elf.section_bytes(i)
            return [struct.unpack_from(">I", data, o)[0] for o in range(0, len(data), 4)]
    return []


# --- compiling a try -----------------------------------------------------------------


def masked(word, kind):
    import fncmp
    return word & ~fncmp.KIND_MASKS.get(kind, 0) if kind else word


def write_words_object(words, symbol, out):
    """An object whose .text is WORDS, under SYMBOL."""
    with tempfile.TemporaryDirectory(dir=prodg_cc.SHM_ROOT) as tmp:
        s = Path(tmp) / "w.s"
        s.write_text(".text\n.globl f\nf:\n" + "".join(f".4byte {w:#010x}\n" for w in words))
        subprocess.run([BIN / "powerpc-eabi-as", "-mgekko", "-o", out, s], check=True, capture_output=True)


def compile_try(d, c_file, out):
    import fncmp

    d = Path(d)
    header = (d / "header.txt").read_text()
    symbol = (d / "symbol.txt").read_text().strip()
    flags = shlex.split((d / "flags.txt").read_text())
    cc_dir = Path(flags[0])
    sep = flags.index("--")
    cc1_flags, as_flags = flags[1:sep], flags[sep + 1 :]
    text = from_c(Path(c_file).read_text())
    text, n = re.subn(rf"(?m)^[^\n]*\b{FN}\s*\([^\n]*\n", lambda _: header, text, count=1)
    if not n:
        sys.exit(f"permute.py: no {FN} line in {c_file}")
    wibo = str(ROOT / "build/tools/wibo")
    # run() gives each run a folder of its own (NU_PERMUTE_TMP) and removes it at
    # the end: the permuter is killed at the time limit, mid-compile.
    parent = os.environ.get("NU_PERMUTE_TMP") or prodg_cc.SHM_ROOT
    with tempfile.TemporaryDirectory(prefix="nu_permute_", dir=parent) as tmp:
        tmp = Path(tmp)
        (tmp / "u.i").write_text(text)
        env = dict(os.environ, SN_NGC_PATH=str(cc_dir), TMP=str(tmp), TEMP=str(tmp), TMPDIR=str(tmp))
        r = subprocess.run([wibo, "-C", str(tmp), str(cc_dir / "cc1plus.exe"), "-quiet", *cc1_flags,
                            str(tmp / "u.i"), "-o", str(tmp / "u.s")], env=env, capture_output=True, text=True,
                           timeout=60)
        if r.returncode:
            sys.stderr.write(r.stdout + r.stderr)
            sys.exit(1)
        r = subprocess.run([wibo, str(cc_dir / "NgcAs.exe"), *as_flags, str(tmp / "u.s"), "-o", str(tmp / "u.o")],
                           env=env, capture_output=True, text=True, cwd=ROOT, timeout=60)
        if r.returncode:
            sys.stderr.write(r.stdout + r.stderr)
            sys.exit(1)
        elf = fncmp.Elf(tmp / "u.o")
        if elf.function(symbol) is None:
            sys.exit(f"permute.py: {symbol} not in the object")
        words = [masked(w, k) for w, k, _, _, _ in fncmp.object_words(elf, tmp / "u.o", symbol, need_text=False)]
        write_words_object(words, symbol, out)


# --- running and judging ---------------------------------------------------------------


def body_of(source_c):
    """The PERMUTED_FN body in one of the permuter's tries."""
    text = Path(source_c).read_text()
    m = re.search(rf"(?m)^[^\n]*\b{FN}\s*\(", text)
    if not m:
        return None
    brace = text.index("{", m.end())
    return from_c(text[brace : matching(text, brace, "{", "}")])


def candidates(d):
    """Completed outputs as (score, sequence number, directory)."""
    tries = []
    for out in d.glob("output-*"):
        m = re.match(r"output-(\d+)-(\d+)$", out.name)
        if m and (out / "source.c").exists():
            tries.append((int(m.group(1)), int(m.group(2)), out))
    return sorted(tries)


def judge(src, symbol, target, quiet=False):
    """fncmp --sweep over the best tries put back into the source; returns fncmp's exit code."""
    d = work_dir(target)
    tries = candidates(d)
    if not tries:
        print(f"{target}: the permuter kept no try")
        return 1
    original = Path(src).read_text()
    qname = (d / "qname.txt").read_text().strip()
    found = find_symbol_definition(original, qname, symbol)
    if isinstance(found, str) and (d / "params.json").exists():
        found = find_definition(original, qname, params=tuple(json.loads((d / "params.json").read_text())))
    if isinstance(found, str):
        sys.exit(f"permute.py: in {src}: {found}")
    start, brace, end = found
    cands = []
    cand_dir = d / "candidates"
    cand_dir.mkdir(exist_ok=True)
    for score, n, out in tries[:TOP]:
        body = body_of(out / "source.c")
        if body is None:
            continue
        path = cand_dir / f"score{score}-{n}{Path(src).suffix}"
        path.write_text(original[:brace] + body + original[end:])
        cands.append(str(path))
    r = subprocess.run([sys.executable, ROOT / "tools/fncmp.py", src, symbol, target, "--sweep", *cands,
                        *(["-q"] if quiet else [])], cwd=ROOT)
    return r.returncode


def wait_legacy(p, d, seconds, patience, base):
    """The legacy engine reports new best scores via output-SCORE-N/source.c."""
    start = last_gain = time.monotonic()
    best = base
    while p.poll() is None:
        now = time.monotonic()
        remaining = seconds - (now - start)
        if patience:
            remaining = min(remaining, patience - (now - last_gain))
        if remaining <= 0:
            os.killpg(p.pid, signal.SIGKILL)
            p.wait()
            return bool(patience and now - last_gain >= patience)
        try:
            p.wait(timeout=min(1, remaining) if patience else remaining)
        except subprocess.TimeoutExpired:
            tries = candidates(d)
            if tries and tries[0][0] < best:
                best = tries[0][0]
                last_gain = time.monotonic()
    return False


def run(src, symbol, target, seconds, threads, legacy=False, no_cache=False, patience=45):
    d = setup(src, symbol, target)
    use_fast = (
        not legacy
        and os.environ.get("NU_PERMUTE_LEGACY") != "1"
        and (d / "fast_meta.json").is_file()
    )
    if use_fast:
        import json
        meta = json.loads((d / "fast_meta.json").read_text())
        if meta.get("fast_ok"):
            import permute_fast
            res = permute_fast.run_fast(
                d, seconds, threads,
                patience=patience,
                use_cache=not no_cache,
                best_only=True,
                better_only=True,
                stop_on_zero=True,
                nice_level=19,
            )
            rate = res["iterations"] / max(res["elapsed"], 1e-6)
            print(
                f"{target}: base score {res['base_score']}, best {res['best_score']}, "
                f"{res['iterations']} tries ({res['fresh_compiles']} fresh, {res['cache_hits']} cached) "
                f"in {res['elapsed']:.1f} s ({rate:.1f}/s, {res['mode']}[k={res['batch_k']}])"
            )
            if res["stalled"]:
                print(f"Stopped after {patience}s without a better score.")
            return judge(src, symbol, target, quiet=True)

    log = d / "permuter.log"
    start = time.monotonic()
    base_score = int((d / "base_score.txt").read_text())
    run_tmp = Path(tempfile.mkdtemp(prefix="nu_permute_run_", dir=prodg_cc.SHM_ROOT))
    with open(log, "w") as f:
        p = subprocess.Popen(["nice", "-n", "19", PERMUTER_PY, "-u", PERMUTER / "permuter.py", "-j", str(threads),
                              "--best-only", "--better-only", "--stop-on-zero", str(d)],
                             stdout=f, stderr=subprocess.STDOUT, start_new_session=True, cwd=d,
                             env=dict(os.environ, NU_PERMUTE_TMP=str(run_tmp)))
        if wait_legacy(p, d, seconds, patience, base_score):
            print(f"Stopped after {patience}s without a better score.")
    shutil.rmtree(run_tmp, ignore_errors=True)
    text = log.read_text(errors="replace")
    base = re.search(r"base score = (\d+)", text)
    iters = re.findall(r"iteration (\d+)", text)
    elapsed = time.monotonic() - start
    if not base:
        print(text[-1500:])
        return 2
    outputs = candidates(d)
    best = outputs[0][0] if outputs else base_score
    tries = int(iters[-1]) if iters else 0
    print(f"{target}: base score {base_score}, best {best}, {tries} tries "
          f"in {elapsed:.1f} s ({tries / max(elapsed, 1e-6):.1f}/s, legacy)")
    return judge(src, symbol, target, quiet=True)


def main():
    args = sys.argv[1:]
    seconds, threads = 600, max(1, (os.cpu_count() or 4) - 4)
    legacy = False
    no_cache = False
    if "--legacy" in args:
        legacy = True
        args.remove("--legacy")
    if "--no-cache" in args:
        no_cache = True
        args.remove("--no-cache")
    patience = 45
    if "--patience" in args:
        i = args.index("--patience")
        if i + 1 == len(args) or not args[i + 1].isdigit():
            sys.exit("--patience needs a nonnegative number of seconds")
        patience = int(args[i + 1])
        del args[i : i + 2]
    if "-s" in args:
        i = args.index("-s")
        seconds = int(args[i + 1])
        del args[i : i + 2]
    if "-j" in args:
        i = args.index("-j")
        threads = int(args[i + 1])
        del args[i : i + 2]
    if not args:
        sys.exit(__doc__)
    cmd, rest = args[0], args[1:]
    if cmd == "compile" and len(rest) == 3:
        compile_try(*rest)
    elif cmd == "setup" and len(rest) == 3:
        print(setup(*rest))
    elif cmd == "judge" and len(rest) == 3:
        sys.exit(judge(*rest))
    elif cmd == "run" and len(rest) == 3:
        sys.exit(run(*rest, seconds, threads, legacy=legacy, no_cache=no_cache, patience=patience))
    else:
        sys.exit(__doc__)


if __name__ == "__main__":
    main()
