#!/usr/bin/env python3
"""High-speed decomp-permuter runner backed by tools/permfast.c (libpermfast.so).

Eliminates every layer of overhead around ProDG cc1plus.exe:
  1. Strips non-target, non-inline function bodies from the unit preamble.
  2. Runs a single pre-warmed wibo/cc1plus.exe fork-server that parses all C++
     headers ONCE, then clones lock-free per-worker sub-servers sharing COW
     header pages in L3 cache.
  3. Double-buffers and fills full K-candidate batches per forked cc1plus.exe
     child (overlapping Python AST generation with cc1plus.exe execution and
     amortizing fork + COW + finish_file overhead to ~0.1 ms/candidate), with
     per-method error attribution and automatic fallback to K=1 or NgcAs.exe.
  4. Replaces NgcAs.exe + Elf + powerpc-eabi-as + powerpc-eabi-objdump + Python
     simplify_objdump + Python difflib with exact in-memory C assembly, Gekko
     disassembly, and SequenceMatcher(autojunk=False) scoring (~0.02-0.08 ms).
  5. Optimizes decomp-permuter's Python AST hot path in-memory (zero disk edits
     to /root/tools/decomp-permuter): trimmed ast.ext, compiled per-class AST
     cloner, type-dispatched NodeVisitor & CGenerator, O(N) var-reads /
     perm_temp_for_expr, lockless shared-memory dedup cache + atomic stats.

Every optimization is self-verified bit-for-bit against fncmp's full-unit
compile and upstream decomp-permuter's base score during setup().
"""
from __future__ import annotations

import bisect
import contextlib
import copy
import ctypes
import difflib
import io
import json
import multiprocessing
import os
import random
import re
import shutil
import signal
import subprocess
import sys
import tempfile
import time
from pathlib import Path
from typing import Any, Dict, List, Optional, Sequence, Tuple

ROOT = Path(__file__).resolve().parent.parent
PERMUTER = Path(os.environ.get("PERMUTER", "/root/tools/decomp-permuter"))
LIB_SRC = ROOT / "tools/permfast.c"
LIB_SO = ROOT / "build/tools/libpermfast.so"
BIN = ROOT / "build/binutils"
FN = "PERMUTED_FN"
QUAL = "__nuq__"
DELETE = "__nudelete__"
REF_PFX = "__nuref__"
REFPTR_PFX = "__nurefptr__"
NEW_PFX = "__nunew__"
NEW0_PFX = "__nunew0__"
CTOR_PFX = "__nuctor__"
CTORI = "__nuctori__"
TPL_PFX = "__nutpl_"
PENALTY_INF = 10**9
MAX_BATCH_K = 64
CACHE_SLOTS = 1 << 20  # 1,048,576 slots (16 MB shared memory)


class _PreMutationError(Exception):
    """Raised when a randomization pass fails before mutating the AST."""


# ---------------------------------------------------------------------------
# Build & load libpermfast.so
# ---------------------------------------------------------------------------

_LIB: Optional[ctypes.CDLL] = None


def ensure_lib() -> ctypes.CDLL:
    global _LIB
    if _LIB is not None:
        return _LIB
    LIB_SO.parent.mkdir(parents=True, exist_ok=True)
    need_build = not LIB_SO.is_file() or LIB_SRC.stat().st_mtime > LIB_SO.stat().st_mtime
    if need_build:
        tmp_so = LIB_SO.with_suffix(f".so.{os.getpid()}.tmp")
        subprocess.run(
            [
                "gcc", "-O3", "-march=native", "-shared", "-fPIC", "-pthread",
                "-Wall", "-Wextra", "-Wno-unused-parameter",
                str(LIB_SRC), "-o", str(tmp_so),
            ],
            check=True,
        )
        os.replace(tmp_so, LIB_SO)
    lib = ctypes.CDLL(str(LIB_SO))

    # Fork-server API
    lib.pf_fs_start_master.argtypes = [
        ctypes.c_char_p,
        ctypes.POINTER(ctypes.c_char_p),
        ctypes.c_char_p,
        ctypes.c_char_p,
    ]
    lib.pf_fs_start_master.restype = ctypes.c_void_p
    lib.pf_fs_clone_worker.argtypes = [ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p]
    lib.pf_fs_clone_worker.restype = ctypes.c_int
    lib.pf_fs_attach_worker.argtypes = [ctypes.c_int, ctypes.c_char_p, ctypes.c_char_p]
    lib.pf_fs_attach_worker.restype = ctypes.c_void_p
    lib.pf_fs_compile_start.argtypes = [
        ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_char_p
    ]
    lib.pf_fs_compile_start.restype = ctypes.c_int
    lib.pf_fs_compile_wait.argtypes = [ctypes.c_void_p, ctypes.c_int]
    lib.pf_fs_compile_wait.restype = ctypes.c_int
    lib.pf_fs_compile.argtypes = [
        ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_char_p, ctypes.c_int
    ]
    lib.pf_fs_compile.restype = ctypes.c_int
    lib.pf_fs_close.argtypes = [ctypes.c_void_p]
    lib.pf_fs_close.restype = None

    # PPC assembler & scorer API
    lib.pf_ppc_assemble_fn.argtypes = [
        ctypes.c_char_p, ctypes.c_size_t, ctypes.c_char_p,
        ctypes.POINTER(ctypes.c_uint32), ctypes.c_int,
    ]
    lib.pf_ppc_assemble_fn.restype = ctypes.c_int
    lib.pf_scorer_create.argtypes = [
        ctypes.POINTER(ctypes.c_uint32), ctypes.c_int, ctypes.c_int, ctypes.c_int
    ]
    lib.pf_scorer_create.restype = ctypes.c_void_p
    lib.pf_scorer_free.argtypes = [ctypes.c_void_p]
    lib.pf_scorer_free.restype = None
    lib.pf_scorer_score_words.argtypes = [
        ctypes.c_void_p, ctypes.POINTER(ctypes.c_uint32), ctypes.c_int,
        ctypes.POINTER(ctypes.c_int32), ctypes.POINTER(ctypes.c_uint64),
    ]
    lib.pf_scorer_score_words.restype = ctypes.c_int
    lib.pf_scorer_score_batch_files.argtypes = [
        ctypes.c_void_p, ctypes.c_char_p, ctypes.c_char_p,
        ctypes.c_int, ctypes.c_int, ctypes.c_char_p, ctypes.c_char_p,
        ctypes.POINTER(ctypes.c_int32), ctypes.POINTER(ctypes.c_uint64),
        ctypes.POINTER(ctypes.c_int32),
    ]
    lib.pf_scorer_score_batch_files.restype = ctypes.c_int

    # Shared memory cache & atomic stats API
    lib.pf_shm_create.argtypes = [ctypes.c_char_p, ctypes.c_uint32, ctypes.c_int32]
    lib.pf_shm_create.restype = ctypes.c_void_p
    lib.pf_shm_open.argtypes = [ctypes.c_char_p, ctypes.c_uint32]
    lib.pf_shm_open.restype = ctypes.c_void_p
    lib.pf_shm_close.argtypes = [ctypes.c_void_p, ctypes.c_uint32]
    lib.pf_shm_close.restype = None
    lib.pf_cache_lookup.argtypes = [
        ctypes.c_void_p, ctypes.c_uint64,
        ctypes.POINTER(ctypes.c_int32), ctypes.POINTER(ctypes.c_uint32),
    ]
    lib.pf_cache_lookup.restype = ctypes.c_int
    lib.pf_cache_insert.argtypes = [ctypes.c_void_p, ctypes.c_uint64, ctypes.c_int32, ctypes.c_uint32]
    lib.pf_cache_insert.restype = None
    lib.pf_stats_add.argtypes = [
        ctypes.c_void_p,
        ctypes.c_uint64, ctypes.c_uint64, ctypes.c_uint64,
        ctypes.c_uint64, ctypes.c_uint64, ctypes.c_uint64,
    ]
    lib.pf_stats_add.restype = None
    lib.pf_stats_read.argtypes = [
        ctypes.c_void_p,
        ctypes.POINTER(ctypes.c_uint64),
        ctypes.POINTER(ctypes.c_int32),
        ctypes.POINTER(ctypes.c_int32),
    ]
    lib.pf_stats_read.restype = None
    lib.pf_shm_set_best.argtypes = [ctypes.c_void_p, ctypes.c_int32]
    lib.pf_shm_set_best.restype = None
    lib.pf_shm_set_stop.argtypes = [ctypes.c_void_p]
    lib.pf_shm_set_stop.restype = None
    lib.pf_shm_get_stop.argtypes = [ctypes.c_void_p]
    lib.pf_shm_get_stop.restype = ctypes.c_int32
    lib.pf_shm_get_best.argtypes = [ctypes.c_void_p]
    lib.pf_shm_get_best.restype = ctypes.c_int32
    lib.pf_hash64.argtypes = [ctypes.c_char_p, ctypes.c_size_t]
    lib.pf_hash64.restype = ctypes.c_uint64

    _LIB = lib
    return lib


def _make_c_argv(args: Sequence[str]):
    arr = (ctypes.c_char_p * (len(args) + 1))()
    for i, a in enumerate(args):
        arr[i] = a.encode()
    arr[len(args)] = None
    return arr


# ---------------------------------------------------------------------------
# Unit preamble stripping & batch-declaration injection
# ---------------------------------------------------------------------------

def _skip_string(text: str, i: int) -> int:
    q = text[i]
    i += 1
    n = len(text)
    while i < n and text[i] != q:
        i += 2 if text[i] == "\\" else 1
    return i + 1


def _matching(text: str, i: int, open_c: str, close_c: str) -> int:
    depth = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c in "\"'":
            i = _skip_string(text, i)
            continue
        # Comments: an apostrophe in one is not a character literal.
        if text.startswith("//", i):
            end = text.find("\n", i)
            i = n if end < 0 else end
            continue
        if text.startswith("/*", i):
            end = text.find("*/", i + 2)
            i = n if end < 0 else end + 2
            continue
        if c == open_c:
            depth += 1
        elif c == close_c:
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise ValueError("unbalanced brackets")


def strip_non_inline_functions(cpp_before: str) -> str:
    """Drop non-inline out-of-line function bodies from cpp_before while preserving
    all types, variables, templates, inline helpers, and free-function prototypes."""
    out: List[str] = []
    n = len(cpp_before)
    i = 0
    stmt_start = 0

    while i < n:
        c = cpp_before[i]
        if c in "\"'":
            i = _skip_string(cpp_before, i)
            continue
        if c == "#":
            nl = cpp_before.find("\n", i)
            i = n if nl < 0 else nl + 1
            continue
        if c == ";":
            out.append(cpp_before[stmt_start : i + 1])
            i += 1
            stmt_start = i
            continue
        if c == "(":
            try:
                i = _matching(cpp_before, i, "(", ")")
            except ValueError:
                out.append(cpp_before[stmt_start:])
                return "".join(out)
            continue
        if c == "{":
            try:
                block_end = _matching(cpp_before, i, "{", "}")
            except ValueError:
                out.append(cpp_before[stmt_start:])
                return "".join(out)
            hdr = cpp_before[stmt_start:i]
            hdr_s = hdr.strip()
            is_type_or_ns = bool(re.search(r"\b(?:class|struct|union|enum|namespace)\b", hdr_s))
            is_extern_c = bool(re.search(r'\bextern\s+"C"\s*$', hdr_s))
            has_eq = "=" in hdr_s and not re.search(r"\boperator\s*=", hdr_s)
            is_inline_or_tpl = bool(re.search(r"\b(?:inline|__inline|__inline__|template)\b", hdr_s))
            has_paren = ")" in hdr_s
            if is_type_or_ns or is_extern_c or has_eq or is_inline_or_tpl or not has_paren:
                out.append(cpp_before[stmt_start:block_end])
                i = block_end
                while i < n and cpp_before[i] in " \t\r\n":
                    i += 1
                if i < n and cpp_before[i] == ";":
                    out.append(";")
                    i += 1
                stmt_start = i
                continue
            if "::" in hdr_s:
                out.append("\n")
            else:
                out.append(hdr.rstrip() + ";\n")
            i = block_end
            stmt_start = i
            continue
        i += 1

    if stmt_start < n:
        out.append(cpp_before[stmt_start:])
    return "".join(out)


def split_headers_and_cpp(pre_with_lines: str, src_name: str) -> Tuple[str, str]:
    """Split preprocessed output preserving EXACT declaration order: everything up to
    the end of the last #include stays in `hdr`, and the trailing .cpp body goes in `cpp`."""
    cur_file = ""
    tagged: List[Tuple[bool, str]] = []
    last_hdr_idx = -1
    for line in pre_with_lines.splitlines():
        if line.startswith("# "):
            m = re.match(r'# \d+ "([^"]+)"', line)
            if m:
                cur_file = m.group(1)
        else:
            is_cpp = cur_file.endswith("/" + src_name) or cur_file == src_name
            if not is_cpp and line.strip():
                last_hdr_idx = len(tagged)
            tagged.append((is_cpp, line))
    hdr_lines = [t[1] for t in tagged[: last_hdr_idx + 1]]
    cpp_lines = [t[1] for t in tagged[last_hdr_idx + 1 :]]
    return "\n".join(hdr_lines) + "\n", "\n".join(cpp_lines) + "\n"


def _find_class_decl_is_static(class_body: str, method_name: str, symbol: str) -> bool:
    m = re.search(rf"(?m)^[^\n;]*\b{re.escape(method_name)}\s*\([^;]*__asm__\s*\(\s*\"{re.escape(symbol)}\"\s*\)", class_body)
    if m:
        return bool(re.search(r"\bstatic\b", m.group(0)))
    m = re.search(rf"(?m)^[^\n;]*\b{re.escape(method_name)}\s*\([^;]*;", class_body)
    if m:
        return bool(re.search(r"\bstatic\b", m.group(0)))
    return False


