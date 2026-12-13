#!/usr/bin/env python3
"""gate.py WT JOBID: judge an agent's uncommitted changes in slot worktree WT.

Last line of output is the verdict: `accepted N ...`, `nochange ...` or
`rejected REASON`. Accepted jobs get fn/out/JOBID.patch (git diff vs the
slot's base commit) and fn/out/JOBID.json (gained functions).

Checks, in order:
1. Paths: only src/UNIT.cpp, include/, config/GNOE78/symbols.txt and
   docs/units/UNIT.md (or docs/unit_notes.md). Other paths are reverted (noted).
2. Hack scan of added lines (volatile, register pins, asm other than
   `__asm__("label")`, pragma, noinline, goto, do-while(0), VARIANT blocks).
3. Build: both OKs; tools/check_link.py.
4. report_diff.py base vs new: nothing at 100% got worse.
5. The unit's fncmp --all -q: nothing VERIFIED at the start is lost; count
   functions newly VERIFIED.
6. If headers changed: fncmp --all -q of every other unit that includes
   them, before and after the header change (no VERIFIED function lost).
"""
import json, os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import DATA as F  # noqa: E402
from nulib import build, code_ranges, function_index, resolve_address  # noqa: E402
WT = Path(sys.argv[1])
JID = sys.argv[2]
D = F / 'jobs' / JID
job = json.loads((D / 'job.json').read_text())  # saved by fnswarm.py when the job started
UNIT = job['unit']
ALLOWED = {f'src/{UNIT}.cpp', 'config/GNOE78/symbols.txt', f'docs/units/{UNIT}.md', 'docs/unit_notes.md'}


def sh(cmd, **kw):
    p = subprocess.run(cmd, cwd=WT, shell=isinstance(cmd, str), stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, text=True, **kw)
    return p.returncode, p.stdout


def verdict(s):
    if s.startswith('rejected'):
        try:
            (F / 'out' / 'rejected').mkdir(parents=True, exist_ok=True)
            b = (D / 'base_commit').read_text().strip()
            (F / 'out' / 'rejected' / f'{JID}.patch').write_text(sh(['git', 'diff', '--cached', '--binary', b])[1])
        except Exception:
            pass
    print(s)
    sys.exit(0)


def statuses(text):
    out = {}
    for l in text.splitlines():
        m = re.match(r'\s+(\S+)\s+(VERIFIED|UNVERIFIED|differs|MISSING)\b(.*)', l)
        if m:
            out[m.group(1)] = (m.group(2), m.group(3).strip())
    return out


base = sh(['cat', str(D / 'base_commit')])[1].strip()
# slot-local links and build output are never part of a job
LOCAL = ('.venv', 'orig/', 'build/', 'build.ninja', 'objdiff.json', 'compile_commands.json', '.ninja_')
def stage():
    _, st = sh(['git', 'status', '--porcelain', '-uall'])
    for l in st.splitlines():
        p = l[3:].split(' -> ')[-1]
        if not p.startswith(LOCAL):
            sh(['git', 'add', '-A', '--', p])
stage()
_, names = sh(['git', 'diff', '--cached', '--name-only', base])
reverted = []
for p in names.split():
    if p in ALLOWED or (p.startswith('include/') and not p.endswith('.orig')):
        continue
    reverted.append(p)
    if sh(['git', 'cat-file', '-e', f'{base}:{p}'])[0] == 0:
        sh(['git', 'checkout', base, '--', p])
    else:
        sh(['git', 'rm', '-q', '--cached', '-f', p])
        try:
            os.remove(WT / p)
        except OSError:
            pass
if reverted:
    print('reverted paths outside the task:', ' '.join(reverted))
stage()
_, names = sh(['git', 'diff', '--cached', '--name-only', base])
code_paths = [p for p in names.split() if not p.startswith('docs/')]
if not code_paths:
    verdict('nochange no code changes')

