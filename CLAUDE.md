# Nicktoons Unite! (GameCube, GNOE78) decompilation

Matching decomp: source that compiles to the retail `main.dol` and `files/vmtext.bin`
byte for byte. See `README.md` for the setup and `docs/compiler.md` for the compiler.

## Commands

- Build and verify: `python3 configure.py && ninja`. It must end with
  `build/GNOE78/main.dol: OK` and `build/GNOE78/vmtext.bin: OK`.
- Rebuild the patched dtk after changing `tools/dtk-prodg.patch`: `tools/build_dtk.sh`.
- Boot the rebuilt game: `tools/run_dolphin.sh [SECONDS]` (headless Dolphin, dumps
  frames to `~/.local/share/dolphin-emu/Dump/Frames`).
- First C draft of a function: `tools/m2c.sh FUNC` (m2c in `.venv`, GCC C++ mode).
- Compile a test file with ProDG:
  `SN_NGC_PATH=build/compilers/ProDG/3.7 build/tools/wibo build/compilers/ProDG/3.7/ngccc.exe -O2 -c x.cpp -o x.o`,
  then `build/binutils/powerpc-eabi-objdump -d x.o`.

## Layout of the binary

- `.vmtext` (`0x7F004000`, 3.2 MB): `files/vmtext.bin`, most of the game and engine
  code, mapped at startup by Nintendo's VM library.
- `.init` / `.text` (`0x80003100` / `0x800034A0`): `main.dol` code. Startup, libsn,
  Nintendo SDK and some engine code.
- `.rodata` `0x80042480`, `.data` `0x800B6F40`, `.bss` `0x800E8500`,
  `.sdata` `0x80195620`, `.sbss` `0x80196B40`, `.sdata2` `0x80197C40`.
  r13 = `_SDA_BASE_` = `0x8019D620`; `.sdata2` is reached through r13 as well.
- The build works on `orig/GNOE78/main_vm.dol`, made by `tools/vmdol.py merge`.
  `config/GNOE78/config.yml` points at it.

## Scope

Decompile the game's own code: the game and Blue Tongue's Toshi engine, almost all
of it in `.vmtext`. Leave Nintendo's SDK, libsn, FMOD, Bink and the C runtime as
original bytes. Only work on one of those when the game code truly can't be done
without it (for example, a header the game code needs), and keep that to the minimum.

Middleware also sits inside `.vmtext`, at the end, so not everything there is in scope.
Found from the strings each function uses (rough ranges, to be refined):
- OPCODE (third-party collision library): around `fn_7F251F84` ("OPCODE WARNING").
- Bink video: around `fn_7F2BEE78`.
- FMOD sound with Ogg Vorbis: about `0x7F2D4F18` to `0x7F30F40C`.
- `.vmtext` ends with the game's GCC constructor list at `0x7F314920`: `-1`, then 568
  constructor addresses in address order (`0x7F006394` to `0x7F2BA634`), then 0.
  dtk currently treats it as code (`gap_00_7F31491C_vmtext`).

## Rules

- Never commit game files: the ISO, `IPL.bin`, `NU_Extracted_Files/`, anything in
  `orig/GNOE78/` except `.gitkeep`, or anything from `build/`.
- Don't commit a change that breaks the `OK` check, unless the user asks.
- Run dtk with a memory limit when trying new configs (`ulimit -v`); ProDG code has
  sent upstream dtk into runaway loops and allocations.
- Function names in `symbols.txt` must be unique. Ghidra's `thunk_FUN_x` names
  were not, and the linker then sent branches to the wrong copy.

## Tools on this machine (pi)

- Ghidra project: `/root/tools/ghidra_proj/NicktoonsUnite.gpr` (main.dol + vmtext.bin,
  analysed). Headless imports need `-loader GameCubeLoader -loader-autoloadMaps false`.
- Dolphin: built from source in `/root/tools/dolphin-src`; `dolphin-emu`,
  `dolphin-emu-nogui` and `dolphin-tool` are in `/root/.local/bin`.
- decomp-permuter: `/root/tools/decomp-permuter`.
