#!/usr/bin/env python3
"""land.py JOBID [--msg TEXT] [--as-is]: land an accepted swarm patch on main.

Default: apply out/JOBID.patch to a clean main, rebuild, check, and commit it
with an explicit path list. --as-is: the patch was already applied in main
and fixed by hand; land main's current changes under src/, include/,
config/ and docs/ (new files included) instead.

Steps:
1. Baseline. Build main without the change (for --as-is the hand edits are
   saved to out/JOBID.asis.patch plus copies of new files, taken out, and
   put back after), keep its report.json, and fncmp the unit and every unit
   that includes a changed header.
2. Apply the change, build (configure.py and ninja must exit 0 and print both
   OKs), tools/check_link.py, tools/report_diff.py against the baseline
   (nothing at 100% got worse).
3. fncmp again: no function of the unit or of a header user that was
   VERIFIED in the baseline may be lost, and at least one function must be
   newly VERIFIED. Functions are compared by original address, so renames
   during review don't count as losses or gains.
4. Log the matches in config/GNOE78/attempts.tsv and commit everything.

On any failure the default mode backs the patch out (main is clean again);
--as-is leaves the hand edits in the working tree (unstaged) so they can be
fixed and landed again. cal_ jobs (model tests) never land.
"""
import datetime
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import DATA as F, REPO  # noqa: E402
import attempts  # noqa: E402
from nulib import build, function_address, parse_fncmp, snapshot_path  # noqa: E402

JID = sys.argv[1]
AS_IS = '--as-is' in sys.argv
msg_extra = sys.argv[sys.argv.index('--msg') + 1] if '--msg' in sys.argv else ''
if JID.startswith('cal_'):
    sys.exit('land: cal_ jobs are model tests (tools/swarm/calibrate.py); they never land')
info = json.loads((F / 'out' / f'{JID}.json').read_text())
patch = F / 'out' / f'{JID}.patch'
UNIT = info['unit']
TMP = F / 'tmp'
TMP.mkdir(parents=True, exist_ok=True)
SAVED = F / 'out' / f'{JID}.asis.patch'
SAVED_NEW = F / 'out' / f'{JID}.asis.new'
AREAS = ('src/', 'include/', 'config/', 'docs/')


def sh(cmd, **kw):
    p = subprocess.run(cmd, cwd=REPO, shell=isinstance(cmd, str), stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, text=True, **kw)
    return p.returncode, p.stdout


def revert(paths):
    """Put `paths` back to HEAD (tracked) or remove them (new)."""
    sh(['git', 'reset', '-q', 'HEAD', '--'] + list(paths))
    for p in paths:
        if sh(['git', 'cat-file', '-e', f'HEAD:{p}'])[0] == 0:
            sh(['git', 'checkout', 'HEAD', '--', p])
        else:
            (REPO / p).unlink(missing_ok=True)


def restore_as_is():
    """Put the saved hand edits back into the working tree."""
    if SAVED.exists() and SAVED.stat().st_size:
        rc, out = sh(['git', 'apply', '--binary', str(SAVED)])
        if rc:
            sys.exit(f'land {JID}: could not put the hand edits back ({out.strip()[-300:]}); '
                     f'they are saved in {SAVED} and {SAVED_NEW}')
    if SAVED_NEW.exists():
        for f in SAVED_NEW.rglob('*'):
            if f.is_file():
                dst = REPO / f.relative_to(SAVED_NEW)
                dst.parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(f, dst)


ATTEMPTS = REPO / 'config/GNOE78/attempts.tsv'
attempts_before = None  # attempts.tsv's bytes before this script added rows


def fail(why, paths=()):
    if attempts_before is not None:
        ATTEMPTS.write_bytes(attempts_before)
    if AS_IS:
        sh(['git', 'reset', '-q', 'HEAD', '--'] + list(paths))  # unstage only: the hand edits stay
        note = f' (hand edits left in the working tree; saved copy: {SAVED})'
    else:
        revert(paths)
        note = ''
    build()
    (F / 'jobs' / JID / 'land.txt').write_text('failed: ' + why + '\n')
    sys.exit(f'land {JID} FAILED: {why}{note}')


def header_users(headers):
    users = set()
    if headers:
        _, deps = sh(['ninja', '-t', 'deps'])
        cur = None
        for l in deps.splitlines():
            m = re.match(r'build/GNOE78/src/(\S+)\.o:', l)
            if m:
                cur = m.group(1)
            elif cur and l.strip() in headers:
                users.add(cur)
    return users


def fncmp_by_addr(unit):
    """{original address or name: (name, status)} of `unit` now."""
    _, t = sh(['python3', 'tools/fncmp.py', f'src/{unit}.cpp', '--all', '-q'])
    if 'summary (' not in t:
        return None, t
    out = {}
    for n, (s, _) in parse_fncmp(t).items():
        a = function_address(unit, n)  # rereads symbols.txt when the patch changed it
        out[a if a is not None else n] = (n, s)
    return out, t


# --- where the change is -----------------------------------------------------------
_, branch = sh(['git', 'rev-parse', '--abbrev-ref', 'HEAD'])
if branch.strip() != 'main':
    sys.exit('main repo is not on branch main')
