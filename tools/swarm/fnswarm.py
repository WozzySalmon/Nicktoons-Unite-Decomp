#!/usr/bin/env python3
"""fnswarm.py [--slots N] [--model M]: run free pi agents on the queue in the data folder.

One job = one unit's small unmatched functions. N fixed worker slots
(fn/wt/sK, branch fn/sK), each reset to main before every job. After the agent
stops, gate.py decides: accepted (patch in fn/out/ID.patch for the lead to
land), nochange, or rejected (with reason). State lives in fn/jobs/ID/.

`touch fn/STOP` drains (no new jobs). A 429 / quota / retired-model answer
requeues the job and marks that model and account limited for 30 minutes
(RATELIMITED.<model>.<account>); jobs whose model is limited wait.
"""
import argparse, fcntl, json, os, re, shutil, subprocess, sys, threading, time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from common import DATA as F, HERE, REPO, sync_mtimes  # noqa: E402
from nulib import build  # noqa: E402

MODEL = 'opencode-go/muse-ember-1.1-free'
THINKING = 'high'
MAX_TURNS = 80
VCC_EXT = Path('/root/.pi/agent/npm/node_modules/@sting8k/pi-vcc/index.ts')
AGENT_TIMEOUT = 45 * 60
lock = threading.Lock()
main_lock = threading.Lock()


def log(msg):
    line = time.strftime('%H:%M:%S ') + msg
    print(line, flush=True)


def sh(cmd, cwd, env=None, timeout=1800):
    p = subprocess.run(cmd, cwd=cwd, shell=isinstance(cmd, str), env=env, timeout=timeout,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    return p.returncode, p.stdout


def slot_env(k):
    t = F / 'tmp' / f's{k}'
    t.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, TMP=str(t), TEMP=str(t), TMPDIR=str(t), HOME='/root')
    return env, t


def setup_slot(k):
    wt = F / 'wt' / f's{k}'
    if wt.exists():
        return wt
    with main_lock:
        sh(['git', 'branch', '-D', f'fn/s{k}'], REPO)
        rc, out = sh(['git', 'worktree', 'add', '-q', '-b', f'fn/s{k}', str(wt), 'main'], REPO)
        if rc:
            raise RuntimeError('worktree add failed: ' + out)
        for f in ('main_vm.dol', 'disc', 'files', 'sys'):
            os.symlink(REPO / 'orig/GNOE78' / f, wt / 'orig/GNOE78' / f)
        os.symlink(REPO / '.venv', wt / '.venv')
        (wt / 'build').mkdir()
        # real copies (not hard links): a tool re-download in a slot must never
        # write into main's files; -a keeps directory mtimes so ninja sees no change
        for d in ('binutils', 'tools', 'compilers', 'GNOE78'):
            subprocess.run(['cp', '-a', str(REPO / 'build' / d), str(wt / 'build' / d)], check=True)
        for f in ('.ninja_log', '.ninja_deps', 'build.ninja'):
            if (REPO / f).exists():
                shutil.copy2(REPO / f, wt / f)
        sync_mtimes(REPO, wt)
    return wt


def reset_slot(wt, env):
    if not (wt / '.venv').exists():
        os.symlink(REPO / '.venv', wt / '.venv')
    rc, out = sh('git reset -q --hard main && git clean -fdq -- src include config docs tools', wt, env)
    if rc:
        raise RuntimeError('reset failed: ' + out)
    ok, out = build(wt, env)
    if not ok:
        raise RuntimeError('baseline build failed: ' + ' | '.join(out[-6:]))


ACCOUNTS = ['first', 'second']
# (model, account) in order of preference: muse-ember on either account, then
# subq-savant (project owner, 2026-12-10: "if they hit the limit try ... SubQ Savant").
# subq-savant was tried 2026-12-10 and dropped: hacks, messy patches, 3-5x slower.
CHOICES = [(m, a) for m in ('opencode-go/muse-ember-1.1-free',) for a in ACCOUNTS]


def acct_key(a):
    return json.load(open(f'/root/.pi/agent/opencode-go.{a}-account.json'))['key']


def limit_file(model, acct):
    return F / f'RATELIMITED.{model.split("/")[-1]}.{acct}'


