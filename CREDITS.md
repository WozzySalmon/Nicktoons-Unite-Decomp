# Credits & Resources

This decompilation of *Nicktoons Unite!* (`GNOE78`) stands on the work of many
open-source tools, reference decompilations, researchers, and communities.
Thank you to everyone who built, documented, and shared these resources.

## Reference Decompilations

### Toshi Engine (Blue Tongue Entertainment)

*Nicktoons Unite!* uses a version of Blue Tongue's Toshi engine sitting between
Toshi 1.0 and Toshi 2.0. These PC (MSVC) decompilations were invaluable for
identifying class names, inheritance hierarchies, field layouts, and engine
conventions:

- **[OpenBarnyard](https://github.com/InfiniteC0re/OpenBarnyard)** (InfiniteC0re & contributors) — *Barnyard* (2006) / Toshi 2.0 decompilation. Primary reference for Toshi engine classes, `AApplication` / `TApplication` / `T*` / `A*` naming, memory, rendering, GUI, input, and animation structures.
- **[OpenJPOG](https://github.com/AdventureT/OpenJPOG)** (AdventureT & contributors) — *Jurassic Park: Operation Genesis* (2003) / Toshi 1.0 decompilation. Reference for older Toshi 1.0 structures (`TObject`/`TClass` layout, `TKernelInterface`, `TPile`, `TApplication`, and emitters) that closely match *Nicktoons Unite!*.
- **[OpenToshi](https://github.com/InfiniteC0re/OpenToshi)** (InfiniteC0re, AdventureT & contributors) — *de Blob* (2008) / Toshi engine decompilation. Reference for AI/pathfinding (`AAINetwork`, `AAISteer`, `AAIMoveSolver`), containers, math helpers, and TRB/asset structures.

### Cross-Game & Multi-Platform References

- **Nicktoons: Battle for Volcano Island decomp** — Companion ProDG GameCube decompilation of Blue Tongue's sequel on the same engine and compiler; shared matching patterns, rename scripts, and cross-referenced functions via [`tools/twins.py`](tools/twins.py).
- ***Nicktoons Unite!* (PS2, `SLUS-21284`)** — Cross-referenced via [`tools/ps2/`](tools/ps2/README.md) as a second compilation of the same source (SN PS2 GCC 2.95.3) to disambiguate equivalent GameCube matches.
- ***The Polar Express* (PC, 2004)** (Blue Tongue Entertainment) — Shared cutscene script format whose debug printer confirmed Blue Tongue's original cutscene command names (`Spawn`, `Goto`, `WaitForEvent`, `PlayAnim`, etc.).

### GameCube ProDG (GCC 2.95) Decompilations

Because *Nicktoons Unite!* was compiled with SN Systems ProDG (`ngccc`/`ngcld`)
rather than Metrowerks CodeWarrior, these fellow ProDG GameCube projects saved
huge amounts of toolchain and compiler-behavior research:

- **[The Sims: Bustin' Out decomp](https://github.com/daftblazer/bustin-out-decomp)** (daftblazer & contributors, CC0) — ProDG relocation analysis patch for `decomp-toolkit` (adapted in [`tools/dtk-prodg.patch`](tools/dtk-prodg.patch)) and detailed notes on GCC 2.95 C++ code generation and ProDG flags.
- **[Dragon Ball Z: Sagas decomp](https://github.com/thebabyhippo303/dbzsagas-decomp)** (thebabyhippo303 & contributors, CC0) — SN inline assert trap word (`0x00000001`) handling and invalid-relocation guard in [`tools/dtk-prodg.patch`](tools/dtk-prodg.patch), plus ProDG toolchain reference.
- **[LEGO Star Wars decomp](https://github.com/ellierocks767/lsw1-decomp)** (ellierocks767 & contributors) — Reference for mixing ProDG game code with Metrowerks-built Nintendo SDK libraries, and SN's `newlib` C library compile flags (`-mfast-cast -fno-common`).

## Build & Decompilation Toolchain

- **[dtk-template](https://github.com/encounter/dtk-template)** (encounter & contributors, CC0) — Project template, build scripts (`tools/project.py`, `tools/download_tool.py`, `tools/decompctx.py`, `tools/transform_dep.py`, `tools/changes_fmt.py`), and `splits.txt`/`symbols.txt` documentation (`docs/dtk/`).
- **[decomp-toolkit (dtk)](https://github.com/encounter/decomp-toolkit)** (encounter & contributors) — Binary splitting, DOL/ELF analysis, disassembly, and progress reporting (built locally with [`tools/dtk-prodg.patch`](tools/dtk-prodg.patch) for ProDG and `vmtext.bin`).
- **[objdiff](https://github.com/encounter/objdiff)** (encounter & contributors) — Object file diffing and strict-mode (`functionRelocDiffs=all`) matching verification.
- **[gc-wii-binutils](https://github.com/encounter/gc-wii-binutils)** (encounter & GNU Binutils contributors) — Gekko-patched PowerPC GNU binutils (`powerpc-eabi-as`, `powerpc-eabi-objdump`, `powerpc-eabi-objcopy`).
- **[sjiswrap](https://github.com/encounter/sjiswrap)** (encounter) — Shift-JIS wrapper included with the `dtk-template` toolchain setup.
- **[wibo](https://github.com/decompals/wibo)** (decompals) — Lightweight Windows executable runner on Linux, enabling fast execution of SN Systems ProDG (`ngccc`, `cc1plus`, `ngcas`, `ngcld`) and our fork-server permuter accelerator.
- **[decomp.dev compiler archive](https://files.decomp.dev/)** (decomp.dev maintainers) — Preserved GameCube/Wii compiler packs, including the SN Systems ProDG 3.5–3.9.3 builds used by `configure.py`.
- **[ps2dev / ps2toolchain-ee](https://github.com/ps2dev/ps2toolchain-ee)** (ps2dev contributors) — Emotion Engine binutils (`mips64r5900el-ps2-elf-objdump`) used by [`tools/ps2/`](tools/ps2/README.md) to disassemble the PS2 version for cross-platform comparison.
- **[Ninja](https://github.com/ninja-build/ninja)** (Evan Martin & contributors, Apache 2.0) — Fast build system, along with `tools/ninja_syntax.py` (Google).

## Reverse Engineering, Matching & Testing

- **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)** (NSA & contributors) — Initial binary analysis, disassembly, and function discovery across `main.dol` and `vmtext.bin`.
- **[Ghidra GameCube Loader](https://github.com/Cuyler36/Ghidra-GameCube-Loader)** (Cuyler36 & contributors) — Loads GameCube `.dol` executables into Ghidra.
- **[m2c](https://github.com/matt-kempster/m2c)** (matt-kempster, simonlindholm & contributors) — Decompiles PowerPC GCC C++ assembly into first-draft C/C++ via [`tools/m2c.sh`](tools/m2c.sh).
- **[decomp-permuter](https://github.com/simonlindholm/decomp-permuter)** (simonlindholm & contributors) — Automated AST-level permutation search for resolving register allocation and scheduling differences (`tools/permute.py`, accelerated by `tools/permfast.c` and `tools/permute_fast.py`), built on **[pycparser](https://github.com/eliben/pycparser)** (Eli Bendersky).
- **[Dolphin Emulator](https://github.com/dolphin-emu/dolphin)** (Dolphin Team & contributors) — Disc extraction and headless boot/frame-dump verification of rebuilt `main.dol` and `vmtext.bin` (`tools/run_dolphin.sh`).
- **[decomp.me](https://decomp.me/)** (decomp.me team) — Scratch context format supported by `tools/decompctx.py`, preserved PS2 `ee-gcc2.95.3-136` compiler release used by [`tools/ps2/`](tools/ps2/README.md), and shared decompilation tooling ecosystem.

## Compiler & Library Reference Sources

- **[GNU Compiler Collection (GCC 2.95.2)](https://gcc.gnu.org/)** (Free Software Foundation & GCC contributors) — Upstream source for GCC 2.95 (the base of ProDG's `ngccc`/`cc1plus`), referenced to understand compiler pass behavior (`loop.c`, `haifa-sched.c`, `gcse.c`, `cse.c`, and C++ front-end internals).
- **[newlib 1.8.2](https://sourceware.org/newlib/)** (Red Hat / Cygnus & contributors) — Upstream C library shipped in SN Systems' toolchain, compiled and matched byte-for-byte via [`tools/libc_match.py`](tools/libc_match.py) to verify libc symbol names in `main.dol`.

## Documentation & Design Inspiration

- **[f4decomp](https://f4decomp.com/)** — Inspiration for the layout and sections (Stats, Trend, Squad, Map, Tokens, Log) of the local progress dashboard (`tools/dashboard.py`).

## People & Communities

Thank you to the broader GameCube/Wii decompilation and Toshi modding
communities for sharing knowledge, answering questions, and keeping tools
working across older compilers and engines:

- **The GameCube / Wii Decomp community** — For building and maintaining the shared tooling, documentation, and compiler archives that make projects like this possible.
- **The OpenToshi / Toshi community** — For documenting Blue Tongue's Toshi engine across multiple games.

## Original Game & Engine

- **Blue Tongue Entertainment** — Original developers of *Nicktoons Unite!* (2005) and the Toshi engine.
- **THQ & Nickelodeon** (and current rights holders) — Original publishers and IP owners.

This project is an independent, non-commercial effort for preservation and
educational purposes. No copyrighted game assets or binaries are included; you
must provide your own legally obtained copy of the game.