_, diff = sh(['git', 'diff', '--cached', '-U0', base, '--'] + [p for p in code_paths if p != 'config/GNOE78/symbols.txt'])
HACKS = [
    (r'\bvolatile\b', 'volatile'),
    (r'\bregister\b', 'register'),
    # inline asm; the allowed `DECLARATION __asm__("label")` is removed before the scan
    (r'\b(asm|__asm|__asm__)\b', 'inline asm'),
    (r'#\s*pragma', 'pragma'),
    (r'noinline|__attribute__|__attribute\b', 'attribute'),
    (r'\bgoto\b', 'goto'),
    (r'while\s*\(\s*0\s*\)', 'do-while(0)'),
    (r'\bVARIANT\b', 'leftover VARIANT block'),
]
CONTROL = {'if', 'else', 'while', 'for', 'do', 'return', 'switch', 'case', 'goto'}
# a declaration's symbol name: `void Init() __asm__("fn_7F0115C4");` or
# `static T *ms_p __asm__("lbl_...");` -- after `)`, `]` or a name, never after a
# control keyword, and followed by `;`, `,` or `=`
ASM_LABEL = re.compile(r'([\w)\]])\s*__asm__\s*\(\s*"[A-Za-z_][\w.$]*"\s*\)(?=\s*[;,=])')


def code_only(line, in_comment):
    """`line` with comments removed and character literals blanked (string
    literals kept), and whether a /* comment is still open at its end."""
    if not in_comment:
        # the inside or end of a block comment that opened above the diff's lines
        if re.match(r'\s*\*(\s|/|$)', line):
            return '', '*/' not in line
        end, start = line.find('*/'), line.find('/*')
        if end >= 0 and (start < 0 or end < start) and '"' not in line[:end]:
            line = line[end + 2:]
    out, i, n = [], 0, len(line)
    while i < n:
        if in_comment:
            j = line.find('*/', i)
            if j < 0:
                return ''.join(out), True
            i, in_comment = j + 2, False
            out.append(' ')
        elif line.startswith('//', i):
            break
        elif line.startswith('/*', i):
            in_comment, i = True, i + 2
        elif line[i] in '"\'':
            q, j = line[i], i + 1
            while j < n and line[j] != q:
                j += 2 if line[j] == '\\' else 1
            out.append(line[i:j + 1] if q == '"' else "' '")
            i = j + 1
        else:
            out.append(line[i])
            i += 1
    return ''.join(out), in_comment


def allowed_label(m):
    before = m.string[:m.end(1)]
    words = set(re.findall(r'\w+', before))
    return m.group(0) if words & CONTROL else m.group(1)


LABEL_ONLY = re.compile(r'\s*__asm__\s*\(\s*"[A-Za-z_][\w.$]*"\s*\)(?=\s*[;,=])')
hits = []
in_comment, prev = False, ''
for l in diff.splitlines():
    if l.startswith(('+++', '---', '@@', 'diff ')):
        in_comment, prev = False, ''  # a new file or hunk: the scan starts fresh
        continue
    if l.startswith('+'):
        code, in_comment = code_only(l[1:], in_comment)
        # the label on its own line under a declaration that ends on the line above
        m = LABEL_ONLY.match(code)
        if m and re.search(r'[\w)\]]\s*$', prev) and not set(re.findall(r'\w+', prev)) & CONTROL:
            code = code[m.end():]
        if code.strip():
            prev = code
        code = ASM_LABEL.sub(allowed_label, code)
        code = re.sub(r'"(\\.|[^"\\])*"', '""', code)  # words in strings don't count
        for pat, what in HACKS:
            if re.search(pat, code):
                hits.append(f'{what}: {l[1:].strip()[:100]}')
if hits:
    print('\n'.join(hits))
    verdict('rejected hack: ' + hits[0])

ok, out = build(WT)
if not ok:
    print('\n'.join(out[-20:]))
    verdict('rejected build not OK (or ninja failed)')
rc, out = sh(['python3', 'tools/check_link.py'])
if rc:
    print(out[-1500:])
    verdict('rejected check_link')
