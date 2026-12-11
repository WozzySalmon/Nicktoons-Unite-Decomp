#!/usr/bin/env python3
"""land.py JOBID [--msg TEXT]: apply fn/out/JOBID.patch to main, rebuild,
check, and commit it with an explicit path list.

Checks: both OKs, check_link, report_diff (main before vs after) nothing
worse, and the gained functions still VERIFIED in main. On any failure the
patch is backed out (git checkout of exactly its paths) and main stays clean.
After a commit, refreshes the fncmp snapshots (build/GNOE78/fncmp/) for the unit and every unit that
includes a changed header.
"""
import json, re, shutil, subprocess, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import DATA as F, REPO  # noqa: E402
from nulib import snapshot_path  # noqa: E402
JID = sys.argv[1]
msg_extra = sys.argv[sys.argv.index('--msg') + 1] if '--msg' in sys.argv else ''
if JID.startswith('cal_'):
    sys.exit('land: cal_ jobs are model tests (tools/swarm/calibrate.py); they never land')
info = json.loads((F / 'out' / f'{JID}.json').read_text())
patch = F / 'out' / f'{JID}.patch'
UNIT = info['unit']


def sh(cmd, **kw):
    p = subprocess.run(cmd, cwd=REPO, shell=isinstance(cmd, str), stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, text=True, **kw)
    return p.returncode, p.stdout


def fail(why, paths=()):
    if paths:
        sh(['git', 'reset', '-q', 'HEAD', '--'] + list(paths))
        for p in paths:
            if sh(['git', 'cat-file', '-e', f'HEAD:{p}'])[0] == 0:
                sh(['git', 'checkout', 'HEAD', '--', p])
            else:
                (REPO / p).unlink(missing_ok=True)
        sh("python3 configure.py >/dev/null && rm -f build/GNOE78/ok && ninja >/dev/null 2>&1")
    (F / 'jobs' / JID / 'land.txt').write_text('failed: ' + why + '\n')
    sys.exit(f'land {JID} FAILED: {why}')


if '--as-is' not in sys.argv and sh(['git', 'status', '--porcelain', '--untracked-files=no'])[1].strip():
    sys.exit('main has uncommitted changes')
if sh(['git', 'rev-parse', '--abbrev-ref', 'HEAD'])[1].strip() != 'main':
    sys.exit('main repo is not on branch main')
if '--as-is' in sys.argv:
    shutil.copy2(F / 'tmp' / 'head_report.json', F / 'tmp' / 'land_report_base.json')
else:
    sh("rm -f build/GNOE78/ok && ninja >/dev/null 2>&1")
    shutil.copy2(REPO / 'build/GNOE78/report.json', F / 'tmp' / 'land_report_base.json')
if '--as-is' in sys.argv:
    # the patch was applied and edited by hand: land main's current changes
    paths = sh(['git', 'diff', '--name-only', 'HEAD'])[1].split()
    sh(['git', 'add', '--'] + paths)
else:
    paths = re.findall(r'^diff --git a/(\S+) b/', patch.read_text(), re.M)
    rc, out = sh(['git', 'apply', '-3', '--recount', '--index', str(patch)])
    if rc:
        fail('patch does not apply: ' + out[-600:], paths)
rc, out = sh("python3 configure.py >/dev/null && rm -f build/GNOE78/ok && ninja 2>&1 | grep -E ': OK|FAILED|rror' | head -20", timeout=900)
if out.count(': OK') != 2:
    fail('build not OK: ' + out[-600:], paths)
rc, out = sh(['python3', 'tools/check_link.py'])
if rc:
    fail('check_link: ' + out[-600:], paths)
rc, out = sh(['python3', 'tools/report_diff.py', str(F / 'tmp' / 'land_report_base.json'), 'build/GNOE78/report.json'])
if rc:
    fail('report got worse: ' + out[-800:], paths)
_, allq = sh(['python3', 'tools/fncmp.py', f'src/{UNIT}.cpp', '--all', '-q'])
now = {m.group(1): m.group(2) for m in re.finditer(r'^\s+(\S+)\s+(VERIFIED|UNVERIFIED|differs|MISSING)\b', allq, re.M)}
kept = [g for g in info['gained'] if now.get(g) == 'VERIFIED']
if not kept:
    fail('no gained function verifies in main', paths)
# log the matches in the attempts log (tools/attempts.py), in the same commit
import datetime  # noqa: E402
import attempts  # noqa: E402
_acct = F / 'jobs' / JID / 'account'
_who = _acct.read_text().split()[0].split('/')[-1] if _acct.exists() else 'muse-ember-1.1-free'
attempts.append([{'function': g, 'unit': UNIT, 'who': _who, 'date': datetime.date.today().isoformat(),
                  'result': 'matched', 'note': f'job:{JID} landed'} for g in kept])
if 'config/GNOE78/attempts.tsv' not in paths:
    paths.append('config/GNOE78/attempts.tsv')
names = ', '.join(kept[:6]) + (f' and {len(kept) - 6} more' if len(kept) > 6 else '')
acct = F / 'jobs' / JID / 'account'
model = acct.read_text().split()[0].split('/')[-1].replace('-free', '') if acct.exists() else 'free model'
title = f'{UNIT.split("/")[-1]}: match {len(kept)} function{"s" * (len(kept) != 1)} ({model})'
body = f'Verified with tools/fncmp.py: {names}.'
if info['headers']:
    body += '\nHeaders changed: ' + ', '.join(info['headers']) + '.'
if msg_extra:
    body += '\n' + msg_extra
body += '\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'
rc, out = sh(['git', 'commit', '-q', '-m', title + '\n\n' + body, '--'] + paths)
if rc:
    fail('commit failed: ' + out, paths)
h = sh(['git', 'rev-parse', '--short', 'HEAD'])[1].strip()
shutil.copy2(REPO / 'build/GNOE78/report.json', F / 'tmp' / 'head_report.json')
(F / 'jobs' / JID / 'land.txt').write_text(f'landed {h}\n')
# refresh snapshots
units = {UNIT}
headers = [p for p in paths if p.startswith('include/')]
if headers:
    _, deps = sh(['ninja', '-t', 'deps'])
    cur = None
    for l in deps.splitlines():
        m = re.match(r'build/GNOE78/src/(\S+)\.o:', l)
        if m:
            cur = m.group(1)
        elif cur and l.strip() in headers:
            units.add(cur)
for u in units:
    _, t = sh(['python3', 'tools/fncmp.py', f'src/{u}.cpp', '--all', '-q'])
    snapshot_path(u).parent.mkdir(parents=True, exist_ok=True)
    snapshot_path(u).write_text(t)
print(f'landed {JID} as {h}: {title}')
