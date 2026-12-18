#!/usr/bin/env python3
"""Save `tools/fncmp.py src/UNIT.cpp --all -q` for every unit with source.

Usage: tools/fncmp_snapshot.py [UNIT ...] [--stale] [--dry-run] [-j N]

Writes build/GNOE78/fncmp/<unit with / as _>.txt for backlog and swarm tools.
Run after ninja. --stale checks input contents and the symbols each comparison
actually read. Without it, force a fresh compile. Failed compiles keep the
last good snapshot and its dependencies.
"""
import argparse
import hashlib
import json
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fncmp  # noqa: E402
import prodg_cc  # noqa: E402
from nulib import ROOT, SNAPDIR, ORIG_DOL, snapshot_path  # noqa: E402

BUILD = SNAPDIR.parent


def units_with_source():
    return [f"{top}/{p.stem}" for top in ("game", "toshi")
            for p in sorted((ROOT / "src" / top).glob("*.cpp"))]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def file_digest(path):
    try:
        return digest(path.read_bytes())
    except FileNotFoundError:
        return None


def header_digests():
    """Hash each transitive header once. Fall back to object timestamps without Ninja deps."""
    try:
        result = subprocess.run(["ninja", "-t", "deps"], cwd=ROOT, capture_output=True, text=True)
    except FileNotFoundError:
        return {}
    if result.returncode:
        return {}
    files = {}
    deps = {}
    current = None
    for line in result.stdout.splitlines():
        if line.startswith("    ") and current is not None:
            name = line.strip()
            if name not in files:
                files[name] = file_digest(ROOT / name)
            current.append((name, files[name]))
        elif line.startswith("build/GNOE78/src/") and line.endswith("(VALID)"):
            current = []
            deps[line.split(":", 1)[0]] = current
        else:
            current = None
    return {k: digest(json.dumps(v).encode()) for k, v in deps.items() if v}


class Inputs:
    def __init__(self):
        self.config = prodg_cc._config_stat_key()
        self.owned, self.code, _, self.symbols = prodg_cc._load_meta()
        self.headers = header_digests()
        self.common = [file_digest(p) for p in (ORIG_DOL, ROOT / "link.json", Path(fncmp.__file__),
                                               Path(prodg_cc.__file__), Path(__file__))]
        self.common.append(os.environ.get("PRODG_CC_LEGACY"))

    def unit_key(self, unit):
        src = unit + ".cpp"
        obj = BUILD / "src" / (unit + ".o")
        headers = self.headers.get(str(obj.relative_to(ROOT)))
        # Both dtk and ninja can rewrite identical files on a global config edit.
        parts = [self.common, file_digest(ROOT / "src" / src), file_digest(obj),
                 file_digest(BUILD / "asm" / (unit + ".s")),
                 headers or (obj.stat().st_mtime_ns if obj.exists() else None),
                 src in fncmp.norepo_units(), src in fncmp.fastmath_units(),
                 self.code.get(src), sorted(self.owned.get(src, ()))]
        return digest(json.dumps(parts).encode())

    def signature(self, key, reads, output):
        # Include the output so an interrupted write or a swarm replacement cannot
        # silently pair a new snapshot with an old dependency file.
        values = [(name, self.symbols.get(name)) for name in reads]
        return digest(json.dumps([key, values, digest(output)]).encode())

    def stale(self, unit, key):
        path = snapshot_path(unit)
        try:
            record = json.loads(path.with_suffix(".json").read_text())
            return record["signature"] != self.signature(key, record["reads"], path.read_bytes())
        except (OSError, ValueError, KeyError, TypeError):
            return True


def snap(unit, inputs, key):
    path = snapshot_path(unit)
    with tempfile.TemporaryDirectory(dir=SNAPDIR) as d:
        deps = Path(d) / "deps.json"
        r = subprocess.run([sys.executable, "tools/fncmp.py", f"src/{unit}.cpp", "--all", "-q",
                            "--symbol-deps", str(deps)], cwd=ROOT,
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        if (r.returncode not in (fncmp.VERIFIED, fncmp.DIFFERS, fncmp.UNVERIFIED)
                or b"summary (" not in r.stdout or not deps.exists()
                or prodg_cc._config_stat_key() != inputs.config or inputs.unit_key(unit) != key):
            return None
        reads = json.loads(deps.read_text())
        deps.write_text(json.dumps({"reads": reads, "signature": inputs.signature(key, reads, r.stdout)}))
        tmp = Path(d) / "snapshot.txt"
        tmp.write_bytes(r.stdout)
        os.replace(tmp, path)
        os.replace(deps, path.with_suffix(".json"))
    return unit


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("units", nargs="*")
    ap.add_argument("--stale", action="store_true")
    ap.add_argument("--dry-run", action="store_true", help="list selected units without compiling or updating snapshots")
    ap.add_argument("-j", type=int, default=max(1, (os.cpu_count() or 4) - 2))
    a = ap.parse_args()
    units = [u.removeprefix("src/").removesuffix(".cpp") for u in a.units or units_with_source()]
    inputs = Inputs()
    keys = {u: inputs.unit_key(u) for u in units}
    if a.stale:
        units = [u for u in units if inputs.stale(u, keys[u])]
    if a.dry_run:
        for unit in units:
            print(unit)
        print(f"fncmp_snapshot: {len(units)} units selected")
        return
    SNAPDIR.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(a.j) as ex:
        results = list(ex.map(lambda u: snap(u, inputs, keys[u]), units))
    failed = [u for u, x in zip(units, results) if not x]
    if failed:
        print(f"fncmp_snapshot: {len(failed)} failed or changed during compile, old snapshots kept: {' '.join(failed[:8])}")
    have = {snapshot_path(u).stem for u in units_with_source()}
    for p in SNAPDIR.glob("*.txt"):
        if p.stem not in have:
            p.unlink(missing_ok=True)
            p.with_suffix(".json").unlink(missing_ok=True)
    print(f"fncmp_snapshot: {len(units) - len(failed)} units refreshed")


if __name__ == "__main__":
    main()