def try_inject_batch_decls(
    preamble: str, header: str, body: str, qname: str, symbol: str, batch_k: int
) -> Optional[Tuple[str, str, str, str]]:
    if "<" in qname or "~" in qname or "operator" in qname:
        return None
    if "::" in qname:
        parts = qname.split("::")
        if len(parts) != 2:
            return None
        cls_name, method_name = parts
        if cls_name == method_name:
            return None
        if re.search(rf"\b{re.escape(method_name)}\s*\(", body):
            return None
        idx_q = header.find(qname)
        if idx_q < 0:
            return None
        p0 = header.index("(", idx_q + len(qname))
        p1 = _matching(header, p0, "(", ")")
        ret_str = re.sub(r"\b(?:inline|__inline|__inline__)\b", "", header[:idx_q]).strip()
        params_str = header[p0:p1]
        after_p = header[p1:].strip()
        if ":" in after_p:
            return None
        const_q = " const" if re.search(r"\bconst\b", after_p) else ""

        matches = list(re.finditer(rf"\b(?:class|struct)\s+{re.escape(cls_name)}\b[^{{;]*\{{", preamble))
        if not matches:
            return None
        c_open = matches[-1].end() - 1
        try:
            c_close = _matching(preamble, c_open, "{", "}") - 1
        except ValueError:
            return None
        cls_body = preamble[c_open:c_close]
        static_q = "static " if _find_class_decl_is_static(cls_body, method_name, symbol) else ""
        method_tag = "__nu_perm_"
        sym_prefix = "nu_perm_"
        decls = "\npublic:\n" + "".join(
            f'    {static_q}{ret_str} {method_tag}{i}{params_str}{const_q} __asm__("{sym_prefix}{i}");\n'
            for i in range(batch_k)
        )
        mod_preamble = preamble[:c_close] + decls + preamble[c_close:]
        header_tmpl = f"{ret_str} {cls_name}::{method_tag}{{i}}{params_str}{const_q}\n"
        return mod_preamble, header_tmpl, sym_prefix, method_tag
    else:
        fn_name = qname
        if re.search(rf"\b{re.escape(fn_name)}\s*\(", body):
            return None
        idx_q = header.find(fn_name)
        if idx_q < 0:
            return None
        p0 = header.index("(", idx_q + len(fn_name))
        p1 = _matching(header, p0, "(", ")")
        ret_str = header[:idx_q].strip()
        params_str = header[p0:p1]
        method_tag = "__nu_perm_"
        sym_prefix = "nu_perm_"
        decls = "\n" + "".join(
            f'{ret_str} {method_tag}{i}{params_str} __asm__("{sym_prefix}{i}");\n'
            for i in range(batch_k)
        )
        mod_preamble = preamble + decls
        header_tmpl = f"{ret_str} {method_tag}{{i}}{params_str}\n"
        return mod_preamble, header_tmpl, sym_prefix, method_tag


def _test_compile_forkserver(
    lib: ctypes.CDLL,
    preamble_text: str,
    fn_text: str,
    cc_dir: Path,
    cc1_flags: List[str],
    check_syms: List[str],
    expected_words: List[int],
) -> bool:
    wibo = str(ROOT / "build/tools/wibo")
    with tempfile.TemporaryDirectory(prefix="nu_fs_chk_", dir="/dev/shm") as td:
        td_p = Path(td)
        pre_p = td_p / "preamble.i"
        in_p = td_p / "in.i"
        out_p = td_p / "out.s"
        err_p = td_p / "err.txt"
        pre_p.write_text(preamble_text)
        in_p.write_text(fn_text)
        wibo_cmd = [wibo, "-C", td, str(cc_dir / "cc1plus.exe"), "-quiet", *cc1_flags]
        c_argv = _make_c_argv(wibo_cmd)
        fs = lib.pf_fs_start_master(str(pre_p).encode(), c_argv, str(cc_dir).encode(), td.encode())
        if not fs:
            return False
        try:
            rc = lib.pf_fs_compile(fs, str(in_p).encode(), str(out_p).encode(), str(err_p).encode(), 30000)
            if rc != 0 or not out_p.exists():
                return False
            s_bytes = out_p.read_bytes()
            wbuf = (ctypes.c_uint32 * 4096)()
            for sym in check_syms:
                nw = lib.pf_ppc_assemble_fn(s_bytes, len(s_bytes), sym.encode(), wbuf, 4096)
                if nw != len(expected_words):
                    return False
                if [wbuf[i] for i in range(nw)] != expected_words:
                    return False
            return True
        finally:
            lib.pf_fs_close(fs)


def prepare_fast_workspace(
    d: Path,
    src: str,
    symbol: str,
    qname: str,
    info: dict,
    header: str,
    body_c: str,
    c_header_str: str,
    all_type_names: List[str],
    ours_words: List[int],
    target_words: List[int],
    py_base_score: int,
) -> dict:
    """Build & bit-exact-verify fast permuter assets inside `d`."""
    import prodg_cc
    import permute

    lib = ensure_lib()
    cc_dir = Path(info["cc_dir"])
    cc1_flags_orig = list(info["cc1_flags"])
    as_flags = list(info["as_flags"])

    pre_m = subprocess.run(
        [*prodg_cc.preprocess_command(info), str(Path(src).resolve())],
        cwd=ROOT, capture_output=True, text=True, check=True,
    ).stdout
    hdr_text, cpp_text = split_headers_and_cpp(pre_m, Path(src).name)
    found = permute.find_symbol_definition(cpp_text, qname, symbol)
    if isinstance(found, str):
        pre_p = subprocess.run(
            [*prodg_cc.preprocess_command(info), "-P", str(Path(src).resolve())],
            cwd=ROOT, capture_output=True, text=True, check=True,
        ).stdout
        s, b, e = permute.find_symbol_definition(pre_p, qname, symbol)
        preamble_candidates = [(pre_p[:s], False)]
        real_body = pre_p[b:e]
    else:
        s, b, e = found
        real_body = cpp_text[b:e]
        stripped_cpp = strip_non_inline_functions(cpp_text[:s])
        preamble_candidates = [
            (hdr_text + stripped_cpp, True),
            (hdr_text + cpp_text[:s], False),
        ]

    flag_candidates = []
    if "-frepo" in cc1_flags_orig:
        flag_candidates.append([f for f in cc1_flags_orig if f != "-frepo"])
    flag_candidates.append(cc1_flags_orig)

    # Dynamic batch size: 64 for small/medium functions (<150 insns), 32 for larger functions
    target_batch_k = 64 if len(target_words) < 150 else 32

    tw_arr = (ctypes.c_uint32 * len(target_words))(*target_words)
    ow_arr = (ctypes.c_uint32 * len(ours_words))(*ours_words)
    c_sc = lib.pf_scorer_create(tw_arr, len(target_words), 0, 1)
    c_scorer_ok = False
    if c_sc:
        sc_out = ctypes.c_int32()
        h_out = ctypes.c_uint64()
        rc = lib.pf_scorer_score_words(c_sc, ow_arr, len(ours_words), ctypes.byref(sc_out), ctypes.byref(h_out))
        lib.pf_scorer_free(c_sc)
        c_scorer_ok = (rc == 0 and sc_out.value == py_base_score)

    chosen = None
    if c_scorer_ok:
        for pre_txt, is_stripped in preamble_candidates:
            batch_info = try_inject_batch_decls(pre_txt, header, real_body, qname, symbol, target_batch_k)
            for fl in flag_candidates:
                if batch_info is not None:
                    mod_pre, hdr_tmpl, sym_prefix, method_tag = batch_info
                    fn_test = (
                        hdr_tmpl.format(i=0) + real_body + "\n"
                        + hdr_tmpl.format(i=1) + real_body + "\n"
                    )
                    if _test_compile_forkserver(
                        lib, mod_pre, fn_test, cc_dir, fl,
                        [f"{sym_prefix}0", f"{sym_prefix}1"], ours_words
                    ):
                        chosen = {
                            "mode": "batch",
                            "batch_k": target_batch_k,
                            "stripped": is_stripped,
                            "preamble": mod_pre,
                            "header_tmpl": hdr_tmpl,
                            "sym_prefix": sym_prefix,
                            "method_tag": method_tag,
                            "cc1_flags": fl,
                        }
                        break
                fn_test_1 = header.rstrip() + "\n" + real_body + "\n"
                if _test_compile_forkserver(lib, pre_txt, fn_test_1, cc_dir, fl, [symbol], ours_words):
                    chosen = {
                        "mode": "single",
                        "batch_k": 1,
                        "stripped": is_stripped,
                        "preamble": pre_txt,
                        "header_tmpl": header.rstrip() + "\n",
                        "sym_prefix": "",
                        "method_tag": symbol,
                        "cc1_flags": fl,
                    }
                    break
            if chosen is not None:
                break

    used_ids = set(re.findall(r"\b\w+\b", c_header_str + "\n" + body_c))
    used_types = [t for t in all_type_names if t in used_ids]
    pretend = " ".join(f"typedef int {n};" for n in used_types)
    base_fast = (f"PERM_PRETEND({pretend})\n" if pretend else "") + f"{c_header_str}\n{body_c}\n"
    (d / "base_fast.c").write_text(base_fast)

    meta = {
        "fast_ok": chosen is not None,
        "c_scorer_ok": c_scorer_ok,
        "symbol": symbol,
        "qname": qname,
        "cc_dir": str(cc_dir),
        "as_flags": as_flags,
        "target_words": target_words,
        "base_words": ours_words,
        "base_score": py_base_score,
        "orig_header": header.rstrip() + "\n",
    }
    if chosen is not None:
        (d / "preamble.i").write_text(chosen["preamble"])
        meta.update({
            "mode": chosen["mode"],
            "batch_k": chosen["batch_k"],
            "stripped": chosen["stripped"],
            "header_tmpl": chosen["header_tmpl"],
            "sym_prefix": chosen["sym_prefix"],
            "method_tag": chosen["method_tag"],
            "cc1_flags": chosen["cc1_flags"],
        })
    (d / "fast_meta.json").write_text(json.dumps(meta))
    return meta


# ---------------------------------------------------------------------------
# In-memory AST optimizations for decomp-permuter (zero disk edits!)
# ---------------------------------------------------------------------------

_PATCHED = False
_CLONER_MAP: Dict[type, Any] = {}


def _build_compiled_cloners(ca_mod: Any) -> None:
    """Compile specialized per-class cloner functions for every pycparser Node subclass."""
    if _CLONER_MAP:
        return
    Node = ca_mod.Node
    cloners: Dict[type, Any] = _CLONER_MAP

    def clone_any(x):
        if x is None:
            return None
        fn = cloners.get(type(x))
        if fn is not None:
            return fn(x)
        if type(x) is list:
            return [clone_any(e) for e in x]
        return x

    # Pre-register fast primitives
    _id = lambda x: x
    for prim in (str, int, bool, float, bytes, type(None)):
        cloners[prim] = _id

    # Generate direct slot-copying function for each ca.Node subclass
    for name in dir(ca_mod):
        cls = getattr(ca_mod, name)
        if isinstance(cls, type) and issubclass(cls, Node) and cls is not Node:
            slots = [s for s in cls.__slots__ if s != "__weakref__"]
            lines = ["def _cl(o):"]
            lines.append("    n = _new(_cls)")
            for s in slots:
                if s in ("coord", "op", "string", "value", "declname", "bitsize"):
                    if s == "bitsize":
                        pass
                    else:
                        lines.append(f"    n.{s} = o.{s}")
                        continue
                if s in ("names", "quals", "storage", "funcspec") and cls.__name__ in (
                    "IdentifierType", "TypeDecl", "PtrDecl", "Decl", "Typedef"
                ):
                    lines.append(f"    v = o.{s}\n    n.{s} = v[:] if v else []")
                    continue
                lines.append(
                    f"    v = o.{s}\n"
                    f"    if v is None:\n"
                    f"        n.{s} = None\n"
                    f"    else:\n"
                    f"        fn = _cloners.get(type(v))\n"
                    f"        if fn is not None:\n"
                    f"            n.{s} = fn(v)\n"
                    f"        elif type(v) is list:\n"
                    f"            n.{s} = [_cloners.get(type(e), _clone_any)(e) for e in v]\n"
                    f"        else:\n"
                    f"            n.{s} = v"
                )
            lines.append("    return n")
            ns = {
                "_new": object.__new__,
                "_cls": cls,
                "_cloners": cloners,
                "_clone_any": clone_any,
            }
            exec("\n".join(lines), ns)
            cloners[cls] = ns["_cl"]


