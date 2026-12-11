"""Small shared helpers for the repo's scripts (not a command).

Paths, the original game's bytes, splits.txt ranges, symbols.txt entries,
configure.py's Matching/NonMatching switch, a build-and-check helper, and the
per-unit fncmp snapshots in build/GNOE78/fncmp/ (tools/fncmp_snapshot.py).
"""
import json
import re
import struct
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config/GNOE78"
BIN = ROOT / "build/binutils"
REPORT = ROOT / "build/GNOE78/report.json"
SNAPDIR = ROOT / "build/GNOE78/fncmp"
ORIG_DOL = ROOT / "orig/GNOE78/main_vm.dol"
RODATA_START = 0x80042480


# --- the original game ---------------------------------------------------------

_dol = None


def dol_sections():
    """[(address, size, file offset)] of orig/GNOE78/main_vm.dol (vmtext included)."""
    global _dol
    if _dol is None:
        data = ORIG_DOL.read_bytes()
        offs = struct.unpack(">18I", data[0:0x48])
        addrs = struct.unpack(">18I", data[0x48:0x90])
        sizes = struct.unpack(">18I", data[0x90:0xD8])
        _dol = (data, [(a, s, o) for o, a, s in zip(offs, addrs, sizes) if s])
    return _dol


def original_bytes(address, size):
    """`size` bytes of the original game at `address`, or None if outside its sections."""
    data, sections = dol_sections()
    for a, s, o in sections:
        if a <= address and address + size <= a + s:
            return data[o + address - a:o + address - a + size]
    return None


def original_section(address):
    """(start, bytes) of the whole original section holding `address`."""
    data, sections = dol_sections()
    for a, s, o in sections:
        if a <= address < a + s:
            return a, data[o:o + s]
    raise KeyError(hex(address))


def bad_alloc_blocks():
    """Start addresses of every "bad_alloc" string in .rodata: one per ProDG source file."""
    start, rodata = original_section(RODATA_START)
    return [start + m.start() for m in re.finditer(rb"bad_alloc\x00", rodata)]


# --- splits.txt / symbols.txt / configure.py ----------------------------------

def unit_ranges(unit):
    """{section: (start, end)} for `unit` ("game/AFoo", no .cpp) from splits.txt."""
    text = (CONFIG / "splits.txt").read_text()
    m = re.search(r"^" + re.escape(unit) + r"\.(?:cpp|c|s):\n((?:\t.*\n)+)", text, re.M)
    if not m:
        raise SystemExit(f"{unit} not in splits.txt")
    out = {}
    for line in m.group(1).splitlines():
        mm = re.match(r"\s*(\S+)\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)", line)
        if mm:
            out[mm.group(1)] = (int(mm.group(2), 16), int(mm.group(3), 16))
    return out


def all_units_ranges():
    """[(unit file name, {section: (start, end)})] in splits.txt order."""
    text = (CONFIG / "splits.txt").read_text()
    units = []
    for m in re.finditer(r"(?m)^(\S+\.(?:cpp|c|s)):\n((?:\t.*\n)*)", text):
        secs = {s.group(1): (int(s.group(2), 16), int(s.group(3), 16))
                for s in re.finditer(r"\t(\S+)\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)", m.group(2))}
        units.append((m.group(1), secs))
    return units


SYM_RE = re.compile(r"^(\S+) = \.(\w+):0x([0-9A-Fa-f]+);(?:.*?type:(\w+))?(?:.*?size:0x([0-9A-Fa-f]+))?")


def symbols():
    """[(name, section, address, type, size)] from symbols.txt."""
    out = []
    for line in open(CONFIG / "symbols.txt"):
        m = SYM_RE.match(line)
        if m:
            out.append((m.group(1), m.group(2), int(m.group(3), 16), m.group(4) or "",
                        int(m.group(5) or "0", 16)))
    return out


FN_RE = re.compile(r"^(\S+) = \.\w+:0x([0-9A-Fa-f]+);.*type:function", re.M)
LOCAL_FNS = ("__static_initialization", "__tcf_", "_GLOBAL_.")


def function_index(symbols_text):
    """name -> [addresses] of every function in a symbols.txt text."""
    idx = {}
    for m in FN_RE.finditer(symbols_text):
        idx.setdefault(m.group(1), []).append(int(m.group(2), 16))
    return idx


def code_ranges(splits_text):
    """unit ("game/AFoo") -> (start, end) of its code in a splits.txt text."""
    code = {}
    for m in re.finditer(r"(?m)^(\S+)\.(?:cpp|c|s):\n((?:\t.*\n)*)", splits_text):
        r = re.search(r"\t\.(?:vmtext|text|init)\s+start:(0x[0-9A-Fa-f]+) end:(0x[0-9A-Fa-f]+)", m.group(2))
        if r:
            code[m.group(1)] = (int(r.group(1), 16), int(r.group(2), 16))
    return code


