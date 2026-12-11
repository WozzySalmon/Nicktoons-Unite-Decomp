# Documentation index

| File | Scope | How to use |
|---|---|---|
| [`../CLAUDE.md`](../CLAUDE.md) | Durable repo facts, commands, workflow, binary layout, scope, hard rules, local tool paths | Read at session start; keep slim and durable |
| [`../README.md`](../README.md) | Human overview, build/run setup, current progress summary | Update status occasionally |
| [`compiler.md`](compiler.md) | ProDG toolchain, compiler version investigation, confirmed/open flags, external ProDG references | Update when flags or exact ProDG version are confirmed |
| [`prodg_notes.md`](prodg_notes.md) | Durable ProDG (GCC 2.95) C++ codegen, ABI, `-frepo`, `TSTRIPPED`, `ngcld`, and `newlib` rules (~2.4k lines; starts with a TOC) | Read TOC or grep when fighting a diff; add new *general* compiler/linker rules here |
| [`toshi_engine.md`](toshi_engine.md) | Durable Toshi engine & Nicktoons Unite! conventions (`TClass`, stubs, `TSingleton`, `TRef`, `.rodata`, core types) | Read when working on Toshi/game classes; add new *engine-wide* patterns here |
| [`unit_notes.md`](unit_notes.md) | Per-unit decompilation log (~21k lines) | **Grep-only** (`rg "UnitName" docs/unit_notes.md`); append unit-specific notes here |
| [`swarm.md`](swarm.md) | The model swarm (`tools/swarm/`): running it, the gate, review checklist, lessons, history | Read before starting or reviewing a swarm run |
| [`dtk/splits.md`](dtk/splits.md) | `splits.txt` format (from `dtk-template`) | Reference for `config/GNOE78/splits.txt` |
| [`dtk/symbols.md`](dtk/symbols.md) | `symbols.txt` format (from `dtk-template`) | Reference for `config/GNOE78/symbols.txt` |
| [`dtk/comment_section.md`](dtk/comment_section.md) | CodeWarrior `.comment` section (from `dtk-template`) | Metrowerks/Nintendo SDK reference only (out of scope for ProDG game code) |
| [`dtk/common_bss.md`](dtk/common_bss.md) | CodeWarrior common BSS (from `dtk-template`) | Metrowerks/Nintendo SDK reference only |

Cross-game compiler, engine, C library, and GameCube notes are also mirrored in
the shared git-backed Obsidian vault at `/root/projects/decomp-vault`
(start from `_Index.md` or search with `rg`).
