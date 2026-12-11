#!/usr/bin/env python3
"""select_jobs.py [MAXSIZE] [MAXFN] [MINSIZE] [SUFFIX]: write queue.jsonl in the data folder, one job per unit that
has source, listing its unmatched functions of at most MAXSIZE bytes (default
200), at most MAXFN per job (default 10). Units with the most small unmatched
functions first; inside a job, unwritten functions first, then by size."""
import json, os, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import DATA, REPO  # noqa: E402
from nulib import read_snapshot  # noqa: E402
MAXSIZE = int(sys.argv[1]) if len(sys.argv) > 1 else 200
MAXFN = int(sys.argv[2]) if len(sys.argv) > 2 else 10
MINSIZE = int(sys.argv[3]) if len(sys.argv) > 3 else 0
SUFFIX = sys.argv[4] if len(sys.argv) > 4 else ''
OUT = 'queue.jsonl' if not SUFFIX else f'queue{SUFFIX}.jsonl'
r = json.load(open(f'{REPO}/build/GNOE78/report.json'))
jobs = []
for u in r['units']:
    n = u['name']
    if not (n.startswith('main_vm/game/') or n.startswith('main_vm/toshi/')):
        continue
    unit = n.split('/', 1)[1]
    if not os.path.exists(f'{REPO}/src/{unit}.cpp'):
        continue
    fns = []
    for f in u.get('functions', []):
        p = f.get('fuzzy_match_percent') or 0.0
        sz = int(f['size'])
        if p >= 100 or sz > MAXSIZE or sz <= MINSIZE:
            continue
        st = read_snapshot(unit).get(f['name'], ('?',))[0]
        if st in ('VERIFIED', 'UNVERIFIED'):
            continue  # instructions already match: a naming chore, not for the model
        fns.append({'name': f['name'], 'size': sz, 'pct': round(p, 1), 'status': st})
    if not fns:
        continue
    fns.sort(key=lambda f: (f['status'] != 'MISSING', f['size']))
    fns = fns[:MAXFN]
    jobs.append({'id': unit.replace('/', '_') + SUFFIX, 'unit': unit, 'functions': fns})
jobs.sort(key=lambda j: -len(j['functions']))
with open(DATA / OUT, 'w') as fp:
    for j in jobs:
        fp.write(json.dumps(j) + '\n')
print(len(jobs), 'jobs,', sum(len(j['functions']) for j in jobs), 'functions')