def _install_ast_optimizations(has_rand_pragmas: bool = False):
    global _PATCHED
    if str(PERMUTER) not in sys.path:
        sys.path.insert(0, str(PERMUTER))
    venv_sp = list((PERMUTER / ".venv/lib").glob("python*/site-packages"))
    for sp in venv_sp:
        if str(sp) not in sys.path:
            sys.path.append(str(sp))

    from perm_pycparser import c_ast as ca
    from src import ast_types, ast_util, randomizer
    from src.ast_types import TypeMap, decayed_expr_type

    if _PATCHED:
        if not has_rand_pragmas:
            _unbounded = randomizer.Region.unbounded()
            randomizer.get_randomization_region = lambda top, idx, rng: _unbounded
        return

    _build_compiled_cloners(ca)

    # 0. Global type-keyed NodeVisitor dispatch cache (2.5x speedup for ALL visitors!)
    def _fast_nv_visit(self, node):
        cls = type(self)
        vmap = cls.__dict__.get("_pf_vmap")
        if vmap is None:
            vmap = {}
            cls._pf_vmap = vmap
        nt = type(node)
        fn = vmap.get(nt)
        if fn is None:
            fn = getattr(cls, "visit_" + nt.__name__, cls.generic_visit)
            vmap[nt] = fn
        return fn(self, node)

    ca.NodeVisitor.visit = _fast_nv_visit

    # 1. Fast get_randomization_region when no PERM_RANDOMIZE pragmas exist
    if not has_rand_pragmas:
        _unbounded = randomizer.Region.unbounded()
        randomizer.get_randomization_region = lambda top, idx, rng: _unbounded

    ID = ca.ID
    Constant = ca.Constant
    Decl = ca.Decl
    UnaryOp = ca.UnaryOp
    BinaryOp = ca.BinaryOp
    StructRef = ca.StructRef
    Assignment = ca.Assignment
    Cast = ca.Cast
    FuncCall = ca.FuncCall
    ExprList = ca.ExprList
    ArrayRef = ca.ArrayRef
    TernaryOp = ca.TernaryOp
    Return = ca.Return
    For = ca.For
    Compound = ca.Compound
    Case = ca.Case
    Default = ca.Default
    While = ca.While
    DoWhile = ca.DoWhile
    Switch = ca.Switch
    Label = ca.Label
    If = ca.If
    EmptyStatement = ca.EmptyStatement
    InitList = ca.InitList
    Typename = ca.Typename
    Pragma = ca.Pragma
    ArrayDecl = ca.ArrayDecl
    PtrDecl = ca.PtrDecl
    TypeDecl = ca.TypeDecl
    FuncDecl = ca.FuncDecl
    FuncDef = ca.FuncDef
    Typedef = ca.Typedef
    Struct = ca.Struct
    Union = ca.Union
    Enumerator = ca.Enumerator
    ParamList = ca.ParamList
    IdentifierType = ca.IdentifierType

    # 1b. Fast build_typemap (replaces NodeVisitor traversal across ast & target_fn!)
    basic_type = ast_types.basic_type

    def fast_build_typemap(ast, target_fn):
        ret = TypeMap()
        typedefs = ret.typedefs
        var_types = ret.var_types
        local_vars = ret.local_vars
        struct_defs = ret.struct_defs

        def walk_type(tp):
            while tp is not None:
                t = type(tp)
                if t is PtrDecl or t is ArrayDecl:
                    tp = tp.type
                elif t is TypeDecl:
                    tp = tp.type
                elif t is Struct or t is Union:
                    if tp.decls and tp.name is not None:
                        struct_defs[tp.name] = tp
                    return
                elif t is FuncDecl:
                    tp = tp.type
                elif t is ca.Enum:
                    if tp.values and tp.values.enumerators:
                        for e in tp.values.enumerators:
                            var_types[e.name] = basic_type("int")
                    return
                else:
                    return

        for item in ast.ext:
            it = type(item)
            if it is Typedef:
                typedefs[item.name] = item.type
                walk_type(item.type)
            elif it is Decl:
                if item.name is not None:
                    var_types[item.name] = item.type
                walk_type(item.type)
            elif it is FuncDef:
                d = item.decl
                if d.name is None:
                    continue
                var_types[d.name] = d.type
                if item is target_fn:
                    # Params
                    args = d.type.args
                    if args is not None and args.params:
                        for p in args.params:
                            if type(p) is Decl:
                                if p.name is not None:
                                    var_types[p.name] = p.type
                                    local_vars.add(p.name)
                                walk_type(p.type)
                    # Body decls (only Decl / Struct / Union / Enum can add entries to typemap!)
                    stack = [item.body]
                    pop, append = stack.pop, stack.append
                    while stack:
                        node = pop()
                        nt = type(node)
                        if nt is Compound:
                            items = node.block_items
                            if items:
                                for sub in items:
                                    st = type(sub)
                                    if st is Decl:
                                        if sub.name is not None:
                                            var_types[sub.name] = sub.type
                                            local_vars.add(sub.name)
                                        walk_type(sub.type)
                                    elif st is Compound or st is If or st is For or st is While or st is DoWhile or st is Switch or st is Case or st is Default or st is Label:
                                        append(sub)
                        elif nt is If:
                            if node.iftrue is not None:
                                append(node.iftrue)
                            if node.iffalse is not None:
                                append(node.iffalse)
                        elif nt is For:
                            if node.init is not None and type(node.init) is ca.DeclList:
                                for sd in node.init.decls:
                                    if sd.name is not None:
                                        var_types[sd.name] = sd.type
                                        local_vars.add(sd.name)
                                    walk_type(sd.type)
                            if node.stmt is not None:
                                append(node.stmt)
                        elif nt is While or nt is DoWhile or nt is Switch:
                            if node.stmt is not None:
                                append(node.stmt)
                        elif nt is Case or nt is Default:
                            if node.stmts:
                                for sub in node.stmts:
                                    st = type(sub)
                                    if st is Decl:
                                        if sub.name is not None:
                                            var_types[sub.name] = sub.type
                                            local_vars.add(sub.name)
                                        walk_type(sub.type)
                                    elif st is Compound or st is If or st is For or st is While or st is DoWhile or st is Switch or st is Case or st is Default or st is Label:
                                        append(sub)
                        elif nt is Label:
                            if node.stmt is not None:
                                append(node.stmt)
        return ret

    ast_types.build_typemap = fast_build_typemap
    randomizer.build_typemap = fast_build_typemap
    build_typemap = fast_build_typemap

    # 2. Fast iterative find_var_reads (zero __build_class__, zero NodeVisitor)
    def fast_find_var_reads(top_node):
        ret = []
        stack = [top_node]
        pop, append, ret_append = stack.pop, stack.append, ret.append
        while stack:
            node = pop()
            t = type(node)
            if t is ID:
                ret_append(node)
            elif t is Constant:
                continue
            elif t is BinaryOp:
                if node.right is not None:
                    append(node.right)
                if node.left is not None:
                    append(node.left)
            elif t is StructRef:
                if node.name is not None:
                    append(node.name)
            elif t is UnaryOp:
                if node.op == "&" and type(node.expr) is ID:
                    continue
                if node.expr is not None:
                    append(node.expr)
            elif t is Assignment:
                if type(node.lvalue) is ID:
                    continue
                if node.rvalue is not None:
                    append(node.rvalue)
                if node.lvalue is not None:
                    append(node.lvalue)
            elif t is Decl:
                if node.init is not None:
                    append(node.init)
            elif t is ArrayRef:
                if node.subscript is not None:
                    append(node.subscript)
                if node.name is not None:
                    append(node.name)
            elif t is FuncCall:
                if node.args is not None:
                    append(node.args)
                if node.name is not None:
                    append(node.name)
            elif t is ExprList:
                exprs = node.exprs
                if exprs:
                    for i in range(len(exprs) - 1, -1, -1):
                        append(exprs[i])
            elif t is Cast:
                if node.expr is not None:
                    append(node.expr)
            else:
                children = node.children()
                for i in range(len(children) - 1, -1, -1):
                    append(children[i][1])
        return ret

    # 3. Fast compute_write_locations (direct child traversal, no .children() allocations!)
    _INC_OPS = frozenset(("p++", "p--", "++", "--"))

    def fast_compute_write_locations(top_node, indices):
        writes: Dict[str, List[int]] = {}
        starts = indices.starts
        stack = [top_node]
        pop, append = stack.pop, stack.append
        while stack:
            node = pop()
            t = type(node)
            if t is ID or t is Constant:
                continue
            if t is BinaryOp:
                if node.right is not None:
                    append(node.right)
                if node.left is not None:
                    append(node.left)
            elif t is StructRef:
                if node.name is not None:
                    append(node.name)
            elif t is Assignment:
                lv = node.lvalue
                if type(lv) is ID:
                    name = lv.name
                    lst = writes.get(name)
                    if lst is None:
                        writes[name] = [starts[node]]
                    else:
                        lst.append(starts[node])
                if node.rvalue is not None:
                    append(node.rvalue)
                if lv is not None:
                    append(lv)
            elif t is UnaryOp:
                ex = node.expr
                if node.op in _INC_OPS and type(ex) is ID:
                    name = ex.name
                    lst = writes.get(name)
                    if lst is None:
                        writes[name] = [starts[node]]
                    else:
                        lst.append(starts[node])
                if ex is not None:
                    append(ex)
            elif t is Decl:
                name = node.name
                if name:
                    lst = writes.get(name)
                    if lst is None:
                        writes[name] = [starts[node]]
                    else:
                        lst.append(starts[node])
                if node.init is not None:
                    append(node.init)
            elif t is Compound:
                items = node.block_items
                if items:
                    for i in range(len(items) - 1, -1, -1):
                        append(items[i])
            elif t is If:
                if node.iffalse is not None:
                    append(node.iffalse)
                if node.iftrue is not None:
                    append(node.iftrue)
                if node.cond is not None:
                    append(node.cond)
            elif t is FuncCall:
                if node.args is not None:
                    append(node.args)
                if node.name is not None:
                    append(node.name)
            elif t is ExprList:
                exprs = node.exprs
                if exprs:
                    for i in range(len(exprs) - 1, -1, -1):
                        append(exprs[i])
            elif t is ArrayRef:
                if node.subscript is not None:
                    append(node.subscript)
                if node.name is not None:
                    append(node.name)
            elif t is Cast:
                if node.expr is not None:
                    append(node.expr)
            elif t is Return:
                if node.expr is not None:
                    append(node.expr)
            elif t is FuncDef:
                if node.body is not None:
                    append(node.body)
                if node.decl is not None:
                    append(node.decl)
            elif t is For:
                if node.stmt is not None:
                    append(node.stmt)
                if node.next is not None:
                    append(node.next)
                if node.cond is not None:
                    append(node.cond)
                if node.init is not None:
                    append(node.init)
            elif t is While:
                if node.stmt is not None:
                    append(node.stmt)
                if node.cond is not None:
                    append(node.cond)
            elif t is DoWhile:
                if node.cond is not None:
                    append(node.cond)
                if node.stmt is not None:
                    append(node.stmt)
            elif t is Switch:
                if node.stmt is not None:
                    append(node.stmt)
                if node.cond is not None:
                    append(node.cond)
            elif t is Case or t is Default:
                stmts = node.stmts
                if stmts:
                    for i in range(len(stmts) - 1, -1, -1):
                        append(stmts[i])
            elif t is TernaryOp:
                if node.iffalse is not None:
                    append(node.iffalse)
                if node.iftrue is not None:
                    append(node.iftrue)
                if node.cond is not None:
                    append(node.cond)
            elif t is Label:
                if node.stmt is not None:
                    append(node.stmt)
            else:
                children = node.children()
                for i in range(len(children) - 1, -1, -1):
                    append(children[i][1])
        return writes

    # 4. Fast compute_node_indices (direct child dispatch, avoids .children() tuple list allocations!)
    def fast_compute_node_indices(top_node):
        starts: Dict[Any, int] = {}
        ends: Dict[Any, int] = {}
        cur = 1

        def visit(node):
            nonlocal cur
            starts[node] = cur
            cur += 2
            t = type(node)
            if t is ID or t is Constant:
                ends[node] = cur
                cur += 2
                return
            if t is BinaryOp:
                if node.left is not None:
                    visit(node.left)
                if node.right is not None:
                    visit(node.right)
            elif t is StructRef:
                if node.name is not None:
                    visit(node.name)
                if node.field is not None:
                    visit(node.field)
            elif t is Assignment:
                if node.lvalue is not None:
                    visit(node.lvalue)
                if node.rvalue is not None:
                    visit(node.rvalue)
            elif t is UnaryOp:
                if node.expr is not None:
                    visit(node.expr)
            elif t is FuncCall:
                if node.name is not None:
                    visit(node.name)
                if node.args is not None:
                    visit(node.args)
            elif t is ExprList:
                for e in node.exprs:
                    visit(e)
            elif t is Compound:
                items = node.block_items
                if items:
                    for sub in items:
                        visit(sub)
            elif t is If:
                if node.cond is not None:
                    visit(node.cond)
                if node.iftrue is not None:
                    visit(node.iftrue)
                if node.iffalse is not None:
                    visit(node.iffalse)
            elif t is ArrayRef:
                if node.name is not None:
                    visit(node.name)
                if node.subscript is not None:
                    visit(node.subscript)
            elif t is Cast:
                if node.to_type is not None:
                    visit(node.to_type)
                if node.expr is not None:
                    visit(node.expr)
            elif t is Return:
                if node.expr is not None:
                    visit(node.expr)
            else:
                for _, child in node.children():
                    visit(child)
            ends[node] = cur
            cur += 2

        visit(top_node)
        return ast_util.Indices(starts, ends)

    # 5. Fast get_mentioned_names
    def fast_get_mentioned_names(fn, region):
        names = []
        stack = [fn]
        pop, append = stack.pop, stack.append
        contains = region.contains_node
        while stack:
            node = pop()
            t = type(node)
            if t is ID:
                if contains(node):
                    names.append(node.name)
            elif t is StructRef:
                if node.name is not None:
                    append(node.name)
            elif t is Constant:
                continue
            else:
                children = node.children()
                for i in range(len(children) - 1, -1, -1):
                    append(children[i][1])
        return names

    # 6. Fast visit_replace (zero typing.cast, direct `type(node) is ...` dispatch)
    _UNARY_LVALUE_OPS = frozenset(("p++", "p--", "++", "--", "&"))

    def fast_visit_replace(top_node, callback):
        def rec(node, toplevel=False, lvalue=False):
            repl = callback(node, not toplevel and not lvalue)
            if repl:
                return repl
            t = type(node)
            if t is ID or t is Constant:
                return node
            if t is BinaryOp:
                node.left = rec(node.left)
                node.right = rec(node.right)
            elif t is StructRef:
                node.name = rec(node.name, False, lvalue and node.type == ".")
            elif t is Assignment:
                node.lvalue = rec(node.lvalue, False, True)
                node.rvalue = rec(node.rvalue)
            elif t is UnaryOp:
                op = node.op
                if op in _UNARY_LVALUE_OPS:
                    node.expr = rec(node.expr, False, True)
                elif op != "sizeof":
                    node.expr = rec(node.expr)
            elif t is FuncCall:
                if type(node.name) is not ID:
                    node.name = rec(node.name)
                if node.args:
                    rec(node.args, True)
            elif t is ExprList:
                exprs = node.exprs
                for i in range(len(exprs)):
                    if type(exprs[i]) is not Typename:
                        exprs[i] = rec(exprs[i])
            elif t is ArrayRef:
                node.name = rec(node.name, False, lvalue)
                node.subscript = rec(node.subscript)
            elif t is Cast:
                if node.expr:
                    node.expr = rec(node.expr)
            elif t is Compound:
                items = node.block_items
                if items:
                    for i in range(len(items)):
                        items[i] = rec(items[i], True)
            elif t is If:
                node.cond = rec(node.cond)
                node.iftrue = rec(node.iftrue, True)
                if node.iffalse:
                    node.iffalse = rec(node.iffalse, True)
            elif t is Decl:
                if node.init:
                    node.init = rec(node.init, type(node.init) is InitList)
            elif t is Return:
                if node.expr:
                    node.expr = rec(node.expr)
            elif t is TernaryOp:
                node.cond = rec(node.cond)
                node.iftrue = rec(node.iftrue, True)
                node.iffalse = rec(node.iffalse, True)
            elif t is For:
                if node.init:
                    r = rec(node.init, True)
                    node.init = None if type(r) is EmptyStatement else r
                if node.cond:
                    node.cond = rec(node.cond)
                if node.next:
                    r = rec(node.next, True)
                    node.next = None if type(r) is EmptyStatement else r
                node.stmt = rec(node.stmt, True)
            elif t is While:
                node.cond = rec(node.cond)
                node.stmt = rec(node.stmt, True)
            elif t is DoWhile:
                node.stmt = rec(node.stmt, True)
                node.cond = rec(node.cond)
            elif t is Switch:
                node.cond = rec(node.cond)
                node.stmt = rec(node.stmt, True)
            elif t is Case or t is Default:
                stmts = node.stmts
                if stmts:
                    for i in range(len(stmts)):
                        stmts[i] = rec(stmts[i], True)
            elif t is Label:
                node.stmt = rec(node.stmt, True)
            return node

        rec(top_node, True)

    def fast_replace_subexprs(top_node, callback):
        def expr_filter(node, is_expr):
            if not is_expr:
                return None
            return callback(node)
        fast_visit_replace(top_node, expr_filter)

    # Read-only fast subexpression iterator (exact same traversal order as replace_subexprs!)
    def iter_subexprs_ro(top_node, out_list, toplevel=True):
        append = out_list.append

        def rec(node, is_tl=False, lvalue=False):
            if not is_tl and not lvalue:
                append(node)
            t = type(node)
            if t is ID or t is Constant:
                return
            if t is BinaryOp:
                rec(node.left)
                rec(node.right)
            elif t is StructRef:
                rec(node.name, False, lvalue and node.type == ".")
            elif t is Assignment:
                rec(node.lvalue, False, True)
                rec(node.rvalue)
            elif t is UnaryOp:
                op = node.op
                if op in _UNARY_LVALUE_OPS:
                    rec(node.expr, False, True)
                elif op != "sizeof":
                    rec(node.expr)
            elif t is FuncCall:
                if type(node.name) is not ID:
                    rec(node.name)
                if node.args:
                    rec(node.args, True)
            elif t is ExprList:
                for e in node.exprs:
                    if type(e) is not Typename:
                        rec(e)
            elif t is ArrayRef:
                rec(node.name, False, lvalue)
                rec(node.subscript)
            elif t is Cast:
                if node.expr:
                    rec(node.expr)
            elif t is Compound:
                items = node.block_items
                if items:
                    for sub in items:
                        rec(sub, True)
            elif t is If:
                rec(node.cond)
                rec(node.iftrue, True)
                if node.iffalse:
                    rec(node.iffalse, True)
            elif t is Decl:
                if node.init:
                    rec(node.init, type(node.init) is InitList)
            elif t is Return:
                if node.expr:
                    rec(node.expr)
            elif t is TernaryOp:
                rec(node.cond)
                rec(node.iftrue, True)
                rec(node.iffalse, True)
            elif t is For:
                if node.init:
                    rec(node.init, True)
                if node.cond:
                    rec(node.cond)
                if node.next:
                    rec(node.next, True)
                rec(node.stmt, True)
            elif t is While:
                rec(node.cond)
                rec(node.stmt, True)
            elif t is DoWhile:
                rec(node.stmt, True)
                rec(node.cond)
            elif t is Switch:
                rec(node.cond)
                rec(node.stmt, True)
            elif t is Case or t is Default:
                stmts = node.stmts
                if stmts:
                    for sub in stmts:
                        rec(sub, True)
            elif t is Label:
                rec(node.stmt, True)

        rec(top_node, toplevel)

    # 7. Ultra-fast perm_temp_for_expr:
    #    - O(N) bottom-up int bitmask for written-variable reads (zero repeated find_var_reads!)
    #    - O(1) Harmonic-number group weighting + bisect_right (20x fewer tuples/allocs!)
    #    - Lazy build_typemap & compute_read_locations (only after candidate selection!)
    #    100% mathematically identical probability distribution to upstream!
    orig_perm_temp = randomizer.perm_temp_for_expr
    MAX_INDEX = randomizer.MAX_INDEX
    PROB_TEMP_PTR = randomizer.PROB_TEMP_PTR
    PROB_TEMP_ASSIGN_AT_FIRST_USE = randomizer.PROB_TEMP_ASSIGN_AT_FIRST_USE
    PROB_RANDOMIZE_TYPE = randomizer.PROB_RANDOMIZE_TYPE
    ensure = randomizer.ensure
    random_bool = randomizer.random_bool
    maybe_reuse_var = randomizer.maybe_reuse_var
    pick_random_subset = randomizer.pick_random_subset
    randomize_type = randomizer.randomize_type
    compute_read_locations = randomizer.compute_read_locations

    # Precomputed Harmonic numbers H[n] = sum_{i=1..n} 1/i for O(1) group weight calculation
    _HARMONIC = [0.0] * 4096
    _h_acc = 0.0
    for _hi in range(1, 4096):
        _h_acc += 1.0 / _hi
        _HARMONIC[_hi] = _h_acc

    def fast_perm_temp_for_expr(fn, ast, indices, region, rng):
        should_make_ptr = random_bool(rng, PROB_TEMP_PTR)
        starts_map = indices.starts
        bisect_left = bisect.bisect_left
        bisect_right = bisect.bisect_right
        unbounded = region.start is None and region.end is None

        # Cache deterministic analysis on `indices` (valid while AST is unmutated, e.g. across _PreMutationError!)
        ptfe_cache = getattr(indices, "_ptfe_cache", None)
        if ptfe_cache is None:
            writes = fast_compute_write_locations(fn, indices)
            var_bit: Dict[str, int] = {}
            bit_writes: List[List[int]] = []
            for idx_v, (vname, wlocs) in enumerate(writes.items()):
                var_bit[vname] = 1 << idx_v
                bit_writes.append(wlocs)
            mask_map: Dict[int, int] = {}
            ptfe_cache = {
                "writes": writes,
                "var_bit": var_bit,
                "bit_writes": bit_writes,
                "mask_map": mask_map,
                "groups": {},
                "typemap": None,
            }
            indices._ptfe_cache = ptfe_cache
        else:
            writes = ptfe_cache["writes"]
            var_bit = ptfe_cache["var_bit"]
            bit_writes = ptfe_cache["bit_writes"]
            mask_map = ptfe_cache["mask_map"]

        def compute_mask(node) -> int:
            nid = id(node)
            m = mask_map.get(nid)
            if m is not None:
                return m
            t = type(node)
            if t is ID:
                m = var_bit.get(node.name, 0)
            elif t is Constant:
                m = 0
            elif t is BinaryOp:
                m = (compute_mask(node.left) if node.left is not None else 0) | (
                    compute_mask(node.right) if node.right is not None else 0
                )
            elif t is StructRef:
                m = compute_mask(node.name) if node.name is not None else 0
            elif t is UnaryOp:
                if node.op == "&" and type(node.expr) is ID:
                    m = 0
                else:
                    m = compute_mask(node.expr) if node.expr is not None else 0
            elif t is Assignment:
                if type(node.lvalue) is ID:
                    m = 0
                else:
                    m = (compute_mask(node.lvalue) if node.lvalue is not None else 0) | (
                        compute_mask(node.rvalue) if node.rvalue is not None else 0
                    )
            elif t is ArrayRef:
                m = (compute_mask(node.name) if node.name is not None else 0) | (
                    compute_mask(node.subscript) if node.subscript is not None else 0
                )
            elif t is Cast:
                m = compute_mask(node.expr) if node.expr is not None else 0
            elif t is FuncCall:
                m = (compute_mask(node.name) if node.name is not None else 0) | (
                    compute_mask(node.args) if node.args is not None else 0
                )
            elif t is ExprList:
                m = 0
                if node.exprs:
                    for e in node.exprs:
                        m |= compute_mask(e)
            elif t is Decl:
                m = compute_mask(node.init) if node.init is not None else 0
            else:
                m = 0
                for _, child in node.children():
                    m |= compute_mask(child)
            mask_map[nid] = m
            return m

        def prev_write_for(orig_expr, ptr_mode) -> int:
            if ptr_mode and type(orig_expr) is ID:
                return -1
            m = compute_mask(orig_expr)
            if not m:
                return -1
            base_index = starts_map[orig_expr]
            pw = -1
            while m:
                lsb = m & -m
                wr = bit_writes[lsb.bit_length() - 1]
                ind = bisect_left(wr, base_index)
                if ind > 0:
                    w_prev = wr[ind - 1]
                    if w_prev > pw:
                        pw = w_prev
                m ^= lsb
            return pw

        def surrounding_writes(orig_expr, base, ptr_mode):
            if ptr_mode and type(orig_expr) is ID:
                return -1, MAX_INDEX
            m = compute_mask(orig_expr)
            if not m:
                return -1, MAX_INDEX
            base_index = starts_map[base]
            pw = -1
            nw = MAX_INDEX
            while m:
                lsb = m & -m
                wr = bit_writes[lsb.bit_length() - 1]
                ind = bisect_left(wr, base_index)
                if ind > 0:
                    w_prev = wr[ind - 1]
                    if w_prev > pw:
                        pw = w_prev
                if ind < len(wr):
                    w_next = wr[ind]
                    if w_next < nw:
                        nw = w_next
                m ^= lsb
            return pw, nw

        H = _HARMONIC
        is_lvalue = ast_util.is_lvalue
        grp_key = (should_make_ptr, region.start, region.end)
        cached_grp = ptfe_cache["groups"].get(grp_key)
        if cached_grp is not None:
            groups, total_weight = cached_grp
        else:
            groups = []
            grp_append = groups.append
            total_weight = 0.0
            einds: Dict[int, int] = {}
            contains = region.contains_node
            triv_mult_val = 0.15 if should_make_ptr else 0.5
            # Cache prev_write_for per expression across nested block levels!
            pw_cache: Dict[int, int] = {}

            def rec(block, reuse_cands) -> List[Any]:
                """Collect groups for `block` AND return all subexprs inside `block`
                so enclosing statements NEVER re-traverse nested blocks!"""
                nonlocal total_weight
                stmts = ast_util.get_block_stmts(block, False)
                reuse_cands = reuse_cands[:]
                assignment_cands = []
                place_starts = []
                past_decls = False
                block_exprs: List[Any] = []

                for index, stmt in enumerate(stmts):
                    st_type = type(stmt)
                    if st_type is Decl:
                        if type(stmt.type) is not ArrayDecl:
                            reuse_cands.append(stmt.name)
                            if type(stmt.type) is not PtrDecl:
                                reuse_cands.append(stmt.name)
                    elif st_type is not Pragma:
                        past_decls = True
                    if past_decls:
                        assignment_cands.append((block, index, stmt))
                        place_starts.append(starts_map[stmt])

                    # Gather stmt's own subexprs WITHOUT re-walking nested blocks!
                    subexprs: List[Any] = []
                    if st_type is Compound:
                        subexprs = rec(stmt, reuse_cands)
                    elif st_type is If:
                        iter_subexprs_ro(stmt.cond, subexprs, False)
                        if stmt.iftrue:
                            subexprs.extend(rec(stmt.iftrue, reuse_cands))
                        if stmt.iffalse:
                            subexprs.extend(rec(stmt.iffalse, reuse_cands))
                    elif st_type is For:
                        if stmt.init:
                            iter_subexprs_ro(stmt.init, subexprs, True)
                        if stmt.cond:
                            iter_subexprs_ro(stmt.cond, subexprs, False)
                        if stmt.next:
                            iter_subexprs_ro(stmt.next, subexprs, True)
                        subexprs.extend(rec(stmt.stmt, reuse_cands))
                    elif st_type is While or st_type is Switch:
                        iter_subexprs_ro(stmt.cond, subexprs, False)
                        subexprs.extend(rec(stmt.stmt, reuse_cands))
                    elif st_type is DoWhile:
                        subexprs.extend(rec(stmt.stmt, reuse_cands))
                        iter_subexprs_ro(stmt.cond, subexprs, False)
                    elif st_type is Case or st_type is Default:
                        subexprs = rec(stmt, reuse_cands)
                    elif st_type is Label:
                        ast_util.for_nested_blocks(stmt.stmt, lambda b: rec(b, reuse_cands))
                        iter_subexprs_ro(stmt, subexprs, True)
                    else:
                        iter_subexprs_ro(stmt, subexprs, True)

                    block_exprs.extend(subexprs)
                    n_places = len(assignment_cands)
                    if not n_places or not subexprs:
                        continue
                    rc_snap = tuple(reuse_cands) if reuse_cands else None
                    for orig_expr in subexprs:
                        if not unbounded and not contains(orig_expr):
                            continue
                        if should_make_ptr and not is_lvalue(orig_expr):
                            continue
                        oid = id(orig_expr)
                        pw = pw_cache.get(oid)
                        if pw is None:
                            pw = prev_write_for(orig_expr, should_make_ptr)
                            pw_cache[oid] = pw
                        if pw < 0:
                            k_valid = n_places
                        else:
                            first_ok = bisect_right(place_starts, pw)
                            k_valid = n_places - first_ok
                        if k_valid <= 0:
                            continue
                        eind = einds.get(oid, 0)
                        new_eind = eind + k_valid
                        einds[oid] = new_eind
                        ot = type(orig_expr)
                        mult = triv_mult_val if (ot is ID or ot is Constant) else 1.0
                        w = mult * (H[new_eind] - H[eind])
                        total_weight += w
                        grp_append((w, orig_expr, assignment_cands, n_places, k_valid, eind, rc_snap))
                return block_exprs

            rec(fn.body, [])
            ptfe_cache["groups"][grp_key] = (groups, total_weight)

        ensure(groups)

        # Sample winning group in O(len(groups)), then exact place within group in O(k_valid)!
        target_w = rng.uniform(0.0, total_weight)
        chosen_grp = groups[-1]
        for g in groups:
            target_w -= g[0]
            if target_w <= 0.0:
                chosen_grp = g
                break
        _, orig_expr, cand_list, n_places, k_valid, eind_before, rc_snap = chosen_grp
        sub_target = rng.uniform(0.0, H[eind_before + k_valid] - H[eind_before])
        picked_j = k_valid - 1
        for j in range(k_valid):
            sub_target -= 1.0 / (eind_before + j + 1)
            if sub_target <= 0.0:
                picked_j = j
                break
        place = cand_list[n_places - 1 - picked_j]
        reuse_cand = rng.choice(rc_snap) if rc_snap else None
        expr = UnaryOp("&", orig_expr) if should_make_ptr else orig_expr

        if random_bool(rng, PROB_TEMP_ASSIGN_AT_FIRST_USE):
            place = None

        typemap = ptfe_cache["typemap"]
        if typemap is None:
            typemap = fast_build_typemap(ast, fn)
            ptfe_cache["typemap"] = typemap
        try:
            expr_type_val = decayed_expr_type(expr, typemap)
            if (
                not should_make_ptr
                and type(expr_type_val) is TypeDecl
                and type(expr_type_val.type) in (Struct, Union)
                and is_lvalue(expr)
            ):
                should_make_ptr = True
                expr = UnaryOp("&", expr)
                expr_type_val = decayed_expr_type(expr, typemap)
        except (KeyError, AssertionError) as exc:
            raise _PreMutationError(str(exc)) from exc

        orig_expr = expr.expr if should_make_ptr else expr
        reads = compute_read_locations(fn, indices)

        assign_before = place[2] if place is not None else orig_expr
        reused_var = maybe_reuse_var(
            reuse_cand, assign_before, orig_expr, expr_type_val,
            reads, writes, indices, typemap, rng,
        )
        if reused_var is not None:
            reused = True
            var = reused_var
        else:
            reused = False
            var = "new_var"
            counter = 1
            while var in writes:
                counter += 1
                var = f"new_var{counter}"

        prev_write, next_write = surrounding_writes(orig_expr, orig_expr, should_make_ptr)
        prev_write = max(prev_write, starts_map[assign_before] - 1)
        replace_cands = []

        if ast_util.is_effectful(expr):
            replace_cands = [orig_expr]
        else:
            all_body_exprs: List[Any] = []
            iter_subexprs_ro(fn.body, all_body_exprs)
            for e in all_body_exprs:
                if prev_write < starts_map[e] <= next_write and ast_util.equal_ast(e, orig_expr):
                    replace_cands.append(e)

        replace_cand_set = set(
            pick_random_subset(rng, replace_cands, replace_cands.index(orig_expr))
        )

        def replacer(e):
            if e in replace_cand_set:
                ret = ID(var)
                if place is None and e is orig_expr:
                    ret = Assignment("=", ret, expr)
                if should_make_ptr:
                    ret = UnaryOp("*", ret)
                return ret
            return None

        fast_replace_subexprs(fn.body, replacer)

        if place is not None:
            block, index, _ = place
            assignment = Assignment("=", ID(var), expr)
            ast_util.insert_statement(block, index, assignment)
        if not reused:
            if random_bool(rng, PROB_RANDOMIZE_TYPE):
                expr_type_val = randomize_type(expr_type_val, typemap, rng)
            ast_util.insert_decl(fn, var, expr_type_val, rng)

    # Attach fast pre-check + precomputed orig_fn helper for copy-on-write on immutable orig_fn!
    def _build_ptfe_groups(fn, indices, region, should_make_ptr, ptfe_cache):
        starts_map = indices.starts
        bisect_left = bisect.bisect_left
        bisect_right = bisect.bisect_right
        unbounded = region.start is None and region.end is None
        var_bit = ptfe_cache["var_bit"]
        bit_writes = ptfe_cache["bit_writes"]
        mask_map = ptfe_cache["mask_map"]

        def compute_mask(node) -> int:
            nid = id(node)
            m = mask_map.get(nid)
            if m is not None:
                return m
            t = type(node)
            if t is ID:
                m = var_bit.get(node.name, 0)
            elif t is Constant:
                m = 0
            elif t is BinaryOp:
                m = (compute_mask(node.left) if node.left is not None else 0) | (
                    compute_mask(node.right) if node.right is not None else 0
                )
            elif t is StructRef:
                m = compute_mask(node.name) if node.name is not None else 0
            elif t is UnaryOp:
                if node.op == "&" and type(node.expr) is ID:
                    m = 0
                else:
                    m = compute_mask(node.expr) if node.expr is not None else 0
            elif t is Assignment:
                if type(node.lvalue) is ID:
                    m = 0
                else:
                    m = (compute_mask(node.lvalue) if node.lvalue is not None else 0) | (
                        compute_mask(node.rvalue) if node.rvalue is not None else 0
                    )
            elif t is ArrayRef:
                m = (compute_mask(node.name) if node.name is not None else 0) | (
                    compute_mask(node.subscript) if node.subscript is not None else 0
                )
            elif t is Cast:
                m = compute_mask(node.expr) if node.expr is not None else 0
            elif t is FuncCall:
                m = (compute_mask(node.name) if node.name is not None else 0) | (
                    compute_mask(node.args) if node.args is not None else 0
                )
            elif t is ExprList:
                m = 0
                if node.exprs:
                    for e in node.exprs:
                        m |= compute_mask(e)
            elif t is Decl:
                m = compute_mask(node.init) if node.init is not None else 0
            else:
                m = 0
                for _, child in node.children():
                    m |= compute_mask(child)
            mask_map[nid] = m
            return m

        def prev_write_for(orig_expr) -> int:
            if should_make_ptr and type(orig_expr) is ID:
                return -1
            m = compute_mask(orig_expr)
            if not m:
                return -1
            base_index = starts_map[orig_expr]
            pw = -1
            while m:
                lsb = m & -m
                wr = bit_writes[lsb.bit_length() - 1]
                ind = bisect_left(wr, base_index)
                if ind > 0:
                    w_prev = wr[ind - 1]
                    if w_prev > pw:
                        pw = w_prev
                m ^= lsb
            return pw

        groups = []
        grp_append = groups.append
        total_weight = 0.0
        einds: Dict[int, int] = {}
        contains = region.contains_node
        is_lvalue = ast_util.is_lvalue
        triv_mult_val = 0.15 if should_make_ptr else 0.5
        H = _HARMONIC
        pw_cache: Dict[int, int] = {}

        def rec(block, reuse_cands) -> List[Any]:
            nonlocal total_weight
            stmts = ast_util.get_block_stmts(block, False)
            reuse_cands = reuse_cands[:]
            assignment_cands = []
            place_starts = []
            past_decls = False
            block_exprs: List[Any] = []
            for index, stmt in enumerate(stmts):
                st_type = type(stmt)
                if st_type is Decl:
                    if type(stmt.type) is not ArrayDecl:
                        reuse_cands.append(stmt.name)
                        if type(stmt.type) is not PtrDecl:
                            reuse_cands.append(stmt.name)
                elif st_type is not Pragma:
                    past_decls = True
                if past_decls:
                    assignment_cands.append((block, index, stmt))
                    place_starts.append(starts_map[stmt])
                subexprs: List[Any] = []
                if st_type is Compound:
                    subexprs = rec(stmt, reuse_cands)
                elif st_type is If:
                    iter_subexprs_ro(stmt.cond, subexprs, False)
                    if stmt.iftrue:
                        subexprs.extend(rec(stmt.iftrue, reuse_cands))
                    if stmt.iffalse:
                        subexprs.extend(rec(stmt.iffalse, reuse_cands))
                elif st_type is For:
                    if stmt.init:
                        iter_subexprs_ro(stmt.init, subexprs, True)
                    if stmt.cond:
                        iter_subexprs_ro(stmt.cond, subexprs, False)
                    if stmt.next:
                        iter_subexprs_ro(stmt.next, subexprs, True)
                    subexprs.extend(rec(stmt.stmt, reuse_cands))
                elif st_type is While or st_type is Switch:
                    iter_subexprs_ro(stmt.cond, subexprs, False)
                    subexprs.extend(rec(stmt.stmt, reuse_cands))
                elif st_type is DoWhile:
                    subexprs.extend(rec(stmt.stmt, reuse_cands))
                    iter_subexprs_ro(stmt.cond, subexprs, False)
                elif st_type is Case or st_type is Default:
                    subexprs = rec(stmt, reuse_cands)
                elif st_type is Label:
                    ast_util.for_nested_blocks(stmt.stmt, lambda b: rec(b, reuse_cands))
                    iter_subexprs_ro(stmt, subexprs, True)
                else:
                    iter_subexprs_ro(stmt, subexprs, True)

                block_exprs.extend(subexprs)
                n_places = len(assignment_cands)
                if not n_places or not subexprs:
                    continue
                rc_snap = tuple(reuse_cands) if reuse_cands else None
                for orig_expr in subexprs:
                    if not unbounded and not contains(orig_expr):
                        continue
                    if should_make_ptr and not is_lvalue(orig_expr):
                        continue
                    oid = id(orig_expr)
                    pw = pw_cache.get(oid)
                    if pw is None:
                        pw = prev_write_for(orig_expr)
                        pw_cache[oid] = pw
                    if pw < 0:
                        k_valid = n_places
                    else:
                        first_ok = bisect_right(place_starts, pw)
                        k_valid = n_places - first_ok
                    if k_valid <= 0:
                        continue
                    eind = einds.get(oid, 0)
                    new_eind = eind + k_valid
                    einds[oid] = new_eind
                    ot = type(orig_expr)
                    mult = triv_mult_val if (ot is ID or ot is Constant) else 1.0
                    w = mult * (H[new_eind] - H[eind])
                    total_weight += w
                    grp_append((w, orig_expr, assignment_cands, n_places, k_valid, eind, rc_snap))
            return block_exprs

        rec(fn.body, [])
        return groups, total_weight

    def ptfe_prepare_readonly(fn, ast, indices):
        """Precompute writes, reads, typemap, and both ptr_mode group tables ONCE on orig_fn."""
        writes = fast_compute_write_locations(fn, indices)
        var_bit: Dict[str, int] = {}
        bit_writes: List[List[int]] = []
        for idx_v, (vname, wlocs) in enumerate(writes.items()):
            var_bit[vname] = 1 << idx_v
            bit_writes.append(wlocs)
        ptfe_cache = {
            "writes": writes,
            "reads": compute_read_locations(fn, indices),
            "var_bit": var_bit,
            "bit_writes": bit_writes,
            "mask_map": {},
            "groups": {},
            "typemap": fast_build_typemap(ast, fn),
        }
        unb = randomizer.Region.unbounded()
        for pm in (False, True):
            ptfe_cache["groups"][(pm, None, None)] = _build_ptfe_groups(fn, indices, unb, pm, ptfe_cache)
        indices._ptfe_cache = ptfe_cache
        return ptfe_cache

    def ptfe_try_readonly_sample(fn, ast, indices, region, rng):
        """Run Steps 0..2 of perm_temp_for_expr on immutable orig_fn in ~8us without cloning!
        Raises _PreMutationError (or RandomizationFailure) if it fails before mutation;
        otherwise returns sampled integer coordinates so caller can clone & finish Steps 3..6."""
        should_make_ptr = random_bool(rng, PROB_TEMP_PTR)
        ptfe_cache = indices._ptfe_cache
        grp_key = (should_make_ptr, region.start, region.end)
        cached_grp = ptfe_cache["groups"].get(grp_key)
        if cached_grp is None:
            cached_grp = _build_ptfe_groups(fn, indices, region, should_make_ptr, ptfe_cache)
            ptfe_cache["groups"][grp_key] = cached_grp
        groups, total_weight = cached_grp
        ensure(groups)
        H = _HARMONIC
        target_w = rng.uniform(0.0, total_weight)
        chosen_grp = groups[-1]
        for g in groups:
            target_w -= g[0]
            if target_w <= 0.0:
                chosen_grp = g
                break
        _, orig_expr, cand_list, n_places, k_valid, eind_before, rc_snap = chosen_grp
        sub_target = rng.uniform(0.0, H[eind_before + k_valid] - H[eind_before])
        picked_j = k_valid - 1
        for j in range(k_valid):
            sub_target -= 1.0 / (eind_before + j + 1)
            if sub_target <= 0.0:
                picked_j = j
                break
        place = cand_list[n_places - 1 - picked_j]
        reuse_cand = rng.choice(rc_snap) if rc_snap else None
        expr = UnaryOp("&", orig_expr) if should_make_ptr else orig_expr
        if random_bool(rng, PROB_TEMP_ASSIGN_AT_FIRST_USE):
            place = None
        typemap = ptfe_cache["typemap"]
        try:
            expr_type_val = decayed_expr_type(expr, typemap)
            if (
                not should_make_ptr
                and type(expr_type_val) is TypeDecl
                and type(expr_type_val.type) in (Struct, Union)
                and ast_util.is_lvalue(expr)
            ):
                should_make_ptr = True
                expr = UnaryOp("&", expr)
                expr_type_val = decayed_expr_type(expr, typemap)
        except (KeyError, AssertionError) as exc:
            raise _PreMutationError(str(exc)) from exc
        orig_expr = expr.expr if should_make_ptr else expr
        starts_map = indices.starts
        place_info = (starts_map[place[0]], place[1], starts_map[place[2]]) if place is not None else None
        # Also compute prev_write/next_write right now while we have orig's mask_map!
        assign_before_idx = place_info[2] if place_info is not None else starts_map[orig_expr]
        pw, nw = -1, MAX_INDEX
        if not (should_make_ptr and type(orig_expr) is ID):
            m = ptfe_cache["mask_map"].get(id(orig_expr), 0)
            bit_writes = ptfe_cache["bit_writes"]
            bl = bisect.bisect_left
            bi = starts_map[orig_expr]
            while m:
                lsb = m & -m
                wr = bit_writes[lsb.bit_length() - 1]
                ind = bl(wr, bi)
                if ind > 0 and wr[ind - 1] > pw:
                    pw = wr[ind - 1]
                if ind < len(wr) and wr[ind] < nw:
                    nw = wr[ind]
                m ^= lsb
        return (place_info, starts_map[orig_expr], reuse_cand, should_make_ptr, expr_type_val, assign_before_idx, pw, nw)

    def ptfe_finish_on_cloned(fn_clone, ast_clone, clone_indices, orig_ptfe_cache, sampled, rng):
        """Finish Steps 3..6 on a freshly cloned orig_fn using precomputed writes/reads/typemap!"""
        place_info, expr_start_idx, reuse_cand, should_make_ptr, expr_type_val, assign_before_idx, prev_write, next_write = sampled
        starts_map = clone_indices.starts
        # Build reverse start->node map ONLY for the needed nodes (fast linear scan over starts_map items)
        need_block_idx = place_info[0] if place_info is not None else -1
        need_stmt_idx = place_info[2] if place_info is not None else -1
        orig_expr = None
        place_block = None
        place_stmt = None
        for nd, st in starts_map.items():
            if st == expr_start_idx:
                orig_expr = nd
            if st == need_block_idx:
                place_block = nd
            if st == need_stmt_idx:
                place_stmt = nd
        expr = UnaryOp("&", orig_expr) if should_make_ptr else orig_expr
        assign_before = place_stmt if place_stmt is not None else orig_expr
        writes = orig_ptfe_cache["writes"]
        reads = orig_ptfe_cache["reads"]
        typemap = orig_ptfe_cache["typemap"]

        reused_var = maybe_reuse_var(
            reuse_cand, assign_before, orig_expr, expr_type_val,
            reads, writes, clone_indices, typemap, rng,
        )
        if reused_var is not None:
            reused = True
            var = reused_var
        else:
            reused = False
            var = "new_var"
            counter = 1
            while var in writes:
                counter += 1
                var = f"new_var{counter}"

        pw = max(prev_write, assign_before_idx - 1)
        replace_cands = []
        if ast_util.is_effectful(expr):
            replace_cands = [orig_expr]
        else:
            all_body_exprs: List[Any] = []
            iter_subexprs_ro(fn_clone.body, all_body_exprs, True)
            for e in all_body_exprs:
                if pw < starts_map[e] <= next_write and ast_util.equal_ast(e, orig_expr):
                    replace_cands.append(e)

        replace_cand_set = set(
            pick_random_subset(rng, replace_cands, replace_cands.index(orig_expr))
        )

        def replacer(e):
            if e in replace_cand_set:
                ret = ID(var)
                if place_info is None and e is orig_expr:
                    ret = Assignment("=", ret, expr)
                if should_make_ptr:
                    ret = UnaryOp("*", ret)
                return ret
            return None

        fast_replace_subexprs(fn_clone.body, replacer)
        if place_info is not None:
            assignment = Assignment("=", ID(var), expr)
            ast_util.insert_statement(place_block, place_info[1], assignment)
        if not reused:
            if random_bool(rng, PROB_RANDOMIZE_TYPE):
                expr_type_val = randomize_type(expr_type_val, typemap, rng)
            ast_util.insert_decl(fn_clone, var, expr_type_val, rng)

    fast_perm_temp_for_expr.__name__ = orig_perm_temp.__name__
    fast_perm_temp_for_expr.__doc__ = orig_perm_temp.__doc__
    fast_perm_temp_for_expr._ptfe_try_ro = ptfe_try_readonly_sample  # type: ignore[attr-defined]
    fast_perm_temp_for_expr._ptfe_prep_ro = ptfe_prepare_readonly  # type: ignore[attr-defined]
    fast_perm_temp_for_expr._ptfe_finish_cloned = ptfe_finish_on_cloned  # type: ignore[attr-defined]

    # Install patches in-memory
    randomizer.find_var_reads = fast_find_var_reads
    randomizer.compute_write_locations = fast_compute_write_locations
    randomizer.get_mentioned_names = fast_get_mentioned_names
    randomizer.visit_replace = fast_visit_replace
    randomizer.replace_subexprs = fast_replace_subexprs
    ast_util.compute_node_indices = fast_compute_node_indices
    for idx, m in enumerate(randomizer.RANDOMIZATION_PASSES):
        if m is orig_perm_temp:
            randomizer.RANDOMIZATION_PASSES[idx] = fast_perm_temp_for_expr
            break
    randomizer.perm_temp_for_expr = fast_perm_temp_for_expr

    # 8. Fast type-dispatched CGenerator with inlined leaf/expr visitors
    _SIMPLE_EXPR_TYPES = frozenset((ID, Constant, StructRef, ArrayRef, FuncCall))

    class FastCGenerator(ast_util.PatchedCGenerator):
        def __init__(self):
            super().__init__()
            self._vmap: Dict[type, Any] = {}

        def visit(self, node):
            t = type(node)
            fn = self._vmap.get(t)
            if fn is None:
                fn = getattr(self, "visit_" + t.__name__, self.generic_visit)
                self._vmap[t] = fn
            return fn(node)

        def visit_ID(self, n):
            return n.name

        def visit_Constant(self, n):
            return n.value

        def visit_StructRef(self, n):
            name = n.name
            nt = type(name)
            sref = name.name if nt is ID else (self.visit(name) if nt in _SIMPLE_EXPR_TYPES else f"({self.visit(name)})")
            return f"{sref}{n.type}{n.field.name}"

        def visit_BinaryOp(self, n):
            l, r = n.left, n.right
            lt, rt = type(l), type(r)
            ls = l.name if lt is ID else (l.value if lt is Constant else (self.visit(l) if lt in _SIMPLE_EXPR_TYPES else f"({self.visit(l)})"))
            rs = r.name if rt is ID else (r.value if rt is Constant else (self.visit(r) if rt in _SIMPLE_EXPR_TYPES else f"({self.visit(r)})"))
            return f"{ls} {n.op} {rs}"

    ast_util._FastCGenerator = FastCGenerator  # type: ignore[attr-defined]
    _PATCHED = True