def limited(model, acct):
    f = limit_file(model, acct)
    return f.exists() and time.time() - f.stat().st_mtime < 1800


PREFER = None  # --model puts that model's (model, account) pairs first


def pick_choice(model=None):
    if model:  # a job that names its model uses only that model
        order = [(model, a) for a in ACCOUNTS]
    else:
        order = sorted(CHOICES, key=lambda c: c[0] != PREFER) if PREFER else CHOICES
    for m, a in order:
        if not limited(m, a):
            return m, a
    return None


def rate_limited(text):
    return bool(re.search(r'\b429\b|rate.?limit|quota|Too Many Requests|ModelDeprecated|\b410\b', text, re.I))


def run_job(job, k):
    jid, unit = job['id'], job['unit']
    d = F / 'jobs' / jid
    d.mkdir(parents=True, exist_ok=True)
    env, tmpd = slot_env(k)
    wt = setup_slot(k)
    (d / 'job.json').write_text(json.dumps(job))  # gate.py reads the job from here
    reset_slot(wt, env)
    if job.get('blank'):
        # a model test (calibrate.py): empty the functions and commit that, so
        # the gate's base is the blanked unit and the agent must rewrite them
        from calibrate import blank_functions
        if blank_functions(wt / 'src' / f'{unit}.cpp', job['blank']) != len(job['blank']):
            return 'error', 'could not blank ' + ' '.join(job['blank'])
        # a commit with no parent: the slot's history doesn't hold the answer
        rc, out = sh('git add -A -- src && c=$(git commit-tree "$(git write-tree)" -m "test: blank functions")'
                     ' && git reset -q --hard "$c"', wt, env)
        if rc:
            return 'error', 'blank commit failed: ' + out[-200:]
        ok, out = build(wt, env)
        if not ok:
            return 'error', 'blanked unit does not build: ' + ' | '.join(out[-4:])
    shutil.copy2(wt / 'build/GNOE78/report.json', d / 'report_base.json')
    _, base = sh(['python3', 'tools/fncmp.py', f'src/{unit}.cpp', '--all', '-q'], wt, env)
    if 'summary (' not in base:
        return 'error', 'baseline fncmp failed: ' + base[-200:]
    (d / 'allq_base.txt').write_text(base)
    (d / 'base_commit').write_text(sh(['git', 'rev-parse', 'HEAD'], wt)[1].strip())
    funcs = '\n'.join(f"- `{f['name']}` ({f['size']} bytes, {f['status']}, objdiff {f['pct']}%)" for f in job['functions'])
    brief = (HERE / 'brief.md').read_text().replace('{WT}', str(wt)).replace('{UNIT}', unit) \
        .replace('{FUNCS}', funcs).replace('{TMPD}', str(tmpd))
    (d / 'brief.md').write_text(brief)
    choice = pick_choice(job.get('model'))
    if choice is None:
        return 'ratelimited', 'every model and account limited'
    model, acct = choice
    (d / 'account').write_text(f'{model} {acct}\n')
    start = time.time()
    sys_prompt = HERE / 'system.md' if (HERE / 'system.md').exists() else wt / 'CLAUDE.md'
    thinking = job.get('thinking') or THINKING
    max_turns = int(job.get('max_turns') or MAX_TURNS)
    warn_turn = max(20, max_turns - 20)
    run_env = dict(env, SWARM_UNIT=unit, SWARM_WT=str(wt),
                   SWARM_MAX_TURNS=str(max_turns), SWARM_WARN_TURN=str(warn_turn))
    tools = 'read,bash,edit,write,grep,find'
    cmd = ['pi', '-p', '-nc', '-ne', '-ns', '--no-mcp',
           '-e', str(HERE / 'worker_guard.ts')]
    if VCC_EXT.exists():
        cmd += ['-e', str(VCC_EXT)]
        tools += ',vcc_recall'
    cmd += ['--tools', tools,
            '--session-dir', str(d / 'session'),
            '--model', model, '--thinking', thinking,
            '--api-key', acct_key(acct),
            '--append-system-prompt', str(sys_prompt), brief]
    with open(d / 'pi.out', 'w') as out, open(d / 'pi.err', 'w') as err:
        try:
            p = subprocess.run(cmd, cwd=wt, env=run_env, stdout=out, stderr=err, timeout=AGENT_TIMEOUT)
            rc = p.returncode
        except subprocess.TimeoutExpired:
            rc = 'timeout'
    mins = (time.time() - start) / 60
    errtext = (d / 'pi.err').read_text(errors='replace')[-4000:]
    _, diff = sh('git status --porcelain -- src include config docs', wt, env)
    hit = rate_limited(errtext)
    if hit:
        limit_file(model, acct).touch()
    tag = f'{model.split("/")[-1]} {acct}'
    if not diff.strip() and hit:
        return 'ratelimited', f'rc={rc} {mins:.1f} min ({tag})'
    rc2, verdict = sh(['python3', str(HERE / 'gate.py'), str(wt), jid], F, env, timeout=1200)
    (d / 'gate.txt').write_text(verdict)
    status = verdict.strip().splitlines()[-1].split()[0] if verdict.strip() else 'error'
    if hit and status != 'accepted':
        # the agent was cut off mid-work: try the job again later
        return 'ratelimited', f'rc={rc} {mins:.1f} min ({tag}, cut off; gate said {status})'
    return status, f'rc={rc} {mins:.1f} min ({tag}); ' + verdict.strip().splitlines()[-1]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--slots', type=int, default=6)
    ap.add_argument('--model', default=None, help='prefer this model (default: CHOICES order)')
    ap.add_argument('--first', type=int, default=0, help='first slot number (for a second runner)')
    ap.add_argument('--queue', default='queue.jsonl', help='queue file in fn/')
    ap.add_argument('--jobs', default=None, help='regex: only job ids that match (default: jobs without a model of their own)')
    ap.add_argument('--thinking', default='high', help='default thinking level for workers (e.g. medium, high)')
    ap.add_argument('--max-turns', type=int, default=80, help='turn budget before worker_guard wraps up a worker')
    a = ap.parse_args()
    global PREFER, THINKING, MAX_TURNS
    PREFER = a.model
    THINKING = a.thinking
    MAX_TURNS = a.max_turns
    started = time.time()
    claimed = set()

    def next_job(k):
        """(job, waiting): the next job to run, or None; waiting is True when
        jobs are left whose models are rate-limited right now."""
        waiting = False
        # claims are shared with other runners through the status files
        with lock, open(F / 'claim.lock', 'w') as lk:
            fcntl.flock(lk, fcntl.LOCK_EX)
            for j in [json.loads(l) for l in open(F / a.queue)]:
                st = F / 'jobs' / j['id'] / 'status'
                if j['id'] in claimed:
                    continue
                if a.jobs is not None:
                    if not re.search(a.jobs, j['id']):
                        continue
                elif j.get('model'):
                    continue  # paid or special-model jobs only run when asked for
                words = st.read_text().split() if st.exists() else []
                if words and words[0] not in ('ratelimited', 'error'):
                    continue
                if pick_choice(j.get('model')) is None:
                    waiting = True  # its model is limited right now: leave it for later
                    continue
                claimed.add(j['id'])
                st.parent.mkdir(parents=True, exist_ok=True)
                st.write_text(f'running s{k}\n')
                return j, waiting
        return None, waiting

    def stopped():
        s = F / 'STOP'
        return s.exists() and s.stat().st_mtime > started

    def worker(k):
        while not stopped():
            job, waiting = next_job(k)
            if not job:
                if waiting:
                    time.sleep(60)  # jobs are left, but their models are rate-limited
                    continue
                return
            st = F / 'jobs' / job['id'] / 'status'
            log(f's{k} start {job["id"]} ({len(job["functions"])} fns)')
            try:
                status, info = run_job(job, k)
            except Exception as e:
                status, info = 'error', repr(e)[:300]
            st.write_text(f'{status} {info}\n')
            log(f's{k} {status} {job["id"]}: {info}')
            if status == 'ratelimited':
                with lock:
                    claimed.discard(job['id'])
            if status == 'error':
                time.sleep(60)

    ts = [threading.Thread(target=worker, args=(k,)) for k in range(a.first, a.first + a.slots)]
    for i, t in enumerate(ts):
        t.start()
        time.sleep(5)  # stagger worktree setup
    for t in ts:
        t.join()
    log('all workers done')


if __name__ == '__main__':
    main()
