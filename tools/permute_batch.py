#!/usr/bin/env python3
"""Batch-run tools/permute.py (fast COW fork-server mode) over backlog near-misses.

Reads Group C (and optionally Group D up to --max-diff) from tools/backlog.py,
auto-resolves each function's compiled symbol from build/GNOE78/fncmp/, runs
`tools/permute.py run` at nice 19, and writes a concise summary of VERIFIED
matches and best diff reductions.

Usage:
  tools/permute_batch.py [--top N] [--seconds S] [-j THREADS] [--max-diff D]
                         [--groups C|C,D] [--unit UNIT] [--skip-existing]
                         [--patience S] [--max-failures N] [--blocker NAME]
                         [--dry-run] [--out FILE]
"""

import argparse
import os
import re
import signal
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT / "tools") not in sys.path:
    sys.path.insert(0, str(ROOT / "tools"))

import backlog  # noqa: E402
from nulib import read_snapshot  # noqa: E402

AS_RE = re.compile(r"\[as ([^\]]+)\]")
DIFF_RE = re.compile(r"(\d+) vs (\d+) insns, (\d+) differ")
SCORE_RE = re.compile(r"base score (\d+), best (\d+), (\d+) tries.*in ([\d.]+) s \(([\d.]+)/s")


def compiled_symbol(unit, orig_name):
    snap = read_snapshot(unit)
    entry = snap.get(orig_name)
    if entry:
        m = AS_RE.search(entry[1])
        if m:
            return m.group(1)
    return orig_name


def select_targets(groups_wanted, max_diff, unit_filter, top_n, skip_existing, max_failures=None, blocker=None):
    _, classified = backlog.work_items(max_failures=max_failures, only=blocker)
    wanted = set(groups_wanted)
    items = []
    for f in classified:
        g = f.get("group")
        if g not in wanted:
            continue
        nd = f.get("ndiff")
        if nd is None or nd <= 0:
            continue
        if max_diff and nd > max_diff:
            continue
        if unit_filter and unit_filter not in f["unit"]:
            continue
        src = ROOT / "src" / f"{f['unit']}.cpp"
        if not src.is_file():
            continue
        if skip_existing and (ROOT / "build/permuter" / f["name"]).exists():
            continue
        sym = compiled_symbol(f["unit"], f["name"])
        items.append({
            "group": g,
            "score": f.get("score", 0),
            "unit": f["unit"],
            "src": f"src/{f['unit']}.cpp",
            "symbol": sym,
            "target": f["name"],
            "size": f["size"],
            "ndiff": nd,
        })
    if top_n:
        items = items[:top_n]
    return items


def run_one(item, seconds, threads, patience=15):
    cmd = [
        sys.executable,
        str(ROOT / "tools/permute.py"),
        "run",
        item["src"],
        item["symbol"],
        item["target"],
        "-s",
        str(seconds),
        "--patience",
        str(patience),
        "-j",
        str(threads),
    ]
    t0 = time.time()
    try:
        p = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, timeout=seconds + 180)
    except subprocess.TimeoutExpired:
        # One stuck run (a slow setup compile, or the batch was paused)
        # shouldn't end the whole batch.
        return {
            "status": "SKIP",
            "elapsed": time.time() - t0,
            "base_diff": item["ndiff"],
            "best_diff": item["ndiff"],
            "detail": f"timed out after {seconds + 180} s",
            "best_file": None,
        }
    elapsed = time.time() - t0
    out = (p.stdout or "") + "\n" + (p.stderr or "")
    lines = [l.strip() for l in out.splitlines() if l.strip()]

    # Detect setup refusal vs actual permute run
    m_score = SCORE_RE.search(out)
    if not m_score:
        reason = lines[-1] if lines else f"exit {p.returncode}"
        return {
            "status": "SKIP",
            "elapsed": elapsed,
            "base_diff": item["ndiff"],
            "best_diff": item["ndiff"],
            "detail": reason[:110],
            "best_file": None,
        }

    base_sc, best_sc, tries, run_s, rate = m_score.groups()
    best_diff = item["ndiff"]
    best_cand = None
    ver_hit = False
    unv_hit = False
    for l in lines:
        if " VERIFIED " in l:
            ver_hit = True
            best_diff = 0
            best_cand = l.split()[0]
            break
        if " UNVERIFIED " in l and not unv_hit:
            unv_hit = True
            best_diff = 0
            best_cand = l.split()[0]
        m_d = DIFF_RE.search(l)
        if m_d:
            d = int(m_d.group(3))
            if d < best_diff:
                best_diff = d
                best_cand = l.split()[0]

    # A lower permuter score alone cannot verify relocations or data.
    expected = 0 if ver_hit else 3 if unv_hit else 1
    if p.returncode != expected:
        status = "SKIP"
        best_cand = None
        best_diff = item["ndiff"]
    elif ver_hit:
        status = "VERIFIED"
    elif unv_hit:
        status = "UNVERIFIED"
    elif best_diff < item["ndiff"]:
        status = "CLOSER"
    else:
        status = "NOCHANGE"

    best_file = None
    if best_cand:
        candidate = ROOT / "build/permuter" / item["target"] / "candidates" / best_cand
        if candidate.is_file():
            best_file = str(candidate.relative_to(ROOT))

    stopped = ", stalled" if "without a better score." in out else ""
    return {
        "status": status,
        "elapsed": elapsed,
        "base_diff": item["ndiff"],
        "best_diff": best_diff,
        "detail": f"score {base_sc}->{best_sc}, {tries} tries @ {rate}/s, {run_s}s{stopped}",
        "best_file": best_file,
    }