rc, out = sh(['python3', 'tools/report_diff.py', str(D / 'report_base.json'), 'build/GNOE78/report.json'])
print(out.strip()[-1500:])
if rc:
    verdict('rejected report got worse')

_, after = sh(['python3', 'tools/fncmp.py', f'src/{UNIT}.cpp', '--all', '-q'])
(D / 'allq_after.txt').write_text(after)
b, a = statuses((D / 'allq_base.txt').read_text()), statuses(after)
# compare by original address, so a rename isn't a loss plus a gain: the base
# names resolve through the base commit's symbols.txt, the new ones through the
# slot's; names several units share (static initializers) by UNIT's code range
_, base_syms = sh(['git', 'show', f'{base}:config/GNOE78/symbols.txt'])
base_idx = function_index(base_syms)
now_idx = function_index((WT / 'config/GNOE78/symbols.txt').read_text())
code_rng = code_ranges((WT / 'config/GNOE78/splits.txt').read_text()).get(UNIT)


def addr_of(name, idx):
    a = resolve_address(idx, code_rng, name)
    return a if a is not None else name


def show(k):
    return f'0x{k:08X}' if isinstance(k, int) else k


b_by = {addr_of(n, base_idx): s for n, (s, _) in b.items()}
a_by = {addr_of(n, now_idx): (n, s) for n, (s, _) in a.items()}
lost = [show(k) for k, s in b_by.items() if s == 'VERIFIED' and a_by.get(k, (None, 'gone'))[1] != 'VERIFIED']
gained = [n for k, (n, s) in a_by.items() if s == 'VERIFIED' and b_by.get(k) != 'VERIFIED']
if lost:
    verdict('rejected unit lost VERIFIED: ' + ' '.join(lost[:5]))

headers = [p for p in code_paths if p.startswith('include/')]
if headers:
    _, deps = sh(['ninja', '-t', 'deps'])
    users, cur = set(), None
    for l in deps.splitlines():
        m = re.match(r'build/GNOE78/src/(\S+)\.o:', l)
        if m:
            cur = m.group(1)
        elif cur and l.strip() in headers and cur != UNIT:
            users.add(cur)
    print(f'headers changed: {" ".join(headers)}; checking {len(users)} other units')

    def allq(u):
        _, t = sh(['python3', 'tools/fncmp.py', f'src/{u}.cpp', '--all', '-q'])
        return statuses(t)

    # baseline: the same slot with the base commit's headers put back
    saved = {h: (WT / h).read_bytes() if (WT / h).exists() else None for h in headers}
    for h in headers:
        if sh(['git', 'cat-file', '-e', f'{base}:{h}'])[0] == 0:
            sh(['git', 'checkout', base, '--', h])
        else:
            (WT / h).unlink()
    try:
        with ThreadPoolExecutor(8) as ex:
            before = dict(zip(sorted(users), ex.map(allq, sorted(users))))
    finally:
        for h, data in saved.items():
            if data is not None:
                (WT / h).write_bytes(data)
            else:
                (WT / h).unlink(missing_ok=True)  # the agent deleted it
        stage()
    with ThreadPoolExecutor(8) as ex:
        after_u = dict(zip(sorted(users), ex.map(allq, sorted(users))))
    broken = [f'{u}:{n}' for u in sorted(users) for n, (st, _) in before[u].items()
              if st == 'VERIFIED' and after_u[u].get(n, ('gone',))[0] != 'VERIFIED']
    if broken:
        print('\n'.join(broken[:20]))
        verdict(f'rejected header change broke {len(broken)} functions in other units')

if not gained:
    verdict('nochange 0 functions gained')
(F / 'out').mkdir(exist_ok=True)
_, patch = sh(['git', 'diff', '--cached', '--binary', base])
(F / 'out' / f'{JID}.patch').write_text(patch)
(F / 'out' / f'{JID}.json').write_text(json.dumps({'unit': UNIT, 'base': base, 'gained': gained,
                                                    'headers': headers, 'reverted': reverted}, indent=1))
verdict(f'accepted {len(gained)} gained: ' + ' '.join(gained))