_CTORI_RE = re.compile(rf"\s*=\s*{CTORI}\s*\(")
_CTOR_RE = re.compile(rf"\b{CTOR_PFX}(\w+)\s*\(")
_NEW0_RE = re.compile(rf"\b{NEW0_PFX}(\w+)\s*\(\s*\)")
_NEW_RE = re.compile(rf"\b{NEW_PFX}(\w+)\s*\(")
_REFPTR_RE = re.compile(rf"\b{REFPTR_PFX}(\w+)\b")
_REF_RE = re.compile(rf"\b{REF_PFX}(\w+)\b")
_TPL_RE = re.compile(rf"{TPL_PFX}([0-9a-f]+)__")


def _extract_body_from_c_fn(fn_c: str) -> str:
    brace = fn_c.index("{")
    body = fn_c[brace:]
    if CTORI in body:
        body = _CTORI_RE.sub("(", body)
    if CTOR_PFX in body:
        body = _CTOR_RE.sub(r"\1(", body)
    if NEW0_PFX in body:
        body = _NEW0_RE.sub(r"(new \1)", body)
    if NEW_PFX in body:
        body = _NEW_RE.sub(r"new \1(", body)
    if REFPTR_PFX in body:
        body = _REFPTR_RE.sub(r"\1 *&", body)
    if REF_PFX in body:
        body = _REF_RE.sub(r"\1 &", body)
    if TPL_PFX in body:
        body = _TPL_RE.sub(lambda m: bytes.fromhex(m.group(1)).decode(), body)
    if QUAL in body:
        body = body.replace(QUAL, "::")
    while (i := body.find(DELETE + "(")) >= 0:
        open_i = i + len(DELETE)
        close_i = _matching(body, open_i, "(", ")") - 1
        body = body[:i] + "delete " + body[open_i + 1 : close_i] + body[close_i + 1 :]
    return body


