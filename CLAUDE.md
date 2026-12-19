# Nicktoons Unite! (GameCube, GNOE78) decompilation

Matching decomp: source that compiles with SN Systems ProDG (GCC 2.95) to the
retail `main.dol` and `files/vmtext.bin` byte for byte.

## Documentation map

- [`README.md`](README.md) — setup, build requirements, and current progress.
- [`docs/compiler.md`](docs/compiler.md) — ProDG toolchain versions, flags, and external ProDG references.
- [`docs/prodg_notes.md`](docs/prodg_notes.md) — index/router to split ProDG (GCC 2.95) topic files under [`docs/prodg/`](docs/prodg/INDEX.md) (`grep -i <keyword> docs/prodg/INDEX.md` first, then read only the matching slice).
- [`docs/toshi_engine.md`](docs/toshi_engine.md) — Toshi engine conventions (`TClass` macros, generated stubs, `TSingleton`, `TRef`, `.rodata` `"bad_alloc"`, core types).
- [`docs/unit_notes.md`](docs/unit_notes.md) — router to per-unit notes under [`docs/units/`](docs/units/README.md) (`docs/units/<UNIT>.md`, mirroring `src/` for active `NonMatching` units).
- [`docs/archive/`](docs/archive/README.md) — complete, unedited originals of `unit_notes.md` (2.07 MB) and `prodg_notes.md` (235 KB) kept as a historical reference (**never edit or load whole into context**).
- [`docs/swarm.md`](docs/swarm.md) — the model swarm (`tools/swarm/`): running it, its gate, the review checklist.
- [`docs/dtk/`](docs/dtk/) — upstream `dtk-template` format references (`splits.md`, `symbols.md`, and Metrowerks SDK-only notes).

## Commands

- **Build and verify:** `python3 configure.py && ninja` — must end with
  `build/GNOE78/main.dol: OK` and `build/GNOE78/vmtext.bin: OK`.
- **Rebuild patched dtk** (after changing `tools/dtk-prodg.patch`): `tools/build_dtk.sh`.
- **Boot rebuilt game:** `tools/run_dolphin.sh [SECONDS]` (headless Dolphin; dumps
  frames to `~/.local/share/dolphin-emu/Dump/Frames`).
- **Dashboard:** port 8000 on pi's Tailscale address (`tailscale ip -4`) on the tailnet (stats, trend, who
  matched what, what's left, tokens, milestones, work list). `tools/dashboard.py`
  builds it; systemd rebuilds it after every `ninja` (`tools/dashboard_install.sh`).
  Trend data: `tools/progress_history.py` (`backfill` rebuilds past days).
  Hand-written milestones: `docs/milestones.md`.
- **First C draft of a function:** `tools/m2c.sh FUNC` (m2c in `.venv`, GCC C++ mode).
- **Manual ProDG compile:**
  `SN_NGC_PATH=build/compilers/ProDG/3.7 build/tools/wibo build/compilers/ProDG/3.7/ngccc.exe -O2 -c x.cpp -o x.o`,
  then `build/binutils/powerpc-eabi-objdump -d x.o`.

## Choosing what to work on

- `tools/backlog.py --refresh` (after `ninja`) lists what's left in groups,
  ranked by bytes gained per effort: A ready to link, B matches in fncmp but
  not counted by objdiff (name labels, give data ranges), C near misses, D
  rewrites, E not written, P parked. Take work from the top of it.
- `tools/labelsweep.py [--apply]` (after `ninja`) does group B's easy part:
  it finds address labels (`lbl_...`) that matching functions use where the
  compiled object has a vtable or static name, and renames the one-to-one,
  same-size ones.
- Log every real try at a function in the attempts log, including failures:
  `tools/attempts.py add FUNCTION claude matched|closer|nochange|rejected|parked "NOTE" [--unit UNIT]`
  (`parked` = given up for now; the note says why and what was tried).
  Commit `config/GNOE78/attempts.tsv` with the work. The backlog and the
  swarm's job picker use it so no model gets a function a stronger model
  (or Claude) already failed on.

