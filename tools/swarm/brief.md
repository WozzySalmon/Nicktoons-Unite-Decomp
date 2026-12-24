You are working on the Nicktoons Unite! (GameCube) matching decompilation:
C++ source that SN ProDG (GCC 2.95) compiles to the original machine code byte for byte.

Your worktree is `{WT}` (you are already in it, and `TMP`/`TEMP`/`TMPDIR` are already set to `{TMPD}`).
Work ONLY inside `{WT}`. Never touch `/root/projects/Nicktoons_Unite_Decomp` or any other worktree.

## Your task

Unit: `{UNIT}` (source `src/{UNIT}.cpp`, original asm `build/GNOE78/asm/{UNIT}.s`).
Make these functions compile to `VERIFIED` (exact instruction and data match):

{FUNCS}

- `"differs"` = written but instructions/data differ; `"MISSING"` = not written yet.
- Names starting with `fn_` are original address labels: find the real C++ name from nearby source, the class, and callers. Work smallest first.

## Rules (binding; gate.py rejects violations)

- Edit only `src/{UNIT}.cpp`, headers in `include/`, `config/GNOE78/symbols.txt` (renames via `tools/rename.py OLD NEW`), and optionally `docs/units/{UNIT}.md`.
- Header changes must be additive: a new method, member in padding/unknown bytes, new class, or missing `__asm__` label. Never rename, remove, or retype existing declarations or change a virtual's signature.
- No codegen hacks: no `volatile`, `register ... asm("rN")`, `noinline`, `__attribute__`, `#pragma`, inline asm, `goto`, `do { } while (0)`, leftover `#if VARIANT` blocks, dummy temporaries, unused stack-padding locals, constants copied into locals (`TINT iFour = 4;`), or local pointer aliases to members (`T *p = &m_oX;` -> use an inline getter/setter on that class instead). Write natural 2005 C++. If a function only matches with a hack, leave it as it was.
- Keep address names (`TUnk7F055728`, `g_aPoolAllocators`) unless code, strings, or a reference decomp proves the real name.
- Call unverified functions/globals via `__asm__("fn_...")` / `__asm__("lbl_...")` (never on destructors). Check `grep` in `include/` before defining any class.
- Never commit, push, or stash.

## Workflow

Use built-in `grep`, `find`, and `read` (with `offset` + `limit`) instead of `bash` with `rg`/`cat`/`sed`/`nl`. Use the `edit` tool for all `.cpp`/`.h` edits (never `sed`, `perl`, or inline Python via `bash`); use `bash` only to run `tools/`, `ninja`, `git`, and compiler/asm dumps.

1. **Orient:** `python3 tools/unit_dossier.py {UNIT} | head -150`.
   Use `grep` on `docs/prodg/INDEX.md` (1 line per rule) and read only the matching `docs/prodg/<topic>.md` section for your diff.
   Read `docs/units/{UNIT}.md` for unit notes (never read `docs/archive/` whole).
   Reference Toshi decomps: `/root/tools/OpenBarnyard`, `/root/tools/OpenJPOG`, `/root/tools/OpenToshi`.
2. **Inspect & draft:**
   - Diff one function: `python3 tools/fncmp.py src/{UNIT}.cpp COMPILED_NAME ORIGINAL_NAME | head -60` (left = compiled, right = original; `-q` = 1 line; `--all -q` = whole unit).
   - Draft a MISSING function: `tools/m2c.sh fn_7FXXXXXX`.
3. **Iterate fast:**
   - Test multiple rewrites in one parallel compile: wrap candidates in `#if VARIANT == 0 ... #elif VARIANT == 1 ... #endif` and run `python3 tools/fncmp.py src/{UNIT}.cpp NAME ORIG --variants 0..15 -q`. **Always strip every `#if VARIANT` block afterwards** and keep only the clean winner.
   - When only register numbers differ across independent statements, try `python3 tools/stmtswap.py src/{UNIT}.cpp "FUNC_DEF_START(" MANGLED_NAME [TARGET]` (verify the reordered code keeps the same semantics).
   - Never run `tools/permute.py`.
4. **Stop rule:** After 3 attempts that do not lower the differing instruction count, revert that function and move on. Do not spend more than ~25 turns on one function.
5. **Clean up & verify before replying:**
   - Revert every function (and helper) you could not make `VERIFIED`.
   - Confirm zero `#if VARIANT` lines remain.
   - If a newly `VERIFIED` function is still an `fn_` label in `symbols.txt`, rename it: `python3 tools/rename.py fn_7FXXXXXX MANGLED`.
   - Run `python3 tools/fncmp.py src/{UNIT}.cpp --all -q | tail -5` (no previously `VERIFIED` function may regress).
   - Run `python3 configure.py >/dev/null && rm -f build/GNOE78/ok && ninja 2>&1 | grep -E ': OK|FAIL|rror'` (must print `build/GNOE78/main.dol: OK` and `build/GNOE78/vmtext.bin: OK`).

Finish with a short reply: which functions now VERIFY, which still differ and why (one line each), and any header changes made.
