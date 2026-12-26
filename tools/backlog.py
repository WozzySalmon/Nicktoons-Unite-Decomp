#!/usr/bin/env python3
"""What's left to do, sorted into groups and ranked by gain per effort.

Usage: tools/backlog.py [-n N] [--group A|B|C|D|E|P] [--json FILE] [--refresh]
                        [--history] [--max-failures N] [--by-blocker] [--blocker NAME]

For example, --group C --history --max-failures 1 shows near misses with
at most one consecutive nochange/rejected attempt and the latest note.
--by-blocker groups the selected work by clues in those notes. These are
heuristics to guide investigation. Parked work stays separate.

Reads build/GNOE78/report.json (objdiff, strict), the fncmp snapshots
(build/GNOE78/fncmp/, tools/fncmp_snapshot.py), configure.py and the
attempts log (config/GNOE78/attempts.tsv, tools/attempts.py). --refresh
updates stale snapshots first (run `ninja` before).

Groups (in-scope code: src/game and src/toshi, without OPCODE/Ice):
  A  ready to link: every function of a NonMatching unit matches in fncmp;
     link it (tools/trylink.py, then data ranges and label fixes)
  B  matches, not counted: fncmp says the function matches but objdiff
     doesn't count it yet: name the labels it uses (VERIFIED: data labels;
     UNVERIFIED: callees named with __asm__), give the unit its data ranges
  C  near miss: differs in at most 10 instructions
  D  rewrite: differs in more
  E  not written: MISSING in fncmp (the unit has source but not this function)
  P  parked: given up for now (the attempts log says why)

Ranking: gain (bytes) / effort. A gains the unit's whole code (it becomes
complete), B/C/D/E the function's size; C also gets a share of its unit's
size when it is one of the last two functions keeping the unit from
linking. Effort grows with the number of differing instructions and
doubles when Claude already tried the function. "next" says who should take
it on the attempts ladder: free (free swarm models), paid, or claude.
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import attempts as attempts_mod  # noqa: E402
from nulib import ROOT, configure_status, load_report, read_snapshot  # noqa: E402

OUT_OF_SCOPE = {"game/Unk7F2465C0", "game/Unk7F25E5D8"}  # OPCODE / Ice (CLAUDE.md "Scope")
REST_RE = re.compile(r"(\d+) vs (\d+) insns, (\d+) differ")


def in_scope(unit):
    return unit.split("/")[0] in ("game", "toshi") and unit not in OUT_OF_SCOPE


def collect(report=None, att=None):
    report = report if report is not None else load_report()
    status = configure_status()
    if att is None:
        att = attempts_mod.summary()
    units, funcs = [], []
    for u in report["units"]:
        unit = u["name"].split("/", 1)[1]
        if not in_scope(unit):
            continue
        m = u.get("measures", {})
        has_src = (ROOT / "src" / f"{unit}.cpp").exists() or (ROOT / "src" / f"{unit}.c").exists()
        snap = read_snapshot(unit) if has_src else {}
        rec = {"unit": unit, "linked": status.get(unit) == "Matching", "source": has_src,
               "code": int(m.get("total_code", 0) or 0), "matched": int(m.get("matched_code", 0) or 0),
               "nfuncs": len(u.get("functions", []))}
        units.append(rec)
        for f in u.get("functions", []):
            name = f["name"]
            st, rest = snap.get(name, ("NOSRC" if not has_src else "?", ""))
            mm = REST_RE.search(rest)
            k = attempts_mod.key(unit, name)
            a = att.get(k)
            funcs.append({
                "unit": unit, "name": name, "size": int(f["size"]),
                "pct": float(f.get("fuzzy_match_percent") or 0.0), "fncmp": st,
                "ndiff": int(mm.group(3)) if mm else None,
                "insns": (int(mm.group(1)), int(mm.group(2))) if mm else None,
                "tried": sorted(a["tried"]) if a else [],
                "failed_tier": a["failed_tier"] if a else 0,
                "parked": a["parked"] if a else None,
                "linked": rec["linked"],
                "key": k,
                "matched_by": a["matched_by"] if a else None,
                "matched_date": a["matched_date"] if a else None,
            })
    return units, funcs


def next_tier(f):
    t = f["failed_tier"]
    if t < attempts_mod.FREE and f["size"] <= 2000:
        return "free"
    if t < attempts_mod.PAID and f["size"] <= 2000:
        return "paid"
    return "claude"


NO_SNAPSHOT = set()


def classify(units, funcs, *, history=None):
    NO_SNAPSHOT.clear()  # filled again below for this run
    by_unit = {}
    for f in funcs:
        by_unit.setdefault(f["unit"], []).append(f)
    items = []
    unit_info = {u["unit"]: u for u in units}
    for unit, fs in by_unit.items():
        u = unit_info[unit]
        if not u["source"]:
            items.append({"group": "E", "unit": unit, "name": f"(whole unit, {len(fs)} functions)",
                          "size": u["code"], "gain": u["code"], "effort": u["code"] / 40, "next": "claude"})
            continue
        # objdiff (strict) at 100% is the final word: those functions are done
        bad = [f for f in fs if f["fncmp"] not in ("VERIFIED", "UNVERIFIED") and f["pct"] < 100.0]
        if not u["linked"] and not bad:
            nu = sum(f["fncmp"] == "UNVERIFIED" for f in fs)
            items.append({"group": "A", "unit": unit, "name": f"(unit, {len(fs)} functions"
                          + (f", {nu} UNVERIFIED)" if nu else ")"), "size": u["code"], "gain": u["code"],
                          "effort": 2 + nu, "next": "claude"})
        for f in fs:
            if f["pct"] >= 100.0:
                continue
            if f["fncmp"] == "?":
                NO_SNAPSHOT.add(unit)  # no fncmp line for it: can't tell how far off it is
                continue
            base = {"unit": unit, "name": f["name"], "size": f["size"], "pct": round(f["pct"], 1),
                    "ndiff": f["ndiff"], "tried": f["tried"]}
            if history is not None and f["key"] in history:
                h = history[f["key"]]
                base.update(last=h["last"], failures=h["failures"])
            if f["fncmp"] in ("VERIFIED", "UNVERIFIED"):
                if f["pct"] < 100.0:
                    items.append(dict(base, group="B", gain=f["size"],
                                      effort=1 if f["fncmp"] == "VERIFIED" else 2,
                                      why="data labels" if f["fncmp"] == "VERIFIED" else "callee labels",
                                      next="claude"))
                continue
            if f["parked"]:
                items.append(dict(base, group="P", gain=f["size"], effort=float("inf"),
                                  note=f["parked"], next="-"))
                continue
            claude_tried = "claude" in f["tried"] or "owner" in f["tried"]
            mult = 2 if claude_tried else 1
            if f["fncmp"] == "MISSING":
                items.append(dict(base, group="E", gain=f["size"], effort=max(1, f["size"] / 40) * mult,
                                  next=next_tier(f)))
                continue
            nd = f["ndiff"] if f["ndiff"] is not None else f["size"] // 4
            if nd <= 10:
                gain = f["size"]
                if not u["linked"] and len(bad) <= 2:
                    gain += u["code"] // len(bad)
                items.append(dict(base, group="C", gain=gain, effort=(3 + nd) * mult, next=next_tier(f),
                                  blocks_unit=not u["linked"] and len(bad) <= 2))
            else:
                items.append(dict(base, group="D", gain=f["size"], effort=(5 + nd / 4) * mult,
                                  next=next_tier(f)))
    for it in items:
        it["score"] = 0 if it["effort"] == float("inf") else round(it["gain"] / it["effort"], 1)
    items.sort(key=lambda it: (-it["score"], it["unit"], it["name"]))
    return items


GROUPS = {"A": "ready to link", "B": "matches, not counted", "C": "near miss",
          "D": "rewrite", "E": "not written", "P": "parked"}


# Prefer explicit pass names to incidental mentions of registers and branches.
BLOCKERS = {
    "stack": (r"frame[ -]?gap|stack (?:frame|slots?|offsets?)|frame 0x|padding local", "rtlinspect.py --slots"),
    "gcse": (r"\b(?:gcse\w*|pre hash|hash buckets?)\b", "gcseorder.py"),
    "cse": (r"\bcse\d*\b|common subexpression", "rtlinspect.py --pass cse"),
    "scheduling": (r"\bsched(?:[12]|rank|dump|uling|uler|uled)?\b|issue slot|interblock|\bluid\b", "schedrank.py"),
    "loop": (r"loopsize|loop\.c|loopdump|hoist\w*|strength reduc|strength-reduc", "loopdump.sh"),
    "float": (r"fcmpu|float (?:compare|branch)|fpbranches|-ffast-math", "fpbranches.py"),
    "calls": (r"arg(?:ument)? order|unused (?:parameter|arg)|call target|vtable slot|wrong callee", "fncmp.py --calls"),
    "branches": (r"cross[ -]?jump|jump2|branch (?:order|shape|direction|targets?)|switch dispatch", "fncmp.py --shape"),
    "registers": (r"\b(?:regalloc|[lg]reg\b|registers?\b|noreg 0|[rf]\d{1,2}\b.{0,10}[rf]\d{1,2}\b)|local-alloc", "rtlinspect.py --regs"),
    "ordering": (r"load/store order|store orders?|load(?:ed|s) early|\blfs\b.*(?:before|after).*\bstw", "schedrank.py"),
    "source": (r"dummylocal|\bdummy\b|\bhacks?\b|dead (?:local|store)|only with (?:an? )?(?:unused|do\s*\{)", "review candidate semantics"),
    "labels": (None, "poolmap.py"),
    "unknown": (None, "fncmp.py --seg"),
}


def blocker(note):
    for name, (pattern, _) in BLOCKERS.items():
        if pattern and re.search(pattern, note, re.I):
            return name
    return "unknown"


def add_blockers(items, rows, history):
    """A score-only retry should not hide a diagnosis from the same revision."""
    pending = {}
    for it in items:
        if it["group"] == "B":
            it["blocker"] = "labels"
        else:
            it["blocker"] = "unknown"
            if "last" in it:
                pending[attempts_mod.row_key(it["last"])] = it
    for row in reversed(rows):
        key = attempts_mod.row_key(row)
        if key not in pending:
            continue
        name = blocker(row["note"])
        if name != "unknown":
            it = pending.pop(key)
            it["blocker"] = name
            if history and row != it["last"]:
                it["evidence"] = row
        elif row["result"] not in ("nochange", "rejected"):
            del pending[key]  # Don't diagnose the current code from an older version.


def work_items(*, history=False, max_failures=None, by_blocker=False, only=None):
    """Apply optional selection after ranking, leaving unit completion bonuses intact."""
    rows = attempts_mod.load()
    att = attempts_mod.summary(rows)
    units, funcs = collect(att=att)
    detailed = history or max_failures is not None or by_blocker or only
    items = classify(units, funcs, history=att if detailed else None)
    if max_failures is not None:
        items = [it for it in items if it["group"] not in "CDE" or it.get("failures", 0) <= max_failures]
    if by_blocker or only:
        add_blockers(items, rows, history)
        if only:
            items = [it for it in items if it["blocker"] == only]
    if detailed and not history:
        for it in items:
            it.pop("last", None)
            it.pop("failures", None)
    return units, items


def blocker_groups(items):
    """Rank categories by active bytes and keep parked work separate."""
    groups = {}
    for it in items:
        groups.setdefault((it["group"] == "P", it["blocker"]), []).append(it)

    def priority(key):
        parked, name = key
        return parked, name == "unknown", -sum(it["size"] for it in groups[key]), name

    for parked, name in sorted(groups, key=priority):
        group = groups[parked, name]
        title = ("parked " if parked else "") + name
        count = len({it["unit"] for it in group})
        print(f"== {title} ({BLOCKERS[name][1]}): {len(group)} item{'s' if len(group) != 1 else ''} in "
              f"{count} unit{'s' if count != 1 else ''}, {sum(it['size'] for it in group):,} bytes")
        yield group


def ranked_groups(items, selected):
    for g, title in GROUPS.items():
        if selected and g != selected.upper():
            continue
        gi = [it for it in items if it["group"] == g]
        if g == "B":
            nunits = len({it["unit"] for it in gi})
            print(f"== {g} {title}: {len(gi)} functions in {nunits} units, {sum(it['size'] for it in gi):,} bytes")
        else:
            print(f"== {g} {title}: {len(gi)} items, {sum(it['size'] for it in gi):,} bytes")
        yield gi


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-n", type=int, default=10, help="items shown per group (default 10)")
    ap.add_argument("--group")
    ap.add_argument("--json")
    ap.add_argument("--refresh", action="store_true")
    ap.add_argument("--by-blocker", action="store_true", help="group by likely blocker, showing -n items per category")
    ap.add_argument("--blocker", choices=BLOCKERS, help="select one likely blocker")
    ap.add_argument("--history", action="store_true", help="show each function's latest attempt and note")
    ap.add_argument("--max-failures", type=int, metavar="N",
                    help="hide C/D/E functions with more than N consecutive nochange/rejected attempts")
    a = ap.parse_args()
    if a.max_failures is not None and a.max_failures < 0:
        ap.error("--max-failures must be nonnegative")
    if a.refresh:
        subprocess.run(["python3", str(ROOT / "tools/fncmp_snapshot.py"), "--stale"], check=True)
    units, items = work_items(history=a.history, max_failures=a.max_failures,
                              by_blocker=a.by_blocker, only=a.blocker)
    if (a.by_blocker or a.blocker) and a.group:
        items = [it for it in items if it["group"] == a.group.upper()]
    if NO_SNAPSHOT:
        print(f"note: {len(NO_SNAPSHOT)} units have functions missing from their fncmp snapshot and are left"
              f" out (run tools/fncmp_snapshot.py --stale): {' '.join(sorted(NO_SNAPSHOT)[:8])}")
    if a.json:
        Path(a.json).write_text(json.dumps({"units": units, "items": items}, default=str))
    groups = blocker_groups(items) if a.by_blocker else ranked_groups(items, a.group)
    for gi in groups:
        for it in gi[:a.n]:
            g = it["group"]
            extra = it.get("note") or it.get("why") or ""
            nd = f" {it['ndiff']} differ" if it.get("ndiff") is not None and g in "CDP" else ""
            who = f" [{it['next']}]" if g in "CDE" else ""
            tried = f" tried:{','.join(it['tried'])}" if it.get("tried") else ""
            prefix = f"[{g}] " if a.by_blocker else ""
            print(f"  {prefix}{it['score']:>8} {it['size']:>6} B {it['unit']:32} {it['name'][:60]}{nd}{who}{tried} {extra[:80]}")
            if a.history and "last" in it:
                r = it["last"]
                streak = f" ({it['failures']} in a row without progress)" if it["failures"] > 1 else ""
                print(f"      {r['date']} {r['who']} {r['result']}{streak}  {r['note']}")
                if "evidence" in it:
                    row = it["evidence"]
                    print(f"      {row['date']} earlier note  {row['note']}")


if __name__ == "__main__":
    main()