## Decompiling a function

1. **Research:** Start with `python3 tools/unit_dossier.py UNIT` for a one-shot
   summary (`splits.txt`, per-function `report.json` match %, strings, `TClass`,
   external callees/globals annotated with existing `include/` headers, Toshi
   reference repo matches, and `docs/units/<UNIT>.md` notes) instead of dozens
   of serial greps. (`tools/strrefs.py` and `rg` still work for targeted lookups.)
   Cross-check Toshi classes against both OpenJPOG (Toshi 1.0) and OpenBarnyard
   (Toshi 2.0), plus OpenToshi for AI/pathfinding (see
   [`docs/toshi_engine.md`](docs/toshi_engine.md)).
2. **Draft:** `tools/m2c.sh fn_7FXXXXXX`.
3. **Implement:** Write source in `src/game/UNIT.cpp` (or `src/toshi/UNIT.cpp`)
   and headers in `include/`. Keep `#include <new>` first in ProDG units so
   `.rodata` starts with `"bad_alloc"`. Unknown classes and globals keep
   address names (`TUnk7F055728`, `lbl_800E86DC`) so they still link. If the
   unit has a generated class stub in `config/GNOE78/class_stubs.txt`, replace
   it and remove its line (see [`docs/toshi_engine.md`](docs/toshi_engine.md)).