_, status = sh(['git', 'status', '--porcelain', '-uall', '--'] + list(AREAS))
changed = sorted({p for l in status.splitlines() for p in l[3:].split(' -> ')})  # a rename: both paths
if AS_IS:
    paths = changed
    if not paths:
        sys.exit('--as-is: no changes in main to land')
else:
    if sh(['git', 'status', '--porcelain', '--untracked-files=no'])[1].strip():
        sys.exit('main has uncommitted changes')
    text = patch.read_text()
    paths = sorted(set(re.findall(r'^diff --git a/(\S+) b/', text, re.M) + re.findall(r'^diff --git a/\S+ b/(\S+)', text, re.M)))
headers = [p for p in paths if p.startswith('include/')]

# --- 1. baseline ---------------------------------------------------------------------------
if AS_IS:
    tracked = [p for p in paths if sh(['git', 'cat-file', '-e', f'HEAD:{p}'])[0] == 0]
    new = [p for p in paths if p not in tracked]
    diff = sh(['git', 'diff', '--binary', 'HEAD', '--'] + tracked)[1] if tracked else ''
    SAVED.write_text(diff)
    shutil.rmtree(SAVED_NEW, ignore_errors=True)
    for p in new:
        dst = SAVED_NEW / p
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(REPO / p, dst)
    revert(paths)
try:
    ok, out = build()
    if not ok:
        sys.exit('land: main does not build without the change: ' + ' | '.join(out[-4:]))
    shutil.copy2(REPO / 'build/GNOE78/report.json', TMP / 'land_report_base.json')
    users = header_users(headers) - {UNIT}
    before = {}
    for u in [UNIT] + sorted(users):
        before[u], _ = fncmp_by_addr(u)
finally:
    if AS_IS:
        restore_as_is()

# --- 2-4. apply, check, commit ---------------------------------------------------------------
try:
    if not AS_IS:
        rc, out = sh(['git', 'apply', '-3', '--recount', '--index', str(patch)])
        if rc:
            fail('patch does not apply: ' + out[-600:], paths)
    ok, out = build()
    if not ok:
        fail('build not OK: ' + ' | '.join(out[-8:]), paths)
    rc, out = sh(['python3', 'tools/check_link.py'])
    if rc:
        fail('check_link: ' + out[-600:], paths)
    rc, out = sh(['python3', 'tools/report_diff.py', str(TMP / 'land_report_base.json'), 'build/GNOE78/report.json'])
    if rc:
        fail('report got worse: ' + out[-800:], paths)
    after, after_text = {}, {}
    lost = []
    for u in [UNIT] + sorted(users):
        after[u], after_text[u] = fncmp_by_addr(u)
        if after[u] is None:
            fail(f'fncmp failed on {u}', paths)
        for k, (n, s) in (before[u] or {}).items():
            if s == 'VERIFIED' and after[u].get(k, (n, 'gone'))[1] != 'VERIFIED':
                lost.append(f'{u}:{n}')
    if lost:
        fail('VERIFIED functions lost: ' + ' '.join(lost[:6]), paths)
    kept = [n for k, (n, s) in after[UNIT].items()
            if s == 'VERIFIED' and (before[UNIT] or {}).get(k, (n, None))[1] != 'VERIFIED']
    if not kept:
        fail('no newly VERIFIED function in main', paths)

    acct = F / 'jobs' / JID / 'account'
    who = attempts.model_name(acct.read_text().split()[0]) if acct.exists() else 'muse-ember-1.1-free'
    attempts_before = ATTEMPTS.read_bytes()
    attempts.append([{'function': g, 'unit': UNIT, 'who': who, 'date': datetime.date.today().isoformat(),
                      'result': 'matched', 'note': f'job:{JID} landed'} for g in kept])
    if 'config/GNOE78/attempts.tsv' not in paths:
        paths.append('config/GNOE78/attempts.tsv')
    sh(['git', 'add', '--'] + paths)
    names = ', '.join(kept[:6]) + (f' and {len(kept) - 6} more' if len(kept) > 6 else '')
    title = f'{UNIT.split("/")[-1]}: match {len(kept)} function{"s" * (len(kept) != 1)} ({who.replace("-free", "")})'
    body = f'Verified with tools/fncmp.py: {names}.'
    if headers:
        body += '\nHeaders changed: ' + ', '.join(headers) + '.'
    if AS_IS:
        body += '\nFixed by hand in review before landing.'
    if msg_extra:
        body += '\n' + msg_extra
    body += '\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'
    rc, out = sh(['git', 'commit', '-q', '-m', title + '\n\n' + body, '--'] + paths)
    if rc:
        fail('commit failed: ' + out, paths)
except SystemExit:
    raise
except BaseException as e:  # an error or Ctrl-C between apply and commit: leave main clean
    fail(f'interrupted: {e!r}', paths)

h = sh(['git', 'rev-parse', '--short', 'HEAD'])[1].strip()
(F / 'jobs' / JID / 'land.txt').write_text(f'landed {h}\n')
for u, t in after_text.items():
    snap = snapshot_path(u)
    snap.parent.mkdir(parents=True, exist_ok=True)
    tmp = snap.with_name(f'{snap.name}.{os.getpid()}.tmp')
    tmp.write_text(t)
    os.replace(tmp, snap)
SAVED.unlink(missing_ok=True)
shutil.rmtree(SAVED_NEW, ignore_errors=True)
print(f'landed {JID} as {h}: {title}')
