# Swarm: cheap models on small functions

The swarm runs many coding agents at once (the `pi` coding agent with
OpenCode Go models) on functions that are small and not yet matching. Each
agent works in its own git worktree. A gate script judges what it changed,
and a person or Claude reviews every accepted patch before it lands on
`main`.

Scripts: `tools/swarm/` (this repo). Data: `NU_SWARM_DATA`, default
`/root/projects/nu-swarm/fn` (job folders, worker worktrees, queues, patches,
logs; outside git, several GB).

The runs so far (2026-11-28 to 12-14) are packed: every session, job folder, review and
patch is in `/mnt/nas/backups/nicktoons-unite-swarm-logs/` on pi (its `README.md` says how
to read it). Before a new run: `mkdir -p /root/projects/nu-swarm/fn`.

## Running it

1. Refresh the fncmp snapshots: `ninja && tools/fncmp_snapshot.py --stale`.
2. Pick jobs: `tools/swarm/select_jobs.py [--tier free|paid --model M] [MAXSIZE] [MAXFN] [MINSIZE] [SUFFIX]`
   writes `queue[SUFFIX].jsonl` in the data folder: one job per unit with
   source, listing up to MAXFN functions of at most MAXSIZE bytes that fncmp
   says differ or are missing. Functions that already match in fncmp are left
   out: naming their labels is a chore for `tools/backlog.py`'s group B, not
   for a model. The attempts log (`tools/attempts.py`) makes a ladder: a
   `free` queue (the default) skips functions any model or Claude already
   failed on, a `paid` queue skips those a paid model or Claude failed on,
   and parked functions go to nobody. A paid queue needs `--model M` (its
   jobs only run on a runner started with `--queue`/`--jobs` for them) and
   defaults to SUFFIX `_paid`. Job ids that already ran are skipped by the
   runner, so use a new SUFFIX for a new round (the script warns).
3. Start a runner as a systemd unit, not with `nohup`/`setsid` (stopping a
   Claude session killed every agent started that way):
   ```
   systemd-run --unit=nu-fn --working-directory=$NU_SWARM_DATA \
     --setenv=PATH="$PATH" --setenv=HOME=/root \
     --property=StandardOutput=append:$NU_SWARM_DATA/fnswarm.log \
     /usr/bin/python3 /root/projects/Nicktoons_Unite_Decomp/tools/swarm/fnswarm.py --slots 10
   ```
   `--first K` starts its slots at K (for a second runner), `--queue FILE`
   and `--jobs REGEX` run another queue (jobs that name a `model` only run
   when asked for this way), `--model M` prefers M. A job whose model is
   rate-limited waits; the others go on. `touch $NU_SWARM_DATA/STOP` drains:
   no new jobs start.
4. Review: `tools/swarm/next.sh N` waits for N accepted jobs and shows them
   (`show.sh ID...` shows any). Land one with `tools/swarm/land.py ID`, or
   apply the patch in main, fix it by hand and run `land.py ID --as-is` (if a
   check fails, the hand edits stay in the working tree to fix and retry).

## Testing a model first

Before a model gets real jobs, test it on functions we already matched:
`tools/swarm/calibrate.py make MODEL [N] [--seed S]` writes a queue of N test
jobs, each with one matched function of an unlinked unit emptied in the
worker's copy. The blanked copy is committed with no parent, so the gate's
base is the blanked unit and `git log` in the slot shows only that commit.
The slot still shares main's git objects, so `git show <commit>`,
`git log --all` or `main:src/...` would find the answer: the report checks
for those.
Run them with the command it prints (`fnswarm.py --queue
queue_cal_<model>.jsonl --jobs '^cal_<model>_s<seed>_'`), then
`calibrate.py report MODEL` counts how many it wrote back to a match. A test
where one of the agent's commands or file paths read the answer is marked
LOOKED (with the command) and doesn't count: git history beyond the slot's
own commit (another ref, a commit hash, `--all`, `reflog`), or a path into
main's checkout, another slot or the swarm's saved patches (`../` included).
Its own slot, the vault, `/root/tools`, its temp folder and main's built
tools are fine. Over the swarm's 462 earlier sessions this flags 23, each a
real look at history or main. Test jobs never land and aren't logged as attempts. Give a model real
jobs only when it matches a fair share cleanly and the gate rejected none of
its patches for hacks.

## What the gate checks (`tools/swarm/gate.py`)

1. Paths: only `src/UNIT.cpp`, `include/`, `symbols.txt` and
   `docs/units/UNIT.md` (or `docs/unit_notes.md`); anything else is reverted.
2. Hack scan of added lines (comments and strings left out): `volatile`,
   `register`, any `asm`/`__asm__` except a declaration's
   `__asm__("label")` (after `)`, `]` or a name, on the same line or the
   next, never after `if`/`else`/`return`), `#pragma`, `noinline`/`__attribute__`, `goto`,
   `do { } while (0)`, leftover `VARIANT` blocks.
