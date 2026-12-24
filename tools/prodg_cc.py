#!/usr/bin/env python3
"""Compile one file with ProDG using GCC's template repository (-frepo).

Adapted from the Bustin' Out decomp's tools/prodg_cc.py (CC0).

With -frepo, the compiler emits no template instance where it is used. It
writes a repository file (NAME.rpo, in the folder it runs in) that lists each
instance the file could provide ("O" lines). The original link step gave each
instance to one object, the first in link order that offered it, marked it
chosen ("C") and compiled that object again. The chosen instances are then
global functions near the end of that object. In this game, AApplication (first
in link order) holds 21 such copies its own code never calls.

This script does the same for one object. It compiles, marks as chosen the
offered instances it should provide, and compiles again until nothing changes.
With --unit NAME (the unit's name in splits.txt), those are the instances whose
mangled name is a symbol inside the unit's address ranges in symbols.txt.
Without --unit, every instance the object itself needs is chosen (for scratch
files). --also SYMBOL chooses that instance as well, if offered: fncmp uses it
to compare a template function before it has its name in symbols.txt.

Chosen instances come after the unit's ordinary functions, in the order they
were first needed, and before its static initialiser and the inline virtual
functions of its classes, if the template's functions are defined outside the
class body (inside it, they come after those).

Fast-path pipeline (enabled automatically when native `gcc` and ProDG's
cc1plus.exe/cc1.exe/NgcAs.exe are available; set PRODG_CC_LEGACY=1 to force
ngccc.exe):
  1. Preprocess ONCE with native `gcc -E` into /dev/shm (avoids wibo's
     case-insensitive directory scans in ProDG cpp.exe).
  2. Run cc1plus.exe/cc1.exe in a private /dev/shm workdir (`wibo -C`),
     seeding .rpo from any existing .rpo so steady-state compiles settle in
     1 pass with zero lock contention.
  3. Assemble ONCE with NgcAs.exe after .rpo settles.
  4. Zero R_PPC_ADDR32 data addends and verify .text size in-memory.

Usage: tools/prodg_cc.py [--unit NAME] [--also SYMBOL] -- COMPILER_COMMAND... -c SRC -o OBJ
"""
import bisect
import fcntl
import hashlib
import os
import pickle
import re
import shutil
import signal
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config/GNOE78"
COMPILE_TIMEOUT = int(os.environ.get("PRODG_CC_TIMEOUT", "90"))
COMPILE_RETRIES = int(os.environ.get("PRODG_CC_RETRIES", "3"))

SHM_ROOT = Path("/dev/shm") if Path("/dev/shm").is_dir() and os.access("/dev/shm", os.W_OK) else Path(tempfile.gettempdir())
_GCC_PATH = shutil.which("gcc")

_META_CACHE = None
_META_CACHE_KEY = None

_CPP_EXTS = {".cpp", ".cc", ".cxx", ".cp", ".c++"}
_C_EXTS = {".c"}


# --- Cached splits.txt / symbols.txt metadata --------------------------------


def game_version():
    """The ProDG version the build uses (configure.py's PRODG_VERSION), like "3.9.3"."""
    return re.search(r'^PRODG_VERSION = "ProDG/([^"]+)"', (ROOT / "configure.py").read_text(), re.M)[1]


def _config_stat_key():
    sp = CONFIG / "splits.txt"
    sy = CONFIG / "symbols.txt"
    st_sp = sp.stat()
    st_sy = sy.stat()
    return (st_sp.st_mtime_ns, st_sp.st_size, st_sy.st_mtime_ns, st_sy.st_size)


