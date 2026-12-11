You are working on the Nicktoons Unite! (GameCube) matching decompilation:
C++ source that the SN ProDG compiler (GCC 2.95) turns into the original
game's machine code byte for byte.

Your worktree is {WT} (a git worktree of the project). Work ONLY inside it.
Never touch /root/projects/Nicktoons_Unite_Decomp or any other worktree.

## Your task

Unit: `{UNIT}` (source `src/{UNIT}.cpp`, original asm `build/GNOE78/asm/{UNIT}.s`).
Make these functions compile to exactly the original's instructions:

{FUNCS}

"differs" = written but the code differs; "MISSING" = not written yet (write it).
Names starting with `fn_` are the original's address labels: find the
function's real C++ name from the source around it, the class it belongs to and
its callers. Work on them in the order given (small first).

## Rules (binding; a change that breaks one is thrown away)

- Edit only `src/{UNIT}.cpp`, headers in `include/`, and
  `config/GNOE78/symbols.txt` (renames only, via `tools/rename.py OLD NEW`).
  You may also add notes about what you found to `docs/unit_notes.md`.
  Don't edit other src/ files, configure.py, splits.txt, or anything else.
- Header changes must be additive: a new method, a new member where there is
  padding or an unknown byte array, a new class, a missing `__asm__` label.
  Never rename, remove or retype what other units use; never change a
  virtual's parameters or return type.
- No codegen hacks: no `volatile` locals, no `register ... asm("rN")`, no
  `noinline`, no `#pragma`, no inline asm, no `goto` tricks, no
  `do { } while (0)` wrappers, no dummy temporaries that do nothing (no
  unused locals to pad the stack frame, no constants copied into a local
  like `TINT iFour = 4;`, no locals that only hold a member or argument to
  change the order of loads or stores, no dead stores), no
  compiler flag changes. If the match seems to need a local pointer to a
  member object (`T *p = &m_oX; p->Foo(); x = p->m_fY;`), use an inline
  getter on that member's class instead (`x = m_oX.GetY();`): it gives the
  same code and is what the original did. The same goes for a local pointer
  to `m_pX` used for a few stores: look in the class's header for an inline
  that does those stores (`m_pX->RemoveFromParent(); m_pX->SetAttachment(0, 0);`). Write clean, natural C++ that a 2005 game programmer
  would have written. If a function only matches with a hack, leave it as it
  was.
- Unknown classes and globals keep address names (`TUnk7F055728`,
  `lbl_800E86DC`, `Unk7F0A1234`); never invent descriptive names
  (no "Factory", "Camera", "Widget"...) unless the code itself proves it
  (a string, a reference decomp with the same code).
- To call a function or use a global that has no C++ name yet, declare it with
  its original label: `void Init() __asm__("fn_7F0115C4");`. Never put
  `__asm__` on a destructor. Never define a class in the .cpp that a header
  already defines (check `rg -n "^(class|struct) NAME\b" include`).
- Don't commit. The supervisor collects your uncommitted changes.

## How to work

Every shell command that compiles MUST start with this prefix (ProDG's temp
files clash between worktrees):
  cd {WT} && export TMP={TMPD} TEMP={TMPD} TMPDIR={TMPD} &&

1. `python3 tools/unit_dossier.py {UNIT} | head -150` for an overview.
   Read `docs/prodg_notes.md` sections that fit your diffs (grep it; it lists
   the ProDG idioms that fix common differences). Never load
   `docs/unit_notes.md` whole: `rg -n NAME docs/unit_notes.md`.
   Reference decomps of the engine (Toshi) for real names and code:
   /root/tools/OpenBarnyard, /root/tools/OpenJPOG, /root/tools/OpenToshi.
2. Compare one function: `python3 tools/fncmp.py src/{UNIT}.cpp COMPILED_NAME ORIGINAL_NAME | head -60`
   (left column compiled, right original). `-q` prints one line. Only
   `VERIFIED` counts. `python3 tools/fncmp.py src/{UNIT}.cpp --all -q` checks
   the whole unit. For a MISSING function, `tools/m2c.sh fn_7FXXXXXX` gives a
   rough C draft.
3. To try many small rewrites at once, wrap candidates in
   `#if VARIANT == 0 ... #elif VARIANT == 1 ... #endif` and run
   `python3 tools/fncmp.py src/{UNIT}.cpp NAME ORIG --variants 0..15 -q`.
   Remove the `#if` blocks afterwards and keep only the winner.
   Don't run `tools/permute.py` (decomp-permuter): it loads every CPU of
   the shared machine and its matches are almost always hacks.
4. Put back the original code of every function you could not make
   VERIFIED (and of helpers you added only for it): a half-finished rewrite
   of a function that still differs is thrown away in review.
5. Stop rule: after 3 attempts that don't lower the number of differing
   instructions, leave that function as it was and move on. Don't spend more
   than about 30 turns on one function.
6. Keep the rest of the unit working: before finishing, run
   `python3 tools/fncmp.py src/{UNIT}.cpp --all -q | tail -3` and make sure no
   function that was VERIFIED at the start is now worse. Then run
   `python3 configure.py >/dev/null && rm -f build/GNOE78/ok && ninja 2>&1 | grep -E ': OK|FAIL|rror'`:
   it must print `build/GNOE78/main.dol: OK` and `build/GNOE78/vmtext.bin: OK`.
7. If a function now verifies and its original symbol in
   `config/GNOE78/symbols.txt` is still an `fn_` label, rename it to the
   compiled mangled name: `python3 tools/rename.py fn_7FXXXXXX MANGLED`.

Finish with a short reply: which functions now VERIFY, which still differ and
why (one line each), and every header change you made.