_SCOPE_TOK_RE = re.compile(
    r'"(?:\\.|[^"\\])*"'          # string literal (ignored)
    r"|'(?:\\.|[^'\\])*'"         # char literal (ignored)
    r"|->"                        # arrow member access
    r"|::"                        # scope op
    r"|[A-Za-z_][A-Za-z0-9_]*"    # identifier / keyword
    r"|[0-9]+(?:\.[0-9]*)?[A-Za-z0-9_]*"  # numeric literal
    r"|[{}();,=*.\[\]:]"          # structural punctuation
    r"|[^\sA-Za-z0-9_{}();,=*.\[\]:\"']+"  # other operators
)
_C_DECL_START_KW = frozenset((
    "const", "volatile", "register", "static", "extern", "auto",
    "signed", "unsigned", "void", "char", "short", "int", "long",
    "float", "double", "bool", "_Bool", "struct", "union", "enum",
))


def _parse_undecl_first_slots(err_txt: str, method_tag: str) -> Optional[Dict[str, int]]:
    """Map each undeclared identifier to the earliest batch slot index where GCC 2.95
    reported it undeclared (-1 if unattributed). Returns None if unrecognized format."""
    first_slot: Dict[str, int] = {}
    cur_slot = -1
    tag_re = re.compile(re.escape(method_tag) + r"(\d+)") if method_tag else None
    undecl_re = re.compile(r"`([A-Za-z_][A-Za-z0-9_]*)' undeclared")
    for line in err_txt.splitlines():
        if "In method `" in line or "In function `" in line or "At top level:" in line:
            cur_slot = -1
            if tag_re is not None:
                m = tag_re.search(line)
                if m:
                    cur_slot = int(m.group(1))
            continue
        if "undeclared" in line and "warning:" not in line:
            if "Each undeclared identifier" in line:
                continue
            matches = undecl_re.findall(line)
            if not matches:
                return None
            for u in matches:
                prev = first_slot.get(u)
                if prev is None or cur_slot < prev:
                    first_slot[u] = cur_slot
    return first_slot if first_slot else None


