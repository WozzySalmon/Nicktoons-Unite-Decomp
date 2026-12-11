#!/usr/bin/env python3
"""select_jobs.py [--tier free|paid --model M] [MAXSIZE] [MAXFN] [MINSIZE] [SUFFIX]: write queue[SUFFIX].jsonl in the data folder, one job per unit that
has source, listing its unmatched functions of at most MAXSIZE bytes (default
200), at most MAXFN per job (default 10). Units with the most small unmatched
functions first; inside a job, unwritten functions first, then by size."""
import json, os, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import DATA, REPO  # noqa: E402
from nulib import read_snapshot  # noqa: E402
import attempts  # noqa: E402
# The attempts ladder (tools/attempts.py): a free-model queue skips functions a
# free model already failed on, a paid-model queue those a paid model or Claude
# failed on; parked functions go to nobody.
TIER = attempts.FREE
MODEL = None
if '--tier' in sys.argv:
    i = sys.argv.index('--tier')
    TIER = {'free': attempts.FREE, 'paid': attempts.PAID}[sys.argv[i + 1]]
    del sys.argv[i:i + 2]
if '--model' in sys.argv:
    i = sys.argv.index('--model')
    MODEL = sys.argv[i + 1]
    del sys.argv[i:i + 2]
if TIER == attempts.PAID and not MODEL:
    sys.exit('--tier paid needs --model M (paid jobs only run on a runner started for them)')
OUT_OF_SCOPE = {'game/Unk7F2465C0', 'game/Unk7F25E5D8'}  # OPCODE / Ice
TRIED = attempts.summary()
MAXSIZE = int(sys.argv[1]) if len(sys.argv) > 1 else 200
MAXFN = int(sys.argv[2]) if len(sys.argv) > 2 else 10
MINSIZE = int(sys.argv[3]) if len(sys.argv) > 3 else 0
SUFFIX = sys.argv[4] if len(sys.argv) > 4 else ('_paid' if TIER == attempts.PAID else '')
OUT = 'queue.jsonl' if not SUFFIX else f'queue{SUFFIX}.jsonl'
r = json.load(open(f'{REPO}/build/GNOE78/report.json'))
jobs = []
for u in r['units']:
    n = u['name']
    if not (n.startswith('main_vm/game/') or n.startswith('main_vm/toshi/')):
        continue
    unit = n.split('/', 1)[1]
    if unit in OUT_OF_SCOPE or not os.path.exists(f'{REPO}/src/{unit}.cpp'):
        continue
    snap = read_snapshot(unit)
    fns = []
    for f in u.get('functions', []):
        p = f.get('fuzzy_match_percent') or 0.0
        sz = int(f['size'])
        if p >= 100 or sz > MAXSIZE or sz <= MINSIZE:
            continue
        st = snap.get(f['name'], ('?',))[0]
        if st in ('VERIFIED', 'UNVERIFIED'):
            continue  # instructions already match: a naming chore, not for the model
        a = TRIED.get(attempts.key(unit, f['name']))
        if a and (a['parked'] or a['failed_tier'] >= TIER):
            continue  # a model at this tier or above already failed on it
        fns.append({'name': f['name'], 'size': sz, 'pct': round(p, 1), 'status': st})
    if not fns:
        continue
    fns.sort(key=lambda f: (f['status'] != 'MISSING', f['size']))
    fns = fns[:MAXFN]
    job = {'id': unit.replace('/', '_') + SUFFIX, 'unit': unit, 'functions': fns}
    if MODEL:
        job['model'] = MODEL
    jobs.append(job)
jobs.sort(key=lambda j: -len(j['functions']))
with open(DATA / OUT, 'w') as fp:
    for j in jobs:
        fp.write(json.dumps(j) + '\n')
print(len(jobs), 'jobs,', sum(len(j['functions']) for j in jobs), 'functions, in', DATA / OUT)
used = [j['id'] for j in jobs if (DATA / 'jobs' / j['id'] / 'status').exists()]
if used:
    print(f'warning: {len(used)} of these job ids already ran (fnswarm.py skips them); use a new SUFFIX:',
          ' '.join(used[:5]))