4. **Verify:** `tools/fncmp.py src/game/UNIT.cpp MANGLED_NAME fn_7FXXXXXX`
   (add `-v all` to try every ProDG version, `-q` for one line, `--all -q` to
   check every function of the unit in one compile, or `--variants 0..15` /
   `--sweep CAND1.cpp CAND2.cpp ...` to test many variants in parallel in
   `/dev/shm`). It checks instructions, call/data targets (`@@`), and `.rodata`
   bytes (`$$`).
   - **Focused diff views (use these before dumping full listings or RTL):**
     - `--calls`: diffs the `bl`/`blrl`/`bctrl` call sequence and indirect/loop
       op counts (`bl`, `blrl`, `bctrl`, `bctr`, `mtctr`, `bdnz`;
       `FNCMP_CALLS_CTX=200` shows the whole sequence around each change). For a
       repo-wide scan of non-matching functions with wrong calls or op counts,
       run `tools/callscan.py [--ops] [--top N]` or `tools/callscan.py UNIT [FUNC]`.
     - `--seg` / `--seg K..K2`: splits the function at `bl`/`blrl`/`bctrl`
       calls into a compact per-segment table (showing `ours`, `orig`, and
       register-blind diff count per segment), or diffs only segment(s) `K..K2`.
     - `--noreg` / `--shape`: register-blind diff (ignores `r3`–`r31`/`f0`–`f31`
       cascades while keeping `r0`/`r1`/`r13`, offsets, and callees) or
       structure-only diff. Both combine with `--seg K..K2` and with
       `--variants` / `--sweep` (ranking candidates by register-blind diff so
       structural fixes surface even when a saved register is still shifted).
   - **Single-shot RTL inspection:** Instead of manual `-da` compiles + `sed`/`grep`
     slices, use `tools/rtlinspect.py SRC FUNC` (FUNC: the mangled name, a
     `fn_HEX` alias, or part of the readable `Class::method(` line; compiles
     in `/dev/shm` with the unit's own flags, such as `-ffast-math`):
     `--pass gcse|lreg|greg|... --regs` (allocation/conflict summary),
     `--slots` (stack-frame offsets & gaps), `--reg N` / `--grep RE -C 2`
     (flattened 1-line-per-insn filter), `--diff cse gcse` (what one pass
     changed), or `--compare CAND.cpp --pass lreg` (diff two candidates' RTL).
   - For a function a few instructions off, try rewrites in parallel instead of
     one edit per run: wrap each candidate in `#if VARIANT == N` blocks and run
     `--variants 0..N` (compiles with `-DVARIANT=0` … `N`), or write whole
     candidate files and pass them to `--sweep` (SRC still names the unit).
     Results come back ranked best first, with the best one's diff.
   - When only register numbers differ in a block of independent statements,
     try `tools/stmtswap.py SRC "FUNC_DEF_START(" MANGLED_NAME [TARGET]`: it
     moves each one-line statement to every other place in its run, compiles
     all of them in parallel and keeps the best, round after round (prints
     the result; `--apply` writes it). Read the result: a move can change
     what the code does.
   - When a constant or address is hoisted out of a loop here but not in
     the original (or the reverse), run `tools/loopdump.sh SRC FUNC_REGEX`
     to see the loop pass's size test (see `docs/prodg_notes.md`).
   - When two independent instructions are swapped, run
     `tools/schedrank.py SRC FUNC_SUBSTR UID_A UID_B` (UIDs from `--find
     REGEX` on the RTL): it prints the scheduler's own priorities and says
     which tie-break key orders them (see `docs/prodg_notes.md`). When the
     swapped pair sets up a call's arguments, also check the callee's
     return type (`void` or not changes which setup wins).
   - When only the stack slots of spilled values differ (same
     instructions), run `tools/gcseorder.py SRC FUNC_SUBSTR [CANDS...]`:
     the slot order can follow GCSE's hash table, whose size comes from
     the insn count (see `docs/prodg_notes.md`).
   - When instructions from the top of a loop body sit in the loop's test
     block here but not in the original (or the reverse), check
     `fncmp ... -- -fno-sched-interblock` and run `tools/scheddump.sh SRC
     FUNC_REGEX` to see the scheduler's regions (see `docs/prodg_notes.md`).
   - When float branches differ: the original never has `bge`/`ble`/`bns`
     after `fcmpu`; `tools/fpbranches.py` lists near misses that do (rewrite
     the compare as `!(a < b)`, `!(a <= b)` or `!(a >= b)`, see
     `docs/prodg/floats_math.md`).
   - When the original loads every value before a group of stores, try an
     existing inline setter instead of the field writes:
     `tools/trysub.py PATTERN REPLACEMENT FILES...` tries a regex rewrite at
     each place separately and keeps the ones that make a function better
     and none worse. `tools/sweep.py PATTERN REPLACEMENT` runs it in
     parallel over every unit with differing functions and then drops the
     files whose total differing instructions went up (engine inline
     forms such as `DotProduct3`, `*=` and `a * b` matched several
     functions this way). Add `--noreg` to both to score with the
     register-blind diff, so a rewrite that fixes the shape but renumbers
     registers is kept (`fncmp --all --noreg` prints those counts), and
     `--objdiff` to sweep.py to build the kept files and put back any whose
     objdiff score fell.
   - When the original keeps two values in one register that this source
     gives two (two blocks' `pProperty`, two loops' `i`, a counter and a
     later loop's index), the source reused one variable:
     `tools/varmerge.py [--apply] FILES...` declares each name that several
     sibling blocks declare once at the top of the function and keeps the
     merges that make a function better and none worse (move the
     declaration to its first use afterwards). `--rename` tries sibling
     loops whose counters have different names; `--reuse` tries assigning
     a new value to a variable that is not used afterwards instead of
     declaring another (`x = x * k`, one `iSize` for two sizes);
     `--split` tries `TYPE x = a OP b;` as `TYPE x = a; x OP= b;`;
     `--dead` tries assigning to an earlier variable of the same type
     that is no longer used instead of declaring a new one;
     `--together` merges all of a function's repeated names at once
     (C-style declarations at the top, when one at a time is worse).
   - To see which compiler pass is behind a near miss, run
     `tools/flagdiag.py [--unit UNIT] [--flags=F1,F2]` (after `ninja`): it
     compiles every unmatched function with each diagnostic flag
     (`-fno-cse-follow-jumps`, `-fno-sched-interblock`, `-g`, ...) and lists
     the ones a flag matches or brings closer (`--versions` does the same
     with each ProDG version). Diagnosis only: the flags break matched units.
   - For register or order differences that resist that, run decomp-permuter:
     `tools/permute.py run SRC MANGLED_NAME fn_7FXXXXXX [-s SECONDS]` (runs at
     `nice 19` using `permute_fast`'s COW fork-server; handles operators, `new`/`delete`,
     templates, local references, and constructor decls/temporaries; only
     fncmp's `VERIFIED` on its tries counts). To sweep multiple Group C
     near-misses automatically, use
     `tools/permute_batch.py [--top N] [-s SECONDS] [-j THREADS] [--skip-existing]`.
     Permuter matches are often hacks (`do { } while (0)`, dummy temporaries):
     use them as hints and write the natural C++ that gives the same code.
   - **Know when to park and move on:** If a stubborn function hasn't moved
     after a few distinct compiler hypotheses and a `permute.py` run (or hits
     an unresolved `FRAMEGAP`), record the exact mechanism/blocker in
     `config/GNOE78/attempts.tsv` and move to the next highest-leverage target
     in `tools/backlog.py` instead of burning dozens of RTL-slicing turns.
   - A `$$` on a vtable load means vtable words differ: run `tools/vtcheck.py UNIT`
     after `ninja` (a slot holding the parent's function usually means an
     override's parameter types differ from the base declaration).
   - Only `VERIFIED` (exit 0) counts as a match (`UNVERIFIED`, exit 3, means
     some targets checked as `%%` aren't named in `symbols.txt` yet).
     `objdiff` in strict mode (`functionRelocDiffs=all`, `build/GNOE78/report.json`)
     is the final word.
   - **Calling unverified functions/globals:** Declare with the original label
     instead of inventing a C++ name in `symbols.txt`:
     `void Init() __asm__("fn_7F0115C4");` or
     `static TUnkX *ms_pSingleton __asm__("lbl_80195874");`.
     **Never** put `__asm__` on a destructor (ProDG silently drops non-virtual
     destructor calls and fails to compile derived/member virtual destructors).
   - **Data ownership & split labels:** A unit's strings/constants only pass
     strict mode once it owns its `.rodata` range in `splits.txt`. Because dtk
     splits data at code references, merge multiple `lbl_` labels belonging to
     one object into the real symbol with its compiled size.
5. **Rename:** Once verified, rename symbols in `config/GNOE78/symbols.txt`
   with `tools/rename.py OLD NEW` (refuses duplicates and entries in
   `config/GNOE78/rejected_renames.tsv`; add wrong names there).
   - Never mark a renamed symbol `scope:local` (dtk appends `_ADDRESS` and
     objdiff stops pairing it), **except** per-unit compiler-generated
     functions (`__static_initialization_and_destruction_0`, `_GLOBAL_.I/.D.*`),
     which **must** stay `scope:local`.
   - A unit with no global symbol gets a random `_GLOBAL_.I` name — leave that
     symbol as `fn_`.
6. **Link (`Matching`):** Only units marked `Matching` in `configure.py` are
   linked from compiled source (others link original bytes). Once all code and
   data match, assign `.rodata`/`.data`/`.bss`/`.sdata` ranges in `splits.txt`,
   split any crossing labels, and switch to `Matching` (use
   `tools/link_unit.py LINK.json` to apply safely). Verify `ninja` prints both
   `OK`s and `tools/check_link.py` reports no missing symbols (`ngcld` can
   silently resolve missing symbols to `0` or exit `99` with no message).
   - `tools/trylink.py UNIT...` switches each fully matched unit to
     `Matching` and keeps it only if the build is OK, `check_link` passes and
     `tools/report_diff.py` says nothing got worse.
   - When a unit won't link: `tools/linkdiag.py UNIT` (first differing
     addresses), `tools/secdiff.py UNIT [SECTION] [--align | --find LO HI]`
     (section bytes vs the original), `tools/fnorder.py UNIT` (function
     order; fix with `tools/reorder_defs.py`), `tools/secgaps.py UNIT` (data
     ranges to give it), `tools/outline.py` / `tools/trimincs.py` (stray
     constants and strings; see docs/prodg_notes.md "Fixing `.rodata` when a
     fully matched unit won't link").
   - A unit's `.rodata` pool (it decides whether objdiff counts matching
     functions): `tools/poolmap.py UNIT` shows original and compiled words
     side by side; `tools/headertry.py UNIT...` finds the header-string
     includes after `<new>`; `tools/autoorder.py UNIT...` puts functions in
     address order. Both keep a change only when fncmp is unchanged.
   - A unit that was several original source files (one `"bad_alloc"` block
     each): `tools/rodata_blocks.py multi` finds them, `rodata_blocks.py unit
     UNIT` shows which functions read which block, `tools/splitunit.py UNIT
     SPEC.json [--write]` splits the source and config so the matched pieces
     can link alone.

## Layout of the binary

- `.vmtext` (`0x7F004000`, 3.2 MB): `files/vmtext.bin`, most game and Toshi
  engine code, mapped at startup by Nintendo's VM library.
- `.init` / `.text` (`0x80003100` / `0x800034A0`): `main.dol` code (startup,
  libsn, Nintendo SDK, some engine code).
- `.rodata` `0x80042480`, `.data` `0x800B6F40`, `.bss` `0x800E8500`,
  `.sdata` `0x80195620`, `.sbss` `0x80196B40`, `.sdata2` `0x80197C40`.
- `r13` = `_SDA_BASE_` = `0x8019D620` (`.sdata`, `.sbss`, and `.sdata2` are
  reached through `r13`).
- The build operates on `orig/GNOE78/main_vm.dol` (created by
  `tools/vmdol.py merge`), referenced by `config/GNOE78/config.yml`.

## Scope

Decompile the game and Blue Tongue's Toshi engine (almost all in `.vmtext`).
Leave Nintendo's SDK, `libsn`, FMOD, Bink, OPCODE, and the C runtime as
original bytes unless game code strictly needs a minimal header/declaration.

Middleware at the end of `.vmtext` (rough ranges, out of scope):
- **OPCODE** (collision library) and the **Ice** library it uses: from
  `0x7F2465C0` (Ice's `Container`), OPCODE around `fn_7F251F84`
  (`"OPCODE WARNING"`). They sit in `game/Unk7F2465C0.cpp` rather than
  `lib/vmtext_libs` because they precede the last static constructor.
- **Bink video:** around `fn_7F2BEE78`.
- **FMOD + Ogg Vorbis:** ~`0x7F2D4F18` to `0x7F30F40C`.
- **`.ctors` / `.dtors`:** `0x7F314920` (`-1`, 568 entries `0x7F006394`–`0x7F2BA634`,
  `0`) and `0x7F315220` (`-1`, 538 entries, `0`) — data sections at the end of
  `vmtext.bin`.

## Rules

- **Never commit game files:** the ISO, `IPL.bin`, `NU_Extracted_Files/`,
  anything in `orig/GNOE78/` except `.gitkeep`, or anything in `build/`.
- **Keep the build green:** never commit a change that breaks the `OK` check
  unless the user explicitly asks.
- **Commits name their agent:** every agent here commits as the same git
  user, so `tools/githooks/prepare-commit-msg` adds `Agent: <agent> (<model>)`
  and `Orca-Session: <chat ID>` lines to each commit an agent makes (on in
  this clone through `core.hooksPath`; never skip or strip them). See who
  made what: `git log --format='%h %(trailers:key=Agent,valueonly) %s'`.
- **Limit dtk memory:** run dtk with `ulimit -v` when testing new configs
  (ProDG code has triggered runaway loops/allocations in upstream dtk).
- **Unique symbol names:** every symbol in `symbols.txt` must be unique
  (duplicate names send linker branches to the wrong copy). The one exception
  is a template vtable the original has twice (see docs/prodg_notes.md,
  "A second copy of a template vtable").
- **Evidence-based naming:** rename a symbol in `symbols.txt` only once its own
  code proves what it is — never from caller guesses alone. Name C library
  functions only from a byte-for-byte newlib 1.8.2 match (`tools/libc_match.py`)
  or written proof from its disassembly.
- **No codegen hacks:** never use `volatile` locals (non-MMIO), register pins
  (`register ... asm("rN")`), `noinline`, `#pragma optimize`, inline-asm
  barriers, or per-file/per-method compiler flag overrides to force a match.
  The one exception is a flag the original build used for that file, with the
  evidence in docs/compiler.md (`cflags_game_fastmath`, "-ffast-math in some
  files"). Write clean, natural C++; if a function is still off by a few instructions,
  leave it `NonMatching` with a note instead of faking a match.
- **No padding locals:** don't declare an unused local (one no instruction
  touches) only to recreate a gap in the original's stack frame. Leave the
  function `NonMatching` with a `// FRAMEGAP:` comment at the spot, log it
  `parked`, and come back to it with `rg FRAMEGAP src/`.
  `tools/condtemp.py SRC "DEF(" NAME` shows at which `if` the original's
  untouched slot was busy (a diagnosis; its helper must not be committed). The same goes for
  a function that matches only with a dummy local (one that is never used,
  or only holds a constant passed instead of the literal): `// DUMMYLOCAL:`
  at the spot, saying what matched (`rg DUMMYLOCAL src/`).
- **Keep docs separated:** keep `CLAUDE.md` to durable repo-wide facts and
  rules. Put general ProDG compiler/linker rules in the matching topic file
  under `docs/prodg/` (and add a 1-line pointer in `docs/prodg/INDEX.md`,
  then run `tools/prodg_index.py --fix` so the line numbers stay right),
  engine-wide Toshi conventions in `docs/toshi_engine.md`, and active
  `NonMatching` per-unit blockers/layout notes in `docs/units/<UNIT>.md` (skip
  prose-log churn when `config/GNOE78/attempts.tsv`, inline code comments, and
  commit messages already record the outcome; remove `docs/units/<UNIT>.md`
  once a unit links `Matching`). Keep `docs/archive/` strictly unedited. When a
  discovery applies across games (ProDG GCC 2.95, `ngcld`, `newlib`, Toshi,
  GameCube/`dtk`), also add an atomic note to the shared vault at
  `/root/projects/decomp-vault`.

## Tools on this machine (pi)

- **Shared decomp Obsidian vault:** `/root/projects/decomp-vault` (start from
  `_Index.md` or search on demand with `rg`; never auto-load the whole vault).
- **Reference Toshi decomps (PC/MSVC):**
  - OpenBarnyard (Toshi 2.0): `/root/tools/OpenBarnyard`
  - OpenJPOG (Toshi 1.0): `/root/tools/OpenJPOG`
  - OpenToshi (de Blob): `/root/tools/OpenToshi`
- **newlib 1.8.2 source:** `/root/tools/newlib/src/newlib-1.8.2`
- **Ghidra project:** `/root/tools/ghidra_proj/NicktoonsUnite.gpr` (`main.dol` +
  `vmtext.bin`, analysed; headless imports need
  `-loader GameCubeLoader -loader-autoloadMaps false`).
- **Dolphin:** built from source in `/root/tools/dolphin-src`; `dolphin-emu`,
  `dolphin-emu-nogui`, and `dolphin-tool` are in `/root/.local/bin`.
- **decomp-permuter:** `/root/tools/decomp-permuter`.