def _check_ident_scope_state(body: str, ident: str, known_types: frozenset) -> int:
    """Three-valued conservative lexical scope verifier for an identifier `ident` that
    GCC 2.95 already proved is NOT in global/class/enum/parameter scope (via an earlier
    slot's "`ident' undeclared" error in the same batch):
      +1 : every unqualified use of `ident` is provably covered by an enclosing local
           declaration -> batch codegen/score is 100% valid.
      -1 : `ident` has an unqualified use and is provably NOT locally declared anywhere
           in `body` -> guaranteed compile error (PENALTY_INF), no K=1 recompile needed.
       0 : uncertain (complex syntax / inner-block shadowing / reorder) -> recheck in K=1."""
    if ident not in body:
        return 1
    if "#" in body:
        body = re.sub(r"(?m)#pragma[^\n]*|^[ \t]*#[^\n]*$", "", body)
        if ident not in body:
            return 1
    toks = _SCOPE_TOK_RE.findall(body)
    n = len(toks)
    scope_stack = [False]
    for_extra_pop: set[int] = set()
    paren = 0
    bracket = 0
    at_stmt_start = True
    in_decl = False
    in_decl_init = False
    decl_brace = 0
    decl_paren = 0
    decl_has_spec = False
    after_tag_kw = False
    for_hdr_active = False
    in_for_init = False
    for_body_pending = False
    for_single_stmt_depth = 0
    prev_tok = ""

    has_out_of_scope_use = False
    ever_declared = False
    uncertain = False

    for i in range(n):
        tok = toks[i]
        c0 = tok[0]
        if c0 == '"' or c0 == "'":
            if for_body_pending:
                for_body_pending = False
                for_single_stmt_depth = len(scope_stack)
            at_stmt_start = False
            after_tag_kw = False
            prev_tok = tok
            continue
        if tok == "{":
            if in_decl_init:
                scope_stack.append(scope_stack[-1])
            elif prev_tok in ("struct", "union", "enum") or after_tag_kw:
                return 0
            else:
                scope_stack.append(scope_stack[-1])
                if for_body_pending:
                    for_extra_pop.add(len(scope_stack))
                    for_body_pending = False
                at_stmt_start = True
                in_decl = False
                in_decl_init = False
                after_tag_kw = False
            prev_tok = "{"
            continue
        if tok == "}":
            cur_d = len(scope_stack)
            if cur_d > 1:
                scope_stack.pop()
            if cur_d in for_extra_pop:
                for_extra_pop.discard(cur_d)
                if len(scope_stack) > 1:
                    scope_stack.pop()
            if not (in_decl_init and len(scope_stack) == decl_brace):
                at_stmt_start = (paren == 0 and bracket == 0)
                in_decl = False
                in_decl_init = False
                after_tag_kw = False
            prev_tok = "}"
            continue
        if tok == "(":
            paren += 1
            if for_hdr_active and paren == 1 and prev_tok == "for":
                at_stmt_start = True
                in_for_init = True
                prev_tok = "("
                continue
            if for_body_pending:
                for_body_pending = False
                for_single_stmt_depth = len(scope_stack)
            if in_decl and not in_decl_init and not decl_has_spec:
                in_decl = False
                uncertain = True
            at_stmt_start = False
            after_tag_kw = False
            prev_tok = "("
            continue
        if tok == ")":
            if paren > 0:
                paren -= 1
            if for_hdr_active and paren == 0:
                for_hdr_active = False
                in_for_init = False
                in_decl = False
                in_decl_init = False
                for_body_pending = True
            at_stmt_start = False
            prev_tok = ")"
            continue
        if tok == "[":
            bracket += 1
            at_stmt_start = False
            prev_tok = "["
            continue
        if tok == "]":
            if bracket > 0:
                bracket -= 1
            at_stmt_start = False
            prev_tok = "]"
            continue
        if tok == ";":
            if in_for_init and paren == 1 and bracket == 0:
                in_for_init = False
                in_decl = False
                in_decl_init = False
                after_tag_kw = False
                at_stmt_start = False
            elif paren == 0 and bracket == 0:
                if for_body_pending:
                    for_body_pending = False
                    if len(scope_stack) > 1:
                        scope_stack.pop()
                elif for_single_stmt_depth and len(scope_stack) == for_single_stmt_depth:
                    for_single_stmt_depth = 0
                    if len(scope_stack) > 1:
                        scope_stack.pop()
                at_stmt_start = True
                in_decl = False
                in_decl_init = False
                after_tag_kw = False
            prev_tok = ";"
            continue
        if tok == ",":
            if in_decl and paren == decl_paren and bracket == 0 and len(scope_stack) == decl_brace:
                in_decl_init = False
                decl_has_spec = True
            at_stmt_start = False
            prev_tok = ","
            continue
        if tok == "=":
            if in_decl and not in_decl_init and paren == decl_paren and bracket == 0 and len(scope_stack) == decl_brace:
                in_decl_init = True
            at_stmt_start = False
            prev_tok = "="
            continue
        if tok == "*":
            if for_body_pending:
                for_body_pending = False
                for_single_stmt_depth = len(scope_stack)
            at_stmt_start = False
            after_tag_kw = False
            prev_tok = "*"
            continue
        if c0.isalpha() or c0 == "_":
            if tok in ("typedef", "asm", "__asm__", "__asm"):
                uncertain = True
            if for_body_pending:
                if tok in ("if", "for", "while", "do", "switch"):
                    return 0
                for_body_pending = False
                for_single_stmt_depth = len(scope_stack)
            if tok == "for" and at_stmt_start and paren == 0 and bracket == 0 and not for_hdr_active:
                nxt = toks[i + 1] if i + 1 < n else ""
                if nxt == "(":
                    scope_stack.append(scope_stack[-1])
                    for_hdr_active = True
                    at_stmt_start = False
                    prev_tok = "for"
                    continue
            allow_decl_here = (paren == 0 and bracket == 0) or (in_for_init and paren == 1 and bracket == 0)
            if at_stmt_start and allow_decl_here:
                at_stmt_start = False
                if tok in _C_DECL_START_KW or tok in known_types:
                    nxt = toks[i + 1] if i + 1 < n else ""
                    if not (tok in known_types and nxt in ("(", "=", ".", "->", "[", "::")):
                        in_decl = True
                        in_decl_init = False
                        decl_brace = len(scope_stack)
                        decl_paren = paren
                        decl_has_spec = tok in known_types
                        after_tag_kw = tok in ("struct", "union", "enum")
                        prev_tok = tok
                        continue
            if in_decl and not in_decl_init and paren == decl_paren and bracket == 0 and len(scope_stack) == decl_brace:
                if after_tag_kw:
                    after_tag_kw = False
                    decl_has_spec = True
                    prev_tok = tok
                    continue
                if tok in _C_DECL_START_KW:
                    after_tag_kw = tok in ("struct", "union", "enum")
                    prev_tok = tok
                    continue
                if tok in known_types and not decl_has_spec:
                    decl_has_spec = True
                    prev_tok = tok
                    continue
                nxt = toks[i + 1] if i + 1 < n else ""
                if nxt == "(":
                    in_decl = False
                    if tok == ident:
                        uncertain = True
                else:
                    if tok == ident:
                        scope_stack[-1] = True
                        ever_declared = True
                    decl_has_spec = True
                    prev_tok = tok
                    continue
            if tok == ident and prev_tok not in (".", "->"):
                nxt = toks[i + 1] if i + 1 < n else ""
                if prev_tok == "goto" or nxt == ":":
                    uncertain = True
                if not scope_stack[-1]:
                    if in_decl and not in_decl_init:
                        uncertain = True
                    elif prev_tok and (prev_tok[0].isalpha() or prev_tok[0] == "_") and prev_tok not in ("return", "else", "case", "do"):
                        uncertain = True
                    elif prev_tok == "*" and paren == 0:
                        uncertain = True
                    has_out_of_scope_use = True
            at_stmt_start = False
            after_tag_kw = False
            prev_tok = tok
            continue
        if for_body_pending:
            for_body_pending = False
            for_single_stmt_depth = len(scope_stack)
        if tok == "::" and in_decl and not in_decl_init:
            in_decl = False
        at_stmt_start = False
        after_tag_kw = False
        prev_tok = tok

    if not has_out_of_scope_use:
        return 1
    if not uncertain:
        return -1
    return 0


def _is_ident_definitely_declared(body: str, ident: str, known_types: frozenset) -> bool:
    return _check_ident_scope_state(body, ident, known_types) == 1


# ---------------------------------------------------------------------------
# Worker process: double-buffered full-K batches + dedicated fork-server + C scorer
# ---------------------------------------------------------------------------

# Shared read-only AST initialized in coordinator BEFORE fork() so workers inherit via COW!
_FORK_BASE_AST: Any = None
_FORK_ORIG_FN: Any = None
_FORK_FN_INDEX: int = 0
_FORK_RAND_METHODS: Any = None
_FORK_ORIG_INDICES: Any = None
_FORK_ORIG_PTFE_CACHE: Any = None
_FORK_KNOWN_TYPES: frozenset = frozenset()


