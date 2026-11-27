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
     virtual one, a derived class's destructor fails to compile. Rename a symbol in `symbols.txt` only once its own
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
   linker resolves a missing symbol to 0 without an error). Linked units:
   `game/Unk7F2847A4.cpp`, `game/ANavigatingComponent.cpp`,
   `game/AParticleEmitStrategy.cpp`, `game/ARandom.cpp`, `toshi/TObject.cpp`,
   `toshi/TPString8.cpp`, `toshi/TPString16.cpp`, `toshi/T2RedBlackTree.cpp`,
   `toshi/TFreeList.cpp`, `toshi/TApplication.cpp`, `toshi/TBitArray.cpp`,
   `toshi/TDebug.cpp`, `toshi/TDList.cpp`, `toshi/TEvent.cpp`,
   `game/Unk7F28E5DC.cpp`, `toshi/TTask.cpp`, `toshi/TMutexLock.cpp`,
   `toshi/TRandom.cpp`, `toshi/TStringManager.cpp`, `toshi/TTRB.cpp`,
   `toshi/TTSF.cpp`, `game/Unk7F298148.cpp`, `toshi/TTimer.cpp`, `toshi/TUtil.cpp`,
   `toshi/TVector2.cpp`, `toshi/TVector3.cpp`, `toshi/TKernelInterface.cpp`,
   `game/Unk7F299E00.cpp`, `game/Unk7F299EC0.cpp`, `toshi/T2DynamicVector.cpp`,
   `toshi/TGlobalEmitter.cpp`, `toshi/Unk7F28ED54.cpp`, `toshi/THPTimer.cpp`,
   `toshi/TLogFile.cpp`, `toshi/TManagedPtr.cpp`, `toshi/TPile.cpp`,
   `toshi/TPlane.cpp`, `toshi/TProfiler.cpp`, `toshi/T2SList.cpp`,
   `toshi/TFileStream.cpp`, `toshi/TFileManager_GC.cpp`, `toshi/Unk7F2A178C.cpp`,
   `toshi/Unk7F2A1950.cpp`, `toshi/TManagedModel.cpp`,
   `toshi/TIndexFactoryResourceInterface.cpp`,
   `toshi/TIndexPoolResourceInterface.cpp`, `toshi/TRenderContext.cpp`,
   `toshi/TResource.cpp`, `toshi/TTextureResource.cpp`,
   `toshi/TVertexFactoryResourceInterface.cpp`.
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
     (listed in `config/GNOE78/class_stubs.txt`, NonMatching): only the class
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
     means TObject sits at N, after a base class with data: the 193 such
     classes derive from an N-byte placeholder base (`TStubBase18`...),
     then TObject. N is 0x18 in 135 of them, then 0x8, 0x28 and 0x4. `--regen` rewrites the existing stubs. Skipped: the
     two units whose create function is in another unit. The static
     initialiser doesn't pass strict mode in any stub: the class names are
     strings, which need the unit's `.rodata` (see above). Limits to fix
     when a stub becomes real source: its vtables have only the slots it
     declares (the destructor's match checks only the vtable's name); its
     `_GLOBAL_.I/.D` names assume `GetClass` is the file's first global
     symbol, which is wrong in the 76 units where other functions come
     first; and 13 `ms_oClass` labels in `symbols.txt` are longer than a
     `TClass` (0x30 bytes) and must be split before the unit is linked.
   - A singleton (`TSingleton<T>`, `include/toshi/TSingleton.h`) keeps its
     pointer in a template static member, `_t10TSingleton1Z7ARandom.ms_pSingleton`,
     explicitly set to 0, so in `.sdata`. With `-frepo` it is defined in the
     first unit that uses it, normally the class's own: give that unit its
     4 bytes of `.sdata` and `prodg_cc.py` emits it there.
   - A unit's `.rodata` can hold strings that none of its functions use: they
     come from inline functions in its headers, which the compiler writes even
     when it doesn't emit the code. `ALoadTimeProfiler` (`game/Unk7F0063EC.cpp`)
     has ten (`"ALoadTimeProfiler::ProfileBegin: '%s' : '%s'"`...); to match
     its `.rodata` the header needs those inline functions, from their callers.
     `toshi/TObject.cpp` has `"TObject"` before its vtable; a never-emitted
     inline function that uses the string gives that order (the real one is
     unknown).

GCC 2.95 (ProDG) C++ rules seen so far:
- The vtable pointer sits after all the data of the first class with virtual
  functions (`TApplication` has 6 words, so it is at 0x18), not at offset 0. So a
  vtable pointer at 0 means that class has no data (the data is in a derived class),
  and a vtable pointer at 0x1C in a 0x30-byte object means a base class with 0x1C
  bytes. The offset shows in every virtual call and every `delete` through a
  virtual destructor: `lwz r9, 0xNN(rX)`. A class's vtable has one 8-byte entry
  per virtual function (dump it from `build/GNOE78/asm/auto_05_*_rodata.s`); declare
  them all, in order, or the vtable and the destructor's slot come out wrong.
- Mangling: constructor `__12AApplication`, destructor `_._12AApplication`, vtable
  `_vt.12AApplication`, method `Name__12AApplicationFv`, plain `Name__Fv`.
- Destructors take an "in-charge" flag: 2 = destroy only, 3 = destroy and free.
  `delete p;` on a class with a destructor becomes `if (p) p->~T(3)`.
- A file-scope object `AApplication g_oTheApp;` makes GCC emit
  `__static_initialization_and_destruction_0` and `_GLOBAL_.I/.D.<first symbol>`.
- Members are initialized in declaration order; write them in the initializer list,
  one member per word, not as an array loop.
