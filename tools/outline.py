#!/usr/bin/env python3
"""Move in-class inline member functions out of a class body.

Usage: tools/outline.py HEADER CLASS NAME [NAME ...]

Each NAME's body leaves CLASS: the class keeps `SIG TSTRIPPED;` and an
`inline` definition is added right after the class. ProDG puts constants of
in-class inline members that a unit doesn't use into that unit's .rodata
anyway (after the vtable); moved out of the class, they stop showing up in
units that don't call them. See docs/prodg_notes.md (TSTRIPPED).
"""
import re, sys


def strip_defaults(sig):
    """`sig` without default arguments: `f(int a = 0, T *p = (T *)0)` -> `f(int a, T *p)`."""
    out, depth, skip, quote = [], 0, False, None
    for k, c in enumerate(sig):
        if quote or c in '"\'':  # inside a string or character literal: no structure
            if quote is None:
                quote = c
            elif c == quote and sig[k - 1] != '\\':
                quote = None
            if not skip:
                out.append(c)
            continue
        if c in '([':
            depth += 1
        elif c in ')]':
            depth -= 1
            if depth == 0:
                skip = False
        elif c == ',' and depth == 1:
            skip = False
        elif c == '=' and depth == 1 and not skip and sig[k + 1:k + 2] != '=' and sig[k - 1:k] not in '=!<>':
            skip = True
            while out and out[-1] == ' ':
                out.pop()
            continue
        if not skip or (depth == 0 and c == ')') or (c == ',' and depth == 1):
            out.append(c)
    return ''.join(out)

p, cls, names = sys.argv[1], sys.argv[2], sys.argv[3:]
s = open(p).read()
m = re.search(r'^(?:class|struct) ' + cls + r'\b[^;{]*\{', s, re.M)
start = m.end()
depth = 1; i = start
while depth:
    if s[i] == '{': depth += 1
    elif s[i] == '}': depth -= 1
    i += 1
end = s.index(';', i) + 1          # after '};'
body = s[start:i - 1]
outs = []
for n in names:
    mm = re.search(r'^([ \t]*)((?:static |virtual )?[^\n;{}]*?(?<!\w)' + re.escape(n) + r'\s*\([^;{]*?\)\s*(?:const)?)\s*\{', body, re.M)
    if not mm: sys.exit('not found: ' + n)
    j = mm.end(); d = 1
    while d:
        if body[j] == '{': d += 1
        elif body[j] == '}': d -= 1
        j += 1
    inner = body[mm.end():j - 1]
    sig = mm.group(2).strip()
    rest = body[j:]
    rest = rest[1:] if rest.startswith('\n') else rest
    body = body[:mm.start()] + mm.group(1) + sig + ' TSTRIPPED;\n' + rest
    # out of the class: no static/virtual keyword and no default arguments
    osig = re.sub(r'^(?:static|virtual)\s+', '', sig)
    osig = strip_defaults(osig)
    osig = re.sub(r'(?<!\w)' + re.escape(n) + r'\s*\(', cls + '::' + n + '(', osig, count=1)
    lines = [l.strip() for l in inner.strip().split('\n')]
    if len(lines) == 1:
        text = 'inline ' + osig + '\n{\n    ' + lines[0] + '\n}\n'
    else:
        # re-indent the body to 4 spaces
        raw = inner.strip().split('\n')
        raw[0] = ' ' * (len(inner.strip('\n').split('\n')[0]) - len(inner.strip('\n').split('\n')[0].lstrip())) + raw[0]
        ind = min(len(l) - len(l.lstrip()) for l in raw if l.strip())
        text = 'inline ' + osig + '\n{\n' + '\n'.join(('    ' + l[ind:]) if l.strip() else '' for l in raw) + '\n}\n'
    outs.append(text)
s = s[:start] + body + s[i - 1:end] + '\n\n' + '\n'.join(outs).rstrip('\n') + '\n' + s[end:]
open(p, 'w').write(s)
print('moved', len(outs))