def _worker_main(
    worker_id: int,
    d_str: str,
    meta: dict,
    run_tmp_str: str,
    sub_pid: int,
    req_fifo: str,
    rsp_fifo: str,
    shm_path: str,
    result_queue: Any,
    base_seed: int,
    keep_prob: float,
    use_cache: bool,
    best_only: bool,
    better_only: bool,
    stop_on_zero: bool,
    nice_level: int,
) -> None:
    try:
        if nice_level > 0:
            try:
                os.nice(nice_level)
            except OSError:
                pass
        sys.setrecursionlimit(10000)

        from src import ast_util, randomizer

        lib = ensure_lib()
        d = Path(d_str)
        run_tmp = Path(run_tmp_str)

        fs = lib.pf_fs_attach_worker(sub_pid, req_fifo.encode(), rsp_fifo.encode())
        if not fs:
            return
        shm = lib.pf_shm_open(shm_path.encode(), CACHE_SLOTS)
        if not shm:
            lib.pf_fs_close(fs)
            return

        target_words = meta["target_words"]
        tw_arr = (ctypes.c_uint32 * len(target_words))(*target_words)
        scorer = lib.pf_scorer_create(tw_arr, len(target_words), 0, 1)
        if not scorer:
            lib.pf_shm_close(shm, CACHE_SLOTS)
            lib.pf_fs_close(fs)
            return

        base_ast = _FORK_BASE_AST
        orig_fn = _FORK_ORIG_FN
        fn_index = _FORK_FN_INDEX
        rand_methods = _FORK_RAND_METHODS
        orig_indices = _FORK_ORIG_INDICES
        orig_ptfe_cache = _FORK_ORIG_PTFE_CACHE
        known_types = _FORK_KNOWN_TYPES
        base_ext = list(base_ast.ext)
        fn_cloner = _CLONER_MAP[type(orig_fn)]
        cgen = ast_util._FastCGenerator()  # type: ignore[attr-defined]
        process_pragmas = ast_util.process_pragmas
        ptfe_method = randomizer.perm_temp_for_expr
        ptfe_try_ro = ptfe_method._ptfe_try_ro
        ptfe_finish_cloned = ptfe_method._ptfe_finish_cloned

        batch_k = int(meta["batch_k"])
        header_tmpl = meta["header_tmpl"]
        sym_prefix_b = meta["sym_prefix"].encode()
        method_tag = meta["method_tag"]
        method_tag_b = method_tag.encode()
        base_score = int(meta["base_score"])
        cc_dir = Path(meta["cc_dir"])
        as_flags = meta["as_flags"]
        wibo = str(ROOT / "build/tools/wibo")

        # Double-buffered /dev/shm paths (slot 0 and slot 1) so Python builds batch N+1
        # while cc1plus.exe compiles batch N in parallel!
        in_paths = [str(run_tmp / f"w{worker_id}_0.i"), str(run_tmp / f"w{worker_id}_1.i")]
        out_paths = [str(run_tmp / f"w{worker_id}_0.s"), str(run_tmp / f"w{worker_id}_1.s")]
        err_paths = [str(run_tmp / f"w{worker_id}_0.err"), str(run_tmp / f"w{worker_id}_1.err")]
        in_paths_b = [p.encode() for p in in_paths]
        out_paths_b = [p.encode() for p in out_paths]
        err_paths_b = [p.encode() for p in err_paths]

        out_scores = (ctypes.c_int32 * batch_k)()
        out_hashes = (ctypes.c_uint64 * batch_k)()
        out_status = (ctypes.c_int32 * batch_k)()
        c_score_tmp = ctypes.c_int32()
        c_hash32_tmp = ctypes.c_uint32()

        worker_rng = random.Random(base_seed + worker_id * 1000003)

        class Chain:
            __slots__ = ("ast", "rng", "last_score", "rand_obj", "cached_indices")

            def __init__(self, seed: int):
                self.ast = None
                self.rng = random.Random(seed)
                self.last_score: Optional[int] = None
                self.cached_indices = None
                ro = object.__new__(randomizer.Randomizer)
                ro.random = self.rng
                ro.methods = rand_methods
                self.rand_obj = ro

        # Fast randomize helper that skips redundant extract_fn and caches indices across _PreMutationError!
        compute_node_indices = ast_util.compute_node_indices
        get_rand_region = randomizer.get_randomization_region
        random_weighted_fn = randomizer.random_weighted
        RandFailure = randomizer.RandomizationFailure

        def randomize_chain(ch: Chain, fresh_from_orig: bool) -> None:
            rng_obj = ch.rng
            if fresh_from_orig:
                # Copy-on-write on immutable orig_fn: if perm_temp_for_expr is chosen,
                # test Steps 0..2 in ~8us using precomputed orig_ptfe_cache BEFORE cloning!
                region = get_rand_region(orig_fn, orig_indices, rng_obj)
                while True:
                    method = random_weighted_fn(rng_obj, rand_methods)
                    if method is ptfe_method:
                        try:
                            sampled = ptfe_try_ro(orig_fn, base_ast, orig_indices, region, rng_obj)
                            # Succeeded! Now clone orig_fn and finish Steps 3..6 directly!
                            a2 = copy.copy(base_ast)
                            a2.ext = list(base_ext)
                            fn_clone = fn_cloner(orig_fn)
                            a2.ext[fn_index] = fn_clone
                            ch.ast = a2
                            ch.cached_indices = None
                            c_idx = compute_node_indices(fn_clone)
                            ptfe_finish_cloned(fn_clone, a2, c_idx, orig_ptfe_cache, sampled, rng_obj)
                            return
                        except RandFailure:
                            continue
                    # Other pass: materialize clone of orig_fn once and run pass!
                    a2 = copy.copy(base_ast)
                    a2.ext = list(base_ext)
                    fn_clone = fn_cloner(orig_fn)
                    a2.ext[fn_index] = fn_clone
                    ch.ast = a2
                    c_idx = compute_node_indices(fn_clone)
                    ch.cached_indices = c_idx
                    region_c = get_rand_region(fn_clone, c_idx, rng_obj)
                    try:
                        method(fn_clone, a2, c_idx, region_c, rng_obj)
                        ch.cached_indices = None
                        return
                    except RandFailure:
                        # Continue loop on materialized clone
                        ast_obj = a2
                        fn_node = fn_clone
                        indices = c_idx
                        region = region_c
                        break
                while True:
                    method = random_weighted_fn(rng_obj, rand_methods)
                    try:
                        method(fn_node, ast_obj, indices, region, rng_obj)
                        ch.cached_indices = None
                        return
                    except RandFailure:
                        pass
            else:
                ast_obj = ch.ast
                fn_node = ast_obj.ext[fn_index]
                indices = ch.cached_indices
                if indices is None:
                    indices = compute_node_indices(fn_node)
                    ch.cached_indices = indices
                region = get_rand_region(fn_node, indices, rng_obj)
                while True:
                    method = random_weighted_fn(rng_obj, rand_methods)
                    try:
                        method(fn_node, ast_obj, indices, region, rng_obj)
                        ch.cached_indices = None
                        return
                    except RandFailure:
                        pass

        # Two independent banks of K chains (for double-buffered pipelining!)
        banks = [
            [Chain(base_seed + worker_id * 1000003 + (bank * batch_k + k) * 9973) for k in range(batch_k)]
            for bank in range(2)
        ]
        local_seen_hashes = set()
        local_best = base_score

        def fallback_single_ngcas(body_cpp: str) -> Tuple[int, int]:
            import fncmp
            import permute
            fb_in = str(run_tmp / f"w{worker_id}_fb.i")
            fb_s = str(run_tmp / f"w{worker_id}_fb.s")
            fb_e = str(run_tmp / f"w{worker_id}_fb.err")
            fb_o = str(run_tmp / f"w{worker_id}_fb.o")
            hdr_0 = header_tmpl.format(i=0) if batch_k > 1 else header_tmpl
            sym_0 = f"{meta['sym_prefix']}0" if batch_k > 1 else meta["symbol"]
            Path(fb_in).write_text(hdr_0 + body_cpp + "\n")
            rc = lib.pf_fs_compile(fs, fb_in.encode(), fb_s.encode(), fb_e.encode(), 30000)
            if rc != 0:
                return PENALTY_INF, 0
            env = dict(os.environ, SN_NGC_PATH=str(cc_dir), TMP=run_tmp_str, TEMP=run_tmp_str, TMPDIR=run_tmp_str)
            r = subprocess.run(
                [wibo, str(cc_dir / "NgcAs.exe"), *as_flags, fb_s, "-o", fb_o],
                env=env, capture_output=True, cwd=ROOT, timeout=30,
            )
            if r.returncode != 0:
                return PENALTY_INF, 0
            elf = fncmp.Elf(fb_o)
            if elf.function(sym_0) is None:
                return PENALTY_INF, 0
            words = [permute.masked(w, k) for w, k, _, _, _ in fncmp.object_words(elf, fb_o, sym_0, need_text=False)]
            warr = (ctypes.c_uint32 * len(words))(*words)
            so = ctypes.c_int32()
            ho = ctypes.c_uint64()
            if lib.pf_scorer_score_words(scorer, warr, len(words), ctypes.byref(so), ctypes.byref(ho)) == 0:
                return so.value, ho.value
            tmp_o = run_tmp / f"w{worker_id}_fbw.o"
            permute.write_words_object(words, sym_0, tmp_o)
            from src.scorer import Scorer
            py_sc = Scorer(
                str(d / "target.o"), stack_differences=False, algorithm="difflib",
                debug_mode=False, ign_branch_targets=True,
                objdump_command=f"{BIN / 'powerpc-eabi-objdump'} -drz -M gekko",
            )
            sv, sh = py_sc.score(str(tmp_o))
            return sv, int(sh[:16], 16)

        def maybe_report(score: int, asm_hash: int, fn_c_str: str) -> bool:
            nonlocal local_best
            gbest = lib.pf_shm_get_best(shm)
            if gbest < local_best:
                local_best = gbest
            if score > base_score:
                return False
            if best_only and score > local_best:
                return False
            if better_only and score >= base_score:
                return False
            if score != 0 and asm_hash in local_seen_hashes:
                return False
            if score < local_best:
                local_best = score
                lib.pf_shm_set_best(shm, score)
            if score != 0:
                local_seen_hashes.add(asm_hash)
            result_queue.put((score, asm_hash, fn_c_str))
            if score == 0 and stop_on_zero:
                lib.pf_shm_set_stop(shm)
                return True
            return False

        def build_full_batch(bank_idx: int):
            """Fill a FULL `batch_k` batch of cache-miss candidates for `bank_idx`!"""
            chains = banks[bank_idx]
            pend_ch: List[Chain] = []
            pend_bodies: List[str] = []
            pend_fn_c: List[str] = []
            pend_src_h: List[int] = []
            b_iters = b_errs = b_pfails = b_hits = 0

            # Keep cycling through this bank's chains until we have a FULL batch of `batch_k`
            # fresh candidates (with a safety cap so a 100%-cache-hit function still flushes stats!).
            max_attempts = batch_k * 8
            attempts = 0
            ch_idx = 0
            while len(pend_bodies) < batch_k and attempts < max_attempts:
                if attempts & 31 == 0 and lib.pf_shm_get_stop(shm):
                    break
                ch = chains[ch_idx]
                ch_idx += 1
                if ch_idx == batch_k:
                    ch_idx = 0
                attempts += 1

                keep = (
                    ch.ast is not None
                    and worker_rng.random() < keep_prob
                    and ch.last_score != 0
                    and ch.last_score != PENALTY_INF
                )
                ch.last_score = None
                if not keep:
                    ch.ast = None
                    ch.cached_indices = None
                    ch.rng.seed(worker_rng.randrange(1, 10**20))
                try:
                    randomize_chain(ch, not keep)
                except _PreMutationError:
                    # AST was NOT mutated before failing -> keep ch.ast and ch.cached_indices!
                    b_pfails += 1
                    continue
                except Exception:
                    b_pfails += 1
                    ch.ast = None
                    ch.cached_indices = None
                    continue

                fn_node = ch.ast.ext[fn_index]
                fn_c = cgen.visit(fn_node)
                if "#pragma" in fn_c or "FIXEDADDR(" in fn_c:
                    fn_c = process_pragmas(fn_c)
                fn_c_bytes = fn_c.encode()
                src_h = lib.pf_hash64(fn_c_bytes, len(fn_c_bytes))

                if use_cache and lib.pf_cache_lookup(shm, src_h, ctypes.byref(c_score_tmp), ctypes.byref(c_hash32_tmp)):
                    sc_val = c_score_tmp.value
                    ch.last_score = sc_val
                    b_iters += 1
                    b_hits += 1
                    if sc_val == PENALTY_INF:
                        b_errs += 1
                    elif sc_val <= local_best:
                        if maybe_report(sc_val, c_hash32_tmp.value, fn_c):
                            break
                    continue

                pend_ch.append(ch)
                pend_bodies.append(_extract_body_from_c_fn(fn_c))
                pend_fn_c.append(fn_c)
                pend_src_h.append(src_h)

            if b_iters or b_pfails:
                lib.pf_stats_add(shm, b_iters, b_errs, b_pfails, b_hits, 0, 0)

            m = len(pend_bodies)
            if m > 0:
                if batch_k > 1:
                    batch_src = "".join(
                        header_tmpl.format(i=idx) + pend_bodies[idx] + "\n"
                        for idx in range(m)
                    )
                else:
                    batch_src = header_tmpl + pend_bodies[0] + "\n"
                with open(in_paths[bank_idx], "w") as f:
                    f.write(batch_src)
            return pend_ch, pend_bodies, pend_fn_c, pend_src_h

        def finish_batch(bank_idx: int, rc: int, pend_ch, pend_bodies, pend_fn_c, pend_src_h):
            """Score a completed batch. MUST be called when `fs` has NO other in-flight request
            so any rare fallback / undeclared-error re-verification can safely use `fs`."""
            nonlocal local_best
            m = len(pend_bodies)
            if m == 0 or rc < 0:
                return
            has_undecl = lib.pf_scorer_score_batch_files(
                scorer, out_paths_b[bank_idx], err_paths_b[bank_idx], rc, m,
                sym_prefix_b, method_tag_b, out_scores, out_hashes, out_status,
            )
            # If GCC 2.95 reported "`NAME' undeclared" in slot j, its file-scope error_mark_node
            # can suppress errors for NAME in later slots idx > j that lack a local declaration of NAME.
            first_undecl = None
            undecl_fallback_all = False
            if has_undecl == 1 and m > 1:
                try:
                    err_txt = Path(err_paths[bank_idx]).read_text(errors="replace")
                    first_undecl = _parse_undecl_first_slots(err_txt, method_tag)
                    if first_undecl is None:
                        undecl_fallback_all = True
                except OSError:
                    undecl_fallback_all = True

            b_iters = b_errs = b_fresh = b_fallbacks = 0
            for idx in range(m):
                ch = pend_ch[idx]
                st = out_status[idx]
                if st == 0 and (undecl_fallback_all or first_undecl is not None):
                    if undecl_fallback_all:
                        st = 2
                    else:
                        body_i = pend_bodies[idx]
                        for uname, fslot in first_undecl.items():
                            if idx > fslot and uname in body_i:
                                sstate = _check_ident_scope_state(body_i, uname, known_types)
                                if sstate == -1:
                                    st = 1  # provably undeclared -> PENALTY_INF, no K=1 needed!
                                    break
                                if sstate == 0:
                                    st = 2  # uncertain -> verify in isolated K=1
                if st == 0:
                    sc_val = out_scores[idx]
                    ah = out_hashes[idx]
                elif st == 1:
                    sc_val = PENALTY_INF
                    ah = 0
                else:
                    b_fallbacks += 1
                    s_hdr = header_tmpl.format(i=0) if batch_k > 1 else header_tmpl
                    fb_in = str(run_tmp / f"w{worker_id}_r.i")
                    fb_out = str(run_tmp / f"w{worker_id}_r.s")
                    fb_err = str(run_tmp / f"w{worker_id}_r.err")
                    with open(fb_in, "w") as f:
                        f.write(s_hdr + pend_bodies[idx] + "\n")
                    rc1 = lib.pf_fs_compile(fs, fb_in.encode(), fb_out.encode(), fb_err.encode(), 30000)
                    if rc1 != 0:
                        sc_val, ah = PENALTY_INF, 0
                    else:
                        s1_sc = (ctypes.c_int32 * 1)()
                        s1_h = (ctypes.c_uint64 * 1)()
                        s1_st = (ctypes.c_int32 * 1)()
                        lib.pf_scorer_score_batch_files(
                            scorer, fb_out.encode(), fb_err.encode(), 0, 1,
                            sym_prefix_b, method_tag_b, s1_sc, s1_h, s1_st,
                        )
                        if s1_st[0] == 0:
                            sc_val, ah = s1_sc[0], s1_h[0]
                        else:
                            sc_val, ah = fallback_single_ngcas(pend_bodies[idx])

                ch.last_score = sc_val
                b_iters += 1
                b_fresh += 1
                if sc_val == PENALTY_INF:
                    b_errs += 1
                if use_cache:
                    lib.pf_cache_insert(shm, pend_src_h[idx], sc_val, ah & 0xFFFFFFFF)
                if sc_val != PENALTY_INF and sc_val <= local_best:
                    gbest = lib.pf_shm_get_best(shm)
                    if gbest < local_best:
                        local_best = gbest
                    would_report = (
                        sc_val <= base_score
                        and (not best_only or sc_val <= local_best)
                        and (not better_only or sc_val < base_score)
                        and (sc_val == 0 or ah not in local_seen_hashes)
                    )
                    if would_report:
                        if rc != 0 and batch_k > 1 and st == 0:
                            s_hdr = header_tmpl.format(i=0)
                            fb_in = str(run_tmp / f"w{worker_id}_v.i")
                            fb_out = str(run_tmp / f"w{worker_id}_v.s")
                            fb_err = str(run_tmp / f"w{worker_id}_v.err")
                            with open(fb_in, "w") as f:
                                f.write(s_hdr + pend_bodies[idx] + "\n")
                            rc_v = lib.pf_fs_compile(fs, fb_in.encode(), fb_out.encode(), fb_err.encode(), 30000)
                            if rc_v != 0:
                                ch.last_score = PENALTY_INF
                                if use_cache:
                                    lib.pf_cache_insert(shm, pend_src_h[idx], PENALTY_INF, 0)
                                continue
                        if maybe_report(sc_val, ah, pend_fn_c[idx]):
                            break
            lib.pf_stats_add(shm, b_iters, b_errs, 0, 0, b_fresh, b_fallbacks)

        # Double-buffered main loop: overlap Python AST building of batch N+1 with cc1plus compile of batch N!
        inflight = None  # (bank_idx, pend_ch, pend_bodies, pend_fn_c, pend_src_h)
        cur_bank = 0
        while not lib.pf_shm_get_stop(shm):
            nxt = build_full_batch(cur_bank)
            if inflight is not None:
                rc_prev = lib.pf_fs_compile_wait(fs, 60000)
                if rc_prev < 0:
                    inflight = None
                    break
                # Finish & score previous batch cleanly while `fs` is idle (takes ~1-2ms, race-free!),
                # then immediately launch next batch (which was ALREADY built in parallel with batch N!).
                finish_batch(inflight[0], rc_prev, inflight[1], inflight[2], inflight[3], inflight[4])
                inflight = None
            if len(nxt[1]) > 0 and not lib.pf_shm_get_stop(shm):
                if lib.pf_fs_compile_start(fs, in_paths_b[cur_bank], out_paths_b[cur_bank], err_paths_b[cur_bank]) == 0:
                    inflight = (cur_bank, *nxt)
                else:
                    break
            cur_bank ^= 1

        if inflight is not None:
            rc_last = lib.pf_fs_compile_wait(fs, 5000)
            if rc_last >= 0:
                finish_batch(inflight[0], rc_last, inflight[1], inflight[2], inflight[3], inflight[4])

        lib.pf_scorer_free(scorer)
        lib.pf_shm_close(shm, CACHE_SLOTS)
        lib.pf_fs_close(fs)
    except KeyboardInterrupt:
        pass