3. Build: configure.py and ninja exit 0 and both `: OK` lines print (the OK
   check alone misses a NonMatching unit that stopped compiling), then
   `tools/check_link.py`.
4. `tools/report_diff.py`: no function that was at 100% got worse.
5. The unit's `fncmp --all -q`, compared by original address (a rename is
   neither a loss nor a gain): nothing that was VERIFIED is lost, and at
   least one function is newly VERIFIED.
6. When headers changed: `fncmp --all -q` of every other unit that includes
   them, before and after the change; no VERIFIED function may be lost.

`land.py` builds main without the change first (its baseline), then repeats
the build, `check_link`, `report_diff` and the VERIFIED checks (the unit and
every unit that includes a changed header, by address) against main as it is
now, logs the newly VERIFIED functions in `config/GNOE78/attempts.tsv`,
commits with an explicit path list, and refreshes those units' snapshots. After a run, `tools/attempts.py
import-swarm` logs the jobs' failures (nochange, rejected) too; a patch
rejected in review gets `tools/attempts.py add FUNCTION MODEL rejected "WHY"`.

## Review checklist (what got rejected or fixed by hand)

The gate can't see these; look for them in every accepted patch:

- Dummy locals, unused temporaries or iterators, padding variables that only
  move the stack frame.
- Pointer or reference aliases to a member (`T *p = &m_x;`): usually an
  existing inline method (RemoveFromParent, SetAttachment, GetValue) or an
  inline helper the original had. Find it.
- Byte-offset casts (`*(int *)((char *)this + 0x40)`) instead of members.
- A per-unit `#define` that changes a shared class, or a shared inline body
  changed to fit one function.
- Free functions standing in for member functions; constructors or
  destructors called as plain functions with a flag.
- Invented descriptive names (no evidence in the code): keep address names.
- A unit's own constants in a struct under its `lbl_` name (hides wrong
  values from fncmp), `.rodata` function-pointer tables instead of a class.
- Hand-written reference counting instead of `TRef`; `operator new` in
  headers; `static TSTRIPPED` free functions to "force" a vtable.
- Duplicate classes: grep `include/` for every new class first.
- Agents' explanations of why something doesn't match are unreliable; only
  fncmp, the build and the full link count.


## Operating lessons

- Worker worktrees get real copies of `build/{tools,compilers,binutils,GNOE78}`
  (`cp -a`), not hard links: a tool re-download in a slot wrote through the
  links into main's files. `common.sync_mtimes` copies main's mtimes so the
  first build in a slot recompiles nothing.
- Each slot needs its own `TMP`: ProDG's temp files (`/tmp/<Src><n>.i`)
  clash between worktrees and hang `ngcas`.
- Never `git stash` in main while slots exist (the stash is shared by all
  worktrees); compare with `git show HEAD:path`.
- Gate on `ninja`'s exit status as well as the OK lines: the OK check only
  builds linked units, so a NonMatching unit that stops compiling still
  prints both OKs.
- A header change can silently un-match a NonMatching unit's function: that
  is why the gate re-checks every unit that includes a changed header.
- Rate limits: free models answer HTTP 429 after an hour or two of 10+
  agents, and their quotas are daily, resetting at 00:00 UTC. A 429 marks
  `RATELIMITED.<model>.<account>` for 30 minutes; a run cut off by one is
  requeued. Free models also get retired without notice (HTTP 410
  `ModelDeprecated`).
- An agent that "ignores" its notes may have overflowed its context: check
  `pi.err` for "exceeds the model's maximum context length".
- `pi` 1.9.0 or newer is needed for `muse-ember-1.1-free` (1.6.1 hung). The
  OpenCode Go keys are in `~/.pi/agent/opencode-go.{first,second}-account.json`.

## History

| When | What | Result |
|---|---|---|
| 2026-11-28 to 12-01 | Unit swarm (`tools/swarm/unit/`): one agent per whole unit, free models hy4-flash, hungerg, iceman, beam | Many units written, most needing several review rounds; stopped when the free models were retired or rate-limited; Claude finished the last 51 jobs |
| 2026-12-02 to 12-03 | Up to 3 Claude Sonnet sub-agents per round | Used the quota faster than one Opus worker; stopped |
| 2026-12-10 | Function swarm, `muse-ember-1.1-free` | Round 1 (functions up to 400 B): 99 jobs, 215 functions. Round 2 (400-1000 B): about 63% of jobs matched something. 237 accepted jobs landed in all |
| 2026-12-10 | `subq-savant-1.4-free` trial | Dropped: hacks, messy patches, 3-5x slower |
| 2026-12-10 | DeepSeek v4.1 Flash (paid, Go plan) on 113 leftover jobs | 52 functions matched (43 counted by objdiff on 2026-12-11); 5-job trial before it: 2 jobs, 4 functions |

Model policy (project owner, 2026-12-10): easy work to free models, hard work to
Claude or a stronger model.
