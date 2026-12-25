#!/usr/bin/env python3
"""Replace addresses in // comments (fn_7F069A64, lbl_801956B8) with the names
config/GNOE78/symbols.txt has for them by now. A mention that only repeats the
declaration next to it is dropped.

  tools/commentnames.py [--apply] [FILE...]     (default: src and include, a dry run)
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYMBOLS = ROOT / "config/GNOE78/symbols.txt"
WIDTH = 100
ADDRESS = re.compile(r"\b(?:fn|lbl)_([78][0-9A-F]{7})\b")


def class_name(text):
    """The class at the start of a mangled name, and the rest: 7AShield, Q2..., t10TSingleton1Z..."""
    m = re.match(r"Q(\d)(.*)", text)
    if m:
        names, rest = [], m[2]
        for _ in range(int(m[1])):
            name, rest = class_name(rest)
            if name is None:
                return None, text
            names.append(name)
        return "::".join(names), rest
    m = re.match(r"t(\d+)", text)
    if m:
        n = int(m[1])
        base, rest = text[m.end():m.end() + n], text[m.end() + n:]
        m = re.match(r"1Z(.*)", rest)
        if m:
            arg, rest = class_name(m[1].lstrip("P"))
            if arg:
                star = " *" if m[1].startswith("P") else ""
                return f"{base}<{arg}{star}>", rest
        return None, text
    m = re.match(r"(\d+)", text)
    if m and len(text) >= m.end() + int(m[1]):
        end = m.end() + int(m[1])
        return text[m.end():end], text[end:]
    return None, text


def readable(symbol):
    """Class::Method for a symbol, or None when it has no plain form."""
    if re.match(r"(fn|lbl|jumptable|gap)_", symbol) or "@" in symbol:
        return None
    if symbol.startswith("_vt."):
        return symbol
    if symbol.startswith("_._"):
        cls, _ = class_name(symbol[3:])
        return cls and f"{cls}::~{re.sub('<.*', '', cls).split('::')[-1]}"
    m = re.match(r"_(.+)\.(\w+)$", symbol)
    if m:
        cls, rest = class_name(m[1])
        if cls and not rest:
            single = re.match(r"TSingleton<(\w+)>$", cls)
            return f"{single[1] if single else cls}::{m[2]}"
        return None
    m = re.match(r"__([\dQt].*)", symbol)
    if m:
        cls, _ = class_name(m[1])
        return cls and f"{cls}::{re.sub('<.*', '', cls).split('::')[-1]}"
    if symbol.startswith("__") or symbol.startswith("_GLOBAL_"):
        return None
    m = re.match(r"(\w+?)__(C?)([\dQt].*|F.*)$", symbol)
    if m:
        if m[3].startswith("F"):
            return m[1]
        cls, _ = class_name(m[3])
        return cls and f"{cls}::{m[1]}"
    return symbol if re.match(r"\w+$", symbol) else None


def load_names():
    names = {}
    for line in SYMBOLS.read_text().splitlines():
        m = re.match(r"(\S+) = \.?\w+:0x([0-9A-F]{8});", line)
        if m:
            name = readable(m[1])
            if name:
                names[m[2]] = name
    return names


def comment_start(line):
    """Index of the // that starts a comment (not one inside a string)."""
    quoted = False
    for i, c in enumerate(line):
        if c == '"' and (i == 0 or line[i - 1] != "\\"):
            quoted = not quoted
        elif not quoted and line.startswith("//", i):
            return i
    return -1


def rewrite(lines, names):
    out, changed, i = list(lines), set(), 0
    for i, line in enumerate(lines):
        at = comment_start(line)
        if at < 0 or not ADDRESS.search(line, at):
            continue
        code, text = line[:at], line[at + 2:]
        near = code
        if not code.strip():
            after = [l for l in lines[i + 1:i + 9] if l.strip() and not l.strip().startswith("//")]
            near = after[0] if after else ""
        def own(m):
            """The mention names the function declared right here."""
            name = names.get(m[1])
            return name and re.search(r"(?<![\w~])" + re.escape(name.split("::")[-1]) + r"\(", near)
        def drop(m):
            return "" if own(re.search(ADDRESS, m[0])) else m[0]
        def drop_colon(m):
            return m[1] if own(re.search(ADDRESS, m[0])) else m[0]
        new = re.sub(r"\b(?:fn|lbl)_[78][0-9A-F]{7}, now \S+", drop, text)
        new = re.sub(r" \((?:fn|lbl)_[78][0-9A-F]{7}\)", drop, new)
        new = re.sub(r"((?:[Ss]lot \d+(?: \(new\))?))(?::| is|,) (?:fn|lbl)_[78][0-9A-F]{7}(?=$|[;.,:])", drop_colon, new)
        if code.strip() or not lines[i - 1].strip().startswith("//"):
            before = new
            new = re.sub(r"^ (?:fn|lbl)_[78][0-9A-F]{7}(?::|;|,|$|\.$) ?", lambda m: " " if drop(m) == "" else m[0], new)
            if new != before and new.strip():
                new = " " + new.strip()[0].upper() + new.strip()[1:]
        new = ADDRESS.sub(lambda m: names.get(m[1], m[0]), new)
        if new == text:
            continue
        changed.add(i)
        out[i] = (code + "//" + new).rstrip() if new.strip() else (code.rstrip() if code.strip() else None)
    return wrap(out, changed), len(changed)


def wrap(lines, changed):
    """Moves words of comment lines that got too long into the next line."""
    out, carry, carry_indent = [], "", ""
    for i, line in enumerate(lines):
        if line is None:
            continue
        only = re.match(r"(\s*)// (\S.*)$", line)
        if carry:
            joins = only and only[1] == carry_indent and not re.match(r"(-|\d+[.:]|0x|\w+\()", only[2])
            if joins:
                line = f"{only[1]}// {carry} {only[2]}"
            else:
                out.append(f"{carry_indent}// {carry}")
            only = re.match(r"(\s*)// (\S.*)$", line)
            must = joins
            carry = ""
        else:
            must = i in changed
        if must and only and len(line) > WIDTH:
            cut = line.rfind(" ", 0, WIDTH + 1)
            if cut > len(only[1]) + 3:
                carry, carry_indent, line = line[cut + 1:], only[1], line[:cut]
                while len(carry_indent) + 3 + len(carry) > WIDTH:
                    out.append(line)
                    line = f"{carry_indent}// {carry}"
                    cut = line.rfind(" ", 0, WIDTH + 1)
                    carry, line = line[cut + 1:], line[:cut]
        out.append(line)
    if carry:
        out.append(f"{carry_indent}// {carry}")
    return out


def main():
    apply = "--apply" in sys.argv
    files = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not files:
        files = subprocess.run(["git", "ls-files", "src", "include"], cwd=ROOT,
                               capture_output=True, text=True, check=True).stdout.split()
    names, total, touched = load_names(), 0, 0
    for name in files:
        path = ROOT / name
        text = path.read_text()
        lines, count = rewrite(text.split("\n"), names)
        if count:
            total, touched = total + count, touched + 1
            if apply:
                path.write_text("\n".join(lines))
    print(f"{total} comment lines in {touched} files" + ("" if apply else " (dry run: --apply writes them)"))


if __name__ == "__main__":
    main()