# ---------------------------------------------------------------------------
# Coordinator: pre-parses AST ONCE, starts 1 master fork-server, clones J workers
# ---------------------------------------------------------------------------

def _write_candidate(d: Path, base_fn_c: str, fn_c: str, score: int) -> Path:
    ctr = 0
    while True:
        ctr += 1
        out_dir = d / f"output-{score}-{ctr}"
        try:
            out_dir.mkdir()
            break
        except FileExistsError:
            pass
    (out_dir / "source.c").write_text(fn_c)
    (out_dir / "score.txt").write_text(f"{score}\n")
    diff = "\n".join(
        difflib.unified_diff(
            base_fn_c.splitlines(), fn_c.splitlines(),
            fromfile="before", tofile="after", lineterm="",
        )
    )
    (out_dir / "diff.txt").write_text(diff + "\n")
    return out_dir


def run_fast(
    d: Path,
    seconds: float,
    threads: int,
    *,
    patience: float = 0,
    keep_prob: float = 0.6,
    use_cache: bool = True,
    best_only: bool = True,
    better_only: bool = True,
    stop_on_zero: bool = True,
    nice_level: int = 19,
    batch_k_override: Optional[int] = None,
    seed: Optional[int] = None,
) -> dict:
    """Run the fast permuter engine on setup directory `d` for up to `seconds`."""
    global _FORK_BASE_AST, _FORK_ORIG_FN, _FORK_FN_INDEX, _FORK_RAND_METHODS
    global _FORK_ORIG_INDICES, _FORK_ORIG_PTFE_CACHE, _FORK_KNOWN_TYPES

    meta_path = d / "fast_meta.json"
    if not meta_path.is_file():
        raise RuntimeError(f"Missing {meta_path}; run setup first")
    meta = json.loads(meta_path.read_text())
    if not meta.get("fast_ok"):
        raise RuntimeError("fast_meta.json indicates fast path unavailable for this function")
    if batch_k_override is not None and meta["batch_k"] > 1:
        meta = dict(meta, batch_k=max(1, min(batch_k_override, meta["batch_k"])))

    lib = ensure_lib()
    run_tmp = Path(tempfile.mkdtemp(prefix="nu_pfast_", dir="/dev/shm"))
    shm_path = str(run_tmp / "shared.shm")
    base_score = int(meta["base_score"])
    shm = lib.pf_shm_create(shm_path.encode(), CACHE_SLOTS, base_score)
    if not shm:
        shutil.rmtree(run_tmp, ignore_errors=True)
        raise RuntimeError("Failed to create shared memory state")

    t_start = time.perf_counter()

    # Pre-parse base_fast.c ONCE in parent BEFORE fork() so all workers inherit AST via COW!
    base_fn_c = (d / "base_fast.c").read_text()
    has_rand_pragmas = "PERM_RANDOMIZE" in base_fn_c
    _install_ast_optimizations(has_rand_pragmas=has_rand_pragmas)
    from src import ast_util, randomizer
    from src.candidate import Candidate
    from src.helpers import get_default_randomization_weights
    from src.perm.eval import perm_evaluate_one
    from src.perm.parse import perm_parse
    from src.preprocess import preprocess

    with contextlib.redirect_stdout(io.StringIO()):
        c_source = preprocess(str(d / "base_fast.c"))
        perms = perm_parse(c_source)
        base_src, _ = perm_evaluate_one(perms)
        orig_fn, fn_index, base_ast = Candidate._cached_shared_ast(base_src, FN)
    weights = get_default_randomization_weights("gcc")
    orig_indices = ast_util.compute_node_indices(orig_fn)
    orig_ptfe_cache = randomizer.perm_temp_for_expr._ptfe_prep_ro(orig_fn, base_ast, orig_indices)
    from perm_pycparser import c_ast as _ca
    _FORK_BASE_AST = base_ast
    _FORK_ORIG_FN = orig_fn
    _FORK_FN_INDEX = fn_index
    _FORK_RAND_METHODS = [(m, weights[m.__name__]) for m in randomizer.RANDOMIZATION_PASSES]
    _FORK_ORIG_INDICES = orig_indices
    _FORK_ORIG_PTFE_CACHE = orig_ptfe_cache
    _FORK_KNOWN_TYPES = frozenset(
        node.name for node in base_ast.ext
        if isinstance(node, _ca.Typedef) and node.name
    )

    wibo = str(ROOT / "build/tools/wibo")
    cc_dir = Path(meta["cc_dir"])
    wibo_cmd = [wibo, "-C", str(run_tmp), str(cc_dir / "cc1plus.exe"), "-quiet", *meta["cc1_flags"]]
    c_argv = _make_c_argv(wibo_cmd)

    master = lib.pf_fs_start_master(
        str(d / "preamble.i").encode(), c_argv, str(cc_dir).encode(), str(run_tmp).encode()
    )
    if not master:
        lib.pf_shm_close(shm, CACHE_SLOTS)
        shutil.rmtree(run_tmp, ignore_errors=True)
        raise RuntimeError("Failed to start master fork-server")

    sub_specs = []
    for wid in range(threads):
        rf = str(run_tmp / f"req_{wid}.fifo")
        sf = str(run_tmp / f"rsp_{wid}.fifo")
        spid = lib.pf_fs_clone_worker(master, rf.encode(), sf.encode())
        if spid <= 0:
            lib.pf_fs_close(master)
            lib.pf_shm_close(shm, CACHE_SLOTS)
            shutil.rmtree(run_tmp, ignore_errors=True)
            raise RuntimeError(f"Failed to clone worker sub-server {wid}")
        sub_specs.append((wid, spid, rf, sf))

    t_ready = time.perf_counter()

    ctx = multiprocessing.get_context("fork")
    result_queue = ctx.Queue()
    base_seed = seed if seed is not None else random.randrange(1, 10**12)

    procs: List[multiprocessing.Process] = []
    for wid, spid, rf, sf in sub_specs:
        p = ctx.Process(
            target=_worker_main,
            args=(
                wid, str(d), meta, str(run_tmp), spid, rf, sf, shm_path,
                result_queue, base_seed, keep_prob, use_cache, best_only,
                better_only, stop_on_zero, nice_level,
            ),
        )
        p.start()
        procs.append(p)

    log_path = d / "permuter.log"
    seen_hashes = set()
    best_score = base_score
    found_zero = False
    stats_arr = (ctypes.c_uint64 * 6)()
    c_best = ctypes.c_int32()
    c_stop = ctypes.c_int32()

    deadline = t_start + seconds
    last_gain = t_ready
    stalled = False
    try:
        with open(log_path, "w") as logf:
            logf.write(
                f"Loading (fast engine: mode={meta['mode']}, batch_k={meta['batch_k']}, "
                f"threads={threads}, warmup={(t_ready - t_start)*1000:.1f}ms)...\n"
                f"[{FN}] base score = {base_score}\n"
            )
            logf.flush()
            while time.perf_counter() < deadline:
                while True:
                    try:
                        sc_val, ah, fn_c_str = result_queue.get_nowait()
                    except Exception:
                        break
                    if sc_val > base_score:
                        continue
                    if best_only and sc_val > best_score:
                        continue
                    if better_only and sc_val >= base_score:
                        continue
                    if sc_val != 0 and ah in seen_hashes:
                        continue
                    if sc_val < best_score:
                        best_score = sc_val
                        last_gain = time.perf_counter()
                        lib.pf_shm_set_best(shm, best_score)
                    if sc_val != 0:
                        seen_hashes.add(ah)
                    out_dir = _write_candidate(d, base_fn_c, fn_c_str, sc_val)
                    logf.write(f"[{FN}] found score {sc_val} (vs {base_score}) -> {out_dir}\n")
                    logf.flush()
                    if sc_val == 0:
                        found_zero = True
                        if stop_on_zero:
                            lib.pf_shm_set_stop(shm)
                            break
                lib.pf_stats_read(shm, stats_arr, ctypes.byref(c_best), ctypes.byref(c_stop))
                if c_stop.value or all(not p.is_alive() for p in procs):
                    break
                if patience and time.perf_counter() - last_gain >= patience:
                    stalled = True
                    logf.write(f"No score improvement for {patience}s. Stopping.\n")
                    break
                time.sleep(0.05)

            lib.pf_shm_set_stop(shm)
            end_wait = time.perf_counter() + 0.6
            for p in procs:
                rem = max(0.0, end_wait - time.perf_counter())
                p.join(timeout=rem)
            for p in procs:
                if p.is_alive():
                    os.kill(p.pid, signal.SIGKILL)
                    p.join()

            while True:
                try:
                    sc_val, ah, fn_c_str = result_queue.get_nowait()
                except Exception:
                    break
                if sc_val <= base_score and (not best_only or sc_val <= best_score) and (not better_only or sc_val < base_score):
                    if sc_val == 0 or ah not in seen_hashes:
                        if sc_val < best_score:
                            best_score = sc_val
                        if sc_val != 0:
                            seen_hashes.add(ah)
                        out_dir = _write_candidate(d, base_fn_c, fn_c_str, sc_val)
                        logf.write(f"[{FN}] found score {sc_val} (vs {base_score}) -> {out_dir}\n")
                        if sc_val == 0:
                            found_zero = True

            lib.pf_stats_read(shm, stats_arr, ctypes.byref(c_best), ctypes.byref(c_stop))
            elapsed = time.perf_counter() - t_start
            logf.write(
                f"iteration {stats_arr[0]}, {stats_arr[1]} errors, {stats_arr[2]} permuter failures, "
                f"fresh={stats_arr[4]}, cache_hits={stats_arr[3]}, fallbacks={stats_arr[5]}, "
                f"best={best_score}, elapsed={elapsed:.2f}s\n"
            )
            if found_zero:
                logf.write("\nFound zero score! Exiting.\n")
    finally:
        for p in procs:
            if p.is_alive():
                try:
                    os.kill(p.pid, signal.SIGKILL)
                except ProcessLookupError:
                    pass
                p.join()
        for _, spid, _, _ in sub_specs:
            try:
                os.kill(spid, signal.SIGKILL)
            except ProcessLookupError:
                pass
        lib.pf_fs_close(master)
        lib.pf_shm_close(shm, CACHE_SLOTS)
        shutil.rmtree(run_tmp, ignore_errors=True)

    return {
        "iterations": int(stats_arr[0]),
        "errors": int(stats_arr[1]),
        "perm_failures": int(stats_arr[2]),
        "cache_hits": int(stats_arr[3]),
        "fresh_compiles": int(stats_arr[4]),
        "fallbacks": int(stats_arr[5]),
        "base_score": base_score,
        "best_score": best_score,
        "found_zero": found_zero,
        "stalled": stalled,
        "elapsed": elapsed,
        "warmup_ms": (t_ready - t_start) * 1000.0,
        "mode": meta["mode"],
        "batch_k": meta["batch_k"],
    }