- Parameter types change argument setup order: Nintendo SDK calls matched only with
  the SDK's `u32` parameters, not with pointers.
- Every `new` inlines Toshi's allocator, `fn_7F29D590(size, 0, 0, -1)`, and `delete`
  of a class without a destructor calls its free (`include/toshi/TMemory.h`). The
  size in `li r3, N` must match, so unknown classes need padding to their size.
- Constructors return `this`: `m_p = new T; if (!m_p->Init()) return;` reuses r3.
- An inline destructor `virtual ~T() {}` stores its own vtable pointer and calls the
  base destructor with the in-charge flag; an implicit one doesn't store it.
- A temporary with a destructor (`F(TPString8(...))`) keeps its own stack slot until
  the function ends. One slot reused for several objects means named locals, each in
  its own `{ }` block.
- An inline function evaluates its arguments before its body, so an argument can be
  computed before calls the body makes (Toshi's inline `TObject::IsA(TClass*)`).
- `cmpwi; li rX, 1; bne; li rX, 0` turns a value into 0/1 (`!= 0`, for `bool` and
  `TBOOL` alike). `clrlwi rX, rX, 31` keeps bit 0 (`& 1`); in `IsUnkReady` it came
  from `bool b = true; b &= f(); b &= g();` with `f` and `g` returning `bool`.
- `cror un, eq, lt` before a float branch comes from `<=`, `cror un, eq, gt` from
  `>=` (objdump writes `so` for `un`): `if (!(a <= b)) a = b;` matched,
  `if (a > b)` did not.
- Separate statements storing through a member or global pointer reload it (a store
  might change it); a local pointer or an inline setter keeps it in a register.
- How a function is written changes registers even when the logic is the same:
  `GetUnkD0Flag` matched only as one `return cond ? x : TFALSE;`.
- Template instances (`-frepo`). Each template function exists once in the game,
  as a global function in the first unit in link order that *offers* it; other
  units call that copy. It comes after the unit's ordinary functions and before
  its static initialiser and its classes' inline virtual functions. A unit
  offers an instance when any code it compiles uses it, even an inline function
  that is never emitted. So AApplication (first in link order) holds 21 copies,
  `fn_7F0060D4` to `fn_7F0062E4`, that its own code never calls. The build
  compiles every ProDG unit through `tools/prodg_cc.py`, which redoes the
  original link step: it emits exactly the offered instances whose mangled name
  is a symbol inside the unit's ranges in `symbols.txt`. fncmp compiles the same
  way and also emits the function it compares, so a template function can be
  compared before it is renamed. To match one: write the template in
  `include/toshi/`, with its functions defined outside the class body (defined
  inside, they come after the static initialiser), make the unit use it
  (AApplication's `OfferTemplateInstances`), compare it with fncmp, then rename
  it. `Clear__t15T2DynamicVector1Z8TString8` (`fn_7F0060E8`) is done. Four more
  copies are `T2DynamicVector<X>::Clear()` for element types without a
  destructor (an empty `mtctr`/`bdnz` loop): `fn_7F006150`, `fn_7F0061BC`,
  `fn_7F0061DC`, `fn_7F006264`. Their names need X, which only their callers can
  show. A two-instruction getter (`lwz r3, 8(r3); blr`) matches many functions,
  so a match alone doesn't name it.
- A class whose virtual functions are all inline gets one global copy of
  them, after the static initialiser, and its vtable in `.rodata`, only in
  the unit with `#pragma implementation "HEADER.h"` when the header has
  `#pragma interface` (`toshi/T2GlobalAllocator.h`, emitted by
  `toshi/TMemory.cpp`). They come in the class's declaration order, which can
  differ from the vtable's (the base class's order). Every inline function of
  such a header is emitted there, so keep other inline code out of it.
- `toshi/TMemory.cpp` (0x7F29C358-0x7F29D968, split from
  `game/Unk7F29ACF0.cpp`) is OpenBarnyard's TMemory without dlmalloc; 41 of
  44 functions match (`Alloc`, `CreateMemBlockInPlace` and
  `fn_7F29D2EC`, OpenBarnyard's TestMemIntegrity, don't yet). `TMemory`
  derives from `TSingleton<TMemory>`: the destructor clears the pointer after
  the members are destroyed. `TMutexLock`'s constructor and destructor are
  inline and call the out-of-line `Create` (returns `Lock()`'s result, not
  `this`) and `Destroy` (no in-charge flag).
- `toshi/TPString8.cpp` (0x7F29E2B4-0x7F29F0EC, was `game/Unk7F29E2B4.cpp`)
  is the string pool: `TPooledString8`, `TPString8Pool` (a `T2Map` from the
  text, `include/toshi/T2Map.h` and `T2RedBlackTree.h`), `TPString8` and
  `TPString8Initialiser`, then the map's template copies. All 32 functions
  match and the unit is linked. Found there:
  - An inline function called with a constant argument gets that constant
    in a register set at the start of its inlined body. Inside a loop, when
    the register is used in a later block after a branch, the loop
    optimiser leaves it in the loop; a plain `m_pPtr = TNULL` is moved out
    and takes a saved register. `~TPString8()` matched only as
    `Release(TNULL)` (`Initialise`, `Deinitialise`).
  - `T2Pair` has one constructor, `(const K &, const V & = V())`: a separate
    key-only constructor built the pair through a pointer register.
  - A call to a function that returns a class by value gets a `crclr`
    unless the class has a user-declared copy constructor (the tree's
    `Iterator` needs one). A copy constructor on `T2Pair` also changed the
    stack-slot order of a by-value argument to the original's.
  - Any return type on `TPString8::Create(pool, const char *)` other than
    `void` changes how its callers set up their arguments
    (`AApplication::InitApp`). It returns `this`, so `TPString8.h` shows
    callers `void` and `TPString8.cpp` (`TPSTRING8_CREATE_RETURNS_THIS`)
    the real type; the return type isn't in the mangled name.
  - An inline member function that another inline member uses before its
    own definition in the class body gets an unused local out-of-line copy.
    Define such helpers first (`TPString8::Increment`/`Decrement`).
  - With `-frepo`, a template function is only offered once its callers
    are emitted: rename the outermost instances first (`T2Map::Insert`),
    then the ones they call (`T2RedBlackTree::Insert`).
  - `x ? a : b` can compile with the branches mirrored; try the inverse
    test (`iCmp > 0 ? left : right`). GCC also merges identical tails of
    two branches (cross-jumping): write the shared statements in each.
- `toshi/T2RedBlackTree.cpp` (0x7F29A5A8-0x7F29ACF0, split from the end of
  `game/Unk7F29999C.cpp`) is the generic red-black tree, linked. Its
  `.rodata` is only `"bad_alloc"`; the files before it have little else
  (0x800AE5E8-0x800AE690), so which one is its own can't be seen from the
  bytes. It got 0x800AE684, the last before `game/Unk7F29ACF0.cpp`'s first
  string. `ms_oNil` is built by a second constructor (`fn_7F29A5AC`, called
  with 0) that points the node at itself.
- The old `game/Unk7F28DF4C.cpp` held eight source files, each with its
  `"bad_alloc"` in `.rodata` (0x800AD8D0-0x800AD91C, in this order):
  TApplication (its vtable, no `"bad_alloc"`), TBitArray, TDebug
  (`TDebug_FinalPrintf`, then `"%s"`), `game/Unk7F28E5DC.cpp` (a
  one-callback class), TDList (`TGenericDList::RemoveAll` and
  `TGenericPriList::Insert`, OpenBarnyard's TDList.cpp), TEvent (OpenJPOG's
  `TGenericEmitter`/`TGenericListener`, all out of line) and TFreeList. All
  are linked; the math functions before them (0x7F28DF4C-0x7F28E1AC) are
  still `game/Unk7F28DF4C.cpp`. The list that TThreadManager keeps is a
  `TDList` (`include/toshi/TDList.h`): the out-of-line `RemoveAll` shows it
  isn't OpenBarnyard's inline `T2DList`.
- `toshi/TTask.cpp` (0x7F2965EC-0x7F296B00, split from the end of
  `game/Unk7F295128.cpp`, linked) is OpenBarnyard's TTask: TObject,
  TRefCounted (0x4) and `TNodeTree<TTask>::TNode` (0x8), the state at
  0x1C; the destructor is pure virtual and `IsCreated`/`IsActive`/`IsDying`
  are out of line. The inline `TNodeTree::Remove`
  (`include/toshi/TNodeTree.h`) reads the parent after the count and
  matched only with the final `m_Next` store through a `TNode *`; keep it
  as it is, other units inline it too.
- `toshi/TTimer.cpp` (0x7F296B70-0x7F296ED8, after `toshi/TMutexLock.cpp`,
  both split from `game/Unk7F296B00.cpp`): all 13 functions match and the
  unit is linked. The 16 zero bytes after OnUpdate's `0.0f`
  (0x800AE3DC-0x800AE3EC) are four removed functions' `0.0f` (see
  `TSTRIPPED` below); they are guessed as the four "start" setters of
  OnUpdate's modes. GCC 2.95
  writes each function's float constants (one per value and mode, 8-aligned
  doubles) before the function, in function order. OnUpdate's events
  matched only as temporaries built by an inline constructor
  (`TTimer::Event`): field stores written out shared one `Throw` call.
