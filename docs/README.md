# Documentation index

| File | Scope | How to use |
|---|---|---|
| [`../CLAUDE.md`](../CLAUDE.md) | Durable repo facts, commands, workflow, binary layout, scope, hard rules, local tool paths | Read at session start; keep slim and durable |
| [`../README.md`](../README.md) | Human overview, build/run setup, current progress summary | Update status occasionally |
| [`../CREDITS.md`](../CREDITS.md) | Full list of tools, reference decomps, docs, people, and thanks | Add new resources or people as we use them |
| [`compiler.md`](compiler.md) | ProDG toolchain, compiler version investigation, confirmed/open flags, external ProDG references | Update when flags or exact ProDG version are confirmed |
| [`prodg_notes.md`](prodg_notes.md) / [`prodg/`](prodg/INDEX.md) | Durable ProDG (GCC 2.95) C++ codegen, ABI, `-frepo`, `TSTRIPPED`, `ngcld`, and `newlib` rules, split into 9 topic files + [`prodg/INDEX.md`](prodg/INDEX.md) | Search `docs/prodg/INDEX.md` first, then read only the matching slice in `docs/prodg/<topic>.md`; add new *general* compiler/linker rules to the matching topic file |
| [`toshi_engine.md`](toshi_engine.md) | Durable Toshi engine & Nicktoons Unite! conventions (`TClass`, stubs, `TSingleton`, `TRef`, `.rodata`, core types) | Read when working on Toshi/game classes; add new *engine-wide* patterns here |
| [`unit_notes.md`](unit_notes.md) / [`units/`](units/README.md) | Per-unit notes for active `NonMatching` units (`docs/units/<unit>.md`, mirroring `src/`) | Read `docs/units/<unit>.md` directly or run `python3 tools/unit_dossier.py UNIT`; delete once `Matching` |
| [`archive/`](archive/README.md) | Unedited verbatim copies of the original monolithic `unit_notes.md` (2.07 MB) and `prodg_notes.md` (235 KB) | Historical "Tower of Babel" reference only — do **not** edit or load whole into context |
| [`swarm.md`](swarm.md) | The model swarm (`tools/swarm/`): running it, the gate, review checklist, lessons, history | Read before starting or reviewing a swarm run |
| [`dtk/splits.md`](dtk/splits.md) | `splits.txt` format (from `dtk-template`) | Reference for `config/GNOE78/splits.txt` |
| [`dtk/symbols.md`](dtk/symbols.md) | `symbols.txt` format (from `dtk-template`) | Reference for `config/GNOE78/symbols.txt` |
| [`dtk/comment_section.md`](dtk/comment_section.md) | CodeWarrior `.comment` section (from `dtk-template`) | Metrowerks/Nintendo SDK reference only (out of scope for ProDG game code) |
| [`dtk/common_bss.md`](dtk/common_bss.md) | CodeWarrior common BSS (from `dtk-template`) | Metrowerks/Nintendo SDK reference only |

Cross-game compiler, engine, C library, and GameCube notes are also mirrored in
the shared git-backed Obsidian vault at `/root/projects/decomp-vault`
(start from `_Index.md` or search with `rg`). The story of this project, what
worked and what didn't, is in its folder `Games/Nicktoons-Unite/`.