def main():
    signal.signal(signal.SIGPIPE, signal.SIG_DFL)
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--top", type=int, default=20, help="Max functions to run (0 = all; default 20)")
    ap.add_argument("--seconds", "-s", type=int, default=45, help="Permuter time budget per function (default 45)")
    ap.add_argument("-j", "--threads", type=int, default=max(1, min(16, (os.cpu_count() or 8) - 4)),
                    help="Worker threads per permute run (default min(16, cpus-4))")
    ap.add_argument("--patience", type=int, default=15,
                    help="stop after this many seconds without a better score (default 15, 0 disables)")
    ap.add_argument("--max-failures", type=int, help="same consecutive failure filter as backlog.py")
    ap.add_argument("--blocker", choices=backlog.BLOCKERS, help="same likely blocker filter as backlog.py")
    ap.add_argument("--max-diff", type=int, default=12, help="Max current instruction diff (default 12)")
    ap.add_argument("--groups", default="C", help="Comma-separated backlog groups (default C)")
    ap.add_argument("--unit", default="", help="Only include units matching substring")
    ap.add_argument("--skip-existing", action="store_true", help="Skip targets with existing build/permuter/<TARGET>")
    ap.add_argument("--dry-run", action="store_true", help="Print selected targets without running")
    ap.add_argument("--out", default="", help="Optional path to save summary report")
    args = ap.parse_args()
    if args.patience < 0 or (args.max_failures is not None and args.max_failures < 0):
        ap.error("--patience and --max-failures must be nonnegative")

    groups_wanted = [g.strip().upper() for g in args.groups.split(",") if g.strip()]
    items = select_targets(groups_wanted, args.max_diff, args.unit, args.top, args.skip_existing,
                           args.max_failures, args.blocker)
    if not items:
        print("No matching targets found.")
        return

    print(f"Selected {len(items)} targets (groups={','.join(groups_wanted)}, max_diff={args.max_diff}, "
          f"s={args.seconds}, patience={args.patience}, j={args.threads}):")
    if args.dry_run:
        for i, it in enumerate(items, 1):
            as_note = f" [as {it['symbol']}]" if it["symbol"] != it["target"] else ""
            print(f"  {i:2d}. [{it['group']}] {it['size']:5d} B  {it['ndiff']:2d} differ  {it['unit']:<28} {it['target']}{as_note}")
        return

    report_lines = []
    wins = []
    for i, it in enumerate(items, 1):
        print(f"[{i}/{len(items)}] {it['unit']} :: {it['target']} ({it['ndiff']} differ, {it['size']} B) ...", flush=True)
        res = run_one(it, args.seconds, args.threads, args.patience)
        line = (
            f"{res['status']:<10} {it['ndiff']:2d}->{res['best_diff']:<2d}  "
            f"{it['unit']:<28} {it['target']:<42} {res['detail']}"
        )
        if res["best_file"]:
            line += f"  [{res['best_file']}]"
        print("  " + line, flush=True)
        report_lines.append(line)
        if res["status"] in ("VERIFIED", "UNVERIFIED", "CLOSER"):
            wins.append((res["status"], line))

    print("\n=== Summary ===")
    print(f"Ran {len(items)} targets: {sum(1 for s, _ in wins if s == 'VERIFIED')} VERIFIED, "
          f"{sum(1 for s, _ in wins if s == 'UNVERIFIED')} UNVERIFIED, "
          f"{sum(1 for s, _ in wins if s == 'CLOSER')} CLOSER")
    for _, line in wins:
        print("  " + line)

    if args.out:
        Path(args.out).parent.mkdir(parents=True, exist_ok=True)
        Path(args.out).write_text("\n".join(report_lines) + "\n")
        print(f"Saved report to {args.out}")


if __name__ == "__main__":
    main()