- `toshi/TScheduler.cpp` (0x7F2955DC-0x7F295EE8, between `toshi/TRandom.cpp`
  and the rest of the old `game/Unk7F295128.cpp`) is OpenBarnyard's
  TScheduler without the delta-time callback, then its template copy of
  `TNodeTree<TTask>::DeleteRecurse`. 11 of 12 functions match;
  `DeleteTaskAtomic` (asm name) differs in one register. Found there:
  `x = a; if (x == b) x = TNULL;` where OpenBarnyard has `?:`; a small
  struct (the tree's `Iterator`) stays on the stack; and the inline
  `TNodeTree` code matched only with `Remove(T *, TBOOL)`, the pointer
  overload, in `DeleteAll`.
- The original was linked with SN ngcld's `--strip-unused`: functions that
  nothing calls are missing from the game, but their float constants and
  strings are still in their file's `.rodata` (TVector2 and TVector3 have
  constants that no function uses; TUtil has `"Changing log file."`,
  OpenBarnyard's `LogSet`). Strings come from a never-emitted inline
  function, but float constants only come with compiled code. Declare such
  a function `TSTRIPPED` (`include/toshi/Defines.h`): it is compiled into
  the section `.stripped`, which `tools/project.py` removes after the
  compile, so only its constants are left, in the right place. What it did
  can't be seen; any code with the same constants in the same order
  (dedup'd per function, in order of first use) is as good. The stripping
  can't be switched on in our link: `--strip-unused` changes the whole
  binary. `toshi/TTimer.cpp`'s extra 16 zero bytes were the same thing.
- `toshi/TUtil.cpp` (0x7F298260-0x7F29869C), `toshi/TVector2.cpp` (to
  0x7F29890C) and `toshi/TVector3.cpp` (to 0x7F298D20) were
  `game/Unk7F298260.cpp` and `game/Unk7F29890C.cpp`; all linked. TUtil is
  OpenBarnyard's without the log file (`LogInitialise` sets both log files
  to TNULL), with `TSingleton<TUtil>` as its base (4 bytes at 0). Found
  there:
  - An uninitialised static array member (`TUtil::s_aiCRC32LUT`) is a
    common symbol, so the linker puts it at the end of `.bss`, away from
    its unit; it needs no `.bss` range.
  - `TUtil::MemSet` must return `void *` (`return memset(...)`): with
    `void`, its callers (`TMemory.cpp`, `game/Unk7F298148.cpp`) schedule
    their argument setup differently.
  - A struct built for a call (`TUtil::LogEvent`) matched only as a plain
    struct filled in field by field: with an inline constructor, the
    first store goes through a register holding the struct's address.
  - The CRC polynomial is kept in a register for the whole loop only when
    it is a local variable (`TUINT32 uiPoly = 0xEDB88320`).
  - TVector2's and TVector3's `Set` must be defined before the
    constructor that uses it: otherwise the static initialiser calls an
    out-of-line copy. Rotate and Abs matched only with separate
    statements in the original's order (`fNewX = ...; y = ...; x = fNewX;`).
- `toshi/TVector4.cpp` (0x7F298D20-0x7F29999C, was `game/Unk7F298D20.cpp`)
  is OpenToshi's (de Blob) out-of-line TVector4. 33 of 34 functions match,
  so it isn't linked: `fn_7F299680` (returns a vector rotated around an
  axis, built with the inline `operator+`/`operator*`) has one more 16-byte
  stack slot that also gets the result (0x18), which no form tried gives.
  Found there: NormaliseXZ/Normalise/NormaliseMag matched only as
  `if`/`else` with one exit (the original merges the last store of both
  branches), and IsEqual only as `if (...) return TTRUE; return TFALSE;`.
  Two removed functions' `1.0f`s need `TSTRIPPED` stand-ins.
