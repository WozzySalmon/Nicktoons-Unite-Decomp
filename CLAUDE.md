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
- **Commit verified work:** `tools/land.sh "MESSAGE" PATH...` builds, checks
  the hashes, the link and the report, and commits and pushes only when all
  pass. Use it instead of a bare `git commit` for source or config changes.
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
  `SN_NGC_PATH=build/compilers/ProDG/3.9.3 build/tools/wibo build/compilers/ProDG/3.9.3/ngccc.exe -O2 -ffast-math -g -c x.cpp -o x.o`,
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
- `tools/twins.py [FUNC...] [--diff]` finds the same function in Volcano
  Island's build (same engine and compiler): source to copy if it matches
  there, else a second compilation of nearly the same source.
- `tools/mutate.py UNIT FUNC` tries hundreds of small real rewrites of one
  function (shared loop counters, block scope, a value in its own local,
  moved declarations, `if`/`else` forms), then pairs of the best, in seconds.
  Run it early; read a match before using it.
- `tools/evolve.py UNIT FUNC [SECONDS] [SEED]` goes further: it keeps a pool
  of versions and combines those rewrites over many rounds.
- `tools/manyvar.py UNIT PRELUDE TARGET VARIANTS` compiles thousands of versions
  of one function in seconds (as free functions in one file): write a small
  script that prints every combination of helpers, locals and statements.
- `tools/ps2/` compares a function with the PS2 version of the game (same source, other
  compiler): it can decide between versions that all match here (`tools/ps2/README.md`).
- `tools/branchscan.py [UNIT [FUNC]]` finds branches that land on another
  instruction than the original's (different logic: a missing `else`).
- `tools/inlinemut.py UNIT FUNC` rewrites the inline functions a function calls;
  `tools/headermut.py` makes one change at a time to the shared headers.
- `tools/regprio.py SRC FUNC` shows why values got the saved registers they
  have (priority, references, live length), for functions where only those differ.
- `tools/argflow.py [FUNC...]` lists calls that take the previous call's result
  as an argument (a missing parameter in our declaration looks like a register
  swap).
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
   address names (`ARenderer`, `g_aPoolAllocators`) so they still link. If the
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
   - **Function a few instructions off:** read
     [`.claude/skills/near-miss/SKILL.md`](.claude/skills/near-miss/SKILL.md)
     (the `near-miss` skill in Claude Code) first. It says which tool fits which
     difference: registers, stack slots, instruction order, loops, float
     branches, reused variables, and the permuter.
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
   `tools/unlabel.py [--apply]` does it for every matched function whose
   declaration has a name and still an `__asm__("fn_...")` label.
   `tools/rename_class.py OLD=NEW` and `tools/rename_method.py CLASS::OLD=NEW`
   rename a class or a method everywhere (source, symbols, docs, logs).
   `tools/commentnames.py [--apply]` replaces addresses in comments with the
   names `symbols.txt` has by now. `tools/rename_slot.py CLASS.Unk5=NEW` renames a numbered function in a class
   and all classes derived from it, `tools/rename_member.py CLASS::m_iUnk18=NEW`
   a class variable. How names are chosen, and how a new name
   can change the code: docs/toshi_engine.md, "Function names".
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
   silently resolve missing symbols to `0` or exit `99` with no message; then
   `tools/undefined.py` lists the names no object defines).
   - `tools/trylink.py UNIT...` switches each fully matched unit to
     `Matching` and keeps it only if the build is OK, `check_link` passes and
     `tools/report_diff.py` says nothing got worse.
   - `tools/layoutcheck.py` (after `ninja`) compares every file's variables with the
     original: place, size and starting value. It must report 0 problems.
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
- The game's own code in `main.dol` is C, at the end of `.text` (`0x800414E0` to
  `0x80042480`): `src/game/initvm.c`, `src/game/DiscErrorText.c`,
  `src/toshi/TGFX_GC.c` (`GameCLib` in `configure.py`; the last one links as
  `.text2`, see `ldscript.ld`). C files take their Nintendo declarations from
  `include/dolphin/dolphin.h` and `gxvi.h`, C++ files from the other headers there.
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
  Write float code the natural way (`a < b`, `x / 0.27f`): the whole game was
  built with `-ffast-math` (docs/compiler.md). Write clean, natural C++; if a function is still off by a few instructions,
  leave it `NonMatching` with a note instead of faking a match.
- **Unused locals only as marked `DEADLOCAL`s:** an unused local (one no
  instruction touches) that recreates a gap in the original's stack frame is
  allowed (owner's decision, 2026-12-22) only when the whole function is
  `VERIFIED` with it, with a plain engine type and a `// DEADLOCAL:` comment
  above it: the gap's size, and that type and name are guesses. Look for a
  real source first (a temporary, an inline's local). If the function still
  differs with it, don't add it: leave a `// FRAMEGAP:` comment at the spot
  and log it `parked`. Lists: `rg DEADLOCAL src/`, `rg FRAMEGAP src/`.
  `tools/condtemp.py SRC "DEF(" NAME` shows at which `if` the original's
  untouched slot was busy (a diagnosis; its helper must not be committed).
- **Constants in locals only as marked `CONSTLOCAL`s:** a local that only
  holds a constant used instead of the literal is allowed (owner's decision,
  2026-12-22) only when the whole function is `VERIFIED` with it, the name
  says what the value is, and a `// CONSTLOCAL:` comment above it says the
  name is a guess. Try real code first (a setter, the statement order).
  `tools/constlocals.py` searches for them.
- **Computations nothing uses only as marked `DEADCODE`:** allowed (owner's
  decision, 2026-12-22) only when the whole function is `VERIFIED` with it and
  something besides the match shows the original had it (sibling code with the
  same line, constants only it needs), with a `// DEADCODE:` comment giving
  that evidence. When several different lines match equally well, don't pick
  one (one exception, the owner's decision of 2026-12-25: `ASmokeParticles::Render`,
  tools/ps2/README.md). Anything else that matches only with a dummy (a dead read, a pointer to
  a local, `x++; x--;`, an empty loop) is not written: `// DUMMYLOCAL:` at the
  spot, saying what matched.
- **Stored values nothing reads only as marked `DEADSTORE`s:** a variable's
  value that no line reads (mostly a starting 0, 1 or `TNULL`), or a pointer
  written back unchanged, is allowed (owner's decision, 2026-12-24) only when
  the whole function is `VERIFIED` with it, with a `// DEADSTORE:` comment that
  says it is a guess, what shows it besides the match (or that nothing does)
  and which other places match as well. Not for a made-up value stored in a
  global. List: `rg DEADSTORE src/`. Check the
  constants' order too (`tools/poolmap.py UNIT`): fncmp can't see it.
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