def _load_meta():
    """Load cached (unit_symbols, unit_has_code, sym_to_unit, symbols_map) from /dev/shm."""
    global _META_CACHE, _META_CACHE_KEY
    key = _config_stat_key()
    if _META_CACHE is not None and _META_CACHE_KEY == key:
        return _META_CACHE

    tag = hashlib.sha1(str(CONFIG).encode()).hexdigest()[:12]
    cache_path = SHM_ROOT / f"nu_prodg_meta_{tag}.pkl"
    try:
        with open(cache_path, "rb") as f:
            cached_key, payload = pickle.load(f)
        if cached_key == key:
            _META_CACHE = payload
            _META_CACHE_KEY = key
            return payload
    except Exception:
        pass

    # Parse splits.txt
    unit_ranges_map = {}
    unit_has_code_map = {}
    range_to_unit = []  # (start, end, unit)
    current = None
    with open(CONFIG / "splits.txt") as f:
        for line in f:
            stripped = line.strip()
            if stripped and not line[0].isspace():
                current = stripped.rstrip(":")
                unit_ranges_map.setdefault(current, [])
                unit_has_code_map.setdefault(current, False)
            elif current is not None:
                first = line.split(None, 1)[:1]
                if first in ([".vmtext"], [".text"], [".init"]):
                    unit_has_code_map[current] = True
                m = re.search(r"start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)", line)
                if m:
                    a, b = int(m.group(1), 16), int(m.group(2), 16)
                    unit_ranges_map[current].append((a, b))
                    range_to_unit.append((a, b, current))

    range_to_unit.sort()
    range_starts = [r[0] for r in range_to_unit]

    # Parse symbols.txt once
    all_syms = []  # (addr, name)
    symbols_map = {}  # name -> (addr, size) or None if duplicate
    sym_to_unit = {}  # name -> unit (first matching code/data range)
    sym_re = re.compile(r"^(\S+) = \.\w+:0x([0-9A-Fa-f]+);(?:.*size:0x([0-9A-Fa-f]+))?")
    with open(CONFIG / "symbols.txt") as f:
        for line in f:
            m = sym_re.match(line)
            if m:
                name = m.group(1)
                addr = int(m.group(2), 16)
                size = int(m.group(3) or "0", 16)
                all_syms.append((addr, name))
                symbols_map[name] = None if name in symbols_map else (addr, size)
                idx = bisect.bisect_right(range_starts, addr) - 1
                if idx >= 0:
                    ra, rb, u = range_to_unit[idx]
                    if ra <= addr < rb and name not in sym_to_unit:
                        sym_to_unit[name] = u

    all_syms.sort()
    sym_addrs = [a for a, _ in all_syms]
    unit_symbols_map = {}
    for u, ranges in unit_ranges_map.items():
        if not ranges:
            continue
        names = set()
        for a, b in ranges:
            lo = bisect.bisect_left(sym_addrs, a)
            hi = bisect.bisect_left(sym_addrs, b)
            for i in range(lo, hi):
                names.add(all_syms[i][1])
        unit_symbols_map[u] = frozenset(names)

    payload = (unit_symbols_map, unit_has_code_map, sym_to_unit, symbols_map)
    try:
        tmp = SHM_ROOT / f".nu_prodg_meta_{tag}.{os.getpid()}.tmp"
        with open(tmp, "wb") as f:
            pickle.dump((key, payload), f, protocol=pickle.HIGHEST_PROTOCOL)
        os.replace(tmp, cache_path)
    except Exception:
        pass

    _META_CACHE = payload
    _META_CACHE_KEY = key
    return payload


def unit_symbols(unit):
    """Names of all symbols inside the address ranges splits.txt gives to `unit`."""
    unit_symbols_map = _load_meta()[0]
    if unit not in unit_symbols_map:
        sys.exit(f"unit {unit} not found in splits.txt")
    return unit_symbols_map[unit]


def unit_has_code(unit):
    """True if splits.txt gives `unit` a code range (.vmtext, .text or .init)."""
    return _load_meta()[1].get(unit, False)


def symbol_to_unit_map():
    """name -> splits.txt unit name."""
    return _load_meta()[2]


def symbols_map():
    """name -> (address, size) or None if duplicate."""
    return _load_meta()[3]


# --- Process execution with timeout/retry ------------------------------------


