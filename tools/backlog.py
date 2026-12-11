#!/usr/bin/env python3
"""What's left to do, sorted into groups and ranked by gain per effort.

Usage: tools/backlog.py [-n N] [--group A|B|C|D|E|P] [--json FILE] [--refresh]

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


def collect(report=None):
    report = report if report is not None else load_report()
    status = configure_status()
    att = attempts_mod.summary()
    units, funcs = [], []
    for u in report["units"]:
        unit = u["name"].split("/", 1)[1]
        if not in_scope(unit):
            continue
        m = u.get("measures", {})
        has_src = (ROOT / "src" / f"{unit}.cpp").exists()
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


def classify(units, funcs):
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


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-n", type=int, default=10, help="items shown per group (default 10)")
    ap.add_argument("--group")
    ap.add_argument("--json")
    ap.add_argument("--refresh", action="store_true")
    a = ap.parse_args()
    if a.refresh:
        subprocess.run(["python3", str(ROOT / "tools/fncmp_snapshot.py"), "--stale"], check=True)
    units, funcs = collect()
    items = classify(units, funcs)
    if NO_SNAPSHOT:
        print(f"note: {len(NO_SNAPSHOT)} units have functions missing from their fncmp snapshot and are left"
              f" out (run tools/fncmp_snapshot.py --stale): {' '.join(sorted(NO_SNAPSHOT)[:8])}")
    if a.json:
        Path(a.json).write_text(json.dumps({"units": units, "items": items}, default=str))
    for g, title in GROUPS.items():
        if a.group and g != a.group.upper():
            continue
        gi = [it for it in items if it["group"] == g]
        if g == "B":
            nunits = len({it["unit"] for it in gi})
            print(f"== {g} {title}: {len(gi)} functions in {nunits} units, {sum(it['size'] for it in gi):,} bytes")
        else:
            print(f"== {g} {title}: {len(gi)} items, {sum(it['size'] for it in gi):,} bytes")
        for it in gi[:a.n]:
            extra = it.get("note") or it.get("why") or ""
            nd = f" {it['ndiff']} differ" if it.get("ndiff") is not None and g in "CDP" else ""
            who = f" [{it['next']}]" if g in "CDE" else ""
            tried = f" tried:{','.join(it['tried'])}" if it.get("tried") else ""
            print(f"  {it['score']:>8} {it['size']:>6} B {it['unit']:32} {it['name'][:60]}{nd}{who}{tried} {extra[:80]}")


if __name__ == "__main__":
    main()
