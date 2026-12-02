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

## Decompiling a function

1. Find what it does: `tools/strrefs.py build/GNOE78/asm/game/UNIT.s` lists the
   strings each function uses. Three decomps of other Toshi games (PC, built with
   MSVC) give names, layouts and logic, never the exact code:
   - OpenBarnyard (`/root/tools/OpenBarnyard`, Barnyard 2006, Toshi 2.0): the most
     engine code (about 1,900 functions) and the same class names (`AApplication`,
     `TApplication`, `T*`/`A*`).
   - OpenJPOG (`/root/tools/OpenJPOG`, Jurassic Park: Operation Genesis 2003,
     Toshi 1.0): older engine code, closer here in places. Its `TObject.cpp` has
     the same layout as ours (`TClass` code inside, one packed version word, the
     store order in `~TClass`).
   - OpenToshi (`/root/tools/OpenToshi`, de Blob 2008): later engine; its Wii code
     is one texture file.
   This engine sits between Toshi 1.0 and 2.0: check a class against both.
2. Draft: `tools/m2c.sh fn_7FXXXXXX`.
3. Write it in `src/game/UNIT.cpp`, headers in `include/`. Unknown classes and globals
   keep address names (`TUnk7F055728`, `lbl_800E86DC`) so they still link.
4. Compare: `tools/fncmp.py src/game/UNIT.cpp MANGLED_NAME fn_7FXXXXXX` (add `-v all` to
   try every ProDG version, `-q` for one line). Its docstring lists every check.
   In short: the instructions, every call and data target by address (`@@`), and
   the bytes of strings, constants and tables against the original game (`$$`).
   A `$$` on a constructor's or destructor's vtable load means the vtable's
   words differ: `tools/vtcheck.py UNIT` names each slot that differs (after
   `ninja`). A slot holding the parent's function usually means the
   override's arguments differ from the shared declaration of that slot.
   It prints VERIFIED (exit 0), UNVERIFIED (exit 3: the code matches, but some
   targets could only be checked for consistency, `%%`, because their names
   aren't in `symbols.txt` yet) or differs (exit 1). Only VERIFIED counts as a
   match. objdiff's progress (`build/GNOE78/report.json`) runs in strict mode
   (`functionRelocDiffs=all`) and is the final word.
   - To verify a call to a function nobody has decompiled, don't invent a C++ name
     for it in `symbols.txt`. Give the declaration the original's name:
     `void Init() __asm__("fn_7F0115C4");` or
     `static TUnkX *ms_pSingleton __asm__("lbl_80195874");`. This works on free
     functions, members, virtual functions and static members. Never put it on a
     non-virtual destructor: ProDG then silently drops the destructor call
     (`delete p` only frees, and a local's destructor isn't called); on a
     virtual one, a derived class's destructor fails to compile, and so does
     the destructor of a class that has one as a member. Rename a symbol in `symbols.txt` only once its own
     code shows what it is.
   - A unit's strings and constants only pass objdiff's strict mode once the unit
     owns its `.rodata` range in `splits.txt` and the layout matches.
     AApplication's is `0x800427AC-0x80042C50`. Its strings match the original
     offsets, but the compiled `.rodata` has 4 more bytes before the first vtable
     (GCC aligns vtables to 8, and this range starts 4 bytes past an 8-byte
     boundary). That will have to be solved before the unit can be linked.
   - dtk only splits data where code points, so one object can have several
     labels in `symbols.txt` (`lbl_800E8620` was `g_oTheApp+0x68`). Strict mode
     then fails on a name that differs for the same address. Merge the labels into
     the real object (its size from the compiled object).
5. When it matches, rename the function in `config/GNOE78/symbols.txt` to its mangled
   name with `tools/rename.py OLD NEW` (objdiff pairs functions by name). It refuses a
   name that already exists, and a name that `config/GNOE78/rejected_renames.tsv` lists
   as wrong for that address; add a line there whenever a name turns out wrong. Then `ninja` must still print both `OK`s
   and the progress line counts it. Don't mark a renamed symbol `scope:local`: dtk
   then adds `_ADDRESS` to its name and objdiff can't pair it. The exception is
   the compiler-generated functions that every unit has under the same name
   (`__static_initialization_and_destruction_0`, `_GLOBAL_.I/.D.*`): they must
   stay `scope:local`, or the linker binds every unit's call to one copy.
6. The final `OK` check only tests units marked `Matching` in `configure.py`; the
   others are linked from the original bytes. A unit can be switched to
   `Matching` once all of its code and data match: give it its `.rodata`,
   `.data` and `.bss` ranges in `splits.txt` (split any `symbols.txt` label that
   crosses a range end), then `ninja` must still print both `OK`s, and
   `tools/check_link.py` must find no missing names (Bustin' Out's notes say SN's
   linker resolves a missing symbol to 0 without an error; here it has also
   stopped with exit code 99 and no message, see `docs/prodg_notes.md`). `tools/link_unit.py
   LINK.json` makes these edits (unit rename, ranges, label splits, symbol
   renames, configure.py) from a small JSON file and refuses ranges that
   overlap another unit's; its docstring has the format. Linked units are marked `Matching` in `configure.py`.
   - A unit with no global symbol gets a random `_GLOBAL_.I` name
     (`_GLOBAL_.I.src_game_Unk7F2847A4.cppTf8paa`), so leave that one as `fn_`.
   - Most units' `.rodata` starts with a `"bad_alloc"` string: GCC's `<new>`
     has an inline `bad_alloc::what()`, and the compiler writes its string where
     the header is read. `#include <new>` (`include/new`) first in the unit gives
     it. A source file's `.rodata` then starts at that string and ends before
     the next file's one (8-aligned when the file has a vtable or a `double`, 4
     otherwise; a unit that holds several source files has several). objdiff
     can't pair our unnamed strings with the original's `lbl_` labels, so its
     data percentage for the unit stays low; the `OK` check proves the bytes.
   - 496 units register a Toshi class (a `TClass` object built in the static
     initialiser), and every one starts with `GetClass`, the two create
     functions and the two static `Initialise`/`Deinitialise` functions.
     `TDECLARE_CLASS()` declares them; `TDEFINE_CLASS_NORUNTIME` (create
     functions return `TNULL`) or `TDEFINE_CLASS` (`new` and placement `new`)
     in `include/toshi/TObject.h` define them and the `TClass`.
     `tools/class_units.py [--simple] [UNIT]` lists each unit's class, parent,
     arguments and vtable slots. Only two units are nothing else
     (`game/ANavigatingComponent.cpp`, `game/AParticleEmitStrategy.cpp`, one
     line each); `game/ARandom.cpp` adds a constructor and destructor. The class's vtable is first in
     `.rodata` after `"bad_alloc"`, then its name. The `TClass` constructor's
     version argument is `(major << 16) | minor`: 0x10000 in most classes, also
     0, 0x10001 and 0x20000 (`TObject`). `GetClass` is `const`, as in
     OpenBarnyard (the code can't show it; the mangled names carry it).
     A pure virtual slot holds `__pure_virtual` (`0x80012EBC`).
   - `tools/gen_class_stubs.py` gave 490 of those units a stub source
     (NonMatching; the 26 still left are listed in
     `config/GNOE78/class_stubs.txt`): only the class
     registration, with a placeholder class of the right size, and the
     functions renamed in `symbols.txt`. Their `GetClass`, empty initialise
     functions, `_GLOBAL_.I/.D` and (NORUNTIME) create functions match. When
     you decompile one of those units, replace its stub with real source and
     remove its line from `class_stubs.txt`. A unit with several classes gets
     them all; a non-empty initialise function is only declared. A stub
     also writes the class's destructor when it is `~T() {}` with the vtable
     pointer at 0 (stores its vtable, calls the parent's destructor): then
     the class derives from its parent, and the parent's destructor and the
     class's vtable get their names (a destructor is recognised from its own
     code: it is in the destructor slot of a vtable whose first slot is the
     class's `GetClass`, and stores that vtable). One after the static
     initialiser is inline (`virtual ~T() {}` in the class).
     A runtime class's create functions are written too when they are
     `new T()` and `new (p) T()` calling a constructor of its own: the stub
     declares the constructor with the original's name
     (`T() __asm__("fn_7F05DCF4");`, not renamed) and casts the result to
     `TObject *`. A `li r4, 0x0` before the call is a default argument
     (`T(TINT = 0)`). An `addi r0, r3, N` after it (with a null check)
     means TObject sits at N, after a base class with data: such classes
     derive from an N-byte placeholder base (`TStubBase18`...), then
     TObject (N was 0x18 in most of them, else 0x8, 0x28 or 0x4). `--regen`
     rewrites the existing stubs. Skipped: the
     two units whose create function is in another unit. The static
     initialiser doesn't pass strict mode in any stub: the class names are
     strings, which need the unit's `.rodata` (see above). Limits to fix
     when a stub becomes real source: its vtables have only the slots it
     declares (the destructor's match checks only the vtable's name); its
     `_GLOBAL_.I/.D` names assume `GetClass` is the file's first global
     symbol, which is wrong in units where other functions come first; and
     some `ms_oClass` labels in `symbols.txt` are longer than a `TClass`
     (0x30 bytes) and must be split before the unit is linked (6 left:
     `grep "ms_oClass = .bss" config/GNOE78/symbols.txt | grep -v size:0x30`).
   - A singleton (`TSingleton<T>`, `include/toshi/TSingleton.h`) keeps its
     pointer in a template static member, `_t10TSingleton1Z7ARandom.ms_pSingleton`,
     explicitly set to 0, so in `.sdata`. With `-frepo` it is defined in the
     first unit that uses it, normally the class's own: give that unit its
     4 bytes of `.sdata` and `prodg_cc.py` emits it there.
   - A unit's `.rodata` can hold strings that none of its functions use: they
     come from inline functions in its headers. In the unit with a class's
     vtable, GCC (`-fno-weak`) writes every inline member function of the
     class out of line, and the original linker removed the unused ones,
     leaving their strings (and float constants, which come after the
     static initialiser's). Declare such functions `TSTRIPPED` in the class
     and define them `inline` after it (`game/ALoadTimeProfiler.cpp`, ten
     strings; `game/ASSeqFlag.cpp`, an inline constructor). When other units
     include the class's header, define them in the unit's `.cpp` instead:
     inline definitions in a shared header put their strings into every unit
     that includes it (`game/PPropertyWriter.cpp`).
     `toshi/TObject.cpp` has `"TObject"` before its vtable; a never-emitted
     inline function that uses the string gives that order (the real one is
     unknown).

## Compiler and per-unit notes

See `docs/prodg_notes.md` for GCC 2.95 (ProDG) C++ codegen rules, linker quirks,
and per-unit decompilation findings. Add new unit-specific notes there instead of
expanding this file.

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
- `vmtext.bin` ends with GCC's constructor list (`.ctors`, `0x7F314920`: `-1`, 568
  entries `0x7F006394` to `0x7F2BA634`, `0`) and destructor list (`.dtors`,
  `0x7F315220`: `-1`, 538 entries, `0`). They are data sections in the build.
- The OPCODE code sits inside a `game/` unit (`game/Unk7F246108.cpp`), not in
  `lib/vmtext_libs`, because it comes before the last constructor.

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