def run_with_timeout(cmd, env=None, cwd=None, cleanup_paths=(), saved_rpo_path=None, capture=False):
    """Run a compiler command in its own process group with timeout and retries.

    wibo/ProDG occasionally hangs in futex_wait (or inside a child ngcas/cc1plus
    process), which would otherwise hang builds indefinitely.
    """
    saved_rpo = saved_rpo_path.read_bytes() if saved_rpo_path and saved_rpo_path.exists() else None
    out_buf = []
    for attempt in range(1, COMPILE_RETRIES + 1):
        if capture:
            p = subprocess.Popen(
                cmd, env=env, cwd=cwd, start_new_session=True,
                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
            )
            try:
                out, _ = p.communicate(timeout=COMPILE_TIMEOUT)
                return p.returncode, out
            except subprocess.TimeoutExpired:
                try:
                    os.killpg(p.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
                out, _ = p.communicate()
                out_buf.append(out or "")
        else:
            p = subprocess.Popen(cmd, env=env, cwd=cwd, start_new_session=True)
            try:
                return p.wait(timeout=COMPILE_TIMEOUT), ""
            except subprocess.TimeoutExpired:
                try:
                    os.killpg(p.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
                p.wait()
        for path in cleanup_paths:
            if path and path.exists():
                path.unlink(missing_ok=True)
        if saved_rpo_path is not None:
            if saved_rpo is None:
                saved_rpo_path.unlink(missing_ok=True)
            else:
                saved_rpo_path.write_bytes(saved_rpo)
        print(
            f"prodg_cc: compiler timed out after {COMPILE_TIMEOUT}s "
            f"(attempt {attempt}/{COMPILE_RETRIES})",
            file=sys.stderr,
            flush=True,
        )
    sys.exit(f"prodg_cc: compiler timed out after {COMPILE_RETRIES} attempts")


# --- In-memory ELF utilities (no objdump/nm subprocesses) --------------------


def elf_undefined_symbols(data):
    """Return set of undefined symbol names (SHN_UNDEF) from a big-endian ELF32 object."""
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        return set()
    shoff, = struct.unpack_from(">I", data, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", data, 0x2E)
    sections = [struct.unpack_from(">10I", data, shoff + i * shentsize) for i in range(shnum)]
    undefs = set()
    for sh in sections:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        strtab = sections[sh[6]]
        str_off = strtab[4]
        for off in range(sh[4], sh[4] + sh[5], 16):
            st_name, _, _, _, _, shndx = struct.unpack_from(">IIIBBH", data, off)
            if shndx == 0 and st_name != 0:
                end = data.index(b"\0", str_off + st_name)
                undefs.add(data[str_off + st_name : end].decode("ascii", "replace"))
    return undefs


def undefine_stripped_globals(buf, sections, shstr_off):
    """Make global symbols defined in .stripped undefined references.

    The build removes .stripped (TSTRIPPED functions, include/toshi/Defines.h),
    and objcopy refuses to when a relocation still names one of its symbols.
    That happens when a unit writes a second copy of an inline function another
    unit owns (`#pragma implementation` of a header both units implement): its
    vtable copy points at the function. The original linker sent such
    references to the first copy and left the unused second copy out; an
    undefined symbol gets the same result from ours.
    """
    stripped = [
        i for i, sh in enumerate(sections)
        if buf[shstr_off + sh[0] : buf.index(b"\0", shstr_off + sh[0])] == b".stripped"
    ]
    if not stripped:
        return
    # Only symbols that code or data outside .stripped refers to: objcopy
    # removes the rest with the section, as before.
    used = set()
    for sh in sections:
        if sh[1] == 4 and sh[7] not in stripped:  # SHT_RELA
            for off in range(sh[4], sh[4] + sh[5], 12):
                used.add(struct.unpack_from(">I", buf, off + 4)[0] >> 8)
    for sh in sections:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        for index, off in enumerate(range(sh[4], sh[4] + sh[5], 16)):
            _, _, _, info, _, shndx = struct.unpack_from(">IIIBBH", buf, off)
            if shndx in stripped and info >> 4 != 0 and index in used:  # not STB_LOCAL
                # st_value = 0, st_size = 0, STT_NOTYPE, st_shndx = SHN_UNDEF
                struct.pack_into(">IIBBH", buf, off + 4, 0, 0, info & 0xF0, 0, 0)


def clear_data_addends_and_text_size(data):
    """Zero R_PPC_ADDR32 addends in non-code sections and return (bytes, text_size).

    ProDG's assembler writes RELA relocations and also stores the addend in the
    relocated word of data sections (a pointer to a string at .rodata+0xC holds
    0xC). ngcld uses only the RELA addend, so the bytes make no difference to
    the linked game, but dtk's objects of the original hold 0 there and objdiff
    counts the difference: code that loads such a pointer then fails the strict
    report (game/ADebugDisplay.cpp, a static pointer to a wide string).
    """
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        return data, 0
    buf = bytearray(data)
    shoff, = struct.unpack_from(">I", buf, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from(">HHH", buf, 0x2E)
    sections = [struct.unpack_from(">10I", buf, shoff + i * shentsize) for i in range(shnum)]
    shstr_off = sections[shstrndx][4]
    undefine_stripped_globals(buf, sections, shstr_off)
    text_size = 0
    for sh in sections:
        name_pos = shstr_off + sh[0]
        name_end = buf.index(b"\0", name_pos)
        if buf[name_pos:name_end] == b".text":
            text_size += sh[5]
        if sh[1] != 4:  # SHT_RELA
            continue
        target = sections[sh[7]]
        if target[2] & 4 or target[1] != 1:  # code (SHF_EXECINSTR), or not SHT_PROGBITS
            continue
        for off in range(sh[4], sh[4] + sh[5], 12):
            r_offset, r_info, r_addend = struct.unpack_from(">IIi", buf, off)
            if r_info & 0xFF != 1:  # R_PPC_ADDR32
                continue
            pos = target[4] + r_offset
            if struct.unpack_from(">i", buf, pos)[0] == r_addend and r_addend != 0:
                struct.pack_into(">i", buf, pos, 0)
    return bytes(buf), text_size


METHOD_RE = re.compile(r"^_\._|__C?(?:\d|Q\d|t\d)")


def globalize_inline_methods(data, unit):
    """Make the unit's inline methods global where symbols.txt has them global.

    With -fno-weak, ProDG makes an inline virtual function local to each file
    whose vtable needs it, when the class has no other file for them (all its
    virtual functions are inline). The original linker kept the first copy for
    every file. The unit that symbols.txt gives such a function to has that
    copy, so the others must be able to link to it (game/AAINetwork's probe
    entity, whose second vtable is in game/ANetworkEditState).
    """
    if unit is None or data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        return data
    wanted = unit_symbols(unit)
    buf = bytearray(data)
    shoff, = struct.unpack_from(">I", buf, 0x20)
    shentsize, shnum = struct.unpack_from(">HH", buf, 0x2E)
    sections = [struct.unpack_from(">10I", buf, shoff + i * shentsize) for i in range(shnum)]
    for number, sh in enumerate(sections):
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        str_off = sections[sh[6]][4]
        symbols = [bytes(buf[off : off + 16]) for off in range(sh[4], sh[4] + sh[5], 16)]
        first_global = sh[7]  # sh_info: the local symbols come first
        moved = []  # NgcAs also leaves local ones after them: those can stay
        found = []
        for index in range(1, len(symbols)):
            st_name, _, _, info, _, shndx = struct.unpack(">IIIBBH", symbols[index])
            if info >> 4 != 0 or not 0 < shndx < 0xFF00:
                continue
            name = buf[str_off + st_name : buf.index(b"\0", str_off + st_name)].decode("ascii", "replace")
            if name in wanted and METHOD_RE.search(name):
                found.append(index)
                if index < first_global:
                    moved.append(index)
        if not found:
            return data
        for index in found:
            symbols[index] = symbols[index][:12] + bytes([0x10 | symbols[index][12] & 0xF]) + symbols[index][13:]
        order = [i for i in range(first_global) if i not in moved] + moved + list(range(first_global, len(symbols)))
        new_index = {old: new for new, old in enumerate(order)}
        for new, old in enumerate(order):
            buf[sh[4] + new * 16 : sh[4] + new * 16 + 16] = symbols[old]
        struct.pack_into(">I", buf, shoff + number * shentsize + 28, first_global - len(moved))
        for rel in sections:
            if rel[1] == 4 and rel[6] == number:  # SHT_RELA of this symbol table
                for off in range(rel[4], rel[4] + rel[5], 12):
                    r_info, = struct.unpack_from(">I", buf, off + 4)
                    struct.pack_into(">I", buf, off + 4, new_index[r_info >> 8] << 8 | r_info & 0xFF)
        return bytes(buf)
    return data


def clear_data_addends(obj):
    """In-place wrapper kept for external callers."""
    data = Path(obj).read_bytes()
    fixed, _ = clear_data_addends_and_text_size(data)
    if fixed != data:
        Path(obj).write_bytes(fixed)


# --- Command parsing & fast 3-stage pipeline ---------------------------------


def _parse_direct_pipeline(cmd):
    """Try to parse `cmd` into (extra_env, wibo, cc_dir, flags, src, obj, want_mmd).

    Returns None if `cmd` cannot safely use the fast 3-stage pipeline.
    """
    if os.environ.get("PRODG_CC_LEGACY") == "1" or not _GCC_PATH:
        return None
    i = 0
    extra_env = {}
    if i < len(cmd) and os.path.basename(cmd[i]) == "env":
        i += 1
        while i < len(cmd) and "=" in cmd[i] and not cmd[i].startswith("-"):
            k, v = cmd[i].split("=", 1)
            extra_env[k] = v
            i += 1
    if i >= len(cmd):
        return None
    wibo = None
    if os.path.basename(cmd[i]) == "wibo":
        wibo = cmd[i]
        i += 1
    if i >= len(cmd) or os.path.basename(cmd[i]).lower() != "ngccc.exe":
        return None
    cc_dir = Path(cmd[i]).resolve().parent
    i += 1

    if not (cc_dir / "cc1plus.exe").is_file() or not (cc_dir / "cc1.exe").is_file() or not (cc_dir / "NgcAs.exe").is_file():
        return None

    cpp_user_flags = []
    cc1_flags = []
    as_flags = []
    src = None
    obj = None
    want_mmd = False
    opt_level = None
    has_repo = False

    while i < len(cmd):
        arg = cmd[i]
        if arg == "-c" and i + 1 < len(cmd):
            src = Path(cmd[i + 1])
            i += 2
        elif arg == "-o" and i + 1 < len(cmd):
            obj = Path(cmd[i + 1])
            i += 2
        elif arg == "-MMD":
            want_mmd = True
            i += 1
        elif arg in ("-I", "-D", "-U", "-include") and i + 1 < len(cmd):
            cpp_user_flags.extend([arg, cmd[i + 1]])
            if arg == "-I":
                as_flags.extend([arg, cmd[i + 1]])
            i += 2
        elif arg.startswith(("-I", "-D", "-U")):
            cpp_user_flags.append(arg)
            if arg.startswith("-I"):
                as_flags.append(arg)
            i += 1
        elif arg in ("-O", "-O0", "-O1", "-O2", "-O3", "-Os"):
            opt_level = arg
            cc1_flags.append(arg)
            i += 1
        elif arg == "-frepo":
            has_repo = True
            cc1_flags.append(arg)
            i += 1
        elif arg.startswith(("-f", "-W", "-m", "-g")) or arg in ("-w", "-pedantic", "-ansi"):
            cc1_flags.append(arg)
            i += 1
        else:
            # Unknown flag (e.g. -Wa,..., -E, -S): fall back to ngccc.exe
            return None

    if src is None or obj is None:
        return None
    ext = src.suffix.lower()
    if ext not in _CPP_EXTS and ext not in _C_EXTS:
        return None

    return {
        "extra_env": extra_env,
        "wibo": wibo,
        "cc_dir": cc_dir,
        "cpp_user_flags": cpp_user_flags,
        "cc1_flags": cc1_flags,
        "as_flags": as_flags,
        "src": src,
        "obj": obj,
        "want_mmd": want_mmd,
        "opt_level": opt_level,
        "has_repo": has_repo,
        "is_cpp": ext in _CPP_EXTS,
    }


def _seed_rpo(rpo_dest, obj, unit, wanted):
    """Seed `rpo_dest` from an existing .rpo file, normalized against `wanted`."""
    candidates = [obj.with_suffix(".rpo")]
    if unit:
        candidates.append(ROOT / "build/GNOE78/src" / Path(unit).with_suffix(".rpo"))
    for seed in candidates:
        if seed.is_file():
            try:
                lines = seed.read_text().splitlines()
            except OSError:
                continue
            out = []
            for line in lines:
                if line.startswith("O ") and line[2:] in wanted:
                    out.append("C" + line[1:])
                elif line.startswith("C ") and line[2:] not in wanted:
                    out.append("O" + line[1:])
                else:
                    out.append(line)
            rpo_dest.write_text("\n".join(out) + "\n")
            return True
    return False


def _normalize_depfile_fallback(depfile, obj, out_dep=None):
    """Convert Windows paths and target in a ProDG-generated .d file to Unix format."""
    if not depfile.is_file():
        return
    try:
        from transform_dep import import_d_file
    except ImportError:
        sys.path.insert(0, str(ROOT / "tools"))
        from transform_dep import import_d_file
    output = import_d_file(str(depfile), str(obj))
    (out_dep or depfile).write_text(output, encoding="UTF-8")


def preprocess_command(info):
    """The native `gcc -E` command (without input and output) that stands in for
    ProDG's cpp: its predefined macros, then the command's -I/-D/-U flags."""
    is_cpp = info["is_cpp"]
    cpp_cmd = [
        _GCC_PATH, "-E", "-nostdinc", "-undef", "-Wno-builtin-macro-redefined",
        "-x", "c++" if is_cpp else "c",
        "-std=gnu++98" if is_cpp else "-std=gnu89",
        "-D__GNUC__=2", "-D__GNUC_MINOR__=95",
        "-D__NOASMPP__",
        "-DPPC", "-D__PPC__", "-D__PPC",
        "-D__CHAR_UNSIGNED__", "-D_BIG_ENDIAN", "-D__BIG_ENDIAN__",
        "-D__PTRDIFF_TYPE__=int", "-D__SIZE_TYPE__=unsigned",
        "-D_CALL_SYSV", "-DSN_TARGET_NGC", "-D__SN__",
    ]
    if is_cpp:
        cpp_cmd.extend(["-U_GNU_SOURCE", "-U__cplusplus", "-D__cplusplus=1", "-D__GNUG__=2", "-D_LANGUAGE_C_PLUS_PLUS"])
    else:
        cpp_cmd.extend(["-U__STDC_VERSION__", "-D_LANGUAGE_C", "-DLANGUAGE_C"])
    if info["opt_level"] and info["opt_level"] != "-O0":
        cpp_cmd.append("-D__OPTIMIZE__")
    if info["opt_level"] == "-Os":
        cpp_cmd.append("-D__OPTIMIZE_SIZE__")
    cpp_cmd.extend(info["cpp_user_flags"])
    return cpp_cmd


def drop_debug_sections(s_file):
    """Leave out the debug data -g writes. The build strips it after compiling
    anyway, and 3.9.3's NgcAs can't assemble it ("Required relocation can't be
    represented in ELF format"). -g's effect on the code itself stays."""
    out, skip = [], False
    for line in s_file.read_bytes().splitlines(keepends=True):
        words = line.split()
        if words[:1] == [b".section"] and len(words) > 1:
            skip = words[1].startswith((b".debug", b".line"))
        if not skip:
            out.append(line)
        elif words[:1] == [b".previous"]:
            skip = False
    s_file.write_bytes(b"".join(out))


def fix_function_labels(s_file):
    """ProDG 3.9.3 marks where each function starts and ends with labels made
    from its name (`.L_fNAME_s:`). A name given with `__asm__("fn_7F07E308")`
    carries GCC's `*` ("use this name as it is") into the label, and NgcAs
    stops there with "Unrecognised opcode". Nothing uses these labels, so the
    `*` is dropped."""
    text = s_file.read_bytes()
    fixed = re.sub(rb"(?m)^(\.L_\w)\*", rb"\1", text)
    if fixed != text:
        s_file.write_bytes(fixed)


def _compile_fast(info, unit, only, also, base_env, cwd=None, capture=False):
    """Run native gcc -E -> wibo -C /dev/shm cc1plus/cc1 -> wibo NgcAs.

    Returns (rc, output), or None to signal fallback to legacy ngccc.exe.
    """
    src = info["src"]
    obj = info["obj"]
    is_cpp = info["is_cpp"]
    has_repo = info["has_repo"]
    cc_dir = info["cc_dir"]
    wibo = str(Path(info["wibo"]).resolve()) if info["wibo"] else None
    want_mmd = info["want_mmd"]
    work_cwd = str(cwd) if cwd is not None else None

    cpp_cmd = preprocess_command(info)

    if want_mmd:
        depfile = obj.with_suffix(".d")
        depfile.parent.mkdir(parents=True, exist_ok=True)
        cpp_cmd.extend(["-MMD", "-MF", str(depfile), "-MT", str(obj)])

    shm_dir = Path(tempfile.mkdtemp(prefix="prodg_cc_", dir=SHM_ROOT))
    try:
        stem = src.stem
        i_file = shm_dir / f"{stem}.i"
        s_file = shm_dir / f"{stem}.s"
        o_tmp = shm_dir / f"{stem}.o"
        rpo = shm_dir / f"{stem}.rpo"
        logs = []

        # Stage 1: Preprocess ONCE with native gcc -E into /dev/shm
        r_cpp = subprocess.run(
            [*cpp_cmd, str(src), "-o", str(i_file)],
            cwd=work_cwd, capture_output=True, text=True,
        )
        if r_cpp.returncode != 0:
            # If a header wasn't found, fall back to ngccc.exe in case of Windows case-insensitivity.
            if "No such file or directory" in r_cpp.stderr:
                return None
            if not capture and r_cpp.stderr:
                sys.stderr.write(r_cpp.stderr)
            return r_cpp.returncode, r_cpp.stdout + r_cpp.stderr
        if r_cpp.stderr:
            if capture:
                logs.append(r_cpp.stderr)
            else:
                sys.stderr.write(r_cpp.stderr)

        # Stage 2: Compile with ProDG cc1plus.exe / cc1.exe in private /dev/shm dir
        env = dict(base_env)
        env.update(info["extra_env"])
        env.setdefault("SN_NGC_PATH", str(cc_dir))
        env["TMP"] = env["TEMP"] = env["TMPDIR"] = str(shm_dir)

        cc1_exe = cc_dir / ("cc1plus.exe" if is_cpp else "cc1.exe")
        as_exe = cc_dir / "NgcAs.exe"
        cc1_prefix = [wibo, "-C", str(shm_dir), str(cc1_exe)] if wibo else [str(cc1_exe)]
        as_prefix = [wibo, str(as_exe)] if wibo else [str(as_exe)]
        cc1_cmd = [*cc1_prefix, "-quiet", *info["cc1_flags"], str(i_file), "-o", str(s_file)]
        as_cmd = [*as_prefix, *info["as_flags"], str(s_file), "-o", str(o_tmp)]

        if has_repo and only is not None:
            _seed_rpo(rpo, obj, unit, only | also)

        assembled = False
        for _ in range(20):
            rc, out = run_with_timeout(
                cc1_cmd, env=env, cwd=None if wibo else str(shm_dir),
                cleanup_paths=(s_file,), saved_rpo_path=rpo, capture=capture,
            )
            if out:
                logs.append(out)
            if rc:
                return rc, "".join(logs)
            fix_function_labels(s_file)
            drop_debug_sections(s_file)
            assembled = False
            if not has_repo or not rpo.exists():
                break
            lines = rpo.read_text().splitlines()
            if only is None:
                rc, out = run_with_timeout(as_cmd, env=env, cwd=work_cwd, cleanup_paths=(o_tmp,), capture=capture)
                if out:
                    logs.append(out)
                if rc:
                    return rc, "".join(logs)
                assembled = True
                wanted = elf_undefined_symbols(o_tmp.read_bytes()) | also
            else:
                wanted = only | also
            changed = False
            for idx, line in enumerate(lines):
                if line.startswith("O ") and line[2:] in wanted:
                    lines[idx] = "C" + line[1:]
                    changed = True
            if not changed:
                break
            rpo.write_text("\n".join(lines) + "\n")
        else:
            sys.exit("template repository did not settle after 20 compiles")

        # Stage 3: Assemble ONCE with NgcAs.exe
        if not assembled:
            rc, out = run_with_timeout(as_cmd, env=env, cwd=work_cwd, cleanup_paths=(o_tmp,), capture=capture)
            if out:
                logs.append(out)
            if rc:
                return rc, "".join(logs)

        # Stage 4: In-memory ELF post-processing & empty-code guard
        obj_bytes, text_size = clear_data_addends_and_text_size(globalize_inline_methods(o_tmp.read_bytes(), unit))
        if unit is not None and unit_has_code(unit) and text_size == 0:
            if obj.exists():
                obj.unlink()
            sys.exit(
                f"prodg_cc: {src} compiled to an object with no code although the unit has a code range; "
                "ProDG does this silently when a class is defined twice (check for a local class "
                "that a header also defines)"
            )
        obj.parent.mkdir(parents=True, exist_ok=True)
        obj.write_bytes(obj_bytes)
        if rpo.exists():
            obj.with_suffix(".rpo").write_bytes(rpo.read_bytes())
        return 0, "".join(logs)
    finally:
        shutil.rmtree(shm_dir, ignore_errors=True)


def _compile_legacy(cmd, unit, only, also, base_env, cwd=None, capture=False):
    """Fallback path running ngccc.exe directly (with /dev/shm TMPDIR)."""
    src = Path(cmd[cmd.index("-c") + 1])
    obj = Path(cmd[cmd.index("-o") + 1])
    want_mmd = "-MMD" in cmd
    work_dir = Path(cwd) if cwd is not None else Path.cwd()
    rpo = work_dir / (src.stem + ".rpo")
    lock_dir = ROOT / "build" / ".rpo_locks"
    lock_dir.mkdir(parents=True, exist_ok=True)
    shm_dir = Path(tempfile.mkdtemp(prefix="prodg_cc_leg_", dir=SHM_ROOT))
    env = dict(base_env)
    env["TMP"] = env["TEMP"] = env["TMPDIR"] = str(shm_dir)
    logs = []
    try:
        with open(lock_dir / f".{src.stem}.rpo.lock", "w") as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            if rpo.exists():
                rpo.unlink()
            try:
                if only is not None and "-frepo" in cmd:
                    _seed_rpo(rpo, obj, unit, only | also)
                for _ in range(20):
                    rc, out = run_with_timeout(
                        cmd, env=env, cwd=str(work_dir),
                        cleanup_paths=(obj,), saved_rpo_path=rpo, capture=capture,
                    )
                    if out:
                        logs.append(out)
                    if rc:
                        return rc, "".join(logs)
                    if not rpo.exists():
                        break
                    lines = rpo.read_text().splitlines()
                    if only is None:
                        wanted = elf_undefined_symbols(obj.read_bytes()) | also
                    else:
                        wanted = only | also
                    changed = False
                    for i, line in enumerate(lines):
                        if line.startswith("O ") and line[2:] in wanted:
                            lines[i] = "C" + line[1:]
                            changed = True
                    if not changed:
                        break
                    rpo.write_text("\n".join(lines) + "\n")
                else:
                    sys.exit("template repository did not settle after 20 compiles")

                obj_bytes, text_size = clear_data_addends_and_text_size(globalize_inline_methods(obj.read_bytes(), unit))
                if unit is not None and unit_has_code(unit) and text_size == 0:
                    obj.unlink()
                    sys.exit(
                        f"prodg_cc: {src} compiled to an object with no code although the unit has a code range; "
                        "ProDG does this silently when a class is defined twice (check for a local class "
                        "that a header also defines)"
                    )
                obj.write_bytes(obj_bytes)
                if rpo.exists():
                    obj.with_suffix(".rpo").write_bytes(rpo.read_bytes())
                if want_mmd:
                    src_dep = obj.parent / (src.stem + ".d")
                    dst_dep = obj.with_suffix(".d")
                    if src_dep.is_file():
                        _normalize_depfile_fallback(src_dep, obj, dst_dep)
                        if src_dep != dst_dep:
                            src_dep.unlink(missing_ok=True)
                    elif dst_dep.is_file():
                        _normalize_depfile_fallback(dst_dep, obj, dst_dep)
                return 0, "".join(logs)
            finally:
                if rpo.exists():
                    rpo.unlink()
    finally:
        shutil.rmtree(shm_dir, ignore_errors=True)


def compile_command(cmd, unit=None, also=(), env=None, cwd=None, capture=False):
    """Compile one object; importable entry point for fncmp.py and other tools."""
    cmd = [str(c) for c in cmd]
    only = unit_symbols(unit) if unit is not None else None
    also_set = set(also)
    base_env = os.environ if env is None else env
    info = _parse_direct_pipeline(cmd)
    if info is not None:
        res = _compile_fast(info, unit, only, also_set, base_env, cwd=cwd, capture=capture)
        if res is not None:
            return res
    return _compile_legacy(cmd, unit, only, also_set, base_env, cwd=cwd, capture=capture)


def main():
    args = sys.argv[1:]
    also, unit = set(), None
    while args and args[0] in ("--unit", "--also"):
        if args[0] == "--unit":
            unit = args[1]
        else:
            also.add(args[1])
        args = args[2:]
    if not args or args[0] != "--":
        sys.exit(__doc__)
    rc, _ = compile_command(args[1:], unit=unit, also=also)
    if rc:
        sys.exit(rc)


if __name__ == "__main__":
    main()
