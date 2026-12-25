# ProDG notes: Inlines, `.rodata`, constant pools, `TSTRIPPED`, and `ngcld` linker

Split verbatim from [`docs/archive/prodg_notes.md`](../archive/prodg_notes.md). See [`INDEX.md`](INDEX.md) for the full topic/rule map.

## Inlines, `.rodata`, and `TSTRIPPED`

<!-- archive: L231-L233 -->
- **Out-of-line emission under `-fno-weak`:** In the unit that emits a class's
  vtable, GCC (`-fno-weak`) emits an out-of-line copy of *every* inline member
  function of that class, called or not, even when all call sites are inlined.

<!-- archive: L234-L270 -->
- **Dead-stripped functions and `TSTRIPPED`:** The retail binary was linked with
  SN `ngcld`'s `--strip-unused`, which removed uncalled functions while leaving
  their strings and float constants in `.rodata` (we cannot enable
  `--strip-unused` globally because it alters the rest of the binary).
  - GCC writes strings from *every* inline function it parses into `.rodata`
    even if never emitted, but float constants are only emitted for compiled
    code (deduplicated per function, in order of first use; floats of stripped
    inline functions appear after the static initialiser's).
  - **A constant pooled before its first visible use** (a function that
    matches but whose pool has, say, 0.9 before 255 although 255 is read
    first) comes from a `const TFLOAT` local declared earlier: its
    initialisation pools the constant at the declaration, the uses are
    folded to the same slot, and the code doesn't change. Declare the
    local where the original's slot order puts it (`AWeaponUpgradeList::Tick`:
    `fPulseBase = 0.9f` at the top, `fZero = 0.0f` before the selection
    test; `ProcessCommand`: `fDelay = 0.5f` at the top of its case). A
    non-`const` local changes the code; try a few positions with
    `fncmp --variants`.
  - **A constant pooled in the middle of a call's arguments** (between two
    argument constants, but read only later) comes from an inline function
    that took it as an argument and dropped it: integrate copies a constant
    argument into a pseudo, which pools it at that point, and the unused
    copy (or a compare of two constants) folds away, leaving the code
    unchanged. A `const` local can't sit inside an expression, and a
    precomputed argument moves its load above earlier calls
    (game/GCSaveLoadState.cpp, `MenuWidth(fWidth - 150.0f, 0.0f)`).
  - Declare dead-stripped functions with `TSTRIPPED` (`include/toshi/Defines.h`),
    which places them in `.stripped` so `tools/project.py` drops the code while
    preserving their `.rodata` constants in place.
  - For a class member, declare `TSTRIPPED` inside the class and define it
    `inline` *after* the class (the attribute is ignored on an in-class
    definition). If other units include the header, define the stripped inline
    in the owning `.cpp` instead so its strings don't leak into other units.
  - If a class's create functions zero members inline without leaving float
    constants in `.rodata`, the class had no constructor of its own: wrap the
    zeroed members in a small helper struct with an inline constructor (no
    vtable, so nothing is emitted out of line).

<!-- archive: L271-L280 -->
- **No orphan float constants from constructors:** an explicit constructor
  that sets float defaults (even `TSTRIPPED`) leaves its constants in `.rodata`
  and its code in the object. If the original's `.rodata` has none, give the
  class no constructor of its own and put the defaults in small member structs
  with inline constructors (no vtable): the implicit constructors are inlined
  into the create and Clone functions and nothing is emitted out of line. A
  member struct's constructor and copy constructor also fix the copy order.
  Two members of one struct fold into plain `this+offset` accesses; a
  base-class struct (multiple inheritance) or one struct holding all four does
  not (it adds `addi rX,r30,4`).

<!-- archive: L281-L284 -->
- **Inline function order:** members defined inside a class are emitted
  together per class (destructor, then the others in declaration order) after
  the static initialiser. Defining them `inline` after the class puts all the
  destructors first.

<!-- archive: L285-L289 -->
- **Inline evaluation order:** Inline functions evaluate their arguments before
  their body, so an argument expression can execute before calls inside the
  inlined body. Default arguments of an inline constructor are likewise
  evaluated at the call site before the inlined body (their constants load
  before a base constructor call and stay in `f30`/`f31` across it).

<!-- archive: L290-L300 -->
- **Order of data and strings in a unit:** functions and namespace-scope
  globals with external linkage (non-`const`, or `extern const`) are written as
  they are parsed, each one's strings just before it. `static` and plain
  namespace-scope `const` objects (internal linkage) wait until the end of the
  unit. There GCC writes first the ones compiled code refers to, in declaration
  order, then on a second pass the ones only those objects point to, again in
  declaration order. So a `static const` table that functions use comes before
  the smaller tables it points to, even though they are declared above it.
  Literals are shared within a unit: a string already written is not written
  again. Internal-linkage objects of 8 bytes or less go to `.sdata2`
  (`game/ALevelTable.cpp`, the level table).

<!-- archive: L301-L304 -->
- **`stdarg.h`:** `include/stdarg.h` implements `va_start` as a struct copy,
  which ProDG inlines; GCC's bundled header uses `__builtin_memcpy`, which
  ProDG turns into a `memcpy` call.

<!-- archive: L305-L310 -->
- **An inline function is inlined only into code compiled after it.** In-class
  inline bodies are compiled in the order they are defined: an inline member
  that calls one defined later in the class gets a real `bl` (and an
  out-of-line copy). `TFileLexerUTF8::Token::IsStringType` is defined before
  `~Token` for this reason.

## Codegen, scheduling, and matching idioms

<!-- archive: L530-L533 -->
- **Arrays of local addresses:** `const T *ap[3] = {&a[0], &a[1], &a[2]};`
  is built in a temporary and copied; with static addresses it is loaded
  from `.rodata`. If the original stores each pointer right after filling
  its element, assign them one by one.

<!-- archive: L622-L625 -->
- **Short wide strings:** `static const TWCHAR a[] = { '-', 0 }` (4 bytes) goes
  to small data and is reached with `li rX, sym@sda21`; a `TS16_LITERAL("\000-\000")`
  lands in `.rodata` (`lis`/`addi`), which is what the original has.