- `toshi/TKernelInterface.cpp` (0x7F29999C-0x7F299E00) is OpenJPOG's
  TKernelInterface without the TObject, as a `TSingleton` (its pointer,
  `lbl_8019606C`, is `_t10TSingleton1Z16TKernelInterface.ms_pSingleton`);
  linked. After it come `game/Unk7F299E00.cpp` (an out-of-line
  T2GenericDList), `game/Unk7F299EC0.cpp` (a stack that allocates in
  blocks, with its vector template copies), `toshi/T2DynamicVector.cpp`
  (T2GenericDynamicVector's constructors, Grow and Reallocate out of line),
  all linked, and `game/Unk7F29A52C.cpp` (a free list), whose `.rodata`
  (0x800AE610-0x800AE684) holds two `"bad_alloc"`s and a vtable of 9 pure
  virtual functions of an unknown class (0x800AE620), so it isn't linked.
  Found there:
  - Any inline constructor before a function in the file (even of a class
    nothing uses) changed how GCC laid out `TApplication::Execute`'s loop.
    TKernelInterface.h has some (TDList.h's, through TEvent.h), so
    `TApplication.cpp` declares the kernel itself.
  - `__asm__` can't go on a virtual destructor either: a derived class's
    destructor then fails to compile ("no matching function for call to
    `TDLL::__dt`"). Rename the destructor in `symbols.txt` instead.
  - `TNodeList::IsEmpty` compares nodes (`m_oRoot.m_pNext == &m_oRoot`):
    when the node isn't at the start of T, GCC then checks the pointer for
    TNULL before converting it, as the original does. The list's
    `Iterator` (FindInterface) checks for TNULL in `++`.
  - The string of a never-emitted `static inline` function comes where the
    function is defined, before the next function's float constants.
  - TMath's `Min`/`Max` take references: the values go through stack
    slots (`stw; addi; cmpw; bge; mr; lwz`).
  - `(T *)(a_iStride + (TUINT)p)` gave `add r0, r6, r4`; `p + a_iStride`
    and every other form gave the operands the other way round.
- `toshi/TTRB.cpp` (0x7F296ED8-0x7F297934), `toshi/TTSF.cpp`
  (0x7F297934-0x7F298148) and `game/Unk7F298148.cpp` (to 0x7F298260, a
  global 0xCC-byte object, `lbl_8012EF50`, nothing else uses) were
  `game/Unk7F296ED8.cpp`; one `"bad_alloc"` each (0x800AE478, 0x800AE484,
  0x800AE490). All linked. TTRB and TTSFI are closest to OpenToshi's (de
  Blob): `ProcessForm(TTSFI &, TFORM *)` with an unused form argument (Load
  passes the file's magic), and the hunks in a `switch`. TFile
  (`include/toshi/TFile.h`) has 4 bytes before its vtable pointer. Found
  there:
  - An inline function that returns a comparison (`IsCurrentHunk`) keeps
    the 0/1 value (`xor; subfic; adde; cmpwi`); the same `==` written in
    the `if` is folded into one compare.
  - The byte swap (`SWAP16`, `include/toshi/TTSF.h`) matched only as a
    macro with `(TUINT16)((TUINT16)(TUINT8)x << 8)`: that keeps
    `clrlwi; slwi` apart. Every inline function form, and every other cast,
    gave a merged `rlwinm`.
  - A pointer the caller computes but never uses (`addi r5, ...` before a
    call) is an argument the callee ignores.
  - `TTSFI`'s "TSFL"/"TSFB" are 4-byte arrays in `.sdata2` (the first
    `.sdata2` split); `TTRB`'s default memory functions are in `.sdata`.
  - Loop pointers: indexing the array in each use (`aRelcEntries[i].x`)
    and taking `&hunk` once before the loop (copied into another register
    for the loop) matched; a reference to the element did not.
- The old `game/Unk7F29463C.cpp` (between `toshi/TObject.cpp` and
  `toshi/TRandom.cpp`) held four source files, one `"bad_alloc"` each, in
  alphabetical order: `toshi/TPile.cpp` (OpenJPOG's TPile, the block
  pointers advance in bytes), `toshi/TPlane.cpp` (two copies of
  OpenToshi's `Set` from three points, neither a constructor: neither
  returns `this`), `toshi/TProfiler.cpp` and `toshi/TQuaternion.cpp`
  (OpenToshi's). The first three are linked. Found there:
  - A whole file can be removed by the linker: TProfiler has no code left,
    only its strings and constants (0x800AE058-0x800AE1D0) and one
    pointer to its file name in `.sdata` (0x80196034, which the unit owns).
    A unit with only data links as long as nothing else refers to an
    unnamed part of it: the pointer at 0x80196034 refers to the string, so
    the unit must own that `.sdata` word too (ngcld exits with 99 and
    prints nothing on an undefined symbol). A TSTRIPPED stand-in must not
    call anything: the removed section's call leaves an undefined symbol.
  - Strings in a TSTRIPPED function come out in source order; an empty
    string `""` gives a 4-byte gap of zeros.
  - TQuaternion: 8 of 11 functions and the static initialiser match, so it
    isn't linked. `operator*=` (`fn_7F29499C`) has the original's
    operations but another schedule (no statement or term order tried
    gives it), and both `RotateVector`s (`fn_7F294E88`, `fn_7F294F84`)
    differ in four registers. Slerp matched only with the copies written
    as one member per statement and the tests as `!(a >= b)` and
    `!(a <= b)`; a quaternion built in a local matched only with its
    members stored one by one (`q.x = ...`), not through the inline
    constructor. Its three globals (0x8012EEC0-0x8012EEF0: (0,0,0,1),
    (0,0,1) and (0,0,1,1)) keep their `lbl_` names.
  - `p.x * n.x + p.y * n.y + p.z * n.z` computes `p.y * n.y` first
    (`fmuls`) and then `fmadds` the x term: in `a + b`, GCC evaluates the
    product `b` first.
- `toshi/T2SList.cpp` (0x7F29ACF0-0x7F29AEA0, split from the old
  `game/Unk7F29ACF0.cpp`, linked) is OpenBarnyard's T2GenericSList out of
  line. It has no `.rodata`: it doesn't include `<new>`.
- `toshi/TFile.cpp` (0x7F29AEA0-0x7F29BE50), `toshi/TFileStream.cpp` (to
  0x7F29C090) and `toshi/TFileManager_GC.cpp` (to 0x7F29C358, our name)
  were the rest of `game/Unk7F29ACF0.cpp`, one `"bad_alloc"` each. They
  are OpenBarnyard's TFileManager (a `TSingleton`, the mutex a member at
  0x34), TFileSystem (vtable pointer at 0x20), TFile (4 bytes before its
  vtable pointer; the destructor is the last, pure slot), TFileStream with
  its TRB job, and the GameCube's `TFileManager::Create`/`Destroy`. 44 of
  45 functions match; TFileStream and TFileManager_GC are linked. TFile.cpp
  isn't: `TFile::SimplifyPath` differs only in that GCC's loop pass keeps
  the `"./"` address (`lis`) inside the original's loop and moves it out of
  ours. `ngccc -dL` writes the loop pass's notes to `/tmp/NAME.i.loop`:
  the second pass moves it ("savings 1 ... moved") because our loop has 70
  insns, under the limit (71 or more; each move lowers it by 3). No source
  form tried gives a loop that is bigger then and the same after. Found
  there:
  - Inline functions in a header read before `toshi/TMemory.h` call a
    local out-of-line copy of `operator delete` (`__builtin_delete`):
    include `TMemory.h` first.
  - Vtables of classes defined in one file come out in the reverse order
    of the class definitions.
  - `#pragma interface` on `TFileStream.h` gives the jobs' inline
    destructors one global copy each, in declaration order; it also emits
    the inline constructor, which the original linker removed, so that one
    is declared `TSTRIPPED` in the class and defined inline after it.
  - `TThread` has no destructor (a derived destructor stores no TThread
    vtable) and is 8-aligned (OSThread), so TFileStream's queue is at
    0x330.
  - `delete GetSingleton()->FindFileSystem("mem");` keeps the name's
    temporary until after the delete; a local and `if (p) delete p;`
    destroys it first.
  - One variable reused (SimplifyPath's index for the loop counter, the
    colon and the slash; one length for both strings) changes register
    choice and which equal value CSE keeps (`iLength + 3`).
  - `while (TTRUE) { ... if (p) Signal(); }` matched TFileStream::Main;
    OpenBarnyard's `do { } while` inside it moved `&m_Jobs` out of the loop.
- The old `game/Unk7F2A3C18.cpp` and `game/Unk7F2A4BBC.cpp` (class
  stubs) held five render files, one `"bad_alloc"` each:
  `toshi/TCameraObject.cpp` (0x7F2A3C18-0x7F2A40E0, OpenBarnyard's with
  out-of-line setters and getters; 13 of 15 match, the centre setters
  differ in one register), `toshi/Unk7F2A40E0.cpp` (OpenBarnyard's
  TSceneObject; here `TSceneObject` is another class, a TObject in
  `game/Unk7F2B1AA0.cpp`, so it keeps an address name; 8 of 9 match,
  RenderIfVisible doesn't), `toshi/TManagedModel.cpp`,
  `toshi/TIndexFactoryResourceInterface.cpp` and
  `toshi/TIndexPoolResourceInterface.cpp` (the last three linked; TResource,
  `include/toshi/TResource.h`, has five virtual functions after the
  destructor). Found there:
  - Each file's `.rodata` has `""` and the `"[ERROR] %s is to long..."`
    message after `"bad_alloc"` (so the message is at +0x10, not +0xC as in
    TSkeleton.cpp): `include/toshi/TRenderName.h` has an inline SetName
    with both, OpenBarnyard's TMaterial::SetName plus a TNULL test.
  - Min/Max through references matched as `const T *p = &a; if (!(a >= b))
    p = &b; return *p;` (the first argument preset, `cror; bso`); every
    `?:` form presets the other one.
  - `(1.0f / 180.0f) * PI` is folded one step at a time (0x3C8EFA36);
    `PI / 180.0f` gives 0x3C8EFA35.
  - fncmp compares one function at a time, but the link needs the file's
    function order: TIndexPoolResourceInterface has Create before OnDestroy,
    and in the other order every function verified but both OKs failed.
  - `m_eFlags(0)` in the initialiser list and `m_eFlags = 3;` in the body
    kept the zero in a saved register across the member's constructor
    (TUnk7F2A40E0's constructor).
- `toshi/TStringManager.cpp` (0x7F295EE8-0x7F2965EC, was
  `game/Unk7F295EE8.cpp`, linked): a small class that holds the two string
  pools (`TUnk80196050`, its instance in `lbl_80196050`), then
  TStringManager's wrappers of the C library. Found there:
  - The file's `.rodata` has `"True"`, `"False"` and a 16-bit `"%c"` that
    no function in the game uses; two never-emitted `static inline`
    functions in the .cpp give them.
  - `a ? f() : g()` and `if (a) return f(); return g();` can place the
    two calls the other way round; `String8Copy` matched with `== -1 ?`,
    the compares only with `!= -1 ?`.
  - `String16Length` matched only with a local set in both branches of an
    `if`/`else`; every `return` form copied the argument to another
    register first.
  - newlib's `isupper` (`(_ctype_ + 1)[(unsigned)c] & 1`) needs the
    pointer-sum form, `*(lbl_800B6591 + (TUINT)c)`: plain indexing of the
    array swaps the `lbzx` operands.
- `toshi/TApplication.cpp` (0x7F28E1AC-0x7F28E3DC, split from
  `game/Unk7F28DF4C.cpp`, linked) is OpenJPOG's TApplication without the
  console; the kernel is the global `lbl_8019606C`
  (`include/toshi/TKernelInterface.h`). Found there:
  - GCC 2.95 emits every inline member function of a class with virtual
    functions that the file uses, out of line and global, in the file that
    defines the class's first virtual function. The original has no such
    copy, so TApplication has no inline members; a `static inline` helper
    in the .cpp gives the same code without the copy.
  - GCC 2.95 vtables end with an 8-byte zero entry: TApplication's 5
    functions take 0x30 bytes, not 0x28.
  - `if (!f()) return TFALSE; return TTRUE;` gives `li 0; beq; li 1`, while
    `return f() != TFALSE;` gives `li 1; bne; li 0`.
- `toshi/TFreeList.cpp` (0x7F28E91C-0x7F28EBC8, split from
  `game/Unk7F28DF4C.cpp`, linked) is OpenBarnyard's TFreeList: the
  constructor links each list into `ms_pLastList`. A loop that runs `n - 1`
  times compiled to a `bdnz` (count) loop only as `for (i = 0; i < n - 1; i++)`.
- After it come five files, one `"bad_alloc"` each, all linked:
  `toshi/TGlobalEmitter.cpp` (0x7F28EBC8), `toshi/Unk7F28ED54.cpp` (a
  curve through four points, 0x7F28ED54), `toshi/THPTimer.cpp` (0x7F28EFB8,
  on OSGetTick and the bus clock), `toshi/TLogFile.cpp` (0x7F28F0F4,
  OpenBarnyard's) and `toshi/TManagedPtr.cpp` (0x7F28F4FC, only the
  TClass: every function of the class was left out). Found there:
  - A template's static data member that needs a constructor
    (`TGlobalEmitter<T>::sm_oListeners`, a list) is in the original a
    common symbol, built in the static initialiser behind a counter
    (`if (++__sn... == 1)`, `__sn_t14TGlobalEmitter1Z19TGenericGlobalEvent.sm_oListeners`).
    Only a compile without `-frepo` gives that (with `-frepo` the member is
    a plain object or undefined), so TGlobalEmitter.cpp is compiled with
    `cflags_game_norepo` (configure.py), and fncmp takes `-- -fno-repo`
    for it. Its template function is then global only through an explicit
    instantiation (`template void TGlobalEmitter<X>::Throw(const X &);`).
    The commons need no range: they link to the names in symbols.txt (at
    the end of `.sbss`). game/Unk7F0115C4.cpp has another such list.
  - A class whose only virtual function is pure gets its vtable from an
    out-of-line constructor, here `TSTRIPPED`
    (`TGenericGlobalEvent::TGenericGlobalEvent`).
  - CSE reuses a register that holds an address: a load straight from a
    global (`lwz r0, sym@sda21`) next to `li rX, sym` matched only through
    an inline getter (`m_oRoot.Next()`), and a separate `li` of `this` in
    `~TNode` only through a local (`T *pThis = this`).
  - Call arguments are worked out left to right, so a format string's
    literal comes before the literals in later arguments. TLogFile::Log's
    `""` comes before its format in the original: it is in an inline
    template function (`NotNull`), whose instance is compiled, and its
    strings written, where it is first used. A `""` written in Log is a
    second copy, so Log's other `""` goes through NotNull too.
  - A va_list declared after a buffer comes after it on the stack (Print).
  - `tools/check_link.py` also takes the linker script's symbols
    (`__OSBusClock`), which THPTimer::Update reads.
- `toshi/TPString16.cpp` (0x7F29D968-0x7F29E2B4, was `game/Unk7F29D968.cpp`)
  is the 16-bit pooled strings, linked. Found there:
  - ProDG's `wchar_t` has 4 bytes and there is no `-fshort-wchar`, but the
    game's 16-bit strings have 2-byte characters. Write them as narrow
    literals with a 0 byte before each character,
    `TS16_LITERAL("\000%\000d\000")` (`include/toshi/TPString16.h`). A
    `static const TWCHAR[]` array gives the same bytes, but arrays come after
    every literal in `.rodata`.
  - A `TBOOL` test written as its own statement frees its temporaries' stack
    slots for the rest of the `if` (`Create`); the same test inside the `if`
    keeps them.
  - A header that includes `<new>` (`T2RedBlackTree.h`, so `T2Map.h` and the
    pool headers) adds `"bad_alloc"` to the `.rodata` of every unit that
    includes it: AApplication declares what it needs from them itself.
- `toshi/TString.cpp` (0x7F29F0EC-0x7F2A178C): 99 of 103 functions match
  (the file's top comment lists the four that don't). Found there:
  - The SDK's low-memory globals are symbols placed at fixed addresses
    (`__OSBusClock`, 0x800000F8), so the code reads them with
    `lis rX, 0x8000; lwz rY, 0xf8(rX)`; a constant address compiles to
    `lis; ori; lwz 0`. Declare them without a size
    (`extern "C" TUINT __OSBusClock[];`, so not through r13). dtk only finds
    relocations into sections: such a symbol needs an `ABS:` line in
    `symbols.txt`, an `add_relocations` entry per instruction in
    `config.yml`, and a definition in `config/GNOE78/ldscript.ld` (without
    it ngcld exits with 99 and prints nothing).
  - GCC copies a loop's exit test to the top only when the test has no
    inline call in it.
  - An inline helper evaluates its argument once, before its body:
    TString16's "free with the allocator or TFree" is written out at each
    use (`TSTRING16_FREE`), because the original loads the pointer in
    each branch.
- The next four units (0x7F2A692C-0x7F2A7C78) are five files:
  `toshi/TShader.cpp` (one file, one `"bad_alloc"`, with TShader, TMaterial
  and TMesh; all but `TShaderList::RemoveShader` match), `toshi/TTextureFactory.cpp`
  (all but `Dump` match), `toshi/TTextureResource.cpp` (OpenBarnyard's
  TTexture; linked), `toshi/TTransformObject.cpp` (split from the start of
  the old `game/Unk7F2A73BC.cpp`; all but `GetLocalMatrixImp` and `Push`
  match) and `toshi/TVertexFactoryResourceInterface.cpp` (linked). Found
  there:
  - A class whose virtual functions are all inline (TMesh, and TMaterial's
    PreRender/PostRender) gets them after the static initialiser of the file
    that defines its `GetClass` (the first virtual function, out of line):
    no `#pragma interface` is needed. They come class by class in the
    file's class order, each in its declaration order (TMesh's destructor
    last, as OpenBarnyard declares it).
  - The `""` of TRenderName.h's SetName can hide in the 4 zero bytes after
    `"bad_alloc"`: the texture files' `"[ERROR]..."` is at +0x10, not +0xC.
  - `TNodeList::Iterator` has `~Iterator() {}`, as TQList's (it gave Dump's
    stack layout; TKernelInterface still matches).
  - TVertexStreamFormat's constructor (in a member array) stored both
    fields from one zero register, in field order, only with a local
    `uiZero`; every pair of assignments gave two registers or the other
    order.
  - `TTransformObject::GetTranslation` matched as `?:` (`mode == 2 ? matrix
    : translation`); the `if` form gave the branch the other way round.
  - The renderer's matrix stack's PushNull (`fn_7F2A79F4`, `m_iTop++`) is a
    template copy at the end of TTransformObject's code; it is written as a
    plain member of a made-up `TMatrixStack` (`include/toshi/TTransformObject.h`).
  - RemoveShader's loop starts with a jump to its test and leaves through
    `beqlr`; OpenBarnyard's `bFound` form gives that loop but keeps the
    `bFound` test, and every form without it copies the test to the top.
- The old `game/Unk7F2A4DB4.cpp` held three files: `toshi/TModel.cpp`
  (0x7F2A4DB4-0x7F2A5C84, NonMatching: all but `LoadTRB()` match, which
  differs in the registers of the collision group's address),
  `toshi/TRenderContext.cpp` and `toshi/TResource.cpp` (both linked).
  Found there:
  - Inline virtual functions defined in the class body came out in the
    wrong order after the static initialiser (`~TNullResource`, then
    `TResource::Invalidate`); an `inline` definition at the end of the
    .cpp gave the original's order.
  - TRenderContext's accessors are inline, so they would be emitted in
    TRenderContext.cpp (see TApplication above): the header hides them
    from that file with `#ifndef TOSHI_TRENDERCONTEXT_CPP`.
  - A loop over a member array compiled to the original's signed compare
    (`cmpw`) and forward counter only as
    `do { ...; pIn++; } while ((TINT)pIn <= (TINT)&arr[N - 1]);`.
  - `new T[n]` calls `__builtin_vec_new` unless `operator new[]` is
    declared: `include/toshi/TMemory.h` has inline `new[]`/`delete[]`.
  - T2DynamicVector template copies for element types defined in the unit
    are written as ordinary members with asm names (the template names
    need the real type names). `Erase` matched only with the two indices
    copied into locals first, as in OpenBarnyard; a `TPString8` member set
    to null needs `strName(TNULL)` in the initialiser list, not a store in
    the body.
- The scheduler reorders independent stores, so the source order of a run of
  stores isn't the emitted order; try orders (a small script that permutes
  lines and runs fncmp -q finds it fast). A store that is overwritten later
  in the function is scheduled first, so keep "redundant" stores the
  original has (GetMemInfo's second `m_uiLargestHole = 0`).
- Address arithmetic shape matters: `(TUINT)p + size + 0xC` gives
  `add; addi`, an inline returning `(void *)((TUINT)this + 0xC)` then
  `+ size` in a second statement gives `addi; add` on the same register.
- Toshi's `T2DynamicVector<T>` here has a virtual destructor (unlike
  OpenBarnyard's): the vtable pointer is at 0x14 and the object is 0x18 bytes.
- Globals of 8 bytes or less are reached through r13 (small data). For an unknown
  global in `.bss`/`.data` (reached with `lis`/`addi`), declare an incomplete type
  (`class TUnkX; extern TUnkX lbl_X;`) so the compiler doesn't use r13.
- Toshi compares its `TBOOL`s with `== TTRUE` (`cmpwi rX, 1`), not plain `if (b)`
  (`cmpwi rX, 0`). GCC may keep such a test in a saved condition register across
  calls (`cmpwi cr4, ...`, with `mfcr`/`mtcrf` in the prologue and epilogue).
- A constructor `T(const T &, T2Allocator * = TNULL)` is the copy constructor:
  returning a `TString8` by value calls it (`fn(ret, &local, 0)`), not a plain copy.
  The default arguments matter.
- Which side of a comparison a variable is on changes the `cmpw` operand order:
  `a_iSize > iLen` and `iLen < a_iSize` compile differently. The shape of an `if`
  can matter too when a branch loads or calls something: `TString8::GetString`
  matched only as `if (!IsIndexValid(i)) return TNULL; return &m_pBuffer[i];`, not
  as `?:` (for plain values the two forms give the same code).
- `include/stdarg.h` has `va_start` as a struct copy, which ProDG inlines; GCC's
  own header uses `__builtin_memcpy`, which ProDG turns into a `memcpy` call.
- A unit can hold several of the original source files (units end at each
  `_GLOBAL_.I` function, and not every file has one). `toshi/TString.cpp` holds
  `TPString8` pool code, the 16-bit string, `TString8` and OS thread wrappers.
- Name a function from its own code, never from what a caller seems to want:
  `strchr` and `strstr` were once named the wrong way round from the two
  `TString8::Find` overloads, which were swapped as well, and every check passed
  because both sides agreed. For an overload pair (`Find(char)` and
  `Find(const char *)`, `operator[]` and `operator[] const`), check the function's
  own code and at least one caller's arguments or use of the result (a string
  pointer or a character; a store through the result means non-const).
- Name a C library function only from a byte-for-byte match with compiled
  newlib 1.8.2 source (SN's C library; a copy is in the Lego Star Wars decomp,
  `src/sn/libc`), or from a written explanation of its own code.
  `tools/libc_match.py [--apply] [string ctype ...]` compiles the newlib source in
  `/root/tools/newlib/src/newlib-1.8.2` and lists every function in `main.dol` that
  matches exactly one newlib function. `memchr`, `memcmp`, `memcpy`, `memmove`,
  `memset`, `strcat`, `strchr`, `strcmp`, `strcpy`, `strlen`, `strncmp`, `strncpy`
  and `strstr` match; `stricmp` is SN's own and doesn't. ProDG's `size_t` is
  `unsigned int`: with `unsigned long`, `memchr`, `memcmp` and `memset` compile
  differently. Run it again after a rebuild: a match that calls an
  unnamed function (`strcat` calls `strcpy`) only verifies once that one is named.
- `toshi/TSkeleton.cpp` (0x7F2A1A50-0x7F2A3C18, split from
  `game/Unk7F2A178C.cpp` after `toshi/Unk7F2A178C.cpp`, the 16-bit
  case-insensitive compares and `_itoa`, and `toshi/Unk7F2A1950.cpp`, the
  OS heap setup and GCInit) is OpenBarnyard's TKeyframeLibrary, TSkeleton
  and TAnimation code. 34 of 41 functions match; the file's own fncmp list
  shows which don't (`UpdateState`, `fn_7F2A2D4C`, isn't written). Found there:
  - `TQList<T>::Iterator` (`include/toshi/TQList.h`) gets the original's
    stack layout (4-byte slots, the iterator kept in memory, a direct
    compare) only with a user-declared `~Iterator() {}` and no copy
    constructor. A copy constructor gives 8-aligned slots; neither keeps it in
    registers. A loop that names its end (`it = Begin(), end = End(); it !=
    end`) compares directly; `it != End()` in the test keeps a 0/1 value.
  - A loop's variables keep their stack slots to the end of the function. Two
    loops share slots (GetAnimation) only when each is in its own `{ }`.
  - A post-increment that returns the old iterator takes a stack slot even
    when the result isn't used, so statement increments are prefix `++it`
    (`void`); AddAnimationFull's frame size matched only with
    `pAnimation = it++` and `it++` in its loop.
  - A static member of a class with constructors that the original has in
    `.data` (`ms_vTranslationScale`) is defined as a plain struct with the
    member's asm name, or the static initialiser builds it.
  - The `_GLOBAL_.I` name comes from the file's first initialised global
    definition, data too: that struct is defined after `fn_7F2A1A50`.
  - A name test that keeps its 0/1 value (then `== TTRUE`) is an inline
    member `len == n ? Compare(...) == 0 : TFALSE` (`&&` gives other code),
    and the length comes from `String8Length` before the stored length is read.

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
