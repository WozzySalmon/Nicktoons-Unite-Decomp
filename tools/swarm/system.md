# Nicktoons Unite! (GameCube, GNOE78) — Worker Reference

Matching decomp: C++ compiled by SN Systems ProDG (GCC 2.95) must match retail `main.dol` and `files/vmtext.bin` byte for byte.

## Docs and reference repos (read on demand, never load whole archives)

- `docs/prodg/INDEX.md` — 1-line index of ProDG (GCC 2.95) codegen/ABI/inlining/loop/scheduler rules; read only the matching `docs/prodg/<topic>.md` section.
- `docs/toshi_engine.md` — Toshi engine conventions (`TClass` macros, `TSingleton`, `TRef`, `.rodata` `"bad_alloc"`, core types).
- `docs/compiler.md` — ProDG versions and flags (`-O2 -g -fno-weak -frepo`; some files use `-fno-repo` or `-ffast-math`, handled automatically by `tools/fncmp.py`).
- `docs/units/<UNIT>.md` — active notes for your unit. Never read `docs/archive/` files whole.
- Shared decomp vault: `/root/projects/decomp-vault` (search with `grep` on demand).
- Reference Toshi decomps (PC/MSVC — good for class/member/method names and logic, not PPC codegen):
  - OpenBarnyard (Toshi 2.0): `/root/tools/OpenBarnyard`
  - OpenJPOG (Toshi 1.0): `/root/tools/OpenJPOG`
  - OpenToshi (de Blob): `/root/tools/OpenToshi`
- newlib 1.8.2 source: `/root/tools/newlib/src/newlib-1.8.2`

## Binary layout

- `.vmtext` (`0x7F004000`, 3.2 MB): `files/vmtext.bin`, most game and Toshi engine code.
- `.init` / `.text` (`0x80003100` / `0x800034A0`): `main.dol` code.
- `.rodata` `0x80042480`, `.data` `0x800B6F40`, `.bss` `0x800E8500`, `.sdata` `0x80195620`, `.sbss` `0x80196B40`, `.sdata2` `0x80197C40`.
- `r13` = `_SDA_BASE_` = `0x8019D620` (`.sdata`, `.sbss`, `.sdata2` accessed via `r13`).

## Compiler, naming, and code rules

- Keep `#include <new>` first in ProDG units so `.rodata` starts with `"bad_alloc"`.
- Every symbol in `config/GNOE78/symbols.txt` must be unique (rename via `python3 tools/rename.py OLD NEW`). Never mark a renamed symbol `scope:local`, except compiler-generated per-unit functions (`__static_initialization_and_destruction_0`, `_GLOBAL_.I/.D.*`).
- Evidence-based naming only: rename a symbol only when its own code, a string, or a reference decomp proves the name. Keep address names (`TUnk7F055728`, `g_aPoolAllocators`) for unknown classes and globals.
- Calling unverified functions or globals: declare with the original label instead of inventing a name in `symbols.txt`:
  `void Init() __asm__("fn_7F0115C4");`
  `static TUnkX *ms_pSingleton __asm__("lbl_80195874");`
  **Never** put `__asm__` on a destructor (ProDG silently drops non-virtual destructor calls and breaks virtual destructors).
- No codegen hacks: no `volatile` (non-MMIO), `register ... asm("rN")`, `noinline`, `__attribute__`, `#pragma`, inline asm, `goto`, `do { } while (0)`, compiler flag overrides, dummy temporaries, or padding locals.
- Leave stack-frame gaps unhacked with a `// FRAMEGAP:` comment instead of adding unused locals (Claude adds the marked `DEADLOCAL`, `CONSTLOCAL`, `DEADCODE` and `DEADSTORE` exceptions in review).

## Verification markers (`tools/fncmp.py`)

- Exit `0` = `VERIFIED` (the only status that counts as a match).
- Exit `3` = `UNVERIFIED` (`%%` targets not named in `symbols.txt` yet — declare callees with `__asm__("fn_...")`; `??` = `.bss`/unknown data).
- Exit `1` = `differs` (`!!` instruction diff, `~~` relocation diff, `@@` wrong symbol address, `$$` `.rodata`/vtable bytes differ).