def resolve_address(idx, rng, name):
    """Original address of function `name` defined in the unit whose code range
    is `rng` (or None if unknown), from a function_index(). Names that several
    units define (static initializers, _GLOBAL_.I/.D, __tcf_) must sit inside
    `rng`; a `fn_XXXXXXXX` name gives its own address."""
    addrs = idx.get(name, [])
    if rng and (len(addrs) > 1 or name.startswith(LOCAL_FNS)):
        addrs = [a for a in addrs if rng[0] <= a < rng[1]]
    if len(addrs) == 1:
        return addrs[0]
    m = re.fullmatch(r"fn_([0-9A-F]{8})", name)
    return int(m.group(1), 16) if m else None


_fn_cache = {}


def _stat_key(path):
    st = path.stat()
    return (st.st_mtime_ns, st.st_size)


def function_address(unit, name):
    """resolve_address() against the repo's current symbols.txt and splits.txt.
    The parsed copies are rebuilt whenever either file changes on disk (a script
    that edits them, like land.py applying a patch, must not see an old copy)."""
    sym, spl = CONFIG / "symbols.txt", CONFIG / "splits.txt"
    key = (_stat_key(sym), _stat_key(spl))
    if _fn_cache.get("key") != key:
        _fn_cache.update(key=key, idx=function_index(sym.read_text()),
                         code=code_ranges(spl.read_text()))
    return resolve_address(_fn_cache["idx"], _fn_cache["code"].get(unit), name)


def configure_status():
    """{unit: "Matching" | "NonMatching" | ...} for every Object(...) in configure.py."""
    text = (ROOT / "configure.py").read_text()
    return {u: s for s, u in re.findall(r'Object\((\w+), "([^"]+)\.(?:cpp|c|s)"', text)}


def set_matching(unit, matching):
    """Switch `unit` between Object(Matching) and Object(NonMatching) in configure.py.
    Returns False when the unit isn't there in the other state."""
    path = ROOT / "configure.py"
    text = path.read_text()
    a, b = ("NonMatching", "Matching") if matching else ("Matching", "NonMatching")
    # no closing parenthesis: some units carry options (cflags=...)
    pat = re.compile(r'Object\(' + a + r', ("' + re.escape(unit) + r'\.(?:cpp|c|s)")')
    if not pat.search(text):
        return False
    path.write_text(pat.sub(lambda m: f"Object({b}, {m.group(1)}", text, count=1))
    return True


# --- building ----------------------------------------------------------------

def sh(cmd, cwd=ROOT, timeout=None):
    """Run `cmd` (a list, or a string for the shell); return (exit code, stdout+stderr)."""
    p = subprocess.run(cmd, cwd=cwd, shell=isinstance(cmd, str), stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, text=True, timeout=timeout)
    return p.returncode, p.stdout


def build(cwd=ROOT, env=None):
    """configure.py + ninja. Returns (ok, output lines with OK/FAILED/errors).
    ok means configure.py and ninja both exited 0 AND both `: OK` lines
    printed: the OK check only covers linked units, so a NonMatching unit
    that stops compiling still prints both OKs (docs/swarm.md)."""
    p = subprocess.run("python3 configure.py >/dev/null && rm -f build/GNOE78/ok && ninja", cwd=cwd, shell=True,
                       env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=1800)
    keep = [l for l in p.stdout.splitlines() if re.search(r": OK|FAILED|rror", l)]
    if p.returncode:
        keep.append(f"(configure.py/ninja exit {p.returncode})")
    return p.returncode == 0 and sum(": OK" in l for l in keep) == 2, keep


def check_link(cwd=ROOT):
    """tools/check_link.py: (ok, last line)."""
    rc, out = sh(["python3", "tools/check_link.py"], cwd)
    return rc == 0, (out.strip().splitlines() or [""])[-1]


# --- objdiff report and fncmp snapshots ----------------------------------------

def load_report(path=REPORT):
    return json.load(open(path))


def snapshot_path(unit):
    return SNAPDIR / (unit.replace("/", "_") + ".txt")


STATUS_RE = re.compile(r"^\s+(\S+)\s+(VERIFIED|UNVERIFIED|differs|MISSING)\b(.*)$", re.M)


def parse_fncmp(text):
    """{function: (status, rest of the line)} from `fncmp.py SRC --all -q` output."""
    return {m.group(1): (m.group(2), m.group(3).strip()) for m in STATUS_RE.finditer(text)}


def read_snapshot(unit):
    """parse_fncmp of the unit's saved snapshot, or {} when there is none."""
    p = snapshot_path(unit)
    return parse_fncmp(p.read_text()) if p.exists() else {}