<!-- archive: L632-L633 -->
- **An explicit `= TNULL` / `= 0` on a static goes to `.sdata`:** a static
  without an initialiser is `.sbss` (`TGUIWidget::ms_oPropertySet`).

<!-- archive: L749-L755 -->
- **A file whose only `.rodata` is a string table nobody reads** (its own
  `"bad_alloc"` followed by names) is a removed lookup function: a
  `TSTRIPPED` `switch` that returns each string in order gives the same bytes.
  The `switch`'s jump table is emitted with the code (into `.stripped`), not
  into `.rodata`. A new `"bad_alloc"` in `.rodata` always starts a new source
  file, even when the code between two units shows no other sign of a split.

## Linker (`ngcld`), small data, and toolchain quirks

<!-- archive: L841-L858 -->
- **Empty objects with exit 0:** a class defined twice in one compile (a local
  stand-in in a `.cpp` for a class an included header also defines, or two
  headers defining the same class) can make `ngccc` write an object with no
  code at all and exit 0, with no message. `AApplication.cpp` and
  `Unk7F055728.cpp` sat like that unnoticed (NonMatching units can't "get
  worse" from nothing). `tools/prodg_cc.py` now fails when a unit with a code
  range compiles to an empty `.text`. To find the duplicate, preprocess with
  `ngccc -E` and count the `class NAME {` definitions. Through
  `prodg_cc.py`'s fast path (native `gcc -E`, then `cc1plus.exe`) the same
  mistake can instead make `cc1plus` segfault: the build stops with
  `ProDG 3.7 failed:` and no message (seen with two headers both defining
  `AParticleSystemBase`).
  In `tools/prodg_cc.py`'s fast path (native `gcc -E`, then `cc1plus`), the
  same mistake can instead crash `cc1plus` with signal 11 (exit 245 or -11,
  no output) while a plain `ngccc` compile of the file still works:
  `include/game/AParticleSystemTypes.h` crashed `AParticleSystemTypes.cpp` by including
  `game/AParticleSystemBase.h` next to `game/ASplashParticles.h`, which declares the
  same class.

<!-- archive: L859-L863 -->
- **Missing symbols in `ngcld`:** SN's linker can silently resolve a missing
  symbol to `0` or exit with code `99` and no error message after reading all
  objects (e.g. when a symbol is renamed in `symbols.txt` while a `Matching`
  unit still calls its old `__asm__("fn_...")` name). Always run
  `tools/check_link.py` to list missing symbols.

<!-- archive: L864-L867 -->
- **Small data (`r13` / `_SDA_BASE_`):** Globals of 8 bytes or less default to
  `.sdata`/`.sbss`/`.sdata2` (reached through `r13`). For an unknown global in
  `.bss`/`.data` (reached via `lis`/`addi`), declare it as an incomplete type
  (`class TUnkX; extern TUnkX lbl_X;`) so ProDG does not use `r13`.

<!-- archive: L868-L872 -->
- **Unreferenced bytes at the end of a unit's `.bss`:** a placeholder
  `static TUINT8 s_aUnk[N];` recreates them only when N is more than 8 (ProDG
  puts 8 bytes or less in `.sbss`). For 8 or fewer, end the unit's `.bss`
  range before them in `splits.txt` and leave them to dtk's automatic split
  (`game/ANTWorldEntity.cpp`: 8 bytes after `ms_oNameMap`).

<!-- archive: L873-L875 -->
- **Multi-file units:** Original splits end at each `_GLOBAL_.I` function, so a
  single unit can contain multiple original `.cpp` files when some lacked static
  initialisers (each original file generally starts `.rodata` with `"bad_alloc"`).

<!-- archive: L876-L879 -->
- **Truncated ProDG assembly output:** ProDG under `wibo` occasionally truncates
  its temporary assembly output (`FileNotFoundError` on `out_3.7.o` in `fncmp`,
  or `ngcas` crashing on a truncated label). Recompiling clears it; watch out
  for stale `.o` files hiding a missing include or truncated compile.

<!-- archive: L880-L890 -->
- **Compile errors with no message:** Some compile errors make ProDG stop
  writing its output partway through the file, with no message and exit code
  0, so `ninja` reports success. Using a member a header no longer declares
  (in `game/ASkinShaderHAL.cpp`) did it: the object ended inside an earlier
  function, whose symbol had size 0. After changing a shared header, check the
  units that use it with `fncmp` (a function compiled as 0 instructions is the
  sign).
  Defining a class under a name an included header already defines does the
  same (a local `ACollisionModelSet` next to `ACameraCollisionEdge.h` in
  `game/ARenderer.cpp`); rename the local class.

## Naming discipline and C library (`newlib`)

<!-- archive: L992-L992 -->
- **`""` and the error string in `.rodata`:** `TRenderName.h` alone gives `"bad_alloc"`, `""`, `"[ERROR]..."`; `TSkeleton.h` alone gives `"bad_alloc"`, `"[ERROR]..."`; `TSkeleton.h` then `TRenderName.h` gives `"bad_alloc"`, `"[ERROR]..."`, `""`. Match the order of the original's `.rodata`.

<!-- archive: L994-L994 -->
- **A float constant with no code:** a 0.0f (or `""`) before the first function's constants, with no instruction reading it, is a function the linker removed: add a `TSTRIPPED` function that returns it (`Unk7F0873E0Stripped`, `Unk7F08AB2CStripped`).

## A float constant used several times in a constructor

<!-- archive: L1038-L1038 -->
- **`#include <new>` in a unit that only has data:** without it the object has no "bad_alloc" at the start of `.rodata`, and the linked rodata is 8 bytes short (the unit's `.rodata` range starts at the string).

<!-- archive: L1039-L1039 -->
- **Several "bad_alloc" strings in one unit's `.rodata` mean several source files; none before the first function means the first file has no `<new>`.** A unit whose floats come before "bad_alloc" (0x7F1E37D8's first five functions) is a file without `<new>` followed by one with it: split `splits.txt` at the first function of the second file and move `.ctors`/`.dtors` with it.

## Source files merged in one unit, and which headers a file includes

<!-- archive: L1070-L1070 -->
- A unit whose `.rodata` has several `"bad_alloc"` strings is several source files; the code boundaries are found from what the rodata between two `"bad_alloc"`s holds: the float constants are in function order, the vtables come after them (a vtable for a class with all-inline virtuals comes before the constants of its inline members), and a file's own static-initialiser strings come last. A file with only a `"bad_alloc"` has code that needs no data.

<!-- archive: L1071-L1071 -->
- **Every included header can add to `.rodata`**: the `[ERROR] %s is to long...` text and the `TTextureFactoryHAL`/`TTextureResourceHAL` strings come from the stripped inline members of headers (`TSkeleton.h`, `TRenderName.h`, `ANTEntityManager.h`, `TTexture*`...). A linked unit has to include exactly the headers the original file did; check with `build/binutils/powerpc-eabi-objdump -s -j .rodata` on a manual `ngccc` compile before linking. The `[ERROR]` text starts 8-aligned after an empty `""` (one byte at +0xC after `"bad_alloc"`) and 4-aligned (+0xC) otherwise.

<!-- archive: L1072-L1072 -->
- **A second base's vtable**: ProDG reuses the base's own vtable when the derived class overrides nothing from it, and a fresh copy has the subobject offset (e.g. `-0x18`) in slot 0. A local vtable with the base's exact slots and a 0 in slot 0 is an intermediate class; give it one `inline virtual` slot redeclared with the base function's `__asm__` name and no body (game/AAIMoveProbe.cpp, `AMoveProbeFunctor`). Local vtables of classes with only inline virtuals come out in the reverse order of the class declarations.

<!-- archive: L1073-L1073 -->
- **Functions after the static initialiser:** a unit-local helper class (a collision query built on the stack) whose destructor and overrides sit *after* `__static_initialization_and_destruction_0` has only inline virtual functions and no `#pragma interface`. ProDG then writes its vtable and the inline functions as local copies at the end of the unit (destructor first, then the other members), and inlines the destructor (a single vtable store) where a local object goes out of scope. Declaring any virtual non-inline makes it the key function and moves it before the static initialiser (Nicktoons Unite `AFreezeRayFunctor`, game/AProjectileFreezeRay). That includes a virtual redeclared only to give it a base function's `__asm__` name: drop such declarations and let the slot inherit the base's (AProjectileFlare's `AFlareCollisionFunctor`).

<!-- archive: L1074-L1074 -->
- **A class with only inline virtual functions** (`#pragma interface` header + `#pragma implementation "NAME.h"` in one unit): the unit emits the vtable, then the inline members in declaration order. Definitions with `__asm__` labels have to be `inline` outside the class body.

<!-- archive: L1075-L1075 -->
- **A base class that must not emit its own vtable**: don't define its virtuals as `Base::Fn` (that makes the base's vtable appear in `.rodata`). Declare the slots in the derived class (same asm labels) and define them `inline` after it: they are emitted with the derived vtable, in declaration order.

<!-- archive: L1076-L1076 -->
- **A first base class with an inline constructor for the singleton store**: `ms_pSingleton = this` before the vtable pointer store means an empty base (`ACollisionManager2Singleton`).

<!-- archive: L1077-L1078 -->
- **Min of three floats through pointer variables** (`pfY = &v.y; pfZ = &v.z; pfMax = pfY; if (!(*pfY >= *pfZ)) pfMax = pfZ; pfR = &v.x; if (!(*pfR >= *pfMax)) pfR = pfMax;`) gives the original's loads-then-addresses order; the `&v.y`-then-`v.y >= v.z` form makes an `lfsu`.

## Findings from the named animation unit (Unk7F022DFC / ANamedAnimation)

<!-- archive: L1110-L1110 -->
- A **stripped function's `printf` text** sits after the float constants of the functions written before it; keep a `TSTRIPPED` member at the end of the unit and don't include headers with `TSTRIPPED` inline members that add strings (`AAnimationBreakpointSound.h`: an empty string).

## The game's operator delete and include order

<!-- archive: L1115-L1115 -->
- `toshi/TMemory.h` defines the game's global `operator delete` inline (it calls `TFree`). A unit whose destructors free the object (`andi. r0, flag, 1; bl TFree`) must include it: without it the call goes to `__builtin_delete`, which nothing defines (ngcld resolves it to 0; `tools/check_link.py` reports it).

<!-- archive: L1116-L1117 -->
- Include `toshi/TMemory.h` **before** any header whose inline code deletes something. If GCC sees a use of `operator delete` first, it later emits the inline definition as a local out-of-line function `__builtin_delete` at the end of `.text`: the object grows by one function, every later address shifts, and the build fails the `OK` check (game/ALocaleEnumMap.cpp, the locale name table).

## Addends written into data words

- **End-of-array pointer named as the next object:** the stop pointer of a
  static array's constructor loop (`s_aNodes + 0x200`) has the address of the
  next object, so dtk writes `lbl_NEXT` where the compiled object has
  `lbl_ARRAY+SIZE`; the function matches in fncmp but not in strict objdiff.
  Add the `@ha`/`@l` pair to `add_relocations` in `config.yml` with the array
  as target and `addend: 0xSIZE` (AModelLoader's static initialiser).

<!-- archive: L1120-L1120 -->
- ProDG's assembler writes `RELA` relocations and *also* stores the addend in the relocated word of a data section: a static pointer to a string at `.rodata+0xC` holds `0x0000000C` in the object. ngcld uses only the `RELA` addend (the game links the same either way), but dtk's objects of the original hold 0 there, so objdiff counted the bytes as different and code that loads such a pointer (`lwz r0, s_wsz@sda21`) failed the strict report. `tools/prodg_cc.py` now zeroes those words after compiling (`clear_data_addends`, only `R_PPC_ADDR32` in non-code sections, only when the word equals the addend). A full rebuild with it still gives both `OK`s.

<!-- archive: L1121-L1122 -->
- Wide string literals: `L"..."` makes 4-byte characters here. Write them with `TS16_LITERAL("\000a\000b\000")` (the last `\000` and the implicit terminator make the 16-bit null).

## Findings from the GUI system unit (AGUISystem)

<!-- archive: L1129-L1130 -->
- A template's static member that should be a plain defined object in a `-fno-repo` unit (here `TSingleton<AGUISystem>::ms_pSingleton` in `.sdata`) needs an explicit specialisation: `template <> AGUISystem *TSingleton<AGUISystem>::ms_pSingleton = TNULL;`. Without it nothing is emitted.

## Findings from ACalamitous

<!-- archive: L1384-L1384 -->
- **`0.010000001f` in `.rodata`** is `0.1f * 0.1f` folded.

<!-- archive: L1414-L1417 -->
- **dtk misses an `@ha` relocation** when a cross-jumped tail separates it
  from its `@l` (two paths share the `lfs ...@l(r9)`): add it with
  `add_relocations` in `config.yml`.

## Unit boundaries, `.sdata` sizes and string alignment

<!-- archive: L1482-L1487 -->
- **Every unit's `.rodata` starts with `"bad_alloc"`.** A `"bad_alloc"` in a
  gap between two units' `.rodata` marks a unit of its own. ATimmyWeapon's
  first two functions (the "PowerupData" loader) were such a unit
  (game/APowerupDataFile.cpp), and a second `"bad_alloc"` right after it is a
  unit with no code at all (game/Unk8008C860.cpp, which also owns 8 zero
  bytes of `.sdata`).

<!-- archive: L1488-L1490 -->
- **`.sdata` holds objects of up to 8 bytes.** A 12-byte object goes to
  `.data` and the code addresses it with `lis`/`addi`, so an `@sda21`
  access proves the object is at most 8 bytes.

<!-- archive: L1491-L1493 -->
- **The "[ERROR] %s is to long" string after `"bad_alloc"`** is 8-aligned
  (4 zero bytes between) when `toshi/TRenderName.h` is the first header after
  `<new>`; through `toshi/TSkeleton.h` first it is only 4-aligned.

<!-- archive: L1494-L1502 -->
- **Inline members defined in a header leak their strings into every unit
  that includes it.** Define a stripped inline whose strings belong to one
  unit in that unit's `.cpp` (ARibbonParticles's two ribbon strings live in
  APickupSolid.cpp).
  This includes a constructor's member initialisers: `ASSeqActor()
  : m_strUnk8("") {}` in `ANTWorldEntity.h` put an unused `""` into the
  `.rodata` of every includer and shifted four linked units by 8 bytes.
  Declare such a constructor in the class and define it `inline` in the one
  `.cpp` that uses it.

<!-- archive: L1503-L1507 -->
- **Emission order:** a member declared in the class with an inline body is
  emitted after the static initialiser in declaration order, so swap the
  declarations to swap them (APropSwitchTarget). Defining an empty virtual
  out of line early in the `.cpp` emits it there; `inline` after the class
  moves it to the group after the static initialiser (ATimmyWeapon).

<!-- archive: L1508-L1516 -->
- **Copies called, not inlined, and where they land:** a copy constructor
  declared in the class but defined `inline` at the end of the `.cpp`, after
  the functions that copy the struct, is called from them and written after
  the static initialiser. A large implicit constructor (a struct of nine
  sub-structs, 0x478 bytes of code) isn't inlined either and is written
  there too, as `__<len><Name>`. GCC 2.95 also doesn't inline a member into
  an inline function defined before it in the class: put `operator=` before
  a copy constructor written as `{ *this = o; }` to inline both (the message
  box's pieces and background in game/AMessageBoxHudElement.cpp).

<!-- archive: L1517-L1522 -->
- **Small effect classes with their own `"bad_alloc"` block are their own
  units.** Two `"bad_alloc"` blocks in what looked like one unit's `.rodata`
  (AShieldInvulnerability) means two source files: the impact effect
  AInvulnerabilityImpact is game/AInvulnerabilityImpact.cpp. Like the other effect units
  (Unk7F1EDF54, Unk7F1F31EC) it has no `<new>`, and its range starts at its
  own string, after the `"bad_alloc"` and padding.

<!-- archive: L1523-L1525 -->
- **An unowned `"bad_alloc"` + `"[ERROR]"` + TTexture block right before a
  unit's floats belongs to that unit** (Unk7F1E37D8 includes `<new>` and
  `toshi/TTextureFactory.h`; its old "no `<new>`" comment was wrong).

<!-- archive: L1526-L1530 -->
- **`ngcld` exits 99 with no message** when a linked unit defines a function
  under its mangled name while `symbols.txt` still calls it `fn_...`: the
  original-bytes objects still reference the `fn_` name, and
  `tools/check_link.py` doesn't report it. Rename the symbols before linking
  (Unk7F1E37D8's T2Vector `Begin`/`End`).

<!-- archive: L1531-L1539 -->
- **The same silent exit 99 from a false pointer:** dtk reads a word of a
  binary data blob that happens to equal an address inside a unit's
  `.rodata` as a pointer, and makes a label there (APhaseSoldierSummon's
  vtable got `lbl_8009C282`, at an odd offset). Once the unit is linked from
  source no object defines that label. Add the word's address to
  `block_relocations` in `config.yml` and merge the label back into the real
  object in `symbols.txt`. `tools/check_link.py` now reads every object in the
  link (original-bytes ones too) and names such a label.
- **And from an undefined virtual:** a class that declares a virtual it
  never defines (the original's slot holds `__pure_virtual`) makes its
  vtable reference a symbol no object defines. Before linking, list the
  compiled object's undefined names that `symbols.txt` lacks
  (`powerpc-eabi-nm OBJ | awk '$1=="U"'`); declare such a virtual `= 0`
  (`tools/vtcheck.py UNIT` shows the slot). A linked unit's own globals
  (an `.sbss` float) also need the unit's data range, or two objects
  define the label (AUpgradeMenuPanel).

## Findings from the shield, weapon and GUI units

<!-- archive: L1542-L1545 -->
- **A `TSTRIPPED` inline member defined in a class's header still emits its
  float constants in the class's own `.cpp`** (an `AParticle::UpdateAge`
  helper put a `-1.0f` into AParticle.cpp's `.rodata`). A helper inline that
  only one unit uses belongs in that unit's `.cpp` (`static inline`).

## Findings from the projectile, pickup and weapon units (second round)

<!-- archive: L1694-L1703 -->
- **A `const` float defined after its use is loaded, not folded.** A
  namespace-scope `static const TFLOAT` defined above the function is folded
  into a `.rodata` literal; `extern const TFLOAT lbl_X;` above and
  `const TFLOAT lbl_X = 2.0f;` at the end of the file gives the original's
  `lfs fN, lbl_X@sda21(r0)` from `.sdata2` (APickupMega). The unit then owns
  that `.sdata2` word in `splits.txt`. The same holds for an integer
  (`lwz rN, lbl_X@sda21(r0)`: `g_iSaveFileBytes` in game/GCFindFileState.cpp).
  A small `const char` array goes to `.sdata2` with a brace initialiser
  (`{ '7', '8' }`) but to `.rodata` with a string initialiser (`"78"`)
  (game/GCLoadFileState.cpp).

## Findings from the hidden-file splits (AFriendEntity, AAnimationBreakpoint, AFadeTransitionState)

<!-- archive: L1725-L1734 -->
- **Signs that one unit holds more than one source file:** two
  `"bad_alloc"` strings inside one unit's `.rodata`; template instances
  (`__t15T2DynamicVector...`, `T2DList` copies) followed by another class's
  `GetClass` (template instances only come at the end of a file); or a
  vtable/string block whose functions sit in the middle of a range. The
  file before the boundary ends with its template instances; the next one
  starts with its `TDEFINE_CLASS` functions. A file without constants has
  only `"bad_alloc"` (12 bytes, padded to 16) as its `.rodata`, so it
  needs `<new>` but none of the headers that add the `[ERROR]` or HAL
  strings.

<!-- archive: L1740-L1744 -->
- **String pointer tables: `.data` or `.rodata`:** `const TCHAR *const
  a[] = {"x", "y"};` goes to `.rodata` (after the strings), `const TCHAR
  *a[]` (pointers not const) to `.data`. If the original has the table in
  `.data` and its `.rodata` has only the strings, drop the second `const`
  (TGUIElement's `ms_csa...NameStr`, game/TGUIElement.cpp).

<!-- archive: L1745-L1758 -->
- **Where a constant array lands in `.rodata`:** a file `static const TFLOAT a[3]` is
  written at the end of the unit's `.rodata` (after the vtables and the
  static initialiser's constants); a class static member
  (`const TFLOAT AClass::ms_afX[3] = {...};`) is written where it is defined,
  among the functions' constants. Define it after `TDEFINE_CLASS`, or the
  `_GLOBAL_.I/.D` pair takes the array's name (game/APropDoorElectric.cpp).
  A function-local `static const TFLOAT a[4]` is also written in place,
  among the constants of the function that declares it; an array the
  original has between two functions' constants is usually one
  (AGiantClam `GetTurnSettings`, `s_afUnk800667A8`).
  A small one (8 bytes or less) goes to `.sdata2` instead, but ProDG
  still writes an unused copy of its initialiser into `.rodata` among the
  function's constants. If the original reads the table through `r13` and
  has no such copy, it was a file-level `static const` (game/AShrinkAimEffect.cpp).

## Findings from the near-miss pass (TViewport, GetHitVertices, sound banks)

<!-- archive: L1808-L1811 -->
- **`TSTRIPPED inline` functions in a header put their strings in every
  file that includes it** (ATerrainInterface.h's "Database" and
  "POOL_ATerrainInterface"). A file that only needs a class from such a
  header needs the class moved to its own header.

<!-- archive: L1812-L1814 -->
- **Constants of stripped functions:** GCC folds `x * 1.0f`, so a stripped
  stand-in that must leave `1.0f` in `.rodata` should add it (`x + 1.0f`).
  Constants are pooled per function in order of first use.

<!-- archive: L1841-L1841 -->
- **A zero word before a unit whose compiled `.rodata` is only 4-aligned:** the original put game/AEntityShadow's `"bad_alloc"` at 0x8009AA50 after 4 zero bytes, but its object (no doubles, no vtable) compiles 4-aligned, so linked it moved to 0x8009AA4C and every later address shifted. Shrink the previous unit's range to its compiled size (game/AEffectManagers: end 0x8009AA4C) and put `align:4` on the unit's `.rodata` line: dtk keeps the 4 bytes as a gap object. The same goes for `.sdata`: ACheatManager's singleton is followed by an unused zero word, so its range ends at 0x8019569C and AInputDeviceManager's `.sdata` line has `align:4`.
- **Start a unit's `.rodata` range at its `"bad_alloc"`, not at the padding before it:** the string is 8-aligned, so when the unit before ends on a 4-byte boundary there are 4 bytes of padding first. A range that includes them still links byte for byte (the linker aligns the object to 8), but dtk's split of the original then starts 4 bytes earlier than the compiled `.rodata`, and objdiff's strict report pairs every constant 4 bytes off (`toshi/TScheduler.cpp`: the constructor and `Update` at 98-99% until the range moved from 0x800AE264 to 0x800AE268; split the label that crosses the new start with `link_unit.py`'s `split_labels`).

## Findings from the platform units (APropPlatform)

<!-- archive: L2082-L2082 -->
- **Small object in `.sdata2` (or `.sdata`) reached with `lis`/`addi`:** a call that passes an 8-byte table with absolute addressing although the table sits in `.sdata2` or `.sdata` (TGUIWidget's place-mode names) means the table was declared without a size (`extern const T a[];`) where it is used and defined later in the unit. A sized declaration gives `li rN, a@sda21`. Define such tables after the unit's first global function so the `_GLOBAL_.I/.D` names stay the same.

## Struct copies into locals, and loop counters

<!-- archive: L2431-L2434 -->
- **`static const` vs `extern const` arrays in `.rodata`:** a file-scope
  `static const` table is written at the end of the unit's `.rodata` (after
  the class name string); an `extern const` one is written where it is
  defined.

## Findings from AGhostSchedule and AGhostRatSchedule

<!-- archive: L2481-L2484 -->
- **Tables declared before their definition:** external-linkage `const` tables
  declared `extern const T a[];` and defined later are written to `.rodata` in
  definition order before the code's constants, and an 8-byte one lands in
  `.sdata2` but is reached with `lis`/`addi`.

<!-- archive: L2485-L2489 -->
- **4 unreferenced bytes between two linked units' `.bss`:** compiled ProDG
  objects align `.bss` to 4, but dtk treats a 4-byte gap before an 8-aligned
  split as padding and links nothing there. End the first unit's range before
  the gap and add `align:4` to the next unit's `.bss` split line; dtk then
  links the gap as padding. The same worked for a 0xC gap before a
  16-aligned `TMatrix44` (AGUISoundFactory's `ms_oClass`, then AGUISystem's
  `.bss`): `align:16` on the next split did not keep the gap, `align:4` did.

## Findings from AEnemySchedule (schedule slots 16 and 17)

<!-- archive: L2550-L2553 -->
- **`.sdata2` objects, sized or not:** a declaration with a size before the use
  (`extern const TINT a[1];`) gives `li rX, a@sda21`; a declaration without a
  size gives `lis`/`addi`, even for the same section. Both can be defined later
  to fix their order.

<!-- archive: L2554-L2557 -->
- **A 4-byte `.sdata2` object followed by another unit's data:** a "pair"
  whose second word looks like a stray int (`{0x10, 0x37}`) may be a 4-byte
  array followed by the next unit's object. Check who uses the next word.

## An inline function's strings are written where it is defined

<!-- archive: L2628-L2641 -->
A string literal in an inline member function goes into `.rodata` at the
point where the compiler reads the function's definition, even when the
function itself is emitted at the end of the file (an inline virtual that
the unit's vtable needs). So the string's place among the other strings
follows the `#include` order, while the function's place in the code
follows the order of the out-of-class `inline` definitions. Every unit that
includes the header gets the string, used or not. A function-local `static
const` array is likewise written among that function's constants, while a
file-level one is written at the end. This holds for a `static inline`
helper in the `.cpp` that nothing calls: its strings still land where it
is defined (an unused `GetCalamitousBoss()` put `"CalamitousBoss"` ahead
of `RemoveUnusedActors`'s other strings in ASSeqController).

Float literals behave differently: an inline function that is never
emitted still puts its float constants into `.rodata`, but at the **end**
of the unit, after everything else (8 bytes for one `1.0f`). An in-class
`static` helper with `a * 255.0f` in `AGameState.h` grew `.rodata` in every
unit that includes the header, so the build no longer matched. A stripped
stand-in (`TSTRIPPED` inline that nothing calls) must therefore pass no
float literals unless the original's `.rodata` ends with them
(ASBL1SandyEscortState's `UnkPrint("Sandy")`).

## Fixing `.rodata` when a fully matched unit won't link

<!-- archive: L2643-L2647 -->
When every function of a unit verifies but the unit can't link, compare
its sections word by word with the original (relocated words masked) and
look at what is missing, extra, or in another order:

<!-- archive: L2648-L2657 -->
- **The strings after `"bad_alloc"`** come from inline functions in the
  headers, in `#include` order. TRenderName.h writes `""` then
  `"[ERROR] %s is to long..."`; TSkeleton.h writes only the `"[ERROR]"`
  message; TTextureFactory.h writes `"TTextureFactoryHAL"` and
  `"TTextureResourceHAL"`. So `""` before `"[ERROR]"` means TRenderName.h
  came first (APropPlayerTeleport), `"[ERROR]"` before `""` means
  AAnimatableObject.h (TSkeleton.h) came first (Unk7F0C4D80), and missing
  TTexture names mean TTextureFactory.h is missing. A header that pulls
  in `<new>` gives `"bad_alloc"` to a unit whose original has none
  (ACameraHelper had to stop including AApplication.h through ACamera.h).

<!-- archive: L2658-L2660 -->
- **A function-local `static const TCHAR *p = "..."`** goes into `.sdata`,
  and its string is written at the declaration's place among the
  function's strings (ASBL1BoulderChaseState's "Bstart"/"Bend").

<!-- archive: L2661-L2663 -->
- **An unreferenced constant first in the unit** (ACameraHelper's -0.9f)
  also fixes the alignment: a unit whose 8-aligned vtable sits 4 bytes
  after the start begins 4 bytes before its first referenced constant.

<!-- archive: L2664-L2666 -->
- **A second `"bad_alloc"` inside one unit's range** means two source
  files: AShieldBob's impact effect (`game/ABobShieldImpact.cpp`) ends with
  its vtable before AShieldVlad's own `"bad_alloc"`.

<!-- archive: L2667-L2674 -->
- **An out-of-line copy the original lacks**, such as an inline `const`
  member used only by other units, is declared `TSTRIPPED` and defined
  `inline` after the class (APropSnapTo::CanSnap).
  The `TSTRIPPED` copy is still compiled at the end of the file, so its
  float constants land at the end of `.rodata`, after the vtables. When the
  original has nothing there, the helper was not a member: a file-local
  `static inline` function taking the object gives the same inlined code and
  no copy (game/AUpgradeMenuPanel.cpp's resize helper).

<!-- archive: L2675-L2679 -->
- **A header's strings sit where it is included.** When a header's `L""` or
  `[ERROR]` text is in the original's `.rodata` after some functions'
  constants, include that header just before the first function that needs
  it (forward-declare its classes in the other headers if they only hold
  pointers) (game/AUpgradeMenuPanel.cpp and `game/AGUIMenu.h`).

<!-- archive: L2680-L2682 -->
- **An inline destructor in the `.cpp`** is emitted at the end of the
  file; the original's place right after the constructor needs it out of
  line (AFxGlow).

<!-- archive: L2683-L2690 -->
- **A constant that sits too early in a function's pool** was named by an
  inlined call whose use of it then folded away. ProDG inlines at the RTL
  level, so a constant argument gets its pool entry when the call is
  expanded, before `1.0f * 255.0f` folds to a constant; a later use of the
  same value reuses that early entry. Opaque white with a computed alpha
  (`(TINT)(a * 255.0f) | 0xFFFFFF00`) is `MakeColourFromFloats(1.0f, 1.0f,
  1.0f, a)` from `toshi/TColor.h` (AProjectileFlareFalling, AScreenRingEffect,
  whose register choice changed too).

<!-- archive: L2691-L2695 -->
- **A GUI translation changed in place** (`t.m_aVectors[2].y += d`) is
  `t.SetTranslation(t.m_aVectors[2].x, t.m_aVectors[2].y + d)`: the store of
  the unchanged x is dropped, and the register choice and store order of a
  preceding `SetIdentity` follow the original (GCSaveLoadState,
  AInGameQuitScreen, AInGamePlayerScreen).

<!-- archive: L2696-L2698 -->
- **dtk can miss a relocation**: a `lis` whose paired `lfs` sits after a
  branch is left without one, and fncmp shows `~~` on an identical
  instruction. Add it under `add_relocations` in `config.yml` (APropPortal).

<!-- archive: L2699-L2701 -->
- **A missing `toshi/TMemory.h`** makes a deleting destructor call
  `__builtin_delete` instead of `TFree`; fncmp doesn't flag it (`??`), but
  ngcld can't link the unit.

<!-- archive: L2702-L2713 -->
- **Function order:** a one-piece `tools/splitunit.py` spec
  (`{"keep": U, "pieces": [{"name": U, "vm": FIRST_CODE, "ro": [LO, HI]}]}`)
  rewrites a unit with its definitions in original address order, taking
  each declaration along with its first user (`reorder_defs.py` can't handle
  one-line definitions). Add forward declarations where a call now comes
  before its callee (ACalamitous, ABob, AVlad, ACrocker).
  It also moves file-level declarations and constants (e.g. `const TFLOAT`
  in `.sdata2`) up to where they are first needed, and that can change what
  GCC inlines: AParticleEmitter's `fn_7F231638` stopped inlining a template
  `PushBack`. objdiff won't flag this when the function wasn't counted yet,
  so run `fncmp --all -q` before and after a reorder; if a function got
  worse, move only the functions that are out of place by hand.

<!-- archive: L2714-L2717 -->
- **`{0, 0, 0, &_._t15T2DynamicVector1Z..., 0, 0}` before a unit's own
  vtable** is a second template vtable copy, not a cleanup record (see the
  bullet on second copies above): name it in `symbols.txt`
  (AProjectileDoodleBob).

<!-- archive: L2718-L2721 -->
- **Functions after the static initialiser** are inline functions written
  out at the end (small virtuals defined in the class, or `inline` in the
  `.cpp`); their constants come after the vtables. An out-of-line one in
  source order needs `inline` (APlayerEntity, ANTCharEntity). A free
  function used only through its address (a draw callback passed as a
  pointer) works the same way: defined `inline`, it is written after the
  inline virtuals with its constants after the vtable (game/AUpgradeListsPanel's
  `ShakeUpgradeTextCallback`).

<!-- archive: L2722-L2723 -->
- **Deferred inline order** is definition order: the original's search
  callbacks' `Unk1` before a class defined later (APlayerEntity).
- **An implicit constructor counts from its first use.** GCC synthesizes a
  compiler-generated member where it is first needed, so one too big to
  inline (AMessageBoxHudElement's 0x478-byte frame constructor, first used by the
  class's own constructor) is written before an inline defined later in the
  file (the background's copy constructor). The original has them the other
  way round: the constructor was declared and defined `inline` after the
  copy constructor (`AMessageBoxFrame::AMessageBoxFrame() {}` at the end
  of game/AMessageBoxHudElement.cpp); its code is the same.

<!-- archive: L2724-L2726 -->
- **Unreferenced -1.0f (or 0.0f, 1.0f) right before the vtables** is the
  constant of a removed function: a `static TSTRIPPED` stand-in at the end
  of the file gives it (most player and enemy units).

<!-- archive: L2727-L2730 -->
- **A `static const` table** (internal linkage) waits for the end of the
  unit: one the original writes where it is defined is `extern const`
  (ANTCharEntity's trail times), and one written with a function's strings
  is a static of that function (ACalamitous's cage names).

<!-- archive: L2731-L2735 -->
- **An inline getter that converts an int to a float** leaves its
  int-to-float double in the unit that writes the class's vtable even when
  `TSTRIPPED`: define it in its only reader's `.cpp` instead
  (ANTCharEntity::GetMaxHealthFloat in ABarHudElement.cpp).


## Strings of a function the linker dropped

- **A dropped function's strings stay in `.rodata`, where it was defined.**
  TGUIWindow's `.rodata` opens with the focus-map error strings of
  OpenBarnyard's copy constructor (`"TGUIWindow '"`, `"': Source widget
  has no name!"`, ...), before the class name, though this game never
  copies a window and the function is gone. Written back as a `TSTRIPPED`
  copy constructor before `InitialiseClass`, it made the unit's pool match
  word for word and objdiff count three more functions. When a unit's pool
  opens with strings that only a later function uses, look in the
  reference decomps for an earlier function (often a copy constructor or a
  debug dump) that uses them too.
- **A string a dropped function shared with a later one moves to the
  dropped function's place.** String literals are emitted once per unit,
  at their first use, so a literal a dropped function and a kept one both
  use sits with the dropped function's data. Unk7F1D08E0's pool has
  `L"Maximum weapon name width"` and `L"???"` before `Create`'s data,
  though only `UpdateUpgradeBars` (later) still uses `L"???"`; a `TSTRIPPED`
  placeholder returning both, defined before `Create`, matched the pool.

- **A float word ahead of the function's other literals, with its `lis` held
  in a saved register from early on:** a function-local
  `static const TFLOAT s_f = 1000000.0f;`. Its `.rodata` word is written
  where the declaration is, so the word comes before the literals the
  function uses later. The address stays live from that point, so the
  `lis` is kept in a saved register (r27) and the `lfs` comes at the first
  use. Declare it where the original's `lis` first appears. A literal, a
  float local (which goes to f31) and a file-scope static all differ
  (`AFXShaderHAL::Render`).

## A file-static string table

- **A unit's `.data` holds an array of string pointers (`ngcld` exits 99
  with the strings undefined when the unit links):** write it as a
  file-static array in the unit (`static const TCHAR *s_asz[] = {"A", ...};`)
  instead of an `extern` label, and give the unit that `.data` range in
  `splits.txt`. The strings then land in the unit's `.rodata` and the
  pointers in its `.data` (APropWater's water-level names).

## Findings from linking AModelLoader

- **`.bss`/`.sbss` order:** a unit's zero-initialised objects that need
  construction (dynamic initialisation, including an array of a class with
  an empty inline constructor) come first, in definition order, then the
  plain (POD) ones, in definition order: a POD array defined between two
  constructed objects still goes after both. AModelLoader's `.bss` is
  `ms_oClass`, its 100-entry table, its 512 node records, then a 0x20-byte
  POD array.
- **A bare `li r0,N; mtctr; bdnz` loop in the static initialiser** is the
  construction of an N-entry array whose class has an empty inline
  constructor (AModelLoader's 100-entry material table), not a delay loop.
- **A `stw`/`stwu` chain of constant addresses into a `.bss` array in the
  static initialiser** (`addi rX,r13,lbl` or `lis/addi` values, then
  `stwu rX,4(rP)`) is an array whose initializer list GCC 2.95 could not
  emit as data: an array of a class with a constructor
  (`T a[6] = { &x, &y, ... }`, the constructor taking the pointer), or an
  element that is a function call. A pointer array whose elements are all
  addresses (`&x`, casts, static members, aggregates holding references)
  is constant and goes to `.data` instead. TGUIWidget's direction names
  (`lbl_8012E3E0`): `&GetStrNorth()`, ... through inline accessors of the
  pooled strings (their table unit has no destructors, so they are plain
  data, not `TPString8` objects).
- **A 12-byte `.sdata` label:** `.sdata` only takes objects of 8 bytes or
  less, so a 12-byte dtk label there is more than one object. AModelLoader's
  `lbl_80195894` holds two string pointers (its loop reads `i <= 1`) and then
  an unreferenced zero word: an 8-byte array plus a separate 4-byte global.
- **`TSingleton<T>::ms_pSingleton` first in `.sdata`:** the repository's
  chosen instance is written after the unit's own `.sdata` objects. An
  explicit specialisation
  (`template <> T *TSingleton<T>::ms_pSingleton = TNULL;`) is written at its
  definition, so define it before the other `.sdata` objects, and after
  `GetClass` so the static initialiser pair keeps the `GetClass` name.
- **Template copies in the order the original has them:** a `T2DList`
  member written as a plain function or an explicit specialisation in the
  unit is emitted where it is defined. Written as a template member in the
  header, the repository emits it with the other chosen instances after the
  unit's functions, in the order they were first needed (AModelLoader's
  `DeleteAll` and its unnamed `Clear` copy).
  APropStamper linked the same way: its vector's explicit specialisations
  (`T2DynamicVector<AStamperTarget>`, with an `operator==` on the element for
  `Find`) and two stand-in stack functions became header template members
  (`TStack::Count()`/`AtUnsafe()`), and all fell into the original order.
- **An empty inline constructor standing in for an out-of-line one** (`T()
  {}` plus `void Construct() __asm__("__1T")` called in the owner's
  constructor) is emitted out of line too, as a 4-byte `blr` under the
  real constructor's name, so the unit's code comes out longer and won't
  link. Declare the real constructor and destructor (`T(); ~T();`) and let
  the owner construct and destroy the member (APropStamper's collision
  cache).
- **A `.sdata` pointer to one of the unit's strings** is a global defined
  in the unit (`const TWCHAR *g_p = L"...";`, not `extern`): the string is
  written to `.rodata` where the definition stands, between the strings of
  the functions around it. When the unit is switched to `Matching` with the
  pointer only declared, the auto `.sdata` split needs the string's label
  and `tools/check_link.py` reports `needs lbl_8009...` that no object
  defines (game/AWeaponUpgradeList's weapon-name width text and `"???"`, which a
  `TSTRIPPED` stand-in held until then). Give the unit the pointers'
  `.sdata` range.

## Findings of 2026-12-24 (the last near misses)

- When the original's constants have a small positive value before its negative
  one, the source had a named epsilon (`static const TFLOAT fEps = ...;` used as
  `fEps` and `-fEps`): the name writes the positive value first (TMath).
- `memset` followed by field stores in a unit's static initialiser is a
  brace-initialised table of a plain struct with some fields left out
  (ACrocker's `s_aStrafeLines`).
- **The pool's order dates a line that left no code of its own.** A constant
  enters the function's pool when the first expression that uses it is
  expanded, so its place shows between which two statements that expression
  stood. AGUIDisplayContext's DrawTexturePie matched with `1.0f` written in the
  wrong place too, but only a line between the size conversion (its
  `0x43300000` double) and the first `0.5f` gives the original's order. fncmp
  can't see this: run `tools/poolmap.py UNIT` on a function that matches with
  a guessed line.
- **A struct with a class member declared inside a function emits its
  constructor.** GCC writes the implicit constructor of a function-local struct
  that has, say, a `TVector3` in it as a 4-byte `blr` before the function
  (`__Q3...` in `tools/fnorder.py`). Declare the struct outside the function
  (TSkeleton's `TKeyframeLibraryInfo`).

## Which file defines a variable

- **Position:** `.sdata`, `.sdata2` and `.data` follow the link order, so the ranges of the
  files around a variable leave a few candidates, often one.
- **A lone `"bad_alloc"` that no code reads** is a file without code. Look at the string after
  it: twelve such files hold only a settings pointer, its TRB and the TRB's name
  (`game/AGhostData.cpp`), others a table of names (`game/AWeaponNames.cpp`).
- **A constant's own file has its value built into its code,** unless it defines it after the
  use. So a file that loads a constant it could own either isn't its home or defines it at the end.
- **After all files' `.bss` or `.sbss`:** a static class member without a value (a common symbol).
- **A 4-byte zero gap in `.sdata`:** give the next file's split `align:4`, else dtk drops the gap
  and everything after it moves.
- **Function-local `static T s_x = f();`** is a variable followed by its flag (`_.tmp_N`) in `.sbss`.
- **A struct table before the lists it points to in `.rodata`:** both are `static const`; the
  compiler writes the referenced ones first, then those that they refer to (`game/AHitAnimations.cpp`).
- **A wrong starting value doesn't show** while the variable's bytes are linked from the
  original. `tools/layoutcheck.py` finds these once the file has a range.
