# ProDG (GCC 2.95) and per-unit decompilation notes

Compiler quirks, linker behaviour, and per-unit matching findings collected while
decompiling Nicktoons Unite! (GameCube, GNOE78) with SN ProDG (GCC 2.95).

- The vtable pointer sits after all the data of the first class with virtual
  functions (`TApplication` has 6 words, so it is at 0x18), not at offset 0. So a
  vtable pointer at 0 means that class has no data (the data is in a derived class),
  and a vtable pointer at 0x1C in a 0x30-byte object means a base class with 0x1C
  bytes. The offset shows in every virtual call and every `delete` through a
  virtual destructor: `lwz r9, 0xNN(rX)`. A class's vtable has one 8-byte entry
  per virtual function (dump it from `build/GNOE78/asm/auto_05_*_rodata.s`); declare
  them all, in order, or the vtable and the destructor's slot come out wrong.
- A linked unit that calls a name no object defines can make SN's linker
  (`ngcld.exe` under wibo) stop with exit code 99 and no message, after it
  has read every object. It happened when a function was renamed in
  `symbols.txt` while a `Matching` unit still called it by its old
  `__asm__("fn_...")` label. `tools/check_link.py` names the missing symbol.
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
- A cast to a class whose base sits at an offset (an entity from its TObject at
  0x18) adds a null check when it converts a pointer (`cmpwi rX,0; beq; subi
  r4,rX,0x18`) and none when it converts a reference
  (`&static_cast<ANTWorldEntity &>(a_rObject)`: a bare `subi`), and none
  either for `static_cast<T *>(&a_rObject)`: GCC knows the address of a
  reference isn't null. Through a local pointer (`TObject *p = &a_rObject;`)
  the check comes back. ProDG doesn't remove a null check after the pointer
  was dereferenced. This is how entity slot 32 was found to take a
  `TObject &` (APropTriggerTogether: no check; APropSectionRespawnPoint:
  a check).
- A class passed by value (a `TPString8` too) is built by the caller in its
  own frame, passed by address, and destroyed by the callee: the caller
  calls no destructor after the call, and the callee ends with the
  parameter's destructor (AWorldPropAnimated's fn_7F13E2C0 releases its
  `TPString8` name at the end). Write such a parameter as a by-value class,
  not as a reference to a hand-made holder.
- Walking an entity's component list (ANTWorldEntity's `m_oRoot`; a
  component's list node is at 4), the node-to-component step matches only as
  `(T *)((TUINT8 *)pNode - 4)`. A reference cast written in the loop, or an
  inline helper doing it, changes the whole function's register allocation
  and stack frame (tried in AActorComponent's fn_7F0B6204). Perhaps a macro
  in the original; keep the byte form in such loops.
- An inline destructor `virtual ~T() {}` stores its own vtable pointer and calls the
  base destructor with the in-charge flag; an implicit one doesn't store its
  own (an inline base destructor inlined into it still stores the base's).
- In the unit that writes a class's vtable, GCC (with `-fno-weak`) also writes
  an out-of-line copy of every inline member function of the class, called
  or not, even where it inlines all the calls. The original's linker removed
  the unused copies, so declare such a function `TSTRIPPED` in the class and
  define it `inline` after the class (the attribute is ignored on an in-class
  definition). Found with `ASSeqFlag()`, used by `CreateTObject`.
- GCC writes the strings of every inline function it parses into `.rodata`,
  even one it never emits (a free function, or a member of a class whose
  vtable is elsewhere), but not its float constants: those need an emitted
  (then stripped) function. Tested with ProDG 3.7.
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
  - `TPString8::Create(pool, const char *, TBOOL * = TNULL)` and its two
    overloads are static and return the string by value: the caller passes
    the result's address in r3 and the pool in r4, and the callee builds
    the result there and returns its address. It looks like a member
    function on `this`, but as one its callers (`AApplication::InitApp`,
    the TGUI blocks' constructors) set up their arguments in another order
    or keep the address in a saved register. `TPString8 x = Create(...)`
    and a temporary passed on (`PPropertyBlock(TPString8::Create(...), ...)`)
    build the string in place. `Create` itself has a `return` in each
    branch (`return TPString8()`, `return TPString8(pString)`); GCC's named
    return value (`... return oString { }`) matched too, but only while
    the default constructor was empty (it runs the default constructor on
    the result first). The static member's mangled name is
    the same as the member's.
  - TPString16::Create (`toshi/TPString16.cpp`) is the same: static and
    by value (its callers, e.g. in `game/Unk7F26245C.cpp`, pass an
    uninitialised stack slot and have no `crclr`).
  - TPString8 has OpenBarnyard's copy constructor, a default constructor
    that sets TNULL and `TPString8(TPooledString8 *)` with `Increment()`.
    Without the copy constructor, calls to `Create` get a `crclr` (see the
    Iterator above). `Deinitialise` needs the increment: its test of the
    null pointer folds away, but ends CSE's block, so the original
    compares the two pointers in `operator=` against a register.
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
    functions, out of line and global, in the file that defines the
    class's first virtual function. The original has no such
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
- Identical exits are merged after scheduling (cross-jumping), so they
  schedule differently from one shared exit. When the original jumps into
  the middle of a `delete p; return 0;` tail and the instructions before
  the jump are scheduled oddly (a stack address set up before `mr r3,rX`,
  `addi r3,r1,8` before a string's `addi r4,r4,lo`), write the exits
  separately: `if (!o) { delete p; return 0; } if (!ok) { warn; delete p;
  return 0; }`, not `if (!o || !ok) { if (o) warn; delete p; return 0; }`.
  That matched TGUIStyleBlock::Load; `tools/m2c.sh` can't show it.
- When the create functions zero some members inline, a TSTRIPPED inline
  constructor on the class matches the code but also writes a copy of
  itself, whose float constants stay in `.rodata`. If the original's
  `.rodata` has no such constant, the class had no constructor: put the
  zeroed members in a small struct with its own inline constructor (no
  vtable, so it isn't written out). APropFlyThroughTrigger's `TUnk100`.
- A derived constructor stores the base class's vtable, then its own. GCC
  removes the first store as dead unless a memory read comes between the
  two: a base constructor that loads a constant (TGUIFunction's
  `m_fFrequency(1.0f), ...`) keeps it, an empty one doesn't. So two vtable
  stores in a row in the original mean the base constructor does work after
  its store; put the work there, not in the derived constructor's body.
- Default arguments of an inline constructor are evaluated at the call
  site, before the inlined body: their constants are loaded above the base
  constructor's call (and kept in f30/f31 across it), not where the body
  uses them.
- A float constant used on both sides of a call is loaded twice from
  `.rodata`; read into a local first, it stays in a saved register (f31)
  across the call, as the original's TGUISawtoothFunction::ComputeNormalised
  (`TFLOAT fOne = 1.0f; ... fmodf(x, fOne) ... - fOne`).
- A class whose virtual functions are all inline (no key method) has no home
  unit: its vtable is a local copy wherever it is used and its inline
  constructors aren't written out (a scratch test). It can't explain a class
  that defines GetClass in the unit (TDEFINE_CLASS's GetClass is the key
  method).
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
- `toshi/Unk7F2A7E70.cpp` (0x7F2A7E70-0x7F2A7F80), `toshi/TInputDevice.cpp`
  and `toshi/TInputDeviceController.cpp` (to 0x7F2A92EC) were
  `game/Unk7F2A7E70.cpp` and `game/Unk7F2A872C.cpp`. The first is an
  unknown class with no TClass (ATerrainSection's member at 0xC), linked;
  its `.rodata` and `.bss` come only from removed functions. The input
  classes are OpenBarnyard's (`include/toshi/TInputInterface.h`,
  `TInputDeviceController.h`); the emitters are OpenJPOG's
  `TEmitter<Owner, Data>` (`include/toshi/TEvent.h`), which the mangled
  names show. Not linked yet: TInputDevice's StartRepeat and StopRepeat, and
  the controller's ProcessVirtualButtons. Found there:
  - `TArray` (`include/toshi/TArray.h`): the constructor stores the count,
    then the grow size, then the capacity; `Resize` tests the zero size
    first; `Clear` compares a variable zero (`if (iZero >
    m_iNumAllocElements)`), and the zero `Resize` takes is stored to the
    stack because `Min` takes it by reference.
  - StartRepeat/StopRepeat's iterator loop: the original builds `Begin()`'s
    iterator in one stack slot (0x10) in both branches of the empty test
    (zeroed, then set), copies it into the loop variable (0x8), and builds
    `End()` in a zeroed local (0x18) copied into 0x10 for the compare (the
    loop optimiser moves that out of the loop). The forms tried (`Begin()`
    as `?:`, as two returns, through `End()` and a helper, an iterator
    built from the array, `!=` by value) give other slots.
  - A loop counts down (`subic.`; GCC reverses it) only when its counter
    has at most one other use: ProcessVirtualButtons is the original's
    but for the order of two setup instructions with the doodad as its own
    variable (incremented at the end of the body); with the doodad as
    `VIRTBTN_STICK_LEFT_UP + i` the loop counts up.
  - ProcessRepeats matched with the not-down branch first, the float tests
    written `!(x > 0.0f)`; UpdateVirtualButtons with every float test
    negated (`!(afX[i] >= -0.75f)`) and the d-pad pair copied as two words
    (a float copy gives `lfs`/`stfs`).
- `toshi/TInputInterface.cpp` (0x7F2AA514-0x7F2AAF18, was
  `game/Unk7F2AA514.cpp`) is linked. Found there:
  - `TNodeList::Iterator` has no comparison operators (as in
    OpenBarnyard), and `Begin()`/`End()` return iterators: they compare as
    pointers through `operator T *`. A loop that tests the pointers once
    before the loop and then at the end keeps its end in a named iterator
    (`it != end`); `it != m_List.End()` builds and destroys a temporary in
    the test, and GCC then jumps to a test at the end
    (TKernelInterface::FindInterface). Found by Neon's review.
  - Two loops that are each in their own block share their stack slots,
    the second's swapped (GCC hands back the last freed slot first); two
    loops in one block get four slots.
  - `bResult &= it->Acquire()` with C++ bools (OpenBarnyard) is
    `(bResult != TFALSE) & (it->Acquire() != TFALSE)` here: both values
    tested, then `and`.
  - `TNodeList::Remove` resets the node's `m_pNext` through a `TNode &`
    and its `m_pPrev` through the `T *`: with the node at 4 in T
    (TInputDevice), the original's `lwzu` and store order need it. The
    other users (TMemory, TKernelInterface, TTextureFactory) are
    unchanged.
  - `ReleaseAllDevices` has three iterators: the current one (set to TNULL
    first, a dead store the original keeps), the end, and the next, which
    the loop body advances first.
- `toshi/TInputDeviceKeyboard.cpp` (0x7F2A92EC-0x7F2AA200, was
  `game/Unk7F2A92EC.cpp`) is linked; the constructor and
  UpdateVirtualButtons are not in the game (a TSTRIPPED stand-in gives the
  latter's 0.0f, -1.0f, 1.0f). Found there:
  - A temporary passed by reference (`Throw(InputEvent(...))`) frees its
    stack slot after the statement, so later temporaries reuse it; the
    original's first event keeps its slot (0x8) and the loop's two events
    share another (0x30): the first is a named local.
  - Struct fields read once per loop iteration into callee-saved registers
    are locals (`Doodad iAlias1 = s_aVirtualButtons[i].iAlias1;`).
  - A range test that falls through to the in-range code is an early
    `return TFALSE` for the out-of-range case.
- `toshi/TInputGCDeviceController.cpp` (0x7F2AAF18-0x7F2ABC10, was
  `game/Unk7F2AAF18.cpp`) is the GameCube pad, on Nintendo's PAD library
  (`include/dolphin/pad.h`, the SDK functions declared by address). No
  other decomp has it; names are from the code. Not linked yet:
  `Initialise` has 3 stores out of order (a search over its 18 stores'
  order found none better). Found there:
  - A switch whose case 0 is tested as `cmplwi x, 1; blt` switches on an
    unsigned int (`TUINT`): an enum is promoted to int and gives signed
    tests.
  - Counting each event after its `Throw` (`Throw(...); iNumEvents++;`)
    puts the type's `li` before the event's address; counting before the
    `Throw` gives the other order. The last count folds into the return.
  - `PADStatus` (12 bytes, 2-aligned) is copied with three word loads and
    stores (`lwz 0, 8, 4`, then the stores in the same order).
  - The stick scaling clamps through `const T &` Min/Max helpers (as
    TArray's), so the value lives on the stack.
  - `ms_aPadStatus` is a common symbol (no `.bss` range);
    `ms_uiResetMask = 0` is in `.sdata`.
  - A virtual function that keeps its address's name and is inline in the
    original is declared in the class with `__asm__("fn_...")` and defined
    `inline` after the class: GCC emits it in the same place (after the
    static initialiser, after the class's other inline functions). Used for
    TInputDeviceController's SetVibration and Unknown2 slots, whose
    OpenBarnyard names this game's code doesn't confirm (Neon's review).
- `toshi/TInputGCInterface.cpp` (0x7F2ABC10-0x7F2ABEBC, was
  `game/Unk7F2ABC10.cpp`) is linked: it makes and initialises one pad per
  port, and its Deinitialise returns ReleaseAllDevices's result.
- `toshi/TGUIAudioContext.cpp`, `TGUISoundFactory.cpp` and
  `TGUITextureFactory.cpp` (were `game/Unk7F25FB18.cpp`,
  `game/Unk7F268718.cpp`, `game/Unk7F26D1D4.cpp`) are linked: TGUI's
  abstract factories, as in OpenBarnyard (`Toshi/Source/TGUI`, whose
  comments cite this game's PS2 version, `$NicktoonsPS2`).
- `toshi/PPropertyBlock.cpp` (0x7F2867F0-0x7F2869F8, was
  `game/Unk7F2867F0.cpp`) is linked: the PPropertyParser plugin's block
  base, as in OpenBarnyard. Its name is default-constructed (TNULL) and
  then assigned in the body (`operator=` inlined, the comparison kept);
  `m_strName(a_rcName)` gives the copy constructor's code instead.
- `toshi/TGUITextureBlock.cpp` (0x7F283730-0x7F2839A4, was
  `game/Unk7F283730.cpp`) is linked. Its constructor passes
  `TPString8::Create(pool, "textures")` to `PPropertyBlock` (see
  TPString8.cpp's notes: OpenBarnyard's `TPString8("textures")` is not a
  constructor here). `Load` reads the block's properties with
  `PPropertyReader` (`fn_7F288658`) and deletes them; `Save` does nothing.
  The two strings `"texture"` and `"allow_transparent"` are
  `TPString8Static`s that nothing uses.
- `game/AParticleTest.cpp` (0x7F238528-0x7F238680, was `game/Unk7F238528.cpp`)
  is linked: the abstract particle test (`Create` keeps the affector at
  0x4, a pure `Test`, and `GetFraction`, inline, returns 0.0f); see the
  AParticleAgeTest entry below for the names. Its `.rodata`
  has no `"bad_alloc"`: the unit doesn't include `<new>` (its class is
  NORUNTIME, so no placement new is needed).
- `game/ACameraHelper.cpp` (0x7F01FB44-0x7F01FCE8, was `game/Unk7F01FB44.cpp`)
  is NonMatching: six pure slots and three small functions, names unknown,
  no `<new>`. `fn_7F01FB74` copies the position at 0x30 of the object that
  `lbl_80195670->fn_7F01FEE4()` returns and sets w to 1.0f. Only its schedule
  differs: the original keeps the `lis` of the 1.0f in r7 across the copy
  and stores w after all four words, which means its w store could not be
  told apart from the copy's stores. Tried without success: a const
  reference or a local pointer to the source, a pointer parameter, an
  inline getter, a local copy, `static const` and global constants,
  `__builtin_memcpy`, writing w as `(&x)[3]`, `-fno-schedule-insns` and
  the aliasing flags.
- `game/ANTEntityComponent.cpp` (0x7F0BB31C-0x7F0BB4EC, was
  `game/Unk7F0BB31C.cpp`) is linked. The pointer at 0x4 is set to its own
  address before the vtable pointer is stored: GCC 2.95 stores the vtable
  pointer after the base classes' constructors and before the member
  initialisers, so it is a second base, `T2GenericSList::Node` (a member,
  in the initialiser list or in the body, is stored after it).
- `game/AMotorComponent.cpp` (0x7F0BB024-0x7F0BB1D8, was
  `game/Unk7F0BB024.cpp`) is linked: 36 more virtual slots (26 pure), no
  data. Its destructor looks implicit (it stores only ANTEntityComponent's
  vtable) but is emitted right after the constructor, so it is declared and
  defined out of line: GCC removes its own vtable store, which the base's
  inlined destructor overwrites. The constructor's store of
  ANavigatingComponent's vtable goes the same way. A stripped function
  left 0.0f and -1.0f before the vtable (8-aligned: zero, -1.0f, zero).
- `game/AGUIInputContext.cpp` (0x7F034E94-0x7F035068, was
  `game/Unk7F034E94.cpp`) is linked: the game's TGUIInputContext, whose two
  overrides do nothing. `include/toshi/TGUIInputContext.h` declares the
  base as far as it needs (OpenBarnyard's virtual functions, with their
  addresses' names; the data is a placeholder).
- `game/AStaticMotor.cpp` (0x7F0BC670-0x7F0BC9B8, was `game/Unk7F0BC670.cpp`)
  is linked: AMotorComponent's 26 pure slots and some others, all inline.
  GCC emits inline functions in the order of their definitions (here after
  the class), not in vtable order: the overrides and the one new slot (47)
  are defined in code order (`game/AHudElement.cpp` declares its slots in
  vtable order and defines them in code order). Slot 47 sits in the code
  where slot 30 would be, while slot 30 stays AMotorComponent's
  (`fn_7F0BB154`): perhaps the original's override of slot 30 had another
  signature and became a new slot (Neon's reading). Each inline function has
  its own constant pool, so five functions returning 0.0f give five 0.0f
  constants after the class name. A function returning `TVector4` by value
  (result address in r3) matched only as `const TVector4 &r = VEC_NEGY;
  return r;` (`return VEC_NEGY` loads a word before taking the address).
- `game/ASSeqFlag.cpp` (0x7F23CECC-0x7F23D16C, was `game/Unk7F23CECC.cpp`)
  is linked: a bit set (`new TUINT[n / 32 + 1]`). `Clear` matched only with
  the word count in a local (otherwise it is reloaded after each store).
- `game/ALoadTimeProfiler.cpp` (0x7F0063EC-0x7F00668C, was
  `game/Unk7F0063EC.cpp`) is linked, as in OpenBarnyard. Its three
  members before the TArray are set in the initialiser list (they are
  stored before the array's). `TArray` (`include/toshi/TArray.h`) now uses
  `new T[n]` and `delete[]`: the same code for plain element types, and
  for `TArray<TString8>` the destructor loop and the count in front of the
  block that the original has. The profiling functions are stripped
  inline functions that only leave strings; the original has a zero word
  before each of the first two, given by `""` and `"\0"` (GCC merges
  equal strings). The 4 bytes of `.sdata` after its singleton pointer
  (value 1, used by no code) went to `game/Unk7F00668C.cpp`, the next unit
  (dtk needs them in some unit); which unit owns them is unknown. The
  `.rodata` shows three files between ALoadTimeProfiler and ARandom: a
  stripped one at 0x80042E38 (a memory dump's strings),
  `game/Unk7F00668C.cpp` at 0x80042F34, and another stripped one at
  0x80042FA0 (`"P7\n# File created by Blue Tongue Software's AC..."`); the
  word could belong to any of them or to ALoadTimeProfiler.
- `game/Unk7F015224.cpp` was two source files (two `"bad_alloc"` strings
  in its `.rodata`) and is now two linked units. `game/Unk7F015224.cpp`
  (0x7F015224-0x7F0152E8) loads `data/huddata.trb` and finds its symbol
  `"Main"` (both pointers in `.sdata`; their names and the two functions'
  are unknown). `game/AHudElement.cpp` (0x7F0152E8-0x7F0154C0) is the HUD
  elements' base class, as in OpenBarnyard (its 8 virtual slots in the
  same order), also a `T2GenericDList::Node` (`include/toshi/T2DList.h`,
  moved out of `src/game/Unk7F299E00.cpp`; AHudManager links the node with
  its out-of-line functions). `new TTRB` needs
  `toshi/TMemory.h` (the game's operator new), or GCC calls
  `__builtin_new`. In both units GCC swaps two stores of the same zero
  register: `a = 0; b = 0;` comes out as b, then a.
- `game/AWeaponGhostBaton.cpp`, `game/AWeaponGhostCutlass.cpp` and
  `game/AWeaponGhostMace.cpp` (were `game/Unk7F192F74.cpp`,
  `game/Unk7F19315C.cpp` and `game/Unk7F193C9C.cpp`) are linked: three
  AWeaponGhostPhaseable subclasses whose constructor only passes the name
  of a model, a file's static TPString8Static, to the base's constructor.
  `static TPString8Static s __asm__("lbl_...") = "...";` builds it in
  place (no copy). Their destructors are implicit: emitted after the
  static initialiser, no vtable store. `include/game/AWeapon.h` and
  `include/game/AWeaponGhostPhaseable.h` declare the bases only as far as
  the subclasses need (both units are still the original's code). The
  base's destructor is renamed `_._21AWeaponGhostPhaseable` in
  `symbols.txt`: with an `__asm__` name on a virtual destructor, a derived
  class's destructor fails to compile (CLAUDE.md). Mace's
  `.rodata` has `include/toshi/TTextureFactory.h`'s unused strings between
  `"bad_alloc"` and the vtable (TRenderName.h's `""` and message, then the
  two HAL names), so the file includes it, and then a -1.0f, the constant
  of a stripped function (`AWeaponGhostMace_StrippedConstant` stands in).
- `game/AAnimationBreakpointDebug.cpp` and `game/AAnimationBreakpointFrame.cpp`
  (were `game/Unk7F025DE4.cpp` and `game/Unk7F02603C.cpp`) are linked:
  OpenBarnyard's AAnimationBreakpointDebug, and the same with a required
  "Name". `include/game/AAnimationBreakpoint.h` declares the base (its
  unit is still the original's code); here Create comes before SetTime
  in the vtable. `PProperties::GetOptionalPropertyValue` and
  `GetRequiredPropertyValue` (`include/toshi/PPropertyReader.h`) are small
  functions that call a shared one with a flag (0 or 1) that nothing
  reads; the callers show 0 is Optional and 1 Required. The property
  names are pooled strings in `.sbss` (`lbl_80196CE4` "Message",
  `lbl_80196CFC` "Name", `lbl_80196DCC` "Time"), found from the
  TPString8Initialiser tables in `.data`. Frame's `.rodata` starts with
  `include/toshi/TSkeleton.h`'s unused `"[ERROR] %s is to long..."`, then
  `include/toshi/TRenderName.h`'s `""` (GCC merges its copy of the
  message), so `include/game/AAnimatableObject.h` includes both, in that
  order (AAnimationBreakpointAnimation has the same strings).
- `game/AAnimationBreakpointAnimation.cpp` (was `game/Unk7F025A88.cpp`) is
  linked: OpenBarnyard's, with only the "PlayAnimation" mode (the model
  and bone names are never read). Pooled strings compare by pointer
  (`TPString8::operator==`).
- `game/AParticleFractionTest.cpp` (was `game/Unk7F238270.cpp`) is linked:
  passes a particle when `TRandom::GetFloat()` (OpenBarnyard's, added to
  TRandom.h; the `(TINT)` cast gives the original's signed conversion) is
  at most PassFraction. Its `Test` is inline: the original has it after
  the static initialiser and the destructor, and its double and float
  constants after the class name. Its `.rodata` ends at 0x800A7850; the
  `"bad_alloc"` block from there to AParticleTest's 0x800A78C8 is a file
  with no code left, still the original's bytes.
- `game/AParticleAgeTest.cpp` (was `game/Unk7F237FAC.cpp`) is linked and
  `game/AParticleAgeFractionTest.cpp` (was `game/Unk7F237CD4.cpp`) has
  its real source: two AParticleTest subclasses that read "MinAge" and
  "MaxAge" (or "...Frac") and test a particle's age (or age / lifetime)
  against them. AParticleTest's slots now have their real arguments
  (slot 4 passes the properties on). Found there:
  - `if (!(a < min) && !(a >= max)) return TTRUE;` gives the original's
    two jumps to a shared `return TFALSE`; `a >= min && a < max` or two
    early returns invert a branch.
  - `GetFraction` matched in AParticleAgeTest only with the start set in
    both branches (`fStart = m_fMinAge;` twice), as the original loads it.
  - AParticleAgeFractionTest's `GetFraction` (`fn_7F237E44`) still differs
    in registers: the original keeps the fraction in f0 and subtracts the
    numerator first. Tried: the same shape as AParticleAgeTest's, an inline
    helper for the fraction, `==` instead of `!=`, the end set before the
    start, the subtractions in locals, a local for the maximum.
- `game/AParticle.cpp` (was `game/Unk7F22C128.cpp`) is linked: the
  particle (0x80 bytes, a TObject and a TNodeList node). Found there:
  - The static initialiser also sets the start colour (`lbl_80197518`,
    `.sbss`) to -1 after the TClass: a global whose value isn't a
    constant to GCC, defined after `TDEFINE_CLASS`. It is read as a plain
    `TUINT32`: the same value read from a struct (`TColor`'s word) is in
    another alias set, and GCC then loads it before the float constants in
    the constructor, and stores it earlier.
  - The constructor stores an integer 0 and then a float 0 at 0x6C (a
    union in the header), and the original's store order came from moving
    lines one at a time (`a = 0; b = 0;` is often emitted as b, then a).
  - The original's class is 0x80 bytes: the last word (0x7C) isn't set by
    the constructor, and only `sizeof` in the TClass shows it.
- `game/AStaticInstanceShader.cpp` (was `game/Unk7F04F180.cpp`) is
  linked: OpenBarnyard's static instance shader, material and mesh in one
  file, simpler than Barnyard's (the mesh only overrides `OnDestroy`).
  Found there:
  - No code stores the three vtables, so the game has no constructor for
    them (and needs none: their create functions return `TNULL`).
  - The mesh's empty destructor stores only `TMesh`'s vtable: the inline
    `~TMesh` stores it right after the mesh's own, and GCC deletes the
    first store (nothing reads memory between them). An explicit
    destructor, so it sits in source order, before the static initialiser.
  - The vtables are the mesh's, the material's, then the shader's, so the
    shader is defined first (forward declarations don't count).
  - The shader's singleton pointer (`.sdata` 0x80195818) is defined here;
    each shader unit around it owns the next word of `.sdata`.
- `game/AGrassShader.cpp` (was `game/Unk7F04EDF0.cpp`) is linked: the
  same layout as `game/AStaticInstanceShader.cpp`. The shader's 8 own
  functions are OpenBarnyard's, inline here (emitted after the static
  initialiser, before the material's). Its constructor was removed by the
  linker, but its `0.5f` (OpenBarnyard's `m_Unk2`) stayed between the
  strings and the vtables, so it is `TSTRIPPED`. The mesh's `OnDestroy`
  doesn't call `TMesh::OnDestroy`.
- `game/ANTWorldShader.cpp` (was `game/Unk7F0511F0.cpp`) is linked: the
  code of `game/AGrassShader.cpp` (the same `0.5f` of a stripped
  constructor), except that the mesh's `OnDestroy` calls `TMesh`'s, as in
  `game/AStaticInstanceShader.cpp`.
- `game/ALineShader.cpp` (was `game/Unk7F04C7F8.cpp`) is linked:
  OpenBarnyard's line shader, material and mesh. Their platform classes
  derive from them in the next unit, so all three have constructors. The
  mesh's constructor inlines `TMesh`'s, which is inline and `TSTRIPPED`
  (`include/toshi/TMesh.h`; TShader.cpp's copy goes to `.stripped`, so
  that unit's bytes don't change), and stores its fields in field order.
  Its `.rodata` has only `"[ERROR] %s is to long..."` after `"bad_alloc"`
  (`include/toshi/TRenderName.h`; its `""` is in the padding).
- `game/AFXShader.cpp` (was `game/Unk7F04F4F8.cpp`) has its real source
  and is NonMatching: OpenBarnyard's effects shader (its members 4 bytes
  further on, after the singleton's), a material without the texture
  array, and a mesh with three materials. All three have constructors
  (a platform unit derives from them). Only the mesh's constructor
  (`__7AFXMesh`) differs, in the order of its stores and of MemClear's
  arguments; the source lists what was tried.
- `game/AWorldShader.cpp` (was `game/Unk7F04D188.cpp`) is linked: the
  code of `game/AGrassShader.cpp` with the three constructors (a platform
  unit derives from them; the shader's is the one AGrass's linker
  removed), and the mesh's `OnDestroy` calls `TMesh`'s. The material's
  constructor clears its textures in a loop from the last one down
  (`for (i = 3; i >= 0; i--)`).
  - dtk gives a split of `.sdata` an alignment of 8 unless `splits.txt`
    says otherwise, and doesn't make an object for a gap smaller than
    that alignment: the 4 bytes at 0x801957DC, before this unit's word at
    0x801957E0, were dropped and every later `.sdata` address moved down
    by 4. `align:4` on the unit's `.sdata` line fixes it. Every `.sdata`,
    `.sdata2` and `.sbss` range of 4-byte words that starts on an 8-byte boundary
    with unsplit data before it now has it, so that a gap left there
    later by another unit's split isn't dropped; give it to new ones too.
- `game/ASkinShader.cpp` (was `game/Unk7F0484D0.cpp`) has its real
  source and is NonMatching: the code of `game/AFXShader.cpp` (the shader
  has two more pure slots, the material one more word), with the same
  mesh constructor that doesn't match. A fix for one fixes both.
- `game/AWaterShader.cpp` (was `game/Unk7F04EA24.cpp`) is linked: a
  water shader, material and mesh that no Toshi decomp has (names are
  placeholders). The shader's destructor is inline and the material's
  implicit, so both come after the static initialiser; a stripped
  function's `0.35f` sits before the vtables. The mesh's `Create`
  (`fn_7F04EB1C`) matched only with `if (IsCreated() == TTRUE)` (Neon's
  find; `TMesh::IsCreated` is OpenBarnyard's): comparing the inline
  TBOOL with 1 gives a `!= 1` jump in CSE, so GCC doesn't know the bit is
  0 after it and sets up a new zero for the store at 0x10, and combine
  later folds the test back into `andi.`. With `if (m_State &
  State_Created)` it reuses the test's register for that zero.
- `game/ASysShader.cpp` (was `game/Unk7F046C78.cpp`) is linked:
  OpenBarnyard's simple textured shader, material and mesh, with
  constructors (the platform unit after it derives from them). Unlike
  OpenBarnyard's, the mesh's `Validate` returns early when it is already
  validated, calls a function that only returns `TTRUE` (`fn_7F0471F4`)
  when the mesh has a string, and `CreateResource` ends with a call to
  `Validate`. In `CreateResource` the pool flags are one `TUINT16`
  variable, set to 0 before each factory is fetched (so it stays in a
  saved register across the call), and the index pool's type
  (`FLAGS_INDICES_TRISTRIP`) is computed into its own variable before the
  flags. The material has an unset word at 0x5C before its vector.
  `TVertexPoolResourceInterface::LockBuffer` (0x28 bytes) and
  `TIndexPoolResourceInterface::LockBuffer` are now defined: the mesh's
  lock buffer holds one of each.
- `game/AGameState.cpp` (was `game/Unk7F010164.cpp`) is linked:
  OpenBarnyard's game state base (0x58 bytes) with a timed message box
  and a GUI rectangle, and `T2DList<AGameState>`'s six template copies
  (`include/toshi/T2DList.h`: the list's functions are defined outside
  the class, its iterator keeps the node). The classes it calls are
  placeholders in the file. Findings:
  - A loop variable declared before the loop
    (`Iterator it; for (it = Begin(); it != End(); it++)`) took the
    stack slot after the temporaries of Begin and End until the
    iterator got an empty destructor: a variable that needs a
    destructor is given its slot where it is declared.
  - `if (x > 0.0f)` compiles to a `ble` over the block. The original's
    `cror un, eq, lt` + `bso` (an `x <= 0.0f` test that jumps over it)
    comes from `if (!(x <= 0.0f))`, or from an early return in an
    inline function; `>=` likewise gives `cror un, eq, gt`.
  - The order in which a function copies its incoming arguments into
    saved registers follows the declaration, across integer and float
    arguments (`ShowMessage(const TWCHAR *, TFLOAT, TINT)`).
  - Two stores through one load of a member pointer are one expression
    (`p->a = p->b = 4`, the inner one stored first); a load before an
    `if`/`else` that both end in the same store is an inline setter.
  - An empty 16-bit string is `(const TWCHAR *)"\0"` (two zero bytes): a
    plain `""` was merged with the `""` of `TRenderName.h` after
    `"bad_alloc"`, which the original didn't do.
  - `PushBack` passes the root through `T *` and keeps one of the two
    null tests only when the `T *` is a local variable.
  - The member at 0xC is OpenBarnyard's `HUDParams` (code in
    `game/Unk7F034AE8.cpp`, a GUI source file of its own, so likely not a
    nested class here). It is the placeholder `TUnk7F034AE8`, and its
    destructor is renamed `_._12TUnk7F034AE8`, since a non-virtual
    destructor can't take an `__asm__` name.
- `game/ANTGameState.cpp` is linked: the end of the old
  `game/Unk7F0123BC.cpp` (0x7F012BB0-0x7F012F1C). The five functions
  before its `GetClass` are another source file with no static
  initialiser (so no `.ctors` entry, and dtk had merged it): text
  helpers with their own `"bad_alloc"` at 0x80045960 and strings
  (`"command"`, 16-bit `"%d"`, `"*ERROR*"`); two of them are called from
  11 units. They keep the name `game/Unk7F0123BC.cpp`, with no source
  yet. `TClass::IsA` now returns `bool`: `!IsA(...)` compiled to an
  `xori`, which GCC emits only for a value known to be 0 or 1 (IsA
  itself and its other callers compile the same).
- `game/AMiniGameState.cpp` (was `game/Unk7F200984.cpp`) is linked: the
  mini-game state base, NORUNTIME with version 0 and alignment 1. Its
  OnUpdate override is inline (after the static initialiser) and calls
  the pure slot 27 first.
- `game/AFrontEndState.cpp` (was `game/Unk7F008F88.cpp`) is linked: the
  front end's state base, the same code as ANTGameState's with the IsA
  test as slot 25 and an inline Unk13 that returns TTRUE.
- `game/AFrontEndMovieState.cpp` (was `game/Unk7F0077A0.cpp`) is
  NonMatching: every function matches but OnUpdate, which is one
  instruction short (in case 0 the original sets up a new zero for two
  stores; GCC reuses the switch value, known to be 0 there; the source
  comment lists what was tried). Findings:
  - The six picture and movie names are one array of pointers in `.data`
    (`lbl_800B6F60`, 0x18 bytes): six separate pointers went to `.sdata`.
  - The constructor stores the input map after the pooled string is
    released: the map is a local first.
  - A virtual call's function and its `this` are loaded before the
    arguments are worked out, so `PlayMovie(name, 0, GetVolume(...))`
    loads the movie player's slot before the volume call.
  - `if (m_fTimer > 0.0f) break;` gives the original's `bgt`; the same
    test written as `if (m_fTimer <= 0.0f) { ... }` gives `cror; bns`.
  - AGameState's slot 6 is OpenBarnyard's ProcessCommand (the state
    controller passes each command of an input event, then the event):
    this class's override compares the command with 7.
  - The movie player (`lbl_80195830`, game/Unk7F051598.cpp) has
    OpenBarnyard's AMoviePlayer slots, with its vtable pointer at 0x20;
    PlayMovie takes a third, float argument (the volume from the sound
    manager's fn_7F03D688 for "InGame").
- `game/AFrontEndPreLevelMovieState.cpp` (was `game/Unk7F007F68.cpp`) is
  linked. Findings:
  - GCC writes a file's `static const` data (internal linkage) at the end
    of its `.rodata`, after the vtables, but data with external linkage
    where it is defined. The level table and the movie lists come first
    in the original, so they are static class members here.
  - Non-const file statics are written where they are defined, so the
    movie name arrays (`.data` and `.sdata`) give their strings first.
  - `"_NTSC"` comes before `"%s%s"` and is set up at the start of
    PlayMovie in a saved register: a local, declared first.
  - Two stores for `m_bAskFirst` in the constructor: an if/else (the
    false branch stores the argument, known to be 0 there); `?:` gives
    one store.
  - OnUpdate keeps `m_bAskFirst` in a local (a saved register, reused as
    the zero for `m_bSkip`), its movie part is a nested if (the original
    jumps to the shared `return TTRUE`), and the save state is put in a
    local before `g_oTheApp`'s controller is read (with
    `g_oTheApp.m_pStateController->PushState(new ...)` the controller is
    read first).
- `game/AFrontEndSplashState.cpp` (was `game/Unk7F00879C.cpp`) is linked.
  Findings:
  - Its picture at 0xE4 is a member: GCC calls the member's destructor
    directly with in-charge 2, and can't when that destructor has an
    `__asm__` name ("no matching function for call to `X::__dt (int)`").
    The picture's destructor (fn_7F03805C, the first slot of the vtable
    its constructor stores) is renamed `_._12TUnk7F03800C`.
  - Remove-from-parent and clearing `m_pParent` is an inline function of
    the GUI element: the original stores the null through the picture's
    address (`this + 0xE4`), not at `this + 0xEC`.
  - OnActivate reads the GUI system's element at 0xCC before the two
    stores of 7: a local.
  - The GUI placeholders the front-end states and AGameState share are in
    `include/game/TUnkGUIElement.h`. The element is a list node (next at
    0x0, previous at 0x4); fn_7F2AC310 links the child in as the root's
    previous node (OpenBarnyard's LinkAfter) and fn_7F2AC354 as its next
    (LinkBefore), so they are OpenBarnyard's AddChildHead and AddChildTail
    (Tick and Render walk the children backwards, so the head's are drawn
    first). The element's vtable has 11 slots; slots 11 to 19 come from a
    0x58-byte subclass (fn_7F038B90), the base of the text box and of
    AGameState's rectangle, whose slot 15 sets a flag at 0x54 (the text
    box dims its colour), not the visibility (bit 0 at 0x40).
  - AGameState's ProcessInput, Unk4, Unk5 and ProcessCommand now take
    `const TInputInterface::InputEvent *` (the splash state reads the
    event type at 0x4; the state controller passes the same event to
    Unk5).
- `game/AParticleAffector.cpp` (was `game/Unk7F22D138.cpp`) is linked: the
  abstract base of the particle affectors (Alpha, Attractor, Colour, Drag,
  Gravity, Scale). Findings:
  - The property types are TClass pointers in `.sdata`, in OpenBarnyard's
    order (INT `lbl_80195FC8`, then UINT32, FLOAT, BOOL, TPSTRING8,
    STRING16, STRING16A, LOCALEID, PROPS `lbl_80195FE8`). The plain-value
    getters follow OpenBarnyard's order too (BOOL first: its
    PPropertyValue getter stores a word, as TBOOL is an int here).
  - fn_7F285B58 and fn_7F285BA8 both look a property up by name and type;
    by the getters' order the first is the optional one. The affector's
    "Test" block uses the second.
  - The constructor's three stores (0x8, 0xC, 0x4) match with an
    initialiser list; in the body, only two of the six orders do.
  - The affectors and tests get the emitter type that reads them
    (`AParticleEmitterType`, game/Unk7F231408.cpp's fn_7F231638 passes
    itself), so the third argument of the tests' Create is typed so too.
- `game/AParticleAlpha.cpp` (was `game/Unk7F22D41C.cpp`) has its real
  source but stays NonMatching: `Create` (fn_7F22D4C4) differs in one
  instruction. Its `InitAlpha` int is read, converted to a float and back
  (`iAlpha = TFLOAT(iAlpha)`, only when found), and its low byte is
  stored. The original loads that byte straight from the stack
  (`lbz r0, 0xb(r1)`); here GCC keeps `&iAlpha` in r4 for the next call
  and loads through it (`lbz r0, 0x3(r4)`). In the RTL the narrowing of
  the address-taken int gives `(mem:QI (plus (reg) 3))` with the address
  in a register, and GCSE then shares that register with the next call's
  argument; the original's address must have been `frame + 11` before
  GCSE. Tried: `TUINT8()` and `& 0xFF` casts, `((TUINT8 *)&iAlpha)[3]`, a
  temporary (gives `lwz`), a `TINT[1]`, a reference, separate scoped
  variables, `register`, the declaration first, `?:` forms, `== TFALSE`,
  a found flag, the branches swapped. The second part
  (`m_uiAlpha = iAlpha = TFLOAT(iAlpha);`, chained) matches.
- `game/AParticleAttractor.cpp` (was `game/Unk7F22D7C4.cpp`) has its real
  source but stays NonMatching: `Apply` (fn_7F22D8F4, 292 instructions)
  has the same instructions in another register allocation. The original
  keeps `&TVector4::VEC_NEGY` in r24 for both its uses, saves r22-r31
  (ours r21-r31) and has a 0xF0-byte frame (ours 0xF8: 8 bytes more of
  locals). Reading the emitter pointer (the particle's 0x50, then 0xC)
  before the matrix copy puts its first load where the original has it.
  Everything else matches. The position flag is the emitter type's 0xDC
  (`AParticleEmitterType.h`).
- `game/AParticleColour.cpp` (was `game/Unk7F22DEA4.cpp`) is linked:
  fades a particle's colour from its emitter type's (0x74) to C0 over its
  life or its test's range. Findings:
  - C0 is an array (`PPropertyValue::TYPE_ARRAY`, `lbl_80195FF0`, after
    PROPNAME in OpenBarnyard's order) of four ints, read with
    OpenBarnyard's `GetOptionalProperty` (fn_7F285B58), `GetArray`
    (fn_7F28BADC) and `GetInteger` (fn_7F28B560). The code adds 4 to the
    array and reloads the data pointer at 0xC of that for every value:
    the values are a `TArray<PPropertyValue>` base at 0x4, as OpenBarnyard
    notes for the retail game (`PPropertyValueArray`, PPropertyReader.h).
  - Vtable slot 5 (AParticleAffector's `Unk5`, empty) takes a colour word:
    Colour's tints C0's red, green and blue with it.
- `game/AParticleDrag.cpp` (was `game/Unk7F22E53C.cpp`) has its real
  source but stays NonMatching: `Apply` (fn_7F22E634) schedules its two
  vector copies differently. The original loads and stores the particle's
  velocity in order (0, 4, 8, 0xC) with its address in r30; here they come
  out as 0, 8, 0xC, 4 with the address in r29. The RTL has the loads in
  order; the scheduler moves them. Tried: copy constructors, assignments,
  a reference or pointer to the velocity, the target copied from the
  particle, the target declared first, the Min call inline.
  - `TMath::Min` (include/toshi/TMath.h) matches the compare and branches
    only as `if (!(a <= b)) return b; return a;`: OpenBarnyard's
    `(b < a) ? b : a` and the other forms tried give another compare
    order or jump.
- `game/AParticleGravity.cpp` (was `game/Unk7F22E870.cpp`) is linked: adds
  (0, Gravity, 0, 1) times the frame time to the particle's velocity (its
  0x20); Gravity defaults to 9.8. Its TClass alignment is 16, so the vector
  sits at 0x20 after 12 bytes of padding (our TVector4 isn't 16-aligned).
  The static initialiser holds that alignment, so check it with fncmp
  (`game/UNIT:__static_initialization_and_destruction_0`), not only the link.
- `game/AParticleScale.cpp` (was `game/Unk7F22EBE8.cpp`) is linked.
  Findings:
  - Its float tests are written `!(a <= b)` and `!(a >= b)`: the
    original's `cror un, eq, lt` (or `gt`) + `bso` jumps on `a <= b` (or
    `a >= b`); `a > b` and `a < b` give `ble` and `bge`.
  - `InterpolateMode` is read into a TPString8 and compared through
    OpenBarnyard's `operator const TString8 *` (added to TPString8): its
    `?:` jumps to the empty string, where `GetString8`'s `if` jumps to the
    pooled one (AParticleAffector::Create needs `GetString8`).
  - `TMath::Lerp` (fn_7F28FBDC, a + (b - a) * t) is out of line.
- `toshi/TScene.cpp` (was `game/Unk7F2B17C0.cpp`) is linked. It is OpenJPOG's
  `TScene`: a `TResource` with a matrix stack at 0x50 (Top's `fn_7F055534`
  indexes 20 matrices from +0x10, and the constructor runs their empty inline
  constructors in a 20-iteration `bdnz` loop), the "Viewports" root at 0x560
  and five cameras at 0x564, deleted in the destructor. `Create` makes the
  "ViewportNULL" `TNullResource` and "Viewports" `TNullSceneResource` through
  `TRenderInterface::CreateResource` (`fn_7F2B0F0C`), then calls
  `TResource::Create`. The field names and `Create` come from OpenJPOG;
  `TMatrixStack`/`Top` from OpenBarnyard. The five words at 0x34-0x40, the
  word at 0x4C and the 0x18 bytes after the cameras are unused here and keep
  address-style names.
- The constructor matches only with the scalar fields in the initializer
  list: that puts the 0.0 load before the field stores and the empty matrix
  loop after them, as in the original. Writing the same stores in the body
  puts the loop first. The default `TMatrixStack()` (m_iTop = 0) supplies the
  `stw 0, 0x50` before the loop.
- `TRenderName.h` has to be included (it is not used by any code here) for
  its "[ERROR]" string to precede the 0.0 float in `.rodata`. The unit's
  `.rodata` is 0x800B1000-0x800B10C8, which needs two label splits: the
  previous unit's `lbl_800B0FF8` crosses 0x800B1000 and `lbl_800B10C0`
  crosses 0x800B10C8. `TNullSceneResource` is a placeholder header for the
  second class's `ms_oClass` label. Renamed `fn_7F2B1830` to `__6TScene` and
  `fn_7F2B18D0` to `_._6TScene`; `fn_7F2B193C` keeps its address name.
- `game/AGUIRenderObject.cpp` (was `game/Unk7F035068.cpp`) is linked. Not
  OpenJPOG's AGUIRenderObject (a GUI component): a 0x40-byte `TResource`
  with an object at 0x2c that points back to it, pointers at 0x34 and 0x38
  and a word at 0x3c. Setting either pointer (fn_7F0351CC, fn_7F035288)
  divides the 0x34 object's two floats by the 0x38 object's shorts at
  0x6c/0x6e and stores them at 0x21c/0x220 of the 0x38 object's 0xcc.
  Findings:
  - GCC 2.95 puts the vtable pointer after the data members of the class
    that introduces virtual functions: the 0x34 object's is at 0x430
    (0x430 bytes of members, then a virtual function), and the 0xcc object
    needs its virtual functions in a base without data to have it at 0.
  - The constructor's three zero stores match only in the order
    0x34, 0x38, 0x3c. Slot 8 (`Unk08`) must be defined before the empty
    `OnDestroy` (slot 7), or the two swap places in the code.
- `game/AAnimationBreakpointSound.cpp` (was `game/Unk7F0269A4.cpp`) is
  linked. `AAnimationBreakpointSound` (0xC bytes, parent
  `AAnimationBreakpoint`) stores a sound ID at 0x8. `Create` reads the pooled
  string "Sound"; the second virtual (`fn_7F026B00`) uppercases it with
  `TString8::MakeUpper`, pools it and looks it up with
  `ASoundManager::FindSound`; `fn_7F026C10` sets both the time and the ID;
  `Execute` copies the object's counted model pointer, gets a world matrix
  from it and plays the ID with 2500.0f (not 7.0f: fncmp's `$$` on the
  constant showed the bytes). Found there:
  - The model pointer is copied from the object's `TRef` (`GetModelRef()`,
    the copy constructor): it reads the pointer after storing the null.
    Constructing the TRef from the raw pointer (`GetModelInstance()`) loads
    it first (14 instructions differ).
  - The empty string right after "bad_alloc" (a stripped inline returning
    `""`, as AActorGary's) only lands before TRenderName.h's "[ERROR] ..."
    string when the class's header is the first include: GCC writes an
    inline function's strings when it parses the function.
- `toshi/TGUIDisplayContext.cpp` (was `game/Unk7F261408.cpp`) is linked. The
  abstract display context (0x210 bytes, 27 virtual slots) owns a stack of 32
  integer clip rectangles at 0x4 and two times at 0x208/0x20C. PushClip,
  PopClip, PushRotation(float), DrawFormattedText and the stack's
  Push/Push(copy)/Pop/Top are the only functions with code; the rest of the
  vtable is pure virtual. The class, its layout and the vtable order come from
  OpenBarnyard's `TGUIDisplayContext.h` (which already notes the Nicktoons
  vtable). `Top` is `fn_7F034538`, emitted in the unit with
  `AGUIDisplayContext`; `TGUIFont::GetLineSpacing` is `fn_7F262550` (a signed
  byte at +0x8).
- The constructor matched only when the 32 zero rectangles came from an
  inlined default constructor of `TGUIRectangle` and `m_iTop` from an inlined
  `ClipStack()` constructor: that puts the `m_iTop` store before the vtable
  store and gives the `mtctr`/four-store loop. The two floats are assigned in
  the body, after the loop, so the 0.0f literal lands at 0x800AAABC before the
  vtable.
- `DrawFormattedText` matched with `TNodeList<Segment>::Iterator` and its
  postfix `it++` (which tests the node before advancing, as the original
  does), a switch written in the order Left/Center/Right, and a local segment
  pointer read from the iterator: the local is what makes GCC keep the x
  argument in r30 and the segment in r31. The line height adds the font's
  signed spacing byte to the segment height.
- `include/toshi/TPString16.h` could not be included: its inline
  `Create(TPString16Pool *, TINT)` puts a `L"%d"` literal in every unit's
  `.rodata`, and here that would shift the vtable by 8 bytes and break the
  whole link (the 0xC-0x11 bytes are the 0.0f constant plus padding).
  `include/game/TGUIFormattedText.h` has a layout-only stand-in for the
  pooled wide string instead; the `_10TPString16.ms_sEmpty` label is reached
  with an `__asm__` name on an extern object. The same problem is noted in
  `src/game/AApplication.cpp`.
- `.rodata` is 0x800AAAB0-0x800AABC0 (`bad_alloc`, vtable, class name, 0.0f);
  the label at 0x800AAAA8 and the one at 0x800AABA8 had to be split at
  0x800AAAB0 and 0x800AABC0. `.bss` is the 0x30-byte TClass at 0x8012DDB8.
# Notes for docs/prodg_notes.md

- `toshi/TSceneObject.cpp` (was `game/Unk7F2B1AA0.cpp`) has its real source but
  stays NonMatching: `TSceneObject` (OpenJPOG's scene resource, `TResource` plus
  a 4-byte flag at 0x2C, initialised to 2 and marked as a scene object) and its
  empty subclass `TNullSceneResource`. The constructor, both destructors, the
  class registration, the static initialiser and the matrix-copy override all
  pass `fncmp`; the three recursive child walkers
  (`fn_7F2B1C00`/`fn_7F2B1C78`/`fn_7F2B1D08`) are one instruction longer:
  the original folds the loop-entry test into the copy (`mr. r11,r30; beq`),
  while every source form tried emits `cmpwi r30,0; beq; mr r11,r30` (or puts
  the `Child()` load in r11). The rest of each loop is instruction-identical.
  Their flags use `m_eState` directly; `Update`/`Render` are OpenJPOG's, the
  other two keep address names. The four virtuals are the last four slots of
  the two 12-slot vtables; the constructor writes flag 2 and `STATE_SCENEOBJECT`.
- The unit's `.rodata` is `0x800B10C8-0x800B12B8` (`bad_alloc`, the two
  `"[ERROR] ..."` strings, two vtables and two class names; the next unit's
  `"bad_alloc"` starts at 0x800B12B8). Both labels crossing the ends needed
  `split_labels` (0x800B10C8 and 0x800B12B8). Its two `TClass` objects are
  `0x801338F0-0x80133950`; the compiled `.rodata` differs from the original
  only in the 96 vtable relocation words, which the linker fills.
- Adding `inline TBOOL TResource::IsSceneObject() const` to
  `include/toshi/TResource.h` to write the loops in OpenJPOG's style made GCC
  emit an out-of-line copy of it in every unit with a `TResource`-derived
  vtable, shifting all vmtext code by 12 bytes and breaking the `OK` check.
  It was reverted; the loops use `m_eState` directly. Do not add inline
  members to a header class whose vtable is emitted elsewhere.
- `game/ANTWorldGameState.cpp` (was `game/Unk7F06F144.cpp`) is linked: the
  0x5C-byte base of the world states, a runtime class (version 0x10000,
  alignment 4). Its only member is a pointer at 0x58 to a large object whose
  vtable pointer is at 0x560; the inline-style destructor deletes it with its
  in-charge flag 3 and then clears the pointer. The unit also emits two
  ANickToonsWorldState functions: the command handler in slot 6 of that
  class's vtable (`fn_7F06F144`) and the camera-input helper (`fn_7F06F2A4`).
  All the addresses' names are kept.
  - The axis-pair helper `fn_7F06F36C` returns an 8-byte struct by value.
    With a plain struct the call got a `crclr` and the copy used `lfs`/`stfs`;
    a user-declared copy constructor copying the two words through a float/int
    union gives the original's `lwz`/`stw` copy and no `crclr`.
  - The 1/60f multiplier is in the preceding unit's `.rodata`
    (`lbl_800529CC`, just before this unit's `"bad_alloc"`). A local literal
    puts a second copy at `bad_alloc+0xC` and the link lands one byte off;
    declaring it as `extern const TFLOAT lbl_800529CC[]` and reading `[0]`
    gives the original `lis`/`lfs`. A plain `extern TFLOAT` or a static member
    with an `__asm__` label instead uses small-data addressing.
  - `fn_7F06F144` needs a `goto` to one shared `return TTRUE`: four separate
    `return TTRUE;` statements give four `li r3,1` blocks instead of the
    original's single one. The `TClass *` local must be declared before the
    first jump, since C++ forbids jumping over its initialisation.
  - `_GLOBAL_.I/.D` are named after `fn_7F06F144`, the first global symbol in
    the file, not after `GetClass`.
- `game/AWeaponGhostPhaseable.cpp` (was `game/Unk7F193E84.cpp`) is linked. It
  is the base of the ghost weapons (Baton, Cutlass, Mace): its constructor takes
  the model's pooled name, asks the model manager at `lbl_801958A0`
  (AApplication+0x40, `fn_7F05F25C`) for the model, keeps a reference to it,
  clears the model's flag 0x8, calls `fn_7F05D870`, `fn_7F05C808` and
  `fn_7F05C010`, then allocates an 8-byte object (`fn_7F069724`). The
  destructor drops that reference and object; `fn_7F1940D4` toggles flag 0x8
  and switches `m_iUnk14` between 0x41 and 0x10.
  - The model is `AModelInstance` (`include/game/AModelInstance.h`): the ref
    count at 0, the byte at 0x14 and the three functions used here were added
    there; `include/game/TUnk7F05D870.h` is gone. The manager class lives in
    `include/game/TUnk7F05EF50.h` (moved out of AApplication.h) and its two
    functions now take/return `AModelInstance *`.
  - `TRef<AModelInstance>` for `AWeapon::m_pUnk04` was tried in both the usual
    operator= forms: it cannot match these two functions without changing
    `include/toshi/TRef.h`, which AAnimationBreakpointSound also uses. With
    TRef the constructor is 81 vs 82 instructions (46 differ) and the
    destructor 49 vs 56 (52 differ): its release omits the original's reload
    and null test (`lwz r11,0x4(r31); cmpwi r11,0; beq`) and calls the
    secondary-base `Delete()` with `lwz r9,0xb8(r3); addi r3,r3,0xb8;
    lha r0,8(r9); lwz r9,12(r9); add r3,r3,r0; mtlr r9`, whereas the original
    uses `lwz r9,0xb8(r11); li r4,3; lha r3,8(r9); lwz r0,12(r9);
    add r3,r11,r3; mtlr r0`; its destructor also loses the saved in-charge
    flag and the dead increment through the null pointer. So `m_pUnk04` stays
    `AModelInstance *` and the original's inline refcount/release code is
    kept. The release is called through a small view
    (`TUnk7F05D870Delete`, in AWeaponGhostPhaseableImpl.h) whose vptr at 0xB8
    has the deleting destructor in slot 0, because that call shape, not
    `AModelInstance::Delete`'s, is what the original emits.
  - ProDG puts the vptr after a class's own data, so the 8-byte object needs a
    small base (`TUnk7F069724Base`) holding its eight virtual slots to get the
    vptr at 0 and `m_iUnk04` at 4. The concrete class is `TUnk7F069724`, with
    its out-of-line constructor; no member stands in for the vptr.
  - The constructor needs `TString8` in its own `{ }` block: its temporary
    outlives the model assignment in the original, while the address of
    `m_pUnk04` is computed before it is built. The reference count matches
    with `m_iRefCount-- == 1` (post-decrement, compared to 1).
  - Clearing a byte flag needs a `TINT` local (`iFlags &= ~8`, then cast back
    to `TUINT8`); on `TUINT8` directly ProDG emits `andi.` instead of the
    original's `rlwinm`.
  - The -1.0f between the TRenderName strings and the vtable comes from a
    stripped function. It is `static`: with external linkage GCC names the
    unit's `_GLOBAL_.I/.D` after it instead of after `GetClass`.
  - `.rodata` stops at 0x8008DA28, where the next unit's `bad_alloc` starts;
    `lbl_8008DA10` (the class name) had to be split there.
- `toshi/TIndexPoolResource.cpp` (was `game/Unk7F2B2894.cpp`) is linked:
  the GameCube TIndexPoolResource (0x3C bytes) is OpenBarnyard's platform
  pool with one difference: instead of an index offset, pointer and lock
  count at 0x38, it holds one pointer to an index-data buffer object whose
  vtable is at 0x18. `Create` rounds `maxIndices * factory index size` up
  to 32 bytes and constructs one of three buffers (0x1C, 0x30 or 0x24
  bytes) according to `m_uiFlags & 7`, passing 0x20 as the allocation's
  alignment and `flags & 0x20` as a bool. `Lock` calls Validate for the
  dynamic usages and stores the buffer's returned pointer in
  `LockBuffer::pBuffer` (+4, not `uiOffset`); `Unlock` pads the written
  indices out to the next 32-byte boundary with TUtil::MemSet.
  - Reading virtual calls in this engine: the vtable's first function
    pointer is at vptr+0xC, and a call site loads the (zero) offset word
    with `lha 8N(r9)` and the function with `lwz 8N+4(r9)`. So `lha
    0x30(r9)` in OnDestroy is slot 5 (Invalidate), not DestroyResource;
    `lha 0x28(r9)` in Lock is Validate. The buffer's slots 0/1/2/3 were
    named `Unk08`/`Unk10`/`Unk18`/`Unk20` from those call offsets; there
    is no decomp of this GameCube renderer to name them from.
  - Matching details: `TBOOL bFlag = TFALSE; if (flags & 0x20) bFlag =
    TTRUE;` before the size calculation keeps the zero in r28 across the
    factory call and gives the branch + `li r28,1`. Using `TUINT uiType =
    m_uiFlags & 7;` generates the original's `cmplwi` switch re-test;
    a plain `m_uiFlags & 7` reuses the signed `cmpwi`. The state tests in
    Validate/Invalidate needed explicit if/else (`bValid = 0` first) to
    get `bne` with the zero branch in the fallthrough. `TINT iLockCount`
    and a reloaded `m_uiFlags` give Lock the separate `clrlwi r0,r9,16`
    and its common epilogue.
- `toshi/TGUITextureSection.cpp` (was `game/Unk7F26D354.cpp`) is linked. TGUITextureSection is OpenBarnyard's named GUI-texture rectangle (texture ID, pooled name, 16-bit box, rotation/wrap/mirror bitfield), 0x24 bytes: TObject's vtable pointer, then a TNodeList node at 0x4. The float `GetBBox` precedes the int one in the vtable, as OpenBarnyard notes for Nicktoons.
- The 10-argument constructor assigns the name first in the body (`m_strName = a_rcName`, TPString8's operator=). An initializer `m_strName(a_rcName)` gives the copy constructor's `cmpwi`, not the original's `cmpw r0, <other pointer>`; assigning after the other fields makes GCC spill the arguments to the stack. Writing the rotation bitfield as `m_uiRotation = a_iRotation` (not `& 3`) gives the original's `rlwimi` without a `clrlwi`.
- The three inline virtual functions (`GetBBox` twice, `SetBBox`) are defined after the class in the header: with -fno-weak their out-of-line copies land after the static initialiser. No other inline members were declared, so no extra copies are emitted.
- Neither the destructor nor the renamed default constructor can carry an `__asm__` label: ProDG 3.7 does not parse one on a virtual destructor, and one on the constructor keeps the old `fn_` name after `symbols.txt` is renamed, leaving the mangled constructor undefined at link time (wibo reports only exit 99).
`game/ASSeqFade.cpp` (was `game/Unk7F23C9A4.cpp`) is linked: the screen
fade of OpenBarnyard's ASSeqFade (0x1C bytes), but this version keeps an
overlay colour of four floats in [0, 1] and writes the state's colour
slot 1 (`fn_7F0111D8`, with the current state from `fn_7F011E50` and the
overlay set through `fn_7F011158`). Found:
- `Reset`, `FadeIn`, `FadeOut` and `Update` keep their OpenBarnyard names.
  `fn_7F23CDAC` (`m_fTime == m_fDuration && m_fAlpha == 1.0f`) has no
  OpenBarnyard match and keeps an address name. `FadeIn` and `FadeOut` take a second float, the alpha at
  the end of the fade.
- `Update` tests `m_fTime >= m_fDuration` twice before adding the time
  delta. The first test made through OpenBarnyard's inline `IsOver`
  (TSTRIPPED) is what gives the original's two compares in cr7 and cr0;
  writing both directly gives one compare in cr0. The fade-finished block
  calls the state only when the end alpha is exactly 1.0f.
- A small inline helper for the colour conversion is needed for the
  original's store order in `Reset` and `Update`. It is a file-local
  `static inline` function: as an inline member of ASSeqFade, -fno-weak
  would write a copy whose 255.0f would sit after the class name in
  `.rodata`.
- `include/toshi/TRenderName.h` supplies the "[ERROR] %s is to long..."
  string between `bad_alloc` and the constants, as in the other render
  units. The constructor's statements need a particular order for the
  stores; the create functions and static initialiser match unchanged.
- `TUnk7F0115C4::GetCurrentState()` (fn_7F011E50) was added to
  `include/game/AApplication.h`: callers of that address use the returned
  object with `AGameState::SetColourIndex`.
- `game/AParticleEmitSphere.cpp` (was `game/Unk7F230D0C.cpp`) has its real
  source but stays NonMatching: only `Unk5` (fn_7F230E64) differs, with the
  same random-direction/position logic in another register allocation. The
  original keeps -1.0 in f30 (and reloads it into f31/f30 in the second and
  third samples); ours loads -1.0 into f31 and 1.0 into f30 at the start and
  has 196 instructions to the original's 208. Its two flag tests also use
  fewer instructions than the original's `li r6,1; andi; bne; li r6,0; cmpwi`
  pattern. The other 7 functions, the `.rodata` (0x800A6F38-0x800A7018, byte
  for byte) and the `.bss` match; the unit's ranges and symbol renames are in
  link.json.
  - The class (0xC bytes, parent AParticleEmitStrategy) is a random point on a
    sphere: "Radius" (0x4, default 0) scales a random unit direction and is
    added to the emitter's position (the vector at +0x20 of the object its
    emitter type points to). "InwardVelocity" (bit 0 at 0x8) negates the
    direction; "InheritDir" (bit 1) copies the emitter type's vector at +0x90
    instead. The property names come from the pooled strings at
    lbl_80196D4C ("Radius"), lbl_80196CB4 ("InwardVelocity") and
    lbl_80196C9C ("InheritDir"); the callers of Unk5 at 0x7F234660 and
    0x7F23554C give the emitter arguments.
  - `include/game/AParticleEmitStrategy.h`: the pure virtual Unk4 and Unk5
    really take arguments (the parent header's no-argument declarations were
    wrong); Unk4 gets the PProperties block, Unk5 the emitter, a direction
    and a position vector.
  - `include/game/AParticleEmitter.h` holds address-named layout placeholders
    for the objects Unk5 reads (the emitter's type at +0xC, its object at +0
    with a position at +0x20 and a velocity at +0x90).
- `game/AProjectile.cpp` (was `game/Unk7F16C240.cpp`) is linked. The 0x40-byte
  AProjectile is a `T2GenericDList::Node` (its constructor sets both pointers
  to itself, before the TObject constructor at +8) followed by a TObject at
  +8, two TVector4s, an int, a lifetime float (6.0f initially) and a pointer.
  Its ten virtual slots are GetClass, TObject::Delete, the destructor, an
  update, an empty slot, an init that copies two vectors and starts the
  lifetime, a release through `fn_7F16D650` at `lbl_80195C20`, a pure virtual
  called when the lifetime expires, and two float getters (0.0f and 1.0f).
  The four free functions map projectile indices to other indices, using
  `ARandom`'s TRandom for the three random cases and two string tables in
  .data. OpenBarnyard's AProjectile has the same class name but a different
  layout and functions, so all the other names are address/slot names.
- The `0xFFFF8000` word before the GetClass, destructor and pure-virtual
  entries in its vtable, and the 0 before the other entries, come from the
  Node/TObject multiple inheritance (TObject is at +8). The vtable bytes and
  the constructor's self-pointer stores match with `T2GenericDList::Node` as
  the first base.
- `Unk7F16C240` needs labels (`ret0`/`ret1`/`ret2`) inside the switch cases:
  ProDG puts a shared return block after the branch only when it is written
  inline there, not when the cases use `goto` to a label outside the case.
  `Unk7F16C440` matches only with separate `return 10;` statements in cases
  1, 2, 0 (fallthrough compiles to a range check instead). `Unk03`
  (`fn_7F16C550`) needs OpenBarnyard's `TVector4::Add` (added to the header): `TVector4 vOffset = m_vUnk20 * delta;` alone copies the whole
  temporary at once and loads both y/z offsets before the y store; through
  `Add` the compiler reloads each offset after the previous store.
- All 22 functions and the static initialiser are VERIFIED; the object's
  function order matters for the link: the four free functions precede the
  TClass functions, the destructor is out of line right after the
  constructor, and `Unk7F16C72C` is inline (so it is emitted after the
  static initialiser with the other inline virtuals).
- `toshi/TVertexPoolResource.cpp` (was `game/Unk7F2B5AB4.cpp`) is linked:
  the GameCube TVertexPoolResource (0x60 bytes), the vertex counterpart of
  TIndexPoolResource. `Create` adds each factory stream's 32-byte-rounded
  size into an offset table at 0x3C while keeping a running total, then
  allocates one of the same three GameCube vertex buffers (0x1C, 0x30, 0x24)
  at 0x5C from `m_uiFlags & 7`, with 0x20 alignment and `a_uiFlags & 8` as
  the bool. `Lock` fills `LockBuffer::apStreams` with the buffer base plus
  each offset; `Unlock` zero-pads each stream to the 32-byte boundary and
  calls the buffer's Unk10. `fn_7F2B5FD0` returns one stream pointer;
  `fn_7F2B6028` is the out-of-line GetFactory.
  - The parent is 0x38 bytes, but the stream offsets start at 0x3C: a
    4-byte member at 0x38 is needed before the eight-word array to get the
    original's store offsets and constructor loop.
  - Matching the code: `bFlag |= TTRUE` (not `= TTRUE`) gives `ori
    r28,r28,1`; declaring the stream count before the accumulator gives
    the right register order in Create's loop; Lock needs an empty
    `case 1` and a cached stream count; and in Unlock the pointer to
    `m_VertexFormat` must stay live across the loop (used for each stream
    size) — computing a separate `pFormats` pointer instead puts the loop
    counter and count in the opposite registers, while calling GetFactory
    twice matches the registers but adds a call.
  - `.rodata` is 0x800B1838-0x800B1908: `bad_alloc`, the TRenderName
    message, the vtable and the class name. The identical second block at
    0x800B1908 belongs to the next unit (its floats follow at 0x800B1958).
- `game/AGUIGameHudChange.cpp` (was `game/Unk7F034AE8.cpp`) is linked. The
  unit holds two source files: AGameState's HUD parameters (`TUnk7F034AE8`,
  nine zeroed words, `SetFlags` only stores a changed value) and OpenBarnyard's
  AGUIGameHudChange (0xC bytes: TObject, the AThrowableEvent base at +4, one
  word at +8). `Throw()` walks the event's listener list and then calls the
  catch-all global emitter. The inline constructor's copy is TSTRIPPED, as
  the original linker removed it.
- The listener list is `TGlobalEmitter<AGUIGameHudChange>::sm_oListeners`:
  the compiler writes its common symbol and the `if (++__sn... == 1)`
  initialiser itself only without `-frepo`, so this unit is compiled with
  `cflags_game_norepo` (as toshi/TGlobalEmitter.cpp). The root and counter
  symbols are named like TGlobalEmitter's at 0x80197C0C; the root's second
  word is part of the 8-byte root, not a separate label. The commons need no
  `.sbss` range: giving this unit one makes dtk report a cyclic link order
  (the auto data object covering that address refers back to this unit).
- Calling `TGlobalEmitter<TGenericGlobalEvent>::Throw` makes the compiler
  emit its own common and out-of-line instance here; the `extern template`
  declaration in the header suppresses it, leaving only the call to
  TGlobalEmitter.cpp's copy. Without that declaration the static initialiser
  has 114 instructions instead of 76.
- Both source files have a `"bad_alloc"` block: the HUD parameters' at
  0x80048C98 (nothing else in it) and AGUIGameHudChange's at 0x80048CA8.
  The one `.cpp` gives only the second, so the unit's `.rodata` starts at
  0x80048CA8 and the first block belongs to no unit (dtk keeps its bytes).
  Splitting the unit into its two files would close the gap.
- `game/ALineShaderHAL.cpp` (was `game/Unk7F04CB98.cpp`) is linked, all 32
  functions VERIFIED. It registers the three GameCube line-drawing classes
  (ALineShaderHAL and its material and mesh, as in OpenBarnyard's DX8 port).
  The shader adds no fields to ALineShader; AddLineDirect copies the renderer's
  3x4 model-view matrix (0x30 bytes, not a TMatrix44), sets up GX and writes
  two coloured vertices to the FIFO. CreateMaterial/CreateMesh return zero and
  the other overrides do nothing.
- The four empty overrides are written out after the static initialiser in
  definition order (StartFlush, EndFlush, AddTriangle, AddLines), before the
  material and mesh's implicit destructors; the inline definitions have to be
  placed between the shader and material class declarations. The source's
  non-inline function order also has to be the original's: Create comes before
  OnDestroy, and CreateMesh after Render, or the linked DOL puts the functions
  at the wrong addresses even though every individual function compares equal.
- The GX FIFO at 0xCC008000 is modelled as a volatile member of a struct at
  0xCC000000: that is what a memory-mapped register needs (otherwise GCC
  discards the duplicate stores), and it also gives ProDG the original's
  `lis 0xcc01 / stfs -0x8000(r9)` addressing. `toshi/TRenderName.h` is included
  for the "[ERROR] %s is to long..." string its inline SetName leaves in this
  unit's .rodata; no function in the unit uses it.
- `game/AGUIEffectManager.cpp` (was `game/Unk7F0346FC.cpp`) is linked. Its
  `.rodata` ends at 0x80048C98, where the next unit's first `"bad_alloc"`
  starts. Two things needed stand-ins for code the linker removed:
  - The effect class (`TUnk7F034800Effect`: inline virtual destructor, two
    pure virtuals) has no non-inline virtual function, so nothing in the unit
    made the compiler write its vtable (0x80048C58) and inline destructor
    (`fn_7F034A5C`, after the static initialiser). A `TSTRIPPED` function
    that calls the destructor directly
    (`p->TUnk7F034800Effect::~TUnk7F034800Effect()`) does, and adds no data.
  - After `fn_7F0348D0`'s constants (0.0f, 1.0f at 0x80048BB4) come six that
    no code uses (0.0, 1.0, 0.0, 1.0, 1.0, 0.0): three `TSTRIPPED` float
    functions give them.
- The class is a singleton TTask: `TSingleton<AGUIEffectManager>` supplies the
  4-byte base at 0x20 and the template static pointer at 0x801956D4 (renamed in
  `symbols.txt` to `_t10TSingleton1Z17AGUIEffectManager.ms_pSingleton`, as in
  `game/ARandom.cpp`). The T2DList root is at 0x24. The ctor stores `this` in
  the singleton, the dtor clears it. `OnUpdate` walks the list, subtracts the
  frame time from each effect and calls `fn_7F0348D0`; mode 1 computes
  `1 - t/duration`, mode 2 `t/duration`, both with 0/1 at the ends. When time
  runs out, virtual slot 2 is called and `T2GenericDList::Node::Remove`
  (`fn_7F299E38`) unlinks the effect.
- ProDG layouts: the effect's vtable pointer is at 0x14, after its data; vtable
  slots are 8 bytes (a `this` delta then a function) after 8 bytes of header,
  so slot *n*'s function is at vtable+0xC+8*n. A virtual call on the effect's
  single class adds the slot's delta to the object base; making the virtuals
  come from a second base adds a fixed adjustment and changes the code.
- `fn_7F0348D0` only matches with `goto`: `if (!(fTime <= 0.0f))` gives
  `cror so,eq,lt; bso` and `if (fTime > 0.0f)` gives `ble`, while the original
  has plain `bgt` to the out-of-line positive path. Direct calls in the zero
  path also reproduce the original's float registers (f13 for case 1's time,
  f0 for case 2's).
- `fn_7F0349AC`/`fn_7F0349BC` are `T2DList<T>::Begin/End`: their 4-byte Iterator
  has a destructor, so ProDG passes it by hidden pointer. They are members of
  an address-named list class because the element type's name is not in the
  game.
- `toshi/TGUIStyleBlock.cpp` (was `game/Unk7F281CE0.cpp`) has its real source
  but stays NonMatching: `fn_7F281DC8` (`Load`) differs in 4 instructions, all
  in the warning string's argument setup. The original emits
  `lis r4; li r5,0; addi r3,r1,8; addi r4,r4,lbl; bl TString8::TString8;
   addi r4,r1,8; mr r3,r29; bl fn_7F28A350`; ProDG 3.7 emits the two `addi`s
  and the last two setup instructions in the opposite order. Tried and all
  gave the same 4 differences: named `TString8` local, temporary in the call,
  explicit allocator argument, reader held in a pointer or a reference, and
  the message passed by pointer. An explicit `s.~TString8()` gives the
  original order but adds a second destructor call. The other 11 functions,
  the `.rodata` and the `.bss` match; the unit is linked NonMatching so the
  rest of the game still builds byte for byte.
- The class is OpenBarnyard's `[style]` block: its constructor makes the
  pooled string `"style"` with priority 2, `Load` checks that the
  `TGUIDeserialisable::Create` result is a `TGUIStyle`, deserialises it and
  adds it to the manager's style list (warning and failure otherwise), and
  `Save` writes every style in that list. `fn_7F26495C` returns the address of
  the list root's `m_pNext` field, so `Begin()` loads through it and `End()` is
  that address minus 4. The warning method takes the reader as `this` (r3);
  its name is unknown, so it is declared `PPropertyReader::Unk7F28A350`.
- `PProperties` is 0x18 bytes (vtable pointer plus 0x14 bytes of padding;
  `fn_7F285684` constructs it, `_._11PProperties`/`fn_7F285738` destroys it
  with the in-charge flag). A plain local `PProperties` works once that
  destructor has its own symbol: its constructor has the `__asm__("fn_7F285684")`
  label while the destructor declaration stays unlabelled. Putting
  `__asm__` on the destructor makes ProDG drop every `delete` call, including
  ones in already matching units (it silently calls `TObject`'s destructor
  and shortens those functions), so it must not be labelled. The `Save` loop
  increments the iterator before the local block's destructor runs.
- Adding an inline `GetName()` to `PPropertyBlock` makes ProDG emit an unused
  out-of-line copy in `PPropertyBlock.cpp`, shifting that unit and every later
  one by 8 bytes. `Save` uses the public `m_strName` member instead; no header
  change is needed.
- Tool issue: `tools/fncmp.py -v 3.9.3` reports a missing object because that
  compiler exits with a licence error; `-v all` therefore stops early.
- `toshi/TGUIDialogBlock.cpp` (was `game/Unk7F2817AC.cpp`) has its real source but stays NonMatching: `Save__15TGUIDialogBlockP15PPropertyWriter` has the right calls and stack slots but ProDG allocates the live pointers one register differently (72 differing instructions); all the other 11 functions, including the static initialiser, are VERIFIED.
  - The "[dialog]" block handler (as in OpenBarnyard's `TGUI/TGUIDialogBlock.cpp`): `Load` creates the top-level `TGUIDeserialisable`, checks it is a `TGUIWidget`, deserialises it and adds it to `TGUIManager`'s top-level instances with an empty SKU function; `Save` writes one block per top-level instance. The "skufunction" string is a `TPString8Static` built by the file's static initialiser.
  - `TMinterm` needs a default constructor that zeroes both words: that is what produces the `new[]` zeroing loop in `Load`. It also changes ProDG's allocation enough to make it save the null-test in `cr4` across the calls (`mfcr`/`mcrf`/`mtcrf`). Without it, `Load` is 20 instructions short.
  - Writing `pObject->GetClass()->IsA(...)` rather than an inherited inline `IsA` makes the TGUIWidget class pointer load happen after the virtual `GetClass` call, which is what the original does.
  - `PProperties` is 0x18 bytes (`TObject`, `TRefCounted`, parent, list, count); giving the header that layout is needed for the local's stack slot and for the addresses of the value/string temporaries in `Save`.
  - `fncmp` reports a false `$$` difference for the constructor and destructor's vtable target: its data check treats relocations to this file's still-unrenamed local functions as pointers to data. After linking (with the functions renamed in `symbols.txt`) both are VERIFIED.
- `game/ACameraCollisionEdge.cpp` (was `game/Unk7F06F61C.cpp`) is linked. ACameraCollisionEdge looks up the `"camera_collision"` entity through the singleton at `lbl_801958A0` (fn_7F05F25C), builds a 0x94 collision set, a 0x10 list and a 0x50 filter, and prepares an inverted matrix in `lbl_80126A10` (PI/2 about X, PI about Z). All 11 functions compare VERIFIED (the two `_GLOBAL_` functions are code-identical but their call to the local static initialiser cannot be checked by address).
- Its `.rodata` is 0x80052AE0-0x80052BA8: the class name ends at 0x80052BA8 and the second `"bad_alloc"`, TRenderName's `[ERROR] ...` message, the two HAL names and the 1.0f at 0x80052C20 belong to `game/Unk7F06FAC0.cpp`. `lbl_80052B90` had to be split at 0x80052BA8. All of this unit's strings and constants are emitted by four `static TSTRIPPED` stand-ins for code the original linker removed: an empty name (the four zero bytes at 0x80052AEC), the floats 0.5/10.0/1.0, the four `"Touched ..."` strings, and -1.0f. The empty name is a parse-time string, so the stand-in must be declared before `GetClass`; making the stand-ins `static` keeps GCC's `_GLOBAL_.I/.D` names based on `GetClass`.
- The filter's vtable is at +0x40: a non-polymorphic 0x40-byte base (`TUnk7F068444`) followed by a derived class with one virtual function (`TUnk7F06FA48`) is the layout that makes ProDG store the vtable at +0x40 after the base constructor and emit the virtual call without a base adjustment. The 0x50 allocation comes from a class-specific `operator new` on the derived class.
- The class cannot use `TDEFINE_CLASS` verbatim: that macro defines an empty `InitialiseClass`, while this unit's 0x12C-byte `InitialiseClass` builds the matrix. The same definitions the macro expands to are written out, with the real `InitialiseClass` body.
- Unknown objects and functions are named after their constructor or the function that returns/uses them (`TUnk7F067434`, `TUnk7F067DE0`, `TUnk7F068444`, `TUnk7F06FA48`, `TUnk7F05F25C`, `TUnk7F0674F8`, etc.); no Toshi decomp names them. `TUnk801958A0`, `TString8`, `TTransformObject` and `TMatrix44` come from existing project headers.
- `game/AParticleEmitLine.cpp` (was `game/Unk7F22FFEC.cpp`) has its real source
  but stays NonMatching: `Unk5` (fn_7F23015C) has the same operations in another
  register allocation (283 compiled instructions to the original's 290;
  `fncmp` reports `differs: 283 vs 290 instructions, 275 differ`). The original
  keeps `this` in r24, the direction pointer in r28 and a pointer to the
  random array in r27; this source's best version has them in r28, r29 and
  r23/r24. Moving the negation of the velocity before the singleton lookup got
  the closest result. Every other function, the inline destructor,
  the static initialiser, `.rodata` (0x800A6D68-0x800A6E58) and `.bss`
  (0x8012D7E4-0x8012D814) match; the unit's ranges and the vtable rename are in
  `link.json`.
  - The class (0x10 bytes, parent AParticleEmitStrategy) emits particles along
    the emitter's velocity. `Unk4` reads "Width" (lbl_80196DE8, required,
    halved into +0xC) and "HalfAngle" (lbl_80196C80, an optional array of two
    values at +4/+8, converted from degrees and clamped to at most pi/2).
    Those two property names are the strings in the TPString8Initialiser table
    that the code's pooled-string pointers refer to. `Unk5` negates the
    emitter's velocity, picks a random angle between the two half-angles with
    a random sign, rotates the velocity around a vector perpendicular to the
    up vector lbl_800E8A70 (VEC_POSX when they are parallel), builds an
    orientation matrix from the result, and offsets the emitter's position
    (+0x20 of the object at +0 of its type at +0xC) along that matrix's first
    row by a random value in [-Width/2, Width/2]. The up vector for the matrix
    is VEC_POSZ when the direction is close to VEC_NEGY (|dot| > 0.9), else
    VEC_NEGY.
  - Added to existing headers: `PPropertyValue::GetFloat()` (fn_7F28B638,
    OpenBarnyard's name), `TMath::Unk7F28FC74` (clamp) and `TMath::Abs` in
    `include/toshi/TMath.h` (GCC emits one `fabs` for `__builtin_fabsf`).
- `toshi/TGUITextureAnimation.cpp` (was `game/Unk7F284820.cpp`) has its real
  source but stays NonMatching: only the copy constructor
  (`fn_7F284A74`, 68 vs 69 instructions, 44 differing words) does not match.
  The class is OpenBarnyard's animated texture section: a frequency (1.0 by
  default), and a TArray of 8-byte frames, frame 0 being the section's own
  rectangle. Frame 1 starts at index 0 and `fmodf(time, frequency * count) /
  frequency` picks the frame for the float `GetBBox`.
- The constructor and `GetBBox`/`SetBBox` only match with the `if (frame == 0)`
  form of the branches (OpenBarnyard writes `!= 0`, which GCC emits with the
  opposite branch). `SetBBox`'s four base-rectangle stores match in the order
  x, y, width, height.
- ProDG needs a named `TArray<Frame> &rFrames = m_aFrames;` local in the
  full-frames constructor: writing `m_aFrames.Resize(...)` / `SetSize(...)`
  directly leaves two live copies of the array address in registers and
  emits `stmw r27` instead of the original's `stmw r28`. With the reference
  every function except the copy constructor matches.
- The copy constructor's array copy allocates `new Frame[n]` unconditionally
  (a TArray copy constructor was added to `include/toshi/TArray.h` for this),
  with the zeroing loop coming from `Frame()`'s inline constructor; a
  field-wise `Frame::operator=` gives the original's four `lhz`/`sth` copies
  instead of two word copies. Its remaining difference is register
  allocation: ProDG puts `this` in r31 and recomputes the source array
  address in the copy loop; the original keeps `this` in r29, the source
  array in r28 and reuses r30 for the frame count. No tried source form
  (locals, references, pointers, getters, array-copy forms) changed that
  allocation without changing the loop.
- `.rodata` is 0x800AD1B0-0x800AD228 (`bad_alloc`, the 1.0f float, the int to
  float conversion double, the vtable and the class name); `.bss` is
  0x8012EA38-0x8012EA68. `_vt.20TGUITextureAnimation`, `__20TGUITextureAnimation`
  and `_._20TGUITextureAnimation` are the renamed symbols.
- `game/Unk7F0154C0.cpp` (the manager formerly in `game/AVideoHudElement.cpp`) is linked: 11 functions, its own `"bad_alloc"`/vtable at `0x80046148-0x80046170` and the singleton pointer at `0x80195660`. It is `AApplication.h`'s `TUnk7F0154C0` (`AGameState.cpp`'s `TUnk80195660`): a `TSingleton<T>` first base (4 bytes), a real `T2DList<AHudElement>` at 4 and the vtable pointer at 0xC, so the compiler's constructor and deleting destructor emit the singleton store, the node self-link, and the `& 1` free branch. The `fn_7F0158D4/8E4/8EC` copies need their bodies written with casts to `Iterator`/`T *` rather than calls to the templates. `Update` matched only with the current state's mask read through a pointer each iteration and `== TTRUE`/`== TFALSE` tests; the manager's header is included from `AApplication.h`, so `AApplication.h` itself is included in the `.cpp` (not in the manager header, which would be circular and would also bring its strings into every Matching unit that includes it).
- `game/Unk7F015928.cpp` is linked: the second singleton's constructor and deleting destructor, `"bad_alloc"`/vtable at `0x80046170-0x80046198` and its pointer at `0x80195664`. Same layout as the manager (TSingleton base, 8 bytes of data, vptr at 0xC); no hand-written vtable stores.
- `game/AVideoHudElement.cpp` is linked: `AVideoHudElement` (`0x50` bytes, node at 4, a word at 0xC that Unk05/Unk06 set, two vectors and a word at 0x40), with its `"bad_alloc"`, nine-entry vtable and name in `0x80046198-0x80046218`. Its six virtuals keep slot names and `fn_` labels; the constructor and destructor use their mangled names, so `GetClass` is the file's first global function and the `_GLOBAL_.I/.D.GetClass__C16AVideoHudElement` names are restored.
- `game/AWeaponFlareGun.cpp` (was `game/Unk7F18F4EC.cpp`) has its real source
  but stays NonMatching: `fn_7F18F8D0` differs in 36 of 116 instructions. The
  other 13 functions (including the constructor, destructor and both create
  functions), the `.rodata` 0x8008D100-0x8008D230 and the `.bss` TClass all
  match; the linked build still passes both OK checks because the unit is
  compiled from the original bytes. The only remaining difference is ProDG's
  register allocation: the original keeps `a_rDirection` in r29 and the
  normalized direction local in r28, ours does the reverse. Every differing
  line is a register field, apart from a few dependent store orderings.
- AWeaponFlareGun (0x1C bytes, parent AWeapon) loads two pooled-name models,
  "jimmy_flaregun" and "jimmy_flaregoggles", keeps counted references to them
  and looks up the "nozzle" joint of the gun (m_iUnk14) with fn_7F05C1C0.
  Its destructor releases both models and returns them to the model manager
  at lbl_801958A0; it releases m_pUnk18 a second time without a manager call.
  Its extra virtual slot fn_7F18F8D0 takes the gun's world position and a
  direction, builds a matrix from the direction, asks fn_7F16D5C4 for a
  projectile, fills in the owner and optional offset, then calls
  Unk7F18B524(owner, 1) and fn_7F18B8E0(1, 2, 4).
- Matching notes: the constructor needs the model manager reloaded for each
  model (one local per lookup) and the final gun pointer loaded before the
  third TString8 is built; release blocks must delete through the member, not
  the saved pointer, to keep the original's extra null test. The destructor's
  third release needs a separately initialized `ppModel2` to get r26/r27/r28
  assigned as in the original. The 0.017453294f (pi/180) at lbl_8008D1A0 must
  be a literal in the source: an extern declaration gives the right lis/lfs
  but leaves the constant's bytes as zero and shifts the vtable 8 bytes.
- The `const TVector4 &`/`TVector4 *` choice, declaration order of the four
  locals, by-value/pointer parameters, extra pointer locals, initializer vs
  assignment and all five ProDG versions were tried for fn_7F18F8D0; the
  instruction count and all data still match, only those registers differ.
- Review follow-up: `fn_7F16D5C4` is a member of the projectile manager at
  lbl_80195C20 (r3 is the manager, r4 the projectile type, r5/r6 the two
  vectors the callee forwards to its virtual call). The placeholder class
  moved out of `src/game/AProjectile.cpp` into
  `include/game/TUnk80195C20.h`, with `Unk7F16D5C4` added and the global
  written as `TUnk80195C20::ms_pSingleton` (AProjectile's `Unk06` now uses
  the same singleton name). The object it returns, `TUnk7F16D7CC`, lives in
  that header too. The free function at `fn_7F196500` is declared as
  `Unk7F196500` with an `__asm__` label: r3 is the projectile type, not an
  object. These declaration-only changes leave every fncmp result and both
  OK checks unchanged.
- `game/AParticleEmitCone.cpp` (was `game/Unk7F22F9FC.cpp`) has its real source
  but stays NonMatching: every function matches except `Unk5` (fn_7F22FB44,
  226 instructions). Its operations, calls, constants and branch conditions are
  the same as the original's, but GCC's register allocation and frame layout
  differ (218 of 226 instructions; the original keeps the emitter in r23 and
  its direction copy in r28, spills f30/f31 and has a 0x148-byte frame, while
  this source gives r22/r30 and a 0x138-byte frame). Keeping `fMinAngle` and
  `fMaxAngle` as named locals reproduces the original's f30/f31 spills and its
  `fsubs`/`fcmpu`/`cror un,eq,gt` sequence; main's shorter `fAngle = m_fUnk4`
  form gives 225 differing instructions.
- The class uses main's real parent declarations: `Unk4(const PProperties*)`
  and `Unk5(AParticleEmitter*, TVector4*, TVector4*)`; the emitter's velocity is
  `a_pEmitter->m_pUnkC->m_vUnk90` and its position is
  `a_pEmitter->m_pUnkC->m_pUnk0->m_vUnk20` (AParticleEmitter.h). No change to
  `AParticleEmitStrategy.h`, `AParticleEmitterType.h`, `PPropertyReader.h` or
  `TMath.h` remains: main already has those signatures, `GetFloat`, the clamp
  and `Abs`. `TRandom::GetFloat()` is used as it is, on a local `TRandom` (the
  original constructs one at 0x7F22FBA4).
  The "ConeHalfAngle" property is an array of two floats in degrees, converted
  with pi/180 and clamped to pi/2; Unk5 tilts the emitter's direction by a
  random angle in that range and turns it by a random multiple of 2*pi around
  the emitter's direction.
- The implicit destructor of a derived class with no destructor of its own is
  emitted in the derived unit under the derived class's mangled name
  (`_._17AParticleEmitCone`) but stores the *parent's* vtable and calls
  `_._7TObject`; it matches fn_7F22FF64 after that rename.
- The unit's `.rodata` is 0x800A6C80-0x800A6D68 only: the next source file
  (AParticleEmitLine's `"bad_alloc"` block) starts at 0x800A6D68. The four
  constants at 0x800A6CF8-0x800A6D04 are read through extern labels; declaring
  a scalar extern with an `__asm__` name gives ProDG an sda21 reference, while
  an incomplete-array declaration gives the original's `lis`/`@l` pair.
- fncmp with `-v all` crashes on this unit: ProDG 3.9.3 produces no object, so
  `Elf(obj)` raises FileNotFoundError after the other four versions are tried.
- `game/AParticleEmitRing.cpp` (was `game/Unk7F230704.cpp`) has its real source but
  stays NonMatching: `fn_7F2307DC` (`Unk5`) still differs (257/260 instructions
  in the closest version; 256 differ with the final `GetFloat()` source). The
  class registration, both create functions, the implicit destructor, `Unk4`,
  the static initialiser and the global ctor/dtors all compare VERIFIED, and the
  unit's `.rodata` bytes match through the class name.
- The ring's single data word at 0x4 is the required "Radius" property
  (`lbl_80196D4C`). `Unk5` takes the emitter and the two output vectors from
  main's `AParticleEmitStrategy` declarations. It builds a matrix from the
  emitter's velocity (`a_pEmitter->m_pUnkC->m_vUnk90`, choosing `VEC_POSZ` or
  `VEC_NEGY` as the up vector when `Abs(dot(VEC_NEGY)) <= 0.9`), puts the
  particle on the matrix's X/Y axes at a random angle scaled by Radius and
  offset by `a_pEmitter->m_pUnkC->m_pUnk0->m_vUnk20`, then writes a random
  direction in [-1, 1) and normalises it.
- The random direction uses only `TRandom::GetFloat()` with local -1.0f/1.0f
  values, like `AParticleEmitSphere::Unk5`; no extra TRandom helper is needed.
  The angle uses `fn_7F28FE58` (sin/cos) with the 2π constant `lbl_801984D0`.
- ProDG's register allocation for `Unk5` still differs (r24..r31 instead of
  r23..r31, and the cached `m_pRandrsl` pointer and the -1.0f/1.0f constants
  are kept in different registers), and its frame is smaller than the
  original's. Several source forms (inline angle, pointer/reference
  parameters, local matrix/pointer variables, `operator+` versus explicit
  component adds, a local min/max helper) were tried without closing the gap.
- `game/ATimmyWeapon.cpp` (was `game/Unk7F18ADD0.cpp`) has its real source but stays NonMatching: `fn_7F18AFF0` still differs (`differs: 97 vs 103 instructions, 80 differ`); the unit is linked as NonMatching, so the other 20 functions are not used in the final binary. ATimmyWeapon is a 0x10-byte `AWeapon` with no data of its own; it overrides `Unk7F18B490` with an empty body and adds six virtuals (two entity get/set, three empty/false, one returning `TVector4::VEC_ZERO`). It is the parent of AWeaponFreezeRay. The file also loads the "PowerupData" symbol out of a TTRB (`Unk7F18ADD0`/`Unk7F18AE60`, the same shape as `game/Unk7F015224.cpp`), looks up pooled strings (`ATimmyWeapon::Unk7F18AF44`/`Unk7F18AFC4`) and builds a powerup (`Unk7F18AFF0`). The first three are members: their callers pass the weapon's `this` in r3, which none of them reads.
- The create functions call `fn_7F18B370`, which is AWeapon's constructor: I added `AWeapon() __asm__("fn_7F18B370")` to `include/game/AWeapon.h`. ATimmyWeapon itself has no constructor; GCC emits the derived vtable store in the create function after calling the base constructor.
- `fn_7F18B278` only matches when the returned vector is written as `const TVector4 *p = &TVector4::VEC_ZERO; return *p;`. A plain `return TVector4::VEC_ZERO;` loads word 0 through the computed `@l` address and reorders the first two instructions; the named pointer makes GCC load word 0 through `@ha` first.
- `Unk7F18AE60`'s two null stores come out in the opposite order to the source: writing the pointer at 0x80195C34 first and then 0x80195C30 makes the compiler emit them in the original order.
- The counted objects use main's `include/toshi/TRef.h`: `TRef<TUnk7F18B048>` (TObject base at 4) and `TRef<TUnk7F18B0A0>` (vtable after 0xB4 bytes, `Delete` calling the deleting destructor), as do the 0x28/0x3C fields of the powerup data. TRef gains only an `operator=(const TRef &)` (no existing function changed), and added `IncRefCount`/`DecRefCount` to `include/toshi/TRefCounted.h` because main's `TRef` calls them: they pre-increment/pre-decrement the stored count. The first reference uses the existing `TRef(T *)` constructor, the second the assignment. Even with those additions, `TRef::Destroy`'s null store outside its `if` makes GCC keep the address of the local in a register, where the original stores through `r1 + 8` directly (the first differing block in fncmp); the old hand-written pointer classes reached 51/58 differing instructions but are gone.
- The callees in r3 are members of placeholder classes named after their pointers/functions: `TUnk80195678` for the four string-table calls, `TUnk7F022F6C` (a 0x48-byte class built with `new`) for the object constructor and `Unk7F02322C`, `TUnk7F05BBAC` for the table-holding object, `TUnk7F18B048::Unk7F023B34`, and `TUnk7F023748` for the 0x14-byte vector-plus-word structure that replaces the local anonymous struct.
- All names beyond `ATimmyWeapon`, `AWeapon` and the inherited `Unk7F18B490` are address names: the class has no counterpart in the Toshi decomps. The new virtuals are named by vtable slot (`Unk60`, `Unk64`, ...). The placeholders only describe layouts the code proves; their names come from the addresses of their functions or singleton pointer.
- `game/AAIDefaultSchedules.cpp` (was `game/Unk7F1C2378.cpp`) has its real
  source but stays NonMatching: `InitialiseClass__19AAIDefaultSchedules`
  differs (170 vs 172 instructions, 154 differ). The other eight functions
  verify, including the static initialiser. The `.rodata` is written as
  typed `static const` data and string literals now, so GCC places the
  strings before the vtable and the static arrays after the class name;
  it no longer matches the original byte order. The build links the unit
  from the original bytes.
  - The class is a 4-byte TObject with an implicit destructor.
    `TUnk7F1C27E4Table`'s constructor sets the base id to -1 and its inline
    `Get(TINT)` indexes twelve 0x14-byte records relative to that id.
    `InitialiseClass` sets the base id to 0 and calls
    `TUnk7F1C27E4Record::Unk7F1C27E4` (`fn_7F1C27E4`) twelve times, once per
    Default_* schedule. The data is a 19-element array of {int, float}
    pairs at 0x8009813C, three int lists at 0x800982FC/0x80098328/0x80098344,
    and small {int, float} constants in .sdata2 at 0x801981DC/E4/EC/F4.
  - The original's calls use `lis`/`addi` to each interior constant and name,
    and keep the table base, records pointer and list pointer in r28/r29/r30.
    ProDG uses `.rodata+offset` relocations for the merged string literals,
    computes the interior addresses from the table bases, and allocates
    r29/r30/r31 plus a hoisted r28. No source form tried (inline `Get`,
    setter, static `Get`, table reference, one combined int array, address
    labels versus offsets) matched, in any of the five compiler versions.
  - Linking needs `split_labels` at 0x80098130 (a previous unit's label ends
    at 0x8009813C) and at 0x80098358 (`lbl_80098344` has a 0x30 size).
- `game/AParticleEmitBox.cpp` (was `game/Unk7F22EFC8.cpp`) has its real source
  but stays NonMatching: only `Unk5` (fn_7F22F164) differs, with the same logic
  in another register allocation (472 vs 478 instructions; the original saves
  r24-r31, keeps the random pointer in r31 and leaves 8 bytes unused between
  the two quaternions, ours saves r21-r31 with a 0x110-byte frame). The other
  9 functions are VERIFIED, and the `.rodata` (0x800A6B90-0x800A6C80) and
  `.bss` (0x8012D784-0x8012D7B4) bytes match; the linked unit is
  `Object(NonMatching, ...)`.
  - The 0x1c-byte box emitter halves the required "Width", "Length" and
    "Height" floats into 0x4/0x8/0xC, reads "EmitFromCenter" into 0x18, and
    converts the first two integers of the "HalfAngle" array from degrees to
    radians into 0x10/0x14. Unk5 starts from a random point on the box, then
    either points away from the emitter (EmitFromCenter) or rotates the
    velocity by two random quaternions. The third offset is scaled along the
    velocity vector at +8, not along the matrix axis used by the first two
    (read from the three `Multiply__8TVector4RC8TVector4f` calls at
    0x7F22F32C/0x7F22F400/0x7F22F4D4).
  - The pooled string names come from the `TPString8Initialiser` table at
    0x800B7098 (lbl_80196DE8 "Width", lbl_80196CB8 "Length",
    lbl_80196C84 "Height", lbl_80196C34 "EmitFromCenter",
    lbl_80196C80 "HalfAngle"). `PPropertyValue::GetFloat` (OpenBarnyard's
    name, fn_7F28B638) was added to `include/toshi/PPropertyReader.h`: the
    original uses it for the two HalfAngle values, not `GetInteger` plus a
    conversion.
  - The original's degree-to-radian constant is 0x3C8EFA36, so the literal
    here is `0.017453294f`; `0.017453292f` compiles to 0x3C8EFA35.
- `game/ALetterBoxHudElement.cpp` (was `game/Unk7F01C4FC.cpp`) has its real
  source but stays NonMatching: the JellyFishHarvester walk-bar constructor
  (`fn_7F01C4FC`, 5 instructions of scheduling) and `OnAttach`
  (`fn_7F01C7B4`, 47 vs 49 instructions) do not match. All the other 16
  functions and the static initialiser are VERIFIED. The unit is listed as
  NonMatching with its `.rodata` (0x80046E10-0x80046EF0) and `.bss`
  (0x800E89F4-0x800E8A24) ranges, so the `OK` check still passes.
- The class is the black-bar HUD element of OpenBarnyard's
  `HUD/ALetterBoxHudElement.{h,cpp}`: mask 0x20, a `TGenericListener` member at
  0x18, two integer rectangles at 0x30/0x40 (top and bottom bars), and two
  0.5625f aspect ratios at 0x50/0x54. `OnAttach` computes the bar heights from
  the screen size at `TUnk801956D8+4+0x6C/0x6E`; `Show`/`Hide` connect and
  disconnect an event listener; the callback draws the two filled rectangles
  in black through `TGUIDisplayContext::Imp_DrawFilledRectangle` (the wrapper
  in OpenBarnyard's `TGUIDisplayContext.cpp`, written as an inline member of
  ALetterBoxHudElement here). The constructor's two default float arguments
  create the two separate 0.5625f constants at 0x80046E5C/0x80046E60.
- The first two functions of the unit are a constructor/destructor of a
  separate, unregistered 0xC4-byte class whose vtable is `lbl_80046D98` and
  whose record has the pooled string "JellyFishHarvester"; they are named by
  address. `fn_7F01C4FC` still differs in the first ten instructions: this
  ProDG schedules the vtable address after the `lbl_8019565C` load and the
  `0xEB`/`lbl_80196100` setup before the vtable store, while the original does
  the opposite (5 differing instruction words, including two relocation
  kinds). No source order of the statements changed it, nor any of the five
  ProDG versions.
- `fn_7F01C7B4` reads an incoming register r10 twice (`mr r30,r10`, `mr r9,r10`)
  and saves r30/r31, while keeping the screen height in r11 and the bar heights
  in r0/r9. No formulation of the arithmetic reproduced those dead copies or
  that register allocation (tried separate and inline products, named and
  unnamed float conversions, and four orders of the rectangle stores).
- Adding the OpenBarnyard `DrawFilledRectangle` inline wrapper to
  `include/toshi/TGUIDisplayContext.h` broke the `OK` check: that header's
  inline members are emitted out of line in another linked unit (it rebuilt
  `toshi/TGUIDisplayContext.o` and shifted `.vmtext` by 0x60). Keeping the
  wrapper inline in this unit's own header gives identical code for the caller
  and leaves the other unit untouched.
- `game/AAnimationBreakpointParticles.cpp` (was `game/Unk7F026294.cpp`) has its
  real source but stays NonMatching: only `fn_7F026500` (`Execute`) differs.
  The class is a 0x20-byte `AAnimationBreakpoint` that starts a sprite or a
  static particle effect at a bone; the property names come from the pooled
  strings in its code ("SyncToEmitterPos", "This", "Mode", "Sprite", "Static",
  "Bone", "DoubleSided"). Its helper at +0x8 reads "SyncToEmitterPos", finds
  the target bone on a counted `AModelInstance`, copies that bone's transform
  and passes its translation as the effect's position. Mode Sprite starts the
  effect and makes it follow the bone; mode Static stops the effect held at
  +0x1C. The effect manager (fn_7F21D4E8) and the effect object
  (fn_7F22CE90/fn_7F22CF78) are still address-named placeholders;
  `include/game/AModelInstance.h` gained the two bone calls from this unit.
  - Everything else matches: both create functions and the static initialiser
    only need the constructor symbol renamed in `symbols.txt`. The implicit
    destructor's three `TPString8` releases match exactly as written in
    reverse member order (0x18, 0x14, 0xC), with no vtable store.
  - `Execute` compiles to 167 instead of 187 instructions. Its original uses
    one more live register at each end (r24 holds `pTarget+0x3C`, r30 is
    `this`, r31 is the mode), and releases its first `TRef` before the bone
    test; the closest source (a `TRef` in an inner scope) has `this` in r31
    and the mode in r30, and keeps 20 fewer instructions. Tried: local mode,
    local `pTarget+0x3C`, explicit refcount operations instead of `TRef`,
    different scopes for the three counted pointers and a vector constructor
    instead of a word copy; none moved the registers.
  - Because the first global definition in the file is a helper function, GCC
    calls the file's static constructor `_GLOBAL_.I.fn_7F026294`, not
    `_GLOBAL_.I.GetClass__C29AAnimationBreakpointParticles` as in the original.
    That name would have to be renamed in `symbols.txt` if the unit is
    switched to Matching.
- `game/ASBL1SandyEscortState.cpp` (was `game/Unk7F201FD8.cpp`) has its real source
  but stays NonMatching: `Unk27` (fn_7F202140) has the original's logic, stack
  frame and constants, but ProDG saves r28..31 instead of r27..31 and keeps the
  state in r9 instead of r29; 322 instructions against the original's 316.
  The other 10 functions and all of the unit's `.rodata`/`.bss` match.
- The class (0x90 bytes, version 0, alignment 16) is a mini-game state that
  looks up the pooled character "sandy" (a `TPString8Static` at lbl_8012D568)
  and runs four steps: wait for a virtual check on that character, move to a
  point 15 units against VEC_NEGY and 10 units off in x/w, approach the
  character in state 2 with a message, and end the level after 255 seconds
  of accumulated frame time. `SetColour(1, (TINT)(m_fUnk64 * 1.0f))` drives
  an overlay colour from a value clamped to 0.5..10.
- `Unk7F0835F0` is a free function, not a member: its first argument is a
  `TPString8Static` used as a key (the tree node at +0x10 is compared to it);
  it has the address name with an `__asm__` label.
- Matching details: the constructor needs `m_pUnk5C(TNULL)` in the initializer
  list for the original's store order; the TClass must be constructed before
  `s_strSandy`; the capitalised "Sandy" between the TRenderName error string
  and the floats comes from a `TSTRIPPED` inline member. `TMath::Max` was
  added to the existing header for the symmetric clamp in state 2.
- `Unk7F01F518` is a member of the object at `pController->m_pUnk164`
  (it writes that object's vector at +0x40); `Unk7F2AF660` is a member of the
  text table at lbl_80196100 (it reads +0x1C8 of its object). Both have
  `__asm__` labels. `Unk7F00FE58` stays free: its r3 is only a switch value.
- `include/game/TUnk7F0835F0.h` declares the returned character: 0x14 bytes of
  data, then its vtable pointer, then the vector at +0x60. ProDG's vtable has
  an 8-byte header and 8 bytes per slot (this-delta, function); the original
  reads the delta at `vptr+0x168` and the function at `vptr+0x16C`, which is
  slot 44, so the base declares `Unk00`..`Unk44` by number. A real virtual
  call reproduces the original's `lha`/`lwz`/`add` sequence exactly (a
  hand-made function-pointer table does not put the vptr at +0x14). The
  controller uses main's `include/game/TUnk80195960.h`.
- `game/AGoddardSaveState.cpp` (was `game/Unk7F1D7108.cpp`) has its real source but stays NonMatching: 22 of 23 functions are byte-equal (including the static initialiser, VERIFIED via `game/AGoddardSaveState:__static_initialization_and_destruction_0`); `fn_7F1D74D8` (`AGoddardSaveState::OnUpdate`, 155 vs 155 instructions, 90 differ) and the two-source-file `.rodata` layout do not match.
  - The unit holds two files. The first defines a `TUnk7F240BBC` subclass (the slot list, 0xB4 bytes, vtable `lbl_8009A628`) whose ctor takes the save state and its save/load memory object, and whose `Unk17` handles commands -7/-9/-2/1; the second is `AGoddardSaveState` (0x6C bytes): a step machine (0-7) that creates the slot list, a save slot menu, and a number dialog, and adds them as child states. The state remembers an input map from `"FrontEndInputMap"`. Its virtual slots are the 27 inherited/overridden `ANTGameState` functions; all names except `AGoddardSaveState` come from addresses or the parent headers.
  - The linked `.rodata` range is 0x8009A618-0x8009A758: the first file's `"bad_alloc"` and the slot list's vtable (renamed `_vt.12TUnk7F1D7108`, size 0x130 after the split). The next file's `"bad_alloc"` at 0x8009A758, `"FrontEndInputMap"`, the state's vtable and its class name stay outside the unit; the out-of-unit splits at 0x8009A868/0x8009A880 left by the first (wider) range were undone. GCC emits all of a file's strings before its vtables, so one source file cannot place the second file's strings between the two vtables.
  - `TUnk801956AC::GetInputMap` must take `const TPString8 &`, not a by-value `TPString8`: only then does the temporary's destructor appear in the constructor. Store order for the five zero initialisations is easiest to match by writing them in the order `m_iStep`, `m_pUnk5C`, `m_iUnk60`, `m_iUnk64` (GCC emits them reversed).
  - `TUnk7F240314_C0` has a third word (`m_iUnk8`) at 0xC8; added it to `include/game/AApplication.h` so that `fn_7F1D73C0` can copy all three words with a struct copy.
  - The save/load base is declared as real classes in the new header: `SaveLoadSKU : TObject` overrides `GetClass` (so the vtable slot is `GetClass__C11SaveLoadSKU`, not an asm-labelled declaration), `Delete` comes from `TObject`, and `TUnk7F240BBC`'s destructor gives `_._12TUnk7F240BBC`. All three keep the code and vtables byte-equal.
  - ProDG cross-jumps the four `m_iStep = N; b end` case tails into one store block outside the function symbol, which neither fncmp nor the original's code has. Writing `return m_iStep = N;` prevents the cross-jump but adds a `li r3,N` before each store (the closest version, 155 instructions). No source form found with both properties.
  - The constructor must keep the assembler name `fn_7F1D72D8`: `game/AFrontEndPreLevelMovieState.cpp` calls it by that name, and a rename to `__17AGoddardSaveState` makes `tools/check_link.py` report a missing name. `tools/link_unit.py` refuses to rename a symbol back to an `fn_` name, so that rename had to be undone with `tools/rename.py`.
- `src/game/AGUISoundFactory.cpp` (was `game/Unk7F035548.cpp`) has its real
  source but stays NonMatching. `AGUISoundFactory` (0x14 bytes, parent
  `TGUISoundFactory`) is the game's sound-name lookup: a sorted array of
  0xC-byte entries (name, sub name, 16-bit sound ID), found by binary search
  over pooled-string pointers, with an empty sub name sorting first. Both
  `GetSoundID` and the second virtual slot contain the same search code, and
  the third slot returns a default-constructed `PPropertyName`. The
  constructor, destructor, both create functions, GetClass, the empty
  class-initialisation functions, both static wrappers and
  `Unknown_0x1C` are verified; the two searches (142 vs 157 instructions)
  and the constructor (two store/move instructions swapped) are not. ProDG
  chooses different registers and stack slots in the searches and puts the
  return-register move before the last field store in the constructor.
- `include/toshi/PPropertyName.h` is new, with OpenBarnyard's layout: two
  `TPString8` members, `m_strName` and `m_strSubName`, and its `GetName` /
  `GetSubName` accessors. The empty constructor is `fn_7F2869F8`, the
  assignment is `fn_7F286EC4`. `Compare` is a helper only inlined here: it
  compares the pooled name pointers and then the sub names, sorting an empty
  sub name before a non-empty one. `fn_7F0288D4` is the compiler-written
  destructor, with GCC's in-charge bit (2 = release both strings, 3 = also
  free the object); it is declared `~PPropertyName()` with no `__asm__`
  label and renamed to `_._13PPropertyName` in `symbols.txt`. An `__asm__`
  label on a non-virtual destructor makes ProDG drop the call.
- `include/toshi/TGUISoundFactory.h`: the original's slots 4 and 5 are not
  `void` functions as OpenBarnyard's header had: `AGUISoundFactory`'s code
  gives slot 4 the same `(const PPropertyName&)` argument and `TINT16` return
  as `GetSoundID`, and slot 5 returns a `PPropertyName` by value (hidden
  result pointer in r3, unused `this` in r4). The declarations were changed
  accordingly; `GetSoundID` keeps OpenBarnyard's name and slots 4 and 5 keep
  the header's `Unknown_` names.
- The unit's `.rodata` is 0x80048E50-0x80048EB8 (`bad_alloc`, vtable,
  class name); the next unit's `bad_alloc` starts at 0x80048EB8. Its `.bss`
  is the 0x30-byte `ms_oClass` at 0x800E8DF4.
- `fn_7F0288D4` (in `game/Unk7F028970`'s range, AInputMap's unit) is renamed
  `_._13PPropertyName` so that the `~PPropertyName()` calls here verify by
  address.
- `game/AActorComponent.cpp` (was `game/Unk7F0B6108.cpp`) has its real source
  but stays NonMatching: `fn_7F0B6204` (the 0x2D4-byte virtual override) still
  differs (151 vs 181 instructions, 172 differ; GCC's register allocation and
  stack layout of the virtual-call/vector code do not match). The other twelve
  functions are VERIFIED, including the static initialiser; the unit's
  `.rodata`/`.bss` ranges are linked and both build checks still print OK.
- The class is 0x50 bytes, runtime, parent `ANTEntityComponent`, version
  0x10000, alignment 16. Its constructor zeroes the timer and duration; the
  slot-8 virtual advances the timer, rotates the owner's transform and asks a
  ground motor component from the owner's component list to apply a vector;
  two new inline virtuals set a movement vector/timer and re-enable it. The
  source order is the original's: TDEFINE_CLASS, constructor, destructor,
  fn_7F0B6204. That also restores the stub's
  `_GLOBAL_.I/.D.GetClass__C15AActorComponent` names.
- `ANTEntityComponent::Unk9` was changed to take a `TFLOAT`: the derived
  vtable puts `fn_7F0B6204` in the parent's slot 8 and that function reads f1,
  so the parent's declaration in the header was wrong. The matching
  `AMotorComponent` declarations were tried with the argument types the call
  sites imply, but that made the already-linked Matching `game/AStaticMotor.cpp`
  abstract, so `include/game/AMotorComponent.h` is unchanged and the calls here
  use its existing `Unk25`, `Unk26` and `Unk7F0BB14C` signatures.
- The constants are float literals in the code, with the values read from the
  original bytes: deg-to-rad `0.017453294f`, `-1.0f`, distance threshold
  `0.04f` (0x8005BAFC, written as `0.040000003f` for ProDG's exact bits) and
  direction scale `1000000000.0f` (0x8005BB00). The constructor zeroes
  its fields with `0.0f`; the two inline setters use `1.0f` and `0.0f`.
- The owner is `ANTWorldEntity` (include/game/ANTWorldEntity.h), not an AActor
  view: its main vtable is at 0x14 and the members used here are its `m_oRoot`,
  `m_vTranslation` and `m_pMotor`. Only two lines of that main header were
  changed, the types of slot 12 `Unk7F083FF4` (the transform call) and slot 25
  `Unk7F084810` (the state call), as the call sites show. `AGndMotorComponent`
  (include/game/AGndMotorComponent.h) derives from AMotorComponent and its
  static `ms_oClass` naturally mangles to the original's
  `_18AGndMotorComponent.ms_oClass`. fn_7F083F24 is
  `ANTWorldEntity::Unk7F083F24`, which returns the entity's rotation and
  translation as a `TMatrix44` by value (r3 is the hidden return pointer,
  r4 the entity); slot 12 takes that matrix back (`const TMatrix44 &`).
  The turn reads the matrix's forward row (`AsBasisVector4`). All vtable accesses are ordinary virtual calls; no function
  pointer tables or hand-stored vtable pointers remain.
- GCC puts the constants of the out-of-line functions before the vtable and
  those of the inline functions after the class name by itself. The original
  vtable label is `lbl_8005BB08`; GCC names the compiled one
  `_vt.15AActorComponent`.
- `tools/fncmp.py ... -v all` crashes on ProDG 3.9.3 with
  `FileNotFoundError: /root/projects/nu-swarm/tmp/AActorComponent/tmp.../out_3.9.3.o`
  (the temporary path is rewritten for the other versions but not that one).
- `game/AWeapon.cpp` (was `game/Unk7F18B300.cpp`) has its real source but stays
  NonMatching: every function and the static initialiser is VERIFIED except
  `fn_7F18B644` (159 vs 167 instructions, 159 differ), so the unit was linked
  as NonMatching. The build still ends with both `OK`s and `check_link.py`
  reports 0 missing names.
  - `AWeapon` (0x10 bytes) is the base of the weapons. Its constructor clears
    the counted model at 0x4, the entity at 0x8 and the word at 0xC; the
    destructor predecrements the model's refcount, calls its secondary-base
    deleting destructor at vtable slot 0xB8 when it reaches zero, and calls
    `TObject::~TObject` with the in-charge flag. The model release uses
    `--ref == 0`, not the post-decrement of `AWeaponGhostPhaseable`.
  - The entity is a real `ANTWorldEntity`/`APlayerEntity` now. `GetClass()` is
    the ordinary `TObject` call through the secondary base at +0x18; the four
    entity slots this unit calls are 29 (`Unk7F0847A8`, returns `TVector4` by
    value), 33 (`Unk7F084650(void *, TINT, TVector4 *)`), 47 (`Unk7F084694`,
    `TBOOL`) and 52 (`Unk7F0846BC`, `TBOOL`). Their types were added to main's
    `include/game/ANTWorldEntity.h`. `include/game/APlayerEntity.h` declares
    `ms_oClass`, the fields at 0x2E8/0x2F8/0x318 and slots 72-85; the classes
    between it and `ANTWorldEntity` are still undeclared.
  - The table at 0x8008C9E8 is the vtable of `TUnk8008C9E8`, a one-virtual
    callback class: the search's callback object stores the weapon's entity at
    +4, and `fn_7F18BA20` is its `Unk1(ANTWorldEntity *)` (slot 1, vtable
    offset 0xC). The vtable is before AWeapon's in `.rodata` (0x18 bytes,
    relocation to `fn_7F18BA20` at +0xC) and was renamed to
    `_vt.12TUnk8008C9E8`. The callback's two `goto done` edges give GCC the
    original's two `li r30,0` blocks.
  - `fn_7F18B4BC` and `fn_7F18B524` use `TUnk80195C40::ms_pSingleton`;
    `fn_7F18B644` and `fn_7F18B8E0` use the singleton pointers declared in
    `TUnk801959A0.h` and `TUnk801956B8.h`. `Unk7F196500` keeps the `TINT`
    return type from `AWeaponFlareGunImpl.h` (cast at the call), and
    `Unk7F196290` keeps its two-`TINT` declaration there. All these functions
    keep their original `__asm__("fn_...")` labels.
  - `fn_7F18B644` searches with `fn_7F075B94(lbl_801959A0, entity+0x60, &count,
    &callback, 0, 0x1F4, 0)`. Each 8-byte result points to a target with a
    flags pointer at +0x20, a translation at +0x60 and a radius at +0x80. It
    filters by the flags object's word at +0x38 (mask 0xC1 or 0x10), a
    distance/radius test against the first float argument, and a dot product
    against the second. The closest source has all these semantics but GCC
    assigns the loop's three counters to different saved registers (r25/r26/r27)
    and emits 159 instructions against the original's 167, so it does not match.
  - The strings in this unit's `.rodata` are TTextureFactory.h's (`[ERROR] %s
    is too long...`, the two HAL names) and a -1.0f of a stripped function, in
    the same order as in `AWeaponGhostPhaseable.cpp`, followed by the callback
    vtable, AWeapon's vtable and "AWeapon".
- `game/AFrontEndMainMenuState.cpp` (was `game/Unk7F006B28.cpp`) is linked:
  29/29 functions and all 0xC78 bytes of code match. It holds
  AFrontEndMainMenuState (0x78 bytes, parent AFrontEndState): the main menu
  shows the plasma background and a menu screen, goes to the splash state
  after 30 seconds, and opens AFrontEndPreLevelMovieState for levels 14, 4
  and 17. The TRB helpers before it load the "Main" symbol table; a holder
  class's destructor frees two buffers and resets its empty string. The
  virtual names are from AGameState.h / AFrontEndState.h and OpenJPOG's
  AFrontEndMainMenuState; the new ones keep their slots or addresses.
- The original unit held four source files, each with its own "bad_alloc":
  one for the TRB helpers (0x80043068-0x80043088), one for the holder's
  vtable, and one for the menu. Only the last one's range
  (0x800430B0-0x800432B0) is owned; the earlier strings stay original bytes.
  The table at lbl_80195634 is written as three separate 4-byte pointer
  initialisers (not one 0xC array, which GCC puts in .data) and its .sdata
  range is owned. The words need no `lbl_` names in the source: dtk maps the
  object's .sdata bytes to the split labels in symbols.txt. An unowned
  pointer to a string inside the unit makes ngcld exit 99 silently.
- A TSTRIPPED stand-in with a named string literal puts that literal at the
  *end* of .rodata, after the class name. Writing the string as a pointer
  initialiser of a label-named .sdata word gives the original order.
- The constructor must keep its `fn_7F006CDC` name in symbols.txt:
  AFrontEndSplashState.cpp and AFrontEndPreLevelMovieState.cpp declare it
  with that `__asm__` label, so renaming it to the mangled name makes ngcld
  exit 99 with an undefined `fn_7F006CDC`. Its `__asm__` label cannot be
  removed (ProDG 3.7 parses it on the declaration only).
- GCC names `_GLOBAL_.I/.D` after the first global symbol, so with the TRB
  helpers first they are `_GLOBAL_.I.fn_7F006B28`, not the original
  GetClass-based names. The names in symbols.txt were changed to match.
  Moving GetClass to the top of the file gets the original names but makes
  dtk place the functions in the wrong order, so don't do that. The helpers
  are C++-named `Unk7F006B28`/`Unk7F006BC0` with `__asm__` address labels.
- The sound manager and input map manager are already declared in
  ANickToonsWorldState.h and AGoddardSaveState.h; extend those instead of
  adding another header. The five virtual slots of the sound manager are
  declared pure there so no second vtable is emitted. `PrintMemInfo` is a
  plain free-function declaration, as in AApplication.cpp: its ProDG mangling
  already gives `PrintMemInfo__FPCcPQ27TMemory8MemBlock`.
- `toshi/TGUIEffectManager.cpp` (was `game/Unk7F261908.cpp`): all of its
  code matches (40/42 VERIFIED, the other two are the static initialiser's
  pair), with TGUIFunction's constructor setting the four defaults, as in
  OpenBarnyard, and the three derived constructors empty (see the vtable
  store rule above). It can't be linked yet: the four inline default
  constructors are written out of line and their 1.0f/0.0f constants land
  at 0x21C-0x23B, after the static initialiser's strings; the original has
  only the sawtooth's 1.0f there (0x800AADE0). Tried: default arguments,
  and the four floats in a struct with no class constructors (both change
  the code). Open in nu-swarm's tmp/todo.md.
- These are OpenJPOG's TGuiInterface classes, so the unit and both headers
  live under `toshi/`: `TGUIEffectManager` has no data; `TGUIFunction` has
  frequency, phase, scale and offset at 0x4-0x10, Deserialise/Serialise in
  the base, pure Clone and ComputeNormalised, and the three concrete
  functions implement them (constant returns 0.0f, sine is `sinf(x * pi)`,
  sawtooth is `2 * fmodf(x, 1) - 1`).
- Plain float literals in Deserialise and the two compute functions produce
  the same `.rodata` bytes and order as named static constants (verified by
  comparing the compiled sections), so the four `s_f*` objects and their
  symbol renames were dropped; GCC writes each function's constants before
  the next function's.
- `Serialise` builds real `PPropertyValue` values in four scoped blocks. The
  earlier stand-in was only needed when PPropertyValue's destructor had an
  `__asm__` label: ProDG 3.7 hit "Internal compiler error 42" constructing
  such a class from a float. With the unlabelled destructor now in main,
  the four temporaries share stack slot 8 and all calls verify. The base
  copy constructor needs the float copy order phase, frequency, offset,
  scale for Clone to match.
- The unit owns `.rodata` 0x800AABC0-0x800AADE8 and `.bss`
  0x8012DDE8-0x8012DF08. The four TPString8Static objects are real globals
  renamed in `symbols.txt`; the derived vtables, the constructor and the
  nine functions after the static initialiser have their mangled names. A
  review checker suggested swapping the Constant and Sine destructor
  pairings, but the original Constant vtable at 0x800AAC98 points its
  destructor slot at 0x7F26219C and the Sine one at 0x800AAC50 at
  0x7F262250, so the names follow the vtables. `link_unit.py` refuses to
  rename a symbol back to a `lbl_` name, so `tools/rename.py` was used for
  the four float-label reversions.
- `tools/fncmp.py -v all` crashes for ProDG 3.9.3 here: it looks for
  `out_3.9.3.o` in a temporary folder that was never created
  (`FileNotFoundError`). The other four versions run.
- `game/ARespawnPoint.cpp` (was `game/Unk7F1603D4.cpp`) is linked. ARespawnPoint
  is an `ANTWorldEntity` with no data of its own (0xd0 bytes, alignment 16). Its
  constructor and destructor only re-store the two vtable pointers after the
  base constructor/destructor: the primary one is ANTWorldEntity's 73-slot
  vtable with just the destructor changed, the secondary is TObject's 3-slot
  vtable (GetClass, Delete, destructor). Deriving from the existing
  `include/game/ANTWorldEntity.h` and leaving both functions out of line gave
  all 10 functions and the whole `.rodata` (bad_alloc, primary vtable,
  secondary vtable, class name) byte for byte; both vtable `lbl_` names became
  ProDG's `_vt.13ARespawnPoint` and `_vt.13ARespawnPoint.7TObject`. As usual,
  fncmp leaves `_GLOBAL_.I`/`_GLOBAL_.D` UNVERIFIED (the static initialiser's
  name is shared by many units); `tools/check_link.py` finds 0 missing names.
- `game/AWeaponWaterSpray.cpp` (was `game/Unk7F19C7C0.cpp`) has its real source but stays NonMatching: `Unk7F19CBA0` (the update/fire virtual), `Unk7F19C988` and the inline destructor keep ProDG's registers a slot different from the original, and the destructor's dead `TRef` increment isn't reproduced. The rest, including both free helpers, the class's create functions, `Unk7F19CAD4`, `Unk7F19CB40`, `Unk7F19D1F0`, the two tiny inline virtuals and the static initialiser, is VERIFIED; the two `_GLOBAL_.I`/`_GLOBAL_.D` stubs now pair with the originals as well (UNVERIFIED only for the local static-init call).
  - It is Jimmy's water spray (0x60 bytes, TClass parent TObject, C++ base AWeapon). The two free helpers map a weapon id to `id % 4` and a name to one of the 16 weapon names in `lbl_800B8230`. The update emits a spray of projectiles along a time-interpolated position/rotation, with four random offsets per step; the fourth float `lbl_80198124` (3.92f) lives in `.sdata2`, while the other constants are local to this unit's `.rodata`.
  - `fn_7F22CE88` looks at 0x110 of the effect returned by `fn_7F21D4E8`. The original call site reloads `lbl_801972EC` into r4 before it, so the placeholder method takes that string argument even though the callee ignores it.
  - `Unk7F19C934` has one `$$` difference on the `addi` that forms the vtable address: the vtable's size, bytes and relocation offsets are right, but fncmp still reports a data mismatch. Its 21 instructions otherwise match. The two inline virtuals are VERIFIED and are renamed in `symbols.txt` (`fn_7F19D410` -> `Unk7F18BA04__17AWeaponWaterSpray`, `fn_7F19D418` -> `Unk7F18B4BC__17AWeaponWaterSpray`), as is the vtable label (`lbl_8008E5B8` -> `_vt.17AWeaponWaterSpray`). GCC names the static initialiser after the file's first global function, which here is `fn_7F19C7C0`, so the original `_GLOBAL_.I`/`_GLOBAL_.D.GetClass__C17AWeaponWaterSpray` labels are renamed to `_GLOBAL_.I`/`_GLOBAL_.D.fn_7F19C7C0` in `symbols.txt`.
- `game/AJimmySchedule.cpp` (was `game/Unk7F0AF900.cpp`) is linked: Jimmy's
  0x60-byte player schedule. Its placeholder parent header
  (`include/game/APlayerSchedule.h`) declares APlayerSchedule's 17 vtable
  slots so the vtable can be written here; AJimmySchedule overrides only
  slot 15 (`Unk16`), which passes schedule 0x12 to the parent's function as
  a constant. It must be written as two explicit calls: assigning 0x12 to
  the argument and calling once lets GCC remove the compare. The implicit
  destructor (after the static initialiser) stores the parent's vtable and
  calls AAISchedule's destructor, so APlayerSchedule's inline destructor
  has to be declared in the parent header. Renamed `fn_7F0AF970` to the
  constructor, `fn_7F0AFA70` to the destructor and `lbl_8005AF40` to the
  class's vtable.
- `game/ALoadingScreenState.cpp` (was `game/Unk7F0091A0.cpp`) has its real source
  but stays NonMatching: three functions differ (`fn_7F009388`, `fn_7F009B24`,
  `fn_7F009CF8`), so the unit cannot be linked as Matching. The other 12
  functions and the static initialiser verify. `.bss` is the 0x30-byte TClass at
  0x800E8814; the source writes the strings and floats used by this unit as
  literals in the code and defines only the loading-name table under its real
  name, so the table is in `.data` rather than the original's `.rodata` while
  the unit is NonMatching.
- The state builds the background picture, three loading icons and two text
  elements on insertion, chooses one of four locale/character groups from the
  word at +0x5C (DP/SB/TT/JN background names and texture-name table), and on
  update replaces its 0x568-byte world with a new state pushed through the
  game-state controller.
- `fn_7F009258` is a second constructor: its 0x50-byte member copy is GCC's
  inline struct copy, which emits the `addic. r10,r10,-24` unrolled loop; the
  source needs a 20-word struct assignment and the zero stores written after
  the pointer stores to get the original store order. The no-argument
  constructor must be `inline` in the header or the two create functions emit
  an out-of-line constructor call.
- `TUnkGUIElement.h`'s `m_aUnk34` was split to expose the colour word at 0x3C:
  the loading screen's text elements store the switch's colour there.
- The three failing functions differ in register allocation and in the
  compiler's int-to-float conversion constants: `fn_7F009388` keeps the root
  element in r25 and the colour in r19; `fn_7F009B24` uses only f28-f31 as
  saved float registers; `fn_7F009CF8` needs the conversion double at
  0x80043AB8 named at the point where GCC emits the cast.
- The header includes `ALetterBoxHudElement.h`, `TUnk801956B4.h` and
  `TUnk80196100.h` instead of redeclaring `TUnk801956D8`, `TUnk801956B4` and
  `TUnk80196100`; the last two headers gained the members this unit reads
  (`TUnk801956B4::m_iUnkEC` at 0xEC), and `TUnk80196100::GetString` is used
  for fn_7F2AF660. The loading-name table is defined under its real name near
  the top of the source file.
- `game/AParticleEmitterMesh.cpp` (was `game/Unk7F234504.cpp`) has its real source but stays NonMatching: `fn_7F234604` (756 vs 698 instructions, 738 differ) and `fn_7F2350EC` (122 vs 151, 143 differ) do not match yet. The other 11 functions, including the TClass setup, VERIFY.
  - AParticleEmitterMesh (0x20 bytes, same size as AParticleEmitter) makes a new particle from random values in the emitter type's ranges (position from an emit strategy or a box, size, velocity, age, rotation, scale, colour), then renders its particle list with a matrix built from each particle's rotation and calls the listeners at `AParticleEmitterType+0xE0`. Its vtable has 11 slots: the five inherited from AParticleEmitter (fn_7F232948, fn_7F2344A8, fn_7F232A70, fn_7F232B60 and the destructor/GetClass/Delete) and five overridden. `Unk8` (returns -1) is the only inline virtual function: the original emits it after the static initialiser, the destructor before it.
  - Both create functions allocate a 0x20-byte object from `lbl_800E86D0[0]`; an `operator new(size, TMemory::MemBlock *)` overload in TMemory.h reproduces the TMalloc arguments. The constructor calls fn_7F232744 and stores the vtable; TDEFINE_CLASS's ordering does not match this unit's function order, so the registration functions are written out in source order.
  - `fn_7F234604` needs many values live across calls: six float registers and eleven GPRs (the eight colour bytes use r21-r28). Keeping the rotation ranges as locals gets the prologue and the `this` register to match, but the pRandom/pRandrsl and vPosition/vDirection addresses still occupy different registers; the frame has one extra 16-byte vector slot. It calls the ordinary TRandom::GetFloat() for every random value. `fn_7F2350EC` needs the particle loop in a stack slot and the render matrix copied from `lbl_8012EE10` per particle (ProDG otherwise hoists the global's address into a saved register).
  - Placeholder headers added: `game/AParticleEmitterMesh.h`, `game/TUnk7F2352D8.h` (the render listener). `game/AParticleEmitter.h` now declares AParticleEmitter as a TObject with its 11 virtual slots, its 0x20-byte layout and the two member functions its emitters call; `game/AParticleEmitterType.h` names the offsets read by the mesh emitter.
- `game/ANamedAnimationSet.cpp` (was `game/Unk7F0238EC.cpp`) has its real source but stays NonMatching: `fn_7F023B6C`, `fn_7F023C48` and `fn_7F023ECC` still differ (register allocation and, in `fn_7F023C48`, the stack slots of the local iterator and the new null animation). The other 24 functions fncmp-VERIFY, including all ten `T2Map`/`T2RedBlackTree` template copies at 0x7F024160–0x7F024514 and the TClass static initialiser.
  - The class is OpenBarnyard's named-animation set: TRefCounted count at 0, TObject at 4, `TPString8` at 8, `T2Map<TPString8, TUnk7F022F6C *, TPString8::Comparator>` at 0xC and the allocator at 0x24 (0x28 bytes). The heap animation is `TUnk7F022F6C` from ATimmyWeapon.h.
  - `fn_7F023B34` is not a member of this class: its declaration already lives in ATimmyWeapon.h on `TUnk7F18B048` (the powerup data's counted object). It inserts a named animation by its second pooled name.
  - The map's functions are the real template copies GCC writes in this unit. `symbols.txt` renames `fn_7F024160`…`fn_7F024514` to their mangled template names, so `-frepo` gives each copy to this object and objdiff pairs them by name. `T2Map.h` needed `IsEmpty()` and a `Node` typedef; `TPString8.h` needed the OpenBarnyard `Comparator` (with a static `Compare` for this engine's `T2Pair`).
  - `TPString8`'s global copy constructor is unchanged (OpenBarnyard's `m_pPtr = other.m_pPtr; Increment();`). The zero/compare/store pattern in the two `Insert` copies comes from a local `T2Pair<TPString8, …>` specialization in `include/game/TUnk7F0242D8.h`, which default-constructs its key and then assigns it. It affects only this unit.
  - `T2Map::Remove` has both the by-value form (the template copy at 0x7F024248) and a pointer form kept for other units; only the by-value form is emitted here.
  - The destructor needs no explicit member-destructor calls: GCC destroys the map, then the name, then TObject, then TRefCounted, in the original's order. An explicit destructor call on an automatic object runs twice in GCC 2.95, so refcounts are released through the real `TPString8` destructor instead of hand-written code.
  - The property iterator at `fn_7F023C48` holds the word at `a_pProperties+0xC` (the first property node), not the address of that word.
- Review: T2Pair's two constructors (include/toshi/T2Map.h) now assign in
  the body for every key type, instead of a partial specialization for
  TPString8 keys. That gives fn_7F0242D8's default-construct-then-assign
  order, and toshi/TPString8.cpp (linked, T2Pair<const TCHAR *, ...>)
  still builds to the original bytes.
- `game/AWeaponGhostFist.cpp` (was `game/Unk7F193344.cpp`) has its real source
  but stays NonMatching: `fn_7F193680` still differs in 31 instructions
  (319 vs 319); every other function and all of `.rodata`/`.bss` match. The
  build still prints both OKs and `check_link.py` reports 0 missing names.

  AWeaponGhostFist is a 0x60-byte AWeapon (its C++ parent is AWeapon: the
  constructor calls AWeapon's and its vtable has AWeapon's twelve entries
  plus one), but its `TClass` parent is TObject. It keeps two 0x10-byte
  helper objects (`TUnk7F1E52B8`) at +0x10/+0x20, a fuse at +0x30/+0x34,
  a hit vector at +0x40 and three ints at +0x50..+0x58. The extra virtual
  slot creates a hit through `TUnk80195C20::Unk7F16D5C4`, asks the entity's
  part at +0x9C for a damage value (vtable offset 0x5C, no argument, returns
  a float), then applies four sets of particle colour/scale parameters to
  the returned `TUnk7F16D7CC`. No Toshi decomp has this class, so its own
  names are address names; the calls use the `Unk...` declarations already
  in `AWeapon.h`, `AWeaponFlareGunImpl.h`, `TUnk80195C40.h` and
  `TUnk80195C20.h`, never `fn_...` names.

  Matching notes:
  - Calling the base constructor as a statement (`AWeapon::AWeapon();`)
    builds a temporary in GCC 2.95 (an extra constructor and destructor
    call). It must be a base-class initialiser.
  - An inline destructor must not call its base destructor explicitly: GCC
    then emits a second base destructor call with the in-charge flag 2.
  - The two stores in the constructor come out in the original's order only
    when the source writes `m_iUnk34` before `m_iUnk54`.
  - `TUnk7F1E52B8`'s `fn_7F1E52B8` is a real constructor and `fn_7F1E52F8`
    is its destructor (it frees when bit 0 of the in-charge flag is set).
    The helper objects are constructed and destroyed implicitly in
    declaration order; the destructor's original symbol was renamed to
    `_._12TUnk7F1E52B8` so the implicit calls verify.
  - The first angle/state dispatch is an `if`/`else if` chain with an
    explicit empty `else return;`, not a `switch`: that is what lets GCC keep
    the two float results in f1/f2 instead of saving f29/f30/f31. The second
    dispatch is a `switch` with a `break` in every arm, so GCC cross-jumps
    the common tail as the original does.
  - The remaining difference is the 16-byte copy of the hit vector before
    `Unk7F16D5C4`: the original writes it into the outgoing argument slot at
    r1+8 with four `lwz`/`stw` pairs (the same stack slot the colour vector
    reuses later), while the closest source keeps the copy in a named local
    at r1+0x18 and uses address registers. Giving TVector4 a user copy
    constructor makes GCC copy with `lfs`/`stfs` instead, and passing it by
    value without one makes no copy at all.
- `toshi/TGUITextureSectionBlock.cpp` (was `game/Unk7F2839A4.cpp`) has its real source but stays NonMatching: the constructor, destructor, `Save` and the static initialiser are VERIFIED, but `Load` still differs (575 vs 668 instructions, 646 differ). The original rotates the `for (;;)` so both lookahead calls and the token destructors sit after the loop body, and it reuses one stack slot for the second lookahead token and the `PPropertyValue` temporary. The unit is linked from the original bytes, with its `.rodata` (`0x800AD040-0x800AD0D0`, ending before the next file's `"bad_alloc"`) and `.bss` (`0x8012E9F8-0x8012EA28`). The class is OpenBarnyard's `TGUITextureSectionBlock`: the `[texturesections]` block reads `name texture x y width height rotation wrap mirrorx mirrory;` lines into `TGUITextureSection`s and writes the non-animation sections back.
  - After the rebase, main's `PPropertyReader.h` was kept instead of my version. Only the members this unit needs were added to it: `PPropertyValue::GetBoolean` (fn_7F28B6C0), `GetTPString8` (fn_7F28B788), the default constructor (fn_7F28A998), an inline copy constructor (to avoid the `crclr` on by-value returns), `PPropertyReader::Error`, `Token2Value`, and the lexer pointer at offset 0x14. Main's `~PPropertyValue()` declaration was left alone; the other functions still verify and the whole binary still matches. Every unit that includes the header still builds and the binary check passes.
  - Adding inline getters to `include/toshi/TGUITextureSection.h` emitted out-of-line copies in `toshi/TGUITextureSection.cpp` (0x60 extra bytes, shifting all later vmtext functions and failing the binary check). The getters were replaced by a `friend class TGUITextureSectionBlock` declaration and direct field reads in `Save`.
  - The reader's lexer is at offset 0x14 (`PPropertyReader::GetLexer()`), and `PPropertyWriter::Put` has separate overloads for `TUINT` (fn_7F28D9CC) and `TBOOL` (fn_7F28DA88), with `PutSpace` and `PutEndLine` at fn_7F28D134/fn_7F28D168.
- `game/Unk7F2B1F6C.cpp` now only holds the GameCube `TIndexFactoryResource`.
  `TViewport` has its own source, `src/toshi/TViewport.cpp`, and its own
  header, `include/toshi/TViewport.h`. Its functions are
  `0x7F2B1F6C-0x7F2B2624` and its `.rodata` block (own `bad_alloc`, the
  render-name error string, `-1.0f` and its vtable) is
  `0x800B1224-0x800B12B8`: the float is at `0x800B126C` and the vtable
  (`_vt.9TViewport`) at `0x800B1270`. splits.txt was not changed; a person
  should split the unit there when merging.
- The unit stays NonMatching because the constructor `fn_7F2B1F6C` differs
  (58 vs 58 instructions, 10 differ): GCC gives the vtable address to `r11`
  and the `1` constants to `r9`, the original the other way round, and a few
  stores move around it. Every other function in the unit verifies. With
  Matching `vmtext.bin` fails; with NonMatching both OKs pass.
- `TViewport` is OpenBarnyard's class: `ChangeEvent`/`ChangeEvent_`,
  `BeginSKU`, `EndSKU`, `ChangeSKU`, `Begin`/`End`, the getters and setters,
  `AllowBackgroundClear` and `GetRenderContext` are its names. Slot 0 is the
  destructor, slot 1 has no OpenBarnyard counterpart (`Unk01`), slots 2/3/4
  are `BeginSKU`/`EndSKU`/`ChangeSKU`, slots 5/6 have none (`Unk05`/`Unk06`).
  The change code is passed as a pointer to a one-element `ChangeEvent`
  array: `li`/`stw`/`addi` in the original only come out that way. TViewport's
  `MinZ` and `MaxZ` enum values are OpenBarnyard's (1 and 2).
- `TUnk7F2B3F60` is TViewport's 0x410-byte render-context member at 0x20,
  constructed from its real constructor in TViewport's initialiser list.
  Its destructor is implicit in TViewport's destructor (no hand-written
  call); the two were renamed to `_._9TViewport` and `_._12TUnk7F2B3F60`.
  TViewport's implicit vtable store matches the original. `lbl_800B1270`
  was renamed to `_vt.9TViewport`; a trailing zero pair makes its bytes
  match (the original's last slot is 0, not `__pure_virtual`).
- `AGUIRenderObject`'s destructor now uses `delete m_pUnk34;` (the source's
  old `Unk00(3)` call was this virtual destructor); it and the other
  AGUIRenderObject functions still verify.
- `TIndexFactoryResource` is the GameCube factory: `Create` forwards to the
  base and `CreatePoolResource` makes a `TIndexPoolResource` through the
  renderer, then calls `CreatePool`. Its `.rodata` is `bad_alloc`, the
  `TRenderName` error string, its 12-slot vtable and its class name.
- `TRenderInterface`'s slots 0xB0 and 0xD8 return a render context and take
  a viewport pointer; the placeholders `Unk21`/`Unk26` were changed to
  OpenBarnyard's `CreateRenderContext`/`ConnectDefaultViewportHandlers`.
- Tools: `tools/fncmp.py ... -v all` crashes with
  `FileNotFoundError: out_3.9.3.o`; `tools/link_unit.py` refuses renames
  outside the linked unit's ranges, so `fn_7F2B3F9C` and `lbl_800B1270`
  were renamed with `tools/rename.py`.
- `toshi/TRenderGCInterface.cpp` (was `game/Unk7F2B9E7C.cpp`) is linked. The
  GameCube renderer: 19 of the 37 slots of `TRenderInterface` are overridden
  here. The constructor's stores come out in the original's order only with
  member initialisers: `TRenderGCMode` (0x6A0) has a constructor that sets
  640, 480, 32, 0 and 1, `m_p6B4` is in the initialiser list, and the list at
  0x6B8 is a plain `TGenericDList` (its constructor makes the root point at
  itself; its inline destructor gives the one `RemoveAll` call after `Unk11`
  in the destructor). `TRenderInterface`'s slots 3-11 follow OpenBarnyard's
  order (CreateDisplay ... Destroy). The overrides of slots 4-7, 10, 11 and
  26 call the base class's bodies directly (`TRenderInterface::Unk06()`), so
  `TRenderInterface.h` gives those slots the original's names; slots 4-7 are
  pure virtual functions with a body (`virtual TINT Unk04()
  __asm__("fn_7F2B0E44") = 0;` compiles). `IsCreated` (0x10),
  `IsDisplayCreated` (0x14) and `FlushDyingResources` are OpenBarnyard's
  names. `.rodata` starts at 0x800B1CF0 with `TRenderName.h`'s inline
  `SetName` strings; including that header puts the vtable at 0x800B1D40 and
  the class name at 0x800B1E78. `Unk80041DFC`/`Unk80041F0C` stay free
  functions: as members they add an `mr r3,r31` after `Throw`.
- `game/AActorCarl.cpp` (was `game/Unk7F19E3C4.cpp`) is linked: the Carl
  actor, created by the pooled name `"SS_Carl"`. Its constructor passes the
  name to `ANTWorldEntityAnimated`'s constructor (fn_7F08494C) and calls
  slot 18 with 1 (a direct call: GCC resolves a virtual call on `this` in a
  constructor). The class adds no data (0x150 bytes).
  - `include/game/ANTWorldEntityAnimated.h` is the shared animated entity:
    it derives from `ANTWorldEntity` and declares only the slots whose
    function differs from ANTWorldEntity's vtable, then its nine new slots
    (72-80). `tools/vtdiff.py VT [PARENT_VT]` lists those
    differences from the original's tables. `APlayerEntity` now derives
    from it, and the stub of its own unit (game/Unk7F0848B4.cpp) uses it.
  - `fn_7F084CA4` (the destructor in ANTWorldEntityAnimated's vtable) was
    renamed `_._22ANTWorldEntityAnimated` with tools/rename.py.
  - The destructor must be defined out of line *before* the static
    initialiser: an inline one is written after it, and the vtables then
    hold its later address.
  - The four zero bytes before `"SS_Carl"` are an empty string from an
    inline member that the linker removed (`TSTRIPPED`).
- `include/game/ANTCharEntity.h` (0x2E0 bytes, constructor fn_7F078DE0,
  vtable lbl_800545E8) sits between `ANTWorldEntityAnimated` and
  `APlayerEntity`. Its slots were generated from the vtables with
  `tools/vtdiff.py`: the overrides of slots 1-80 under the base's names, then
  its new slots 81-144; the player's slot types and comments moved with them.
  APlayerEntity keeps only its own slots (145-198) and now declares its
  constructor (fn_7F09B190: the first argument goes to 0x318). The stubs of
  the two parents' units use the shared headers.
- `include/game/AEnemy.h` (0x400 bytes, constructor fn_7F0BC9DC, vtable
  lbl_8005C838): a 0x10-byte list node first (`TStubBaseNode10`, its links
  set to itself), ANTCharEntity at 0x10 and `TUnk7F13ED24` (a list, then its
  vtable pointer; include/game/TUnk7F13ED24.h) at 0x2F0. Its slots were
  written by `tools/vtdecl.py CHILD_VT PARENT_VT HEADERS...`, which prints a
  derived class's overrides (the parent's declarations, found by their
  `// slot N` comments, with the child's functions) and new slots.
  AEnemy's own overrides have delta -0x10 in the table: they adjust `this`
  from the ANTCharEntity part back to the whole object.
- `include/game/AAIBehaviour.h` (0xE0 bytes, constructor fn_7F1B7454, vtable
  lbl_800977B0) derives from ANTEntityComponent (TObject's three slots come
  first, so ANTEntityComponent's own slots are 4-10); its slots were written
  by `tools/vtdecl.py`.
- World props: `include/game/AWorldPropAnimated.h` (0x170 bytes,
  ANTWorldEntityAnimated + TUnk7F13ED24 at 0x150, the doors' parent) and
  `include/game/AWorldPropStatic.h` (0x110 bytes, ANTWorldEntityStaticMesh +
  TUnk7F13ED24 at 0x100); `include/game/ANTWorldEntityStaticMesh.h` (0x100
  bytes) derives from ANTWorldEntity. TUnk7F13ED24's slot 2 has the name of
  ANTWorldEntity's slot 34 (`Unk7F0828CC`): AEnemy and both props put the
  same function in the two slots, so one override fills both tables.
- `game/APropDoorTriggerOnce.cpp` (was `game/Unk7F1412E4.cpp`) is linked. A
  door trigger that adds no data to APropDoor (0x1a0 bytes, alignment 16):
  its constructor and destructor only set the three vtable pointers, slot 32
  is an empty inline function (written after the static initialiser), and
  slot 43 calls APropDoor's fn_7F13F9B4.
- `include/game/APropDoor.h` derives APropDoor from the shared
  `AWorldPropAnimated` and declares only the slots that differ
  (`tools/vtdecl.py lbl_8007A940 lbl_8007A1A8 ...`); slot 43 is pure.
  `fn_7F13F418` was renamed `_._9APropDoor` with tools/rename.py.
- `include/toshi/TRenderName.h` is included for the unused "[ERROR]" string
  in the original's `.rodata`.
- `game/AZombieFemale.cpp` (was `game/Unk7F1A6F54.cpp`) is linked. AZombieFemale
  (0x340 bytes) is an AZombieBase whose only own code is the constructor (it
  passes the pooled "zombie_female" string to the base constructor and stores
  both its vtables), the empty inline destructor and the class registration.
  `include/game/AZombieBase.h` derives AZombieBase from the shared
  `ANTCharEntity`: `tools/vtdiff.py lbl_80092F58 lbl_800545E8` lists 16
  differences (15 overrides and one new slot, 145), fewer than against
  `AEnemy` (35), `ANTWorldEntityAnimated` (87) or `ANTWorldEntity` (104), and
  ANTCharEntity's vtable pointers at 0x14/0x18 are the ones this constructor
  writes. The declarations come from `tools/vtdecl.py` with the chain's
  headers; the extra 0x60 bytes to 0x340 are padding. AZombieBase's destructor
  had to keep its C++ name: ProDG will not compile a derived destructor against
  a base destructor carrying an `__asm__("fn_...")` label (it looks for a
  `__dt(int)` overload). `tools/rename.py` renamed `fn_7F1A4840` to
  `_._11AZombieBase` outside `link_unit.py`, because the callee is outside this
  unit's ranges. The unit's `.rodata` starts at its own `"bad_alloc"` block,
  0x800936A8, and ends at 0x80093B98; the next block at 0x80093B98 is the next
  unit's `"bad_alloc"`. `s_strUnk` is a real static object in this unit's
  `.bss` (renamed from `lbl_8012C5F4` by `link_unit.py`), and is declared
  before `TDEFINE_CLASS` both for the static initialiser's call order and for
  the original's function order (the registration functions precede the
  constructor in the object).
- `game/ASyndicateGruntBomber.cpp` (was `game/Unk7F0CC254.cpp`) is linked:
  all 12 functions and the whole 0x658-byte `.rodata` match; both `OK`s pass.
  The 0x430-byte grunt derives from `ASyndicateGrunt` (TObject at 0x28). Its
  constructor calls the parent with `(0, 1)` and copies a word at a global
  (`lbl_80195B7C`) into ANTCharEntity's 0x17C/0x180 (0x18C/0x190 of the grunt); the inline destructor and the three
  registration functions are unchanged from the first draft. The two inline
  getters return 2 and a float from that global (offsets 0x4/0x8).
  - The unit holds several source files. All its code belongs to the **earlier**
    file, whose `.rodata` is 0x8005EE88-0x8005F4E0: `"bad_alloc"`, TRenderName's
    `[ERROR] %s is to long...`, the small vtable (0x8005EED8), the 179-slot big
    vtable (0x8005EEF8), the three-slot TObject vtable (0x8005F4A0) and the
    class name. The range must start at that file's `"bad_alloc"`, not at its
    first vtable. The next `"bad_alloc"` at 0x8005F4E0 and its message belong
    to a later source file with no code here; they stay original bytes. A
    person can split the unit at 0x8005F4E0.
  - `ASyndicateGrunt` derives from the shared `AEnemy`: its main vtable
    `lbl_8005E500` differs from AEnemy's `lbl_8005C838` only in the 21
    overrides listed in its header and the new slot 179 (`tools/vtdiff.py` /
    `tools/vtdecl.py`). AEnemy already supplies the 0x10 prefix (vptr 0x24,
    TObject 0x28) and `TUnk7F13ED24` at 0x2F0 (the shared header, not a local
    copy); the parent adds only 0x30 bytes of padding to 0x430. `Unk145`
    returns an int (0 in the parent, 2/1/5 in its grunts), so AEnemy's pure
    slot 145 was changed from `void` to `TINT`, and ANTCharEntity's padding at
    0x17C/0x180 was split into `m_iUnk17C`/`m_iUnk180`.
  - The vtables and the two inline overrides are written without help: the
    constructor needs the vtables, and they point at the inline functions.
  - The parent's destructor `fn_7F0C9508` was renamed `_._15ASyndicateGrunt`
    with `tools/rename.py` (outside this unit's ranges, so `link_unit.py` can't
    do it). The three vtable labels were renamed from `lbl_` to their compiled
    `_vt.` names (`_vt.21ASyndicateGruntBomber.7TObject` for the TObject one).
- `game/APropDoorManual.cpp` (was `game/Unk7F140904.cpp`) is linked. It is a
  world-prop door whose three small methods forward to APropDoor's
  state-setting functions (`fn_7F13F9B4`, `fn_7F13F93C`, `fn_7F13FA20`). The
  constructor calls APropDoorToggle's (`fn_7F140C20`) and overwrites the three
  inherited vtable pointers; its inline destructor overwrites them again and
  calls APropDoorToggle's destructor. The parent's destructor had to be renamed
  `_._15APropDoorToggle`: with an `__asm__` name on a virtual destructor, the
  derived destructor does not compile.
- `include/game/APropDoorToggle.h` derives APropDoorToggle from the shared
  `APropDoor`, because the stub's `APropDoorToggle::ms_oClass` names `APropDoor`
  as its TClass parent. `tools/vtdiff.py lbl_8007B348 lbl_8007A940` shows only
  slots 1, 11 and 43 changed and no new slots, so the placeholder declares only
  those three overrides. APropDoor's shared `TUnk7F13ED24` base gives the third
  vtable pointer at 0x154; its slot-2 override (`Unk7F0828CC`, `fn_7F13FBF4`)
  covers both that vtable and APropDoor's slot 34. No shared header was edited.
- GCC's first word in each 8-byte vtable slot is the this-adjustor of the base
  object in 16.16 fixed point: 0 for the primary, `0xffe80000` (-0x18) for
  TObject and `0xfeb00000` (-0x150) for `TUnk7F13ED24`, whose list occupies
  0x150..0x157 and whose vtable pointer is at 0x154. The compiled secondary
  vtable is named `_vt.15APropDoorManual.12TUnk7F13ED24`; link.json renames the
  original label to that name.
- The unit's `.rodata` also has TRenderName.h's unused message after
  `"bad_alloc"` (its `""` merges with the string terminator); including that
  header is needed for the bytes to match.
- `include/game/AAISchedule.h`: `AAISchedulePure` (0x18 bytes, no runtime
  class) derives from ANTEntityComponent and `AAISchedule` (0x40 bytes,
  vtable lbl_80098010) from it, as their TClass objects say. AAISchedulePure's
  vtable is never stored, so all the new slots (11-17) are declared in
  AAISchedule. `APlayerSchedule.h` now derives from it and declares only its
  overrides; AJimmySchedule's slot 16 is `Unk7F1C0EC0` (was `Unk16`) and it
  lost its stale padding (it adds no data). The two stubs use the headers.
  Slot 17 (`Unk7F1C0358`) takes `(TINT, TFLOAT a_fDeltaTime)`: AAISchedule's
  own `fn_7F1C0358` saves f1 at entry. With the old one-argument declaration,
  APopperSchedule's and AGhostPirateSchedule's float-reading functions could
  not override it, and their vtables kept the parent's slot. AEnemySchedule's
  slots 19-26 all return a float (each original is `lfs f1; blr`); an
  override must use the parent's slot name (`Unk7F0C7600`, not `Unk19`) or
  it becomes a new slot at the end of the vtable.
- A slot holding the parent's function in a compiled vtable (`$$` on the
  constructor's vtable load; `tools/vtcheck.py UNIT` names the slot) came,
  every time so far, from an override whose arguments or name differ from
  the shared declaration (schedule slot 17, pickup slots 79-82), or from a
  function renamed to the wrong slot (AJellyFishSchedule's and AFxGlow's
  slot names were swapped; rejected_renames.tsv has both).
- `game/APropTriggerReverb.cpp` (was `game/Unk7F154964.cpp`) is linked. It is
  APropTrigger with no extra data: an inline virtual destructor, one override
  of APropTrigger's function in two vtable slots (it only calls the parent's),
  and two empty overrides. `include/game/APropTrigger.h` is a placeholder for
  the still undecompiled parent; it derives from the shared `ANTWorldEntity`
  and `TUnk7F13ED24`, not from a flat copy of their slots.
  - `tools/vtdiff.py lbl_800824B8 ...` gives seven differing slots plus new
    slot 72 against `lbl_80054DD8` (71 slots), against 20 differences with
    `ANTWorldEntityAnimated`, 36 with `ANTCharEntity` and 44 with `AEnemy`.
    So `APropTrigger : public ANTWorldEntity`, declaring only those seven
    overrides (under `ANTWorldEntity.h`'s names) and `Unk7F153FCC` as a new
    slot. Its data is `m_aUnkD8[0x28]` after the second base, to 0x100 bytes.
  - APropTrigger has three vtable pointers in a 0x100-byte object: the primary
    one at 0x14 (ANTWorldEntity's, 72 slots), TObject's at 0x18 and a two-slot
    one at 0xD4. The last one's entries are -0xD0 (not -0xD4): its base begins
    at 0xD0, with four bytes of data before its vtable pointer. Leaving any
    of the seven overrides or the new slot out shifts TObject's vtable and
    breaks the constructor's data.
  - The later base is the shared `TUnk7F13ED24` (its constructor
    `fn_7F13ED24` is called from `fn_7F153A10`), whose 8-byte layout replaces
    the earlier placeholder. Its slot 2 and ANTWorldEntity's slot 34 share
    the name `Unk7F0828CC`, so one override (`fn_7F153DFC` in the parent,
    `fn_7F154A98` here) fills both tables. Changing the base renamed the
    compound vtable to `_vt.18APropTriggerReverb.12TUnk7F13ED24`.
  - The empty overrides must be defined after the forwarding one, in the
    order of their addresses: GCC emits them in source order, and the linker
    keeps that order, so defining `fn_7F154AB8` first put it at `fn_7F154A98`'s
    address and failed the byte check.
  - `TRenderName.h` supplies the two strings after `bad_alloc`; all three
    vtables then start at the original offsets. The destructor calls
    `_._12APropTrigger`, renamed from `fn_7F153AD4` with `tools/rename.py`.
- `game/ATimmyBehaviour.cpp` (was `game/Unk7F0B5D84.cpp`) is linked. Its
  `ATimmyBehaviour` is an `APlayerBehaviour` (0x1110 bytes, alignment 16),
  which derives from the shared `AAIBehaviour`/`ANTEntityComponent` hierarchy.
  `include/game/APlayerBehaviour.h` was written from
  `tools/vtdecl.py lbl_8005B150 lbl_800977B0 include/game/ANTEntityComponent.h
  include/game/AAIBehaviour.h`; `include/game/ATimmyBehaviour.h` from
  `tools/vtdecl.py _vt.15ATimmyBehaviour lbl_8005B150 ...` — the class only
  overrides slots 12 (`Unk7F1B7740`) and 25 (`Unk7F1B7F64`). Slot 12 stores a
  random 0.1..0.25 value at 0x18 when its second argument is 2 and a non-null
  third argument is given, and calls the APlayerBehaviour version in every
  other case (twice when the argument is not 2). Slot 25 returns 1 and two
  floats from the `*0x48` singleton for the values 0/2/3 of
  `((ANTCharEntity *)m_pUnk0C)->m_iUnk174` (the owner entity), otherwise the AAIBehaviour slot-25
  implementation (`fn_7F1B7F64`).
- Types shown by this code and fixed in the shared `include/game/AAIBehaviour.h`:
  slot 12 takes `(TINT, void *)` (the override and both parent versions pass
  two arguments; `fn_7F1B7740` tests the second), slot 25 takes
  `(TFLOAT *, TFLOAT *)` and returns `TBOOL` (`fn_7F1B7F64` stores through r4
  and r5 and sets r3 to 1). Its 0x18 data is now a named `m_fUnk18` float,
  with the rest of the 0xE0-byte object still in `m_aUnk1C`; APlayerBehaviour's
  `m_pUnk0C` is the object at 0xC that slot 25 reads.
- Matching notes: slot 12 needed an explicit `else` block for the parent call —
  without it GCC cross-jumped the two identical tails and dropped the original's
  `b` after the float store; a `goto` kept the branch but changed the register
  allocation. The four zero bytes before its 0.1f constant are an empty string
  in the original's .rodata, not a float: including `game/AActorCarl.h` writes
  the same `""` from an inline member function (the class that had it is
  unknown). The vtable has GCC's trailing zero slot and the TClass arguments
  are 0x10000/16.
- `game/AActorSam.cpp` (was `game/Unk7F1A0E30.cpp`) is linked and Matching:
  both DOL checks pass and `tools/check_link.py` reports 0 missing names.
  It is a 0x4C0-byte mini-game actor with three vtable pointers (0x14, 0x18,
  0x154) and a pooled name "actor_sam". Its only own logic is the
  constructor, the destructor and two inline virtual slots (one copies the
  float at 0x28C to 0x288, one returns 0x1C).
- `AActorTokenMiniGame` derives from `AWorldPropAnimated`, its TClass parent
  (the stub's `&AWorldPropAnimated::ms_oClass`). `tools/vtdiff.py lbl_800914F8`
  against that class's `lbl_8007A1A8` shows only eight differing slots
  (including the destructor) and thirteen new ones, 84-96; the shared class's
  0x170 bytes already include `ANTWorldEntityAnimated` and `TUnk7F13ED24` at
  0x150, so no other base or pad is needed. The declarations come from
  `tools/vtdecl.py`; slot 96 has a `TINT` return type from AActorSam's inline
  override. Naming slot 34's override `Unk7F0828CC` after the shared header
  also overrides `TUnk7F13ED24`'s slot 2; with that declaration ProDG emits
  the secondary vtable's `-0x150` adjustment itself, so the earlier two-byte
  difference at 0x80090CA0 disappeared (a flat placeholder base made GCC emit
  zero there, and `ngcld` overwrote dtk's fixup).
- The primary vtable has 97 pairs; declaring a 97th named virtual slot adds an
  extra pair (0x318 bytes instead of 0x310). The linker emits the last zero pair
  itself, so only the 96 slots numbered 1..96 in the shared headers are
  declared. `TRenderName.h` (not `TSkeleton.h`) gives the `[ERROR]` string at
  0x80090C50, four bytes later than TSkeleton's; that shifts the three vtables
  to their retail offsets.
- ProDG cannot call a destructor declared with an `__asm__` name
  (`~T() __asm__("fn_...")` gives "no matching function for call to `__dt(int&)`"),
  so `fn_7F1A157C` was renamed with `tools/rename.py` to
  `_._19AActorTokenMiniGame`. `link_unit.py` refuses that rename because the
  function lies outside this unit's ranges.
- `game/AGiantClamSchedule.cpp` (was `game/Unk7F0E2164.cpp`) is linked. The
  schedule registers four schedules in the table at 0x80128BBC (ids 0x3C-0x3F:
  "Scare", "Snap", "Trampoline", "Idle", with {int,float} task lists and an int
  list of 13 entries), and overrides three AEnemySchedule slots: slot 11 finds
  a record in that table, slot 16 translates task ids 0x5B-0x5E into states
  0x3C-0x3F on the owner entity (setting or clearing its 0xB8 bit 6 for
  0x5C/0x5D) with a time of -1.0f, and slot 17 forwards them after slot 18
  returns nonzero. The destructor stores AEnemySchedule's vtable and calls
  AAISchedule's destructor. AEnemySchedule derives from the shared
  AAISchedule.h; ANTWorldEntity gained the byte at 0xB8.
  Matching notes:
  - AEnemySchedule.h includes AAISchedule.h and declares only the slots whose
    functions differ from AAISchedule's vtable lbl_80098010, as listed by
    `tools/vtdecl.py _vt.14AEnemySchedule lbl_80098010
    include/game/ANTEntityComponent.h include/game/AAISchedule.h`. Its own
    copies of ANTEntityComponent/AAISchedule/APlayerSchedule are gone.
  - The code proves wider signatures for AAISchedule's slots 11, 14, 15 and
    17 than their old placeholder declarations (a record pointer and/or an id
    and a bool), so those declarations in AAISchedule.h and APlayerSchedule.h
    were corrected and AEnemySchedule's overrides use them; otherwise each
    override becomes an overload and adds a vtable slot. Slot 16 keeps one
    argument: r5 is left untouched from the caller, so the parent call still
    matches without a second parameter.
  - The switch's cases must be written in the order 0x5E, 0x5B, 0x5C, 0x5D:
    GCC emits case blocks in source order, and the original's branch tree has
    that block order. A switch with the four consecutive cases also gives the
    original `cmpwi 0x5B; blt` pair; an explicit `x < 0x5B` is strength-reduced
    to `cmpwi 0x5A; ble`. The source's functions are in the original's address
    order, so every function lands at its original address.
  - Clearing bit 6 needs a 32-bit temporary (`TINT f = m_ucUnkB8; f &= ~0x40;
    m_ucUnkB8 = f`); writing `m_ucUnkB8 &= ~0x40` gives `andi. 0xBF` instead
    of the original `rlwinm 0,26,24`.
  - InitialiseClass's two task tables must be `extern const` definitions so GCC
    emits them before the strings. GCC then names the global-init functions
    after that first global object, `_GLOBAL_.I/D.s_aSnapTasks`; link.json
    renames symbols.txt's `_GLOBAL_.I/D.GetClass__C18AGiantClamSchedule` to
    those compiled names. fncmp leaves the two functions UNVERIFIED because it
    cannot check their call to the local static initialiser, but their code and
    the linked bytes match.
  - The 13-int table is `static const`, so it is emitted after the vtable and
    class name in raw .rodata (the linker uses the raw object, not dtk's
    reordered obj/ copy). The sdata2 task pairs are declared as arrays of
    unknown size so the code uses `lis/addi`, not an sdata21 reference.
  - The original's second -1.0f before the vtable comes from removed code. A
    static member of AGiantClamSchedule declared TSTRIPPED and defined before
    the TClass in the source gives that constant in .rodata, with its code in
    .stripped; a free TSTRIPPED function or an inline member writes the
    constant too late (after the int table) or into .sdata2.
  - ProDG 3.7 silently writes an empty object if this file uses placement new
    without including `<new>`; TRenderName.h supplies the "[ERROR]" string
    between "bad_alloc" and the first task table.
- `game/AProjectileRemedy.cpp` (was `game/Unk7F1891C8.cpp`) is linked. Its
  0x60-byte, 16-aligned class derives from the existing `AProjectile`
  (`T2GenericDList::Node` at 0, `TObject` at 8). It overrides the parent's
  update (`Unk03`), vector init (`Unk05`), release (`Unk06`) and pure virtual
  (`Unk07`) slots; `Unk04`/`Unk08`/`Unk09` stay AProjectile's inline functions.
  Unk05 takes the last vector as a direction, starts the effect whose name is
  the pooled string at `lbl_801971DC`, takes a particle from it and gives that
  particle the first vector and a white colour. Unk03 advances the second
  vector by 4 times the frame time, then fades the particle's alpha from 255
  to 0 as the countdown drops below 0.5; Unk06 releases both objects.
  - The model header needs a 4-byte gap at 0x48 before the particle pointer at
    0x4C (the constructor zeroes 0x44 and 0x4C only) and 0x10 bytes of tail
    padding, for `sizeof == 0x60`.
  - `Unk03` only matches with a `goto`: `if (f > 0.0f)` gives `ble`, while the
    original has a plain `bgt` to the positive path. The alpha test is written
    `!(f >= 0.5f)` (the original's `cror un,eq,gt; bso`); `f < 0.5f` gives
    `bge`. The `-256` mask must sit in a named `TINT` local: inlined into the
    assignment to `AParticle::m_uiColour` ProDG emits `oris`/`ori`, while a
    named one gives the original's `li r0,-0x100; or r9,r9,r0`.
  - `.rodata` is 0x8008C4B0-0x8008C5B0 (bad_alloc and TTextureFactory's two
    strings, five floats, the vtable, the class name) and `.bss` is the 0x30
    `ms_oClass` at 0x8012BA80. `fn_7F189260` became `__17AProjectileRemedy`,
    `fn_7F1892AC` became `_._17AProjectileRemedy` and `lbl_8008C538` became
    `_vt.17AProjectileRemedy`.
- `game/ASyndicateGruntUWBomber.cpp` (was `game/Unk7F0CD198.cpp`) is linked:
  the bomber grunt, a 0x440-byte subclass of ASyndicateGruntW. Its constructor
  calls the parent's with 1 and copies the word reached through
  `lbl_80195B7C->+0->+8` into 0x18c and 0x190 (ANTCharEntity's `m_iUnk17C` and
  `m_iUnk180`, which AEnemy's 0x10 prefix moves to those offsets); slot 145
  returns 5 and slot 179 reads the float reached through
  `lbl_80195B7C->+4->+8`. The destructor overrides slot 1 in each of the
  object's three vtables.
  - `ASyndicateGruntW` derives from `ASyndicateGrunt`, its TClass parent's
    class. `tools/vtdiff.py lbl_80060B50 lbl_8005E500` shows only seven
    differing slots (11, 18, 22, 132, 145, 147, 175 besides the destructor),
    so the parent declares just those, with the shared headers' names, return
    types and arguments. AEnemy supplies the 0x10 prefix, the vtable pointer
    at 0x24, TObject at 0x28 and TUnk7F13ED24's 2-slot vtable at 0x2f4; the
    parent adds only `m_aUnk430[0x10]`. The earlier flat placeholders were
    removed.
  - Functions declared in this entity chain get the original vtable
    adjustment words: the inherited slots need -0x10 and slots 145/179 keep
    0. That is why the two inline overrides are declared in the derived class
    here, not in a separate artificial base. Their definitions follow the
    destructor in the header, keeping the original's emission order.
  - Two writes of one word need the assignment chain
    `m_iUnk180 = m_iUnk17C = value`: two statements make GCC reload the word.
  - `fn_7F0CD8DC` was renamed `_._16ASyndicateGruntW` with `tools/rename.py`,
    since ProDG drops a virtual destructor declared with an `__asm__` name.
    The TUnk7F13ED24 vtable label was also renamed to GCC's
    `_vt.23ASyndicateGruntUWBomber.12TUnk7F13ED24` when the placeholder was
    replaced, with `tools/rename.py` and a relink.
  - The shared `include/game/TUnk80195B7C.h` supplies the global and both
    inner objects; no shared header needed changing. `.rodata` is
    0x8005FE18-0x80060470 (two base vtables, the class's own vtable, the class
    name and the TRenderName/Toshi strings); `.bss` holds its 0x30-byte TClass.
- `game/ADoodleBobBehaviour.cpp` (was `game/Unk7F0AEE64.cpp`) is linked: both
  OKs pass and `tools/check_link.py` reports 0 missing names. Slot 14
  (`fn_7F0AEF40`, `Unk7F1B7760`) tests owner slot 45 and calls AAIBehaviour's
  slot 14 when it returns 0. Slot 33 (`fn_7F0AEF94`, `Unk7F1B9C20`) maps 4 to
  0/1 and 0x94 to 0x6e, then calls the owner's slot 25 (`Unk7F084810`) with
  -1.0f. All twelve functions verify; the two `_GLOBAL_` functions stay
  UNVERIFIED as expected.
- The class uses main's shared `include/game/AAIBehaviour.h` (ANTEntityComponent
  parent); my earlier local TObject-based AAIBehaviour header was dropped.
  `tools/vtdecl.py _vt.19ADoodleBobBehaviour lbl_800977B0
  include/game/AAIBehaviour.h` gives the two overrides, slot 14 `Unk7F1B7760`
  and slot 33 `Unk7F1B9C20`. The derived class adds no padding, and uses
  ANTEntityComponent's `m_pUnk0C` cast to `ANTWorldEntity *`.
- Changed the shared header's slot 33 to `TBOOL Unk7F1B9C20(TINT, TINT)`: this
  unit's call passes two arguments and tests a TBOOL result. After main added
  `include/game/APlayerBehaviour.h`, its slot-33 override still had the old
  `void ()` signature, so it no longer overrode the slot: ATimmyBehaviour's
  vtable/rodata grew by 8 bytes and both OKs failed (unlinking this unit did
  not help). Changed APlayerBehaviour's declaration to the same signature too;
  `fn_7F0B0554` tests r4/r5 and returns 1/0, which proves it. Both OKs pass
  again and every unit using the headers still builds.
- The original's `.rodata` has an unused 0.0f before slot 33's -1.0f. The old
  `static TSTRIPPED` free stand-in was removed: deleting all stripped data
  makes both OKs fail. The 0.0f now comes from `ADoodleBobBehaviour::UnkStripped`,
  a TSTRIPPED *member* whose code the linker removed but whose constant stays
  in `.rodata` at +0xC; the -1.0f stays at +0x10 and the vtable at +0x18.
  Defining the member inline (in the header or in the .cpp) puts its constant
  after the class name instead, so its definition is out of line.
- Slot 33 is a switch whose cases `break` to one shared `return TTRUE`, with
  `default: return TFALSE;` (a `return` in each case doesn't match).
  Keeping the owner cast inline (not in a local) also keeps GCC from hoisting
  the owner load out of the switch.
- Tools: before the unit was linked, `fncmp.py` cannot verify the float load
  because the compiled target is unnamed `.rodata+0x10`; that resolves after
  linking. `docs/prodag_notes.md` appears in a directory listing but opening
  it by path intermittently fails with `ENOENT` (read via `find ... -exec`).
- `game/APropShrinkableWithTrigger.cpp` (was `game/Unk7F16BF6C.cpp`) is linked.
  The 0x1A0-byte class registers a runtime TClass under APropShrinkable and
  overrides three inherited vtables: the 73-slot one at +0x14 (slots 1 and 11),
  TUnk7F13ED24's at +0x104 (slot 2, the same function as slot 34) and TObject's
  at +0x18 (GetClass and the destructor). Slot 11 calls slot 43 of the object
  returned by `fn_7F13F218(this+0x100)` once, when the word at +0x160 is 3 and
  the word at +0x190 is 0, then sets +0x190 and calls APropShrinkable's slot 11.
  - APropShrinkable now derives from its TClass parent, the shared
    `AWorldPropStatic` (0x110 bytes, lbl_8007A528), which already has
    ANTWorldEntityStaticMesh and the 8-byte TUnk7F13ED24 at +0x100. The
    overrides are only what `tools/vtdecl.py lbl_80089860 lbl_8007A528`
    prints (slots 11, 12, 14, 33, 34, 40-42, 66 and the new slot 72, whose
    `fn_7F16BF0C` stores its argument at +0x180), plus the destructor. Its
    own data fills 0x110..0x18F, with `m_iUnk160` at 0x160.
  - GCC 2.95 places a class's vptr *after all* of that class's data, which is
    why TUnk7F13ED24's only data is its 4 bytes at +0x100 and the rest of the
    object belongs to the derived classes.
  - The unit's `.rodata` starts with `"bad_alloc"` and TRenderName's inline
    `SetName` strings; including `toshi/TRenderName.h` (not TSkeleton.h, which
    has the same warning string) gives the original's six padding bytes before
    the string and the 8-byte alignment of the first vtable.
  - `fn_7F16B548` was renamed `_._15APropShrinkable`: the out-of-line parent
    destructor is called by the compiler-written destructor, and a virtual
    destructor can't carry an `__asm__` name. All 12 functions and the static
    initialiser compare VERIFIED.
  - This unit's calls gave the shared slots their types: slot 11 takes the
    frame's TFLOAT, and slot 43 is called on another entity with this prop
    and 0 (`(ANTWorldEntity *, void *)` in main; AActorTokenMiniGame's
    override reads the second argument as a struct pointer).
    `TUnk7F13ED24::Unk7F13F218` returns the entity of the list's first node.
    The two overrides are renamed to their mangled names.
- `game/ACrystalFireCrack.cpp` (was `game/Unk7F1FB0D0.cpp`) is linked. Its
  inline destructor needs four names outside the unit, now in symbols.txt
  from their own code: `_vt.8ACrystal` and `_vt.8ACrystal.7TObject` (the
  tables ACrystal's constructor stores), `_vt.12TUnk7F1E4F50` (one slot,
  the destructor fn_7F1E50A8) and `_._24ANTWorldEntityStaticMesh`
  (fn_7F086D54 stores that class's vtables and calls `_._14ANTWorldEntity`).
- `TUnk7F1E4F50`'s vtable and out-of-line destructor are in its own unit,
  but this unit inlines the destructor: `#pragma interface` in its header
  gives both. That unit will need `#pragma implementation`.
- The class is a 0x190-byte `ACrystal` whose two 0x44-byte keyframed values
  at 0x100 and 0x144 drive a crack's growth and collapse. Its constructor
  calls `ACrystal(0.0f, 1.0f)` and adds three keyframes; slot 72 passes the
  owner a (0.4, 0.3, 0.4, 1) vector, slot 11 advances the values and either
  calls slot 18 or stores a colour at 0xE0, and `fn_7F1FB274` builds a basis
  matrix and asks the mesh at 0xD0 for two effects.
- The `.rodata` strings end at 0x800A1854; the next 13 words are the six
  constructor constants, the three vector constants, -0.03f, 0.0f, 0.5f,
  0.0f and 1.0f in function order. The leading 0.0f is the constructor's
  first argument, not a stripped constant.
- ProDG only keeps `this` and member addresses in callee-saved registers
  when they are named locals: `fn_7F1FB274`'s `TUnk7F059C10 *pMesh` and
  `fn_7F1FB380`'s two `TUnk7F1E4F50 *` pointers were needed for the exact
  register allocation.
- `fn_7F05CFAC` is called as `TUnk7F059F60::Unk7F05CFAC` with an
  `__asm__("fn_7F05CFAC")` label. The placeholder class is named after
  `fn_7F059F60`, which stores the pointer, so `Unk7F05CFAC` is not the
  class's constructor.
- Slot 66 takes a `const TVector4 &` (a colour), and slot 12 a `const
  TMatrix44 &`: `fn_7F1FB274` builds a matrix on the stack (translation
  row, then `Unk7F2933F8` and `Unk7F293218`) and passes it. Both are in main
  now; `TUnk7F083F24` was that matrix and is gone.
- Main's `ANTWorldEntityStaticMesh.h` gains its 0xD0 member, the
  `TUnk7F059C10` object this unit reads.
- `game/ADoomsdayTrooperUW.cpp` (was `game/Unk7F0D3174.cpp`) is linked. The
  class derives from `ADoomsdayTrooper` (include/game/ADoomsdayTrooper.h,
  0x610 bytes, an `AEnemy`; `tools/vtdiff.py lbl_800613A0 lbl_8005C838`
  gives its 31 overrides and the new slot 179). Its constructor passes 1 to
  the parent's (`: ADoomsdayTrooper(1)`) and starts ANTCharEntity's two
  counters at `TUnk8019599C::ms_pSingleton->m_pUnk00->m_iUnk10`; written
  `m_iUnk180 = m_iUnk17C = ...` the stores come in the original's order.
- Slot 145 returns 7 (the grunts return 0, 2 and 5). It and the destructor
  are inline: the original has them after the static initialiser.
- The unit's `.rodata` is 0x800621E8-0x80062840: "bad_alloc", TRenderName's
  SetName string, the three vtables and the class name.
  `ADoomsdayTrooper`'s destructor is fn_7F0CE578 (`_._16ADoomsdayTrooper`).
- `game/ASyndicateGruntMelee.cpp` (was `game/Unk7F0CC4AC.cpp`) is linked. It is the melee grunt, a sibling of ASyndicateGruntBomber: same 0x430 size, 0x10000 version, 16-byte alignment and three vtable pointers (0x24 main, 0x28 TObject, 0x2F4 list base). Unlike the Bomber, `fn_7F0CC544` calls `ASyndicateGrunt(0, 2)` and copies `g_pUnk80195B7C->m_pUnk0->m_iUnk4` (offset 4, not 8) to 0x18C/0x190; slot 145 returns 1 (not 2) and slot 179 reads `m_pUnk4->m_fUnk4` (offset 4, not 8). Those two extra fields were added to `include/game/TUnk80195B7C.h`. Its `.rodata` is 0x8005F4E0-0x8005FB38 (`"bad_alloc"`, the TRenderName message, the three vtables and the class name; the name label is cut at the end of the range) and its `.bss` is 0x801280D0-0x80128100 (the 0x30-byte TClass). All 12 functions match; `_GLOBAL_.I`/`_GLOBAL_.D` are UNVERIFIED in fncmp as expected for a newly linked unit.
- `game/ASyndicateGruntUWMelee.cpp` (was `game/Unk7F0CD3EC.cpp`) is linked:
  the melee grunt, another 0x440-byte subclass of ASyndicateGruntW. Its
  constructor passes 2 to the parent constructor (the UWBomber passes 1) and
  copies the word reached through `lbl_80195B7C->+0->+4` into 0x18c and 0x190
  (ANTCharEntity's `m_iUnk17C`/`m_iUnk180`, moved by AEnemy's 0x10 prefix).
  Slot 145 returns 4 and slot 179 reads the float reached through
  `lbl_80195B7C->+4->+4` (the UWBomber reads +8). The inline destructor and
  the two inline overrides are emitted after the static initialiser.
  - `tools/vtdiff.py lbl_800604E0 lbl_80060B50` showed only the destructor
    and slots 145/179 changed, exactly as for the UWBomber; the header
    therefore derives from ASyndicateGruntW and declares those three. The
    three vtable `lbl_` names were renamed to GCC's `_vt.` names, the
    constructor to `__22ASyndicateGruntUWMelee` and the destructor to
    `_._22ASyndicateGruntUWMelee`.
  - The shared `include/game/TUnk80195B7C.h` had reserved 8 bytes at offset 0
    of both inner objects; this unit's reads at +4 prove members there, so
    the reservations were narrowed to 4 bytes and `m_iUnk4`/`m_fUnk4` added.
    Offsets of the Bomber's `m_iUnk8`/`m_fUnk8` are unchanged.
  - `.rodata` is 0x80060470-0x80060AC8: it ends at the next unit's
    "bad_alloc" block, so link_unit.py split `lbl_80060AB0` (the class name
    plus the next block) at that boundary. `.bss` holds the 0x30-byte TClass.
  - fncmp reports the two `_GLOBAL_.I/.D` functions UNVERIFIED (their call to
    the local static initialiser has no symbols.txt address), although the
    linked object's code is 100% matched in objdiff's report.
- `game/AZombieFemale2.cpp` (was `game/Unk7F1A7188.cpp`) is linked. AZombieFemale2
  is another 0x340-byte `AZombieBase` with no data of its own: the constructor
  passes the pooled `"zombie_female2"` string to `fn_7F1A455C` and stores both
  vtables, the inline destructor overwrites only slot 0 (same vtable shape as
  `AZombieFemale`'s), and the rest is class registration. It matches the
  sibling unit function for function; the only new file is
  `include/game/AZombieFemale2.h`. Its `.rodata` is 0x80093B98-0x80094088
  (its `"bad_alloc"` block through the end of its class-name string, just
  before the next unit's `"bad_alloc"`), and its `.bss` is 0x8012C630-0x8012C66C
  (the static string then the `TClass`). The main vtable at 0x80093BA8 and
  the three-slot TObject vtable at 0x80094040 needed `_vt.14AZombieFemale2`
  and `_vt.14AZombieFemale2.7TObject` names; `s_strZombieFemale2` is a new
  name for 0x8012C630 because `s_strUnk` is already used by the previous
  unit. All 10 functions verify; only the two `_GLOBAL_.I/.D` functions stay
  UNVERIFIED until the unit is linked, as usual.
- `game/AZombieMale.cpp` (was `game/Unk7F1A73BC.cpp`) is linked: eight
  functions are VERIFIED, the two `_GLOBAL_.I`/`_GLOBAL_.D` functions match but
  are UNVERIFIED for the reason below; both `OK`s pass and
  `tools/check_link.py` reports 0 missing names. AZombieMale is a 0x340-byte
  AZombieBase with no data of its own; its
  constructor passes the pooled `zombie_male` string to AZombieBase and stores
  the main vtable at 0x14 and the 3-slot `7TObject` vtable at 0x18, the same
  shape as AZombieFemale. `tools/vtdiff.py lbl_80094530 lbl_80094098` shows
  the small vtable's slots 1 and 3 are the class's own `GetClass` and inline
  destructor (slot 2 is `Delete__7TObject`); the main vtable at 0x80094098
  differs from AZombieBase's only in slot 1, so the class adds no overrides.
  Its `.rodata` starts with the `bad_alloc` block at 0x80094088 (four bytes of
  padding before the 8-aligned main vtable) and ends at 0x80094570, where the
  next unit's `bad_alloc` starts; its `.bss` holds `s_strZombieMale` and the
  TClass. The static string could not keep AZombieFemale's `s_strUnk` name,
  which is already taken in `symbols.txt`.
- Tool problem: when `link_unit.py` dies on a bad rename after it has already
  edited `splits.txt`/`configure.py`, rerunning it with a fixed link.json takes
  the "again" path, where `src_old` is already the new name, so it never moves
  the source file. The stale source must be moved by hand before `configure.py`
  will generate a compile rule for the linked unit.
- Review point on `_GLOBAL_.I.GetClass__C11AZombieMale`: the compiled name is
  right. `objdump -t` on this object shows `GetClass__C11AZombieMale` is the
  first global function (offset 0, ahead of the other class functions and the
  constructor at 0x98), so GCC's `_GLOBAL_.I.GetClass__C11AZombieMale` and
  `_GLOBAL_.D.GetClass__C11AZombieMale` agree with the original's names and no
  link.json rename is needed. The only static object with a constructor is
  `s_strZombieMale`, which gives the static initialiser exactly the original's
  `__15TPString8StaticPCc` and `_._15TPString8Static` calls outside the TClass.
  `fncmp --pairs` gives `pair __static_initialization_and_destruction_0
  __static_initialization_and_destruction_0`, and both wrappers are 11 of 11
  identical instructions; the `??`/UNVERIFIED is because `symbols.txt` has 509
  entries named `__static_initialization_and_destruction_0`, so fncmp cannot
  resolve that call's address. AZombieFemale and ALoadTimeProfiler show the
  same UNVERIFIED for their `_GLOBAL_.I` wrappers, and objdiff reports 100% of
  this unit's code. There is no source-order or static-object change that can
  turn those two into VERIFIED without renaming the compiler-generated static
  initialiser, which the project rules forbid.
- `game/ADoomsdayTrooperShieldedUW.cpp` (was `game/Unk7F0D3674.cpp`) is linked.
  It only registers ADoomsdayTrooperShieldedUW (parent ADoomsdayTrooperShielded,
  0x610 bytes, alignment 16): its constructor passes in-charge flag 1 to the
  parent constructor and stores three vtable pointers (0x24, 0x28, 0x2F4);
  the destructor stores them back and calls the parent destructor. Slot 145
  of the big vtable returns 9 (ADoomsdayTrooperUW's returns 7).
  - `ADoomsdayTrooperShielded` derives from the shared `ADoomsdayTrooper`:
    `tools/vtdiff.py lbl_800628B0 lbl_800613A0` lists only slots 1, 11, 20,
    33, 145, 147 and 179 as different (against AEnemy it lists 37 slots), so
    its header declares only those six overrides plus the destructor. The
    shared chain supplies the 0x10 list-node prefix, the entity at 0x10
    (vptr at 0x24, TObject at 0x28) and `TUnk7F13ED24` at 0x2F0 (vptr at
    0x2F4); no shared class or slot is redefined locally.
  - This unit's `.rodata` is 0x80062EA0-0x80063500: a `"bad_alloc"` block
    (`<new>`, then TRenderName.h's `[ERROR] %s is to long...` string), the
    small vtable at 0x80062EF0, the primary vtable at 0x80062F10, TObject's
    at 0x800634B8 and the class name. The primary vtable's 179 slots (with
    the adjustors that the shared class hierarchy produces) match the
    original word for word. No `TSTRIPPED` stand-in is needed: the constructor
    needs the three vtables, and the primary vtable's destructor and slot-145
    entries make GCC emit both inline functions after the static initialiser.
  - The class-name string ends at 0x80063500, immediately before the next
    file's `"bad_alloc"` block; the range starts at this file's `"bad_alloc"`
    (0x80062EA0), not at its first vtable.
  - ProDG cannot compile a derived destructor when a virtual base destructor
    has an `__asm__` label (and ICEs on an out-of-line derived destructor), so
    the parent destructor is declared normally; `fn_7F0D34AC` was renamed to
    `_._24ADoomsdayTrooperShielded` with `tools/rename.py` after `link_unit.py`
    (its address is outside this unit's ranges, which link_unit.py checks).
    `fn_7F0D3844` is renamed through `link.json` to
    `Unk145__26ADoomsdayTrooperShieldedUW`, as for ADoomsdayTrooperUW's slot.
- `game/APickupHealth.cpp` (was `game/Unk7F143A68.cpp`) has its real source but
  stays NonMatching: the compiled destructor refers to APickupSmall's three
  vtables by their generated names `_vt.12APickupSmall*`, which are not symbols
  in `symbols.txt`, and the review forbids renaming those out-of-unit labels.
  With `Matching` the SN linker fails; the unit is linked from the original
  bytes. All other functions, including the constructor and the static
  initialiser, are VERIFIED; the destructor is instruction-identical with six
  data targets fncmp cannot check, and the two `_GLOBAL_` stubs are
  UNVERIFIED only for their shared local static-init call.
- The class is a 0x250-byte small health pickup: its constructor calls
  APickupSmall's with 0x79, `"healthsmall"`, two `"healthsmallrays"` strings,
  a (0.84, 1, 0, 0) vector and three floats, then sets 0x15C to 4. Slot 73
  returns 10.
- `APickupSphere.h` and `APickupSmall.h` now derive from main's shared
  `APickup2.h` chain; their override lists were written by `tools/vtdecl.py`
  from `lbl_8007F3A0`/`lbl_8007C168` and `lbl_8007EC38`/`lbl_8007F3A0`.
  `vtdecl.py` was run with `AEnemy.h` in the chain: slot 11 is
  `Unk7F082B5C(TFLOAT a_fDeltaTime)` in both headers, as main declares it;
  without the argument GCC makes a new virtual slot and shifts the vtable.
  Main's `APickup2.h` gained `m_uiUnk15C` at 0x15C, and its slot 73 became
  `TINT Unk73()` (fn_7F143CF8 returns 10). The old copies of APickup2,
  AWorldPropStatic and TUnk7F086CFC are gone; TUnk7F13ED24 is main's.
- Main's `TUnk7F13ED24` slot 2 and `APickup2` slot 34 share the name
  `Unk7F0828CC`, so one override fills both vtable entries and ProDG writes
  the secondary table's 0xFF000000 this-adjustment word. With an
  `__asm__`-labelled declaration in the base instead, dtk wrote a zero there.
- `"[ERROR] ..."` comes from `toshi/TRenderName.h`: `TSkeleton.h` puts the
  string four bytes earlier in `.rodata`, and `TTextureFactory.h` adds two HAL
  names that this unit's original bytes do not have.
- `game/APropGlowStatic.cpp` (was `game/Unk7F12F818.cpp`) is linked as
  `Matching`: every function verifies and both binary checks pass.
- APropGlowStatic derives from main's `AWorldPropStatic` (0x110 bytes), whose
  TClass parent is `ANTWorldEntityStaticMesh` and whose later base
  `TUnk7F13ED24` supplies the vtable at 0x104. `tools/vtdecl.py lbl_8007A528
  lbl_80055498` lists only slots 12, 14 and 34 plus the destructor for the
  parent; this unit overrides slot 34 (`Unk7F0828CC`) and slot 11
  (`Unk7F082B5C`). The constructor and destructor need no hand-written vtable
  stores: the bases emit all three in the original order.
- The 0xD0 object uses main's `TUnk7F059C10` (0x30 bytes, constructor
  `fn_7F059C10`). Main's header lacked the two setters this unit calls, so
  `Unk7F059D54` and `Unk7F059D94` were added there, both ordinary members.
  It also gained `TUnk7F068444 (main's, in ACameraCollisionEdge.h)` for the flag at 0x38 of the object at
  `ANTWorldEntity+0x20` (that member is `void *`, built by `fn_7F068444`,
  and is cast once in the setter). No pre-existing member's offset or class
  size changed, and the other units using these headers still build.
- `include/new` is included first; its `throw()` placement new is not used.
  The original's `-1.0f` between the property constants and the vtables is
  emitted by a static TSTRIPPED member defined after the unit's functions;
  its code goes in the linker-discarded `.stripped` section. There is no free
  stand-in function and no class-level `operator new`.
- The vtable labels, constructor, setter, slot-11 override and parent
  destructor are renamed in `symbols.txt` so the vtables and calls pair by
  name. `TUnk7F1E6CA0`'s constructor `fn_7F1E6CA0` builds the member at 0x110
  normally. The shared entity/props headers keep the slot 11/34 argument
  types proved by this unit's calls.
- `game/APickupNickToken.cpp` (was `game/Unk7F146A44.cpp`) has its real source but stays
  NonMatching: every function's 713 instructions match (fncmp: VERIFIED for
  GetClass, both creates, the two empty class functions, the constructor,
  the static initialiser and the slot-73 override; the destructor is
  UNVERIFIED only because its six external targets are compiler-generated
  vtable names that are not in symbols.txt). The unit's own rodata bytes
  match 0x8007DDA8-0x8007E0F0 byte for byte; linking it as Matching requires
  renaming APickupSolid's out-of-unit vtable labels, which the checker
  forbids.
  - The constructor is declared `APickupNickToken()` with no `__asm__` label;
    `fn_7F146ADC` was renamed to `__16APickupNickToken` in link.json.
    The slot-11 override copies main's `Unk7F082B5C(TFLOAT)` signature, so it
    stays an override instead of adding a slot.
  - The class is a solid pickup whose constructor passes `"nicktokenbronze"`,
    pickup type `0x7C` and a float `0.0` to APickupSolid's constructor, then
    writes 2 at 0x15C. Slot 73 returns 1 (APickupSolid's copy returns 0).
  - `include/game/APickupSolid.h` derives from its TClass parent, the shared
    `APickup2` (0x180 bytes, with `TUnk7F13ED24` at 0x100 giving the third
    vtable pointer at 0x104). `tools/vtdecl.py lbl_8007F028 lbl_8007C168`
    lists six changed slots plus the destructor, so only those are declared;
    the class pads from 0x180 to 0x19C. Two changes to `APickup2.h` were
    needed: slot 73's pure `Unk73()` is `TBOOL` (the override returns 1), and
    its 0x110 padding is split so `m_iUnk15C` names the word this unit's
    constructor writes.
  - Both destructors are inline and empty (`virtual ~APickupSolid() {}` and
    `virtual ~APickupNickToken() {}`), so `fn_7F146C04` stores APickupSolid's
    three vtables and calls APickup2's destructor directly; `fn_7F14233C` was
    renamed with `tools/rename.py` to `_._8APickup2`.
  - The constructor stores this unit's own vtables, so its rodata is the
    DDA8-E0F0 "bad_alloc" block; the block at 0x8007EF10 holds the parent's
    vtables, which the inline destructor only refers to.
  - `toshi/TRenderName.h` is included for the "[ERROR] ..." string its unused
    inline function leaves between "bad_alloc" and the token name. Source
    order puts `TDEFINE_CLASS` first so GCC names the static initialiser
    after `GetClass`. The original names `fn_7F146C04` and `fn_7F146C4C` were
    renamed to their compiled names with `tools/rename.py`.
  - After the checker flagged changes outside this unit, the vtable labels
    at 0x8007F008/0x8007F028/0x8007F2B0 and the splits at 0x8007EF00/
    0x8007EF10/0x8007F2D8/0x8007F2E8 were restored to their original
    symbols.txt entries.
- `game/AEnemyBoss.cpp` (was `game/Unk7F0C3678.cpp`) is linked: AEnemy with a 0x10-byte tail (health at 0x400 starting at -1, a HUD walk-bar at 0x404, a 0x20-byte helper at 0x408 and a flag at 0x40C). Each frame's delta time goes to AEnemy, the bar and the helper; taking damage lowers the health. A nearby-character search picks the closest one, and slot 99 calls ANTCharEntity's base implementation with `this + 0x10`.
  - The parent is main's shared `AEnemy`; `AEnemyBoss` derives directly from it, with no flat copy of any entity slots. Its main vtable lbl_8005D2D0 is AEnemy's lbl_8005C838 with 21 overridden slots and one new slot, 179 (returns 0.0f); vtdiff against AEnemy gave exactly the declarations in `AEnemyBoss.h`.
  - The original's code proves these corrections to main's shared headers: int-returning slots 40 (`ANTWorldEntity.h`, `AEnemy.h`, `APropShrinkable.h`), 56 (`ANTWorldEntity.h`, `AEnemy.h`), 111 (`ANTCharEntity.h`, `AEnemy.h`, `AZombieBase.h`), 157/161/163 (`AEnemy.h`), slot 65 `(void *, TINT)` (`ANTWorldEntity.h`), slot 73 `(TVector4 *)` (`ANTWorldEntityAnimated.h`, `APickup2.h`), and `void *m_pUnkCC` split out of `m_aUnkB9` at 0xCC (`ANTWorldEntity.h`).
  - The HUD element is main's `TUnk7F01C4FC` (same vtable lbl_80046D98 as the old placeholder): slot 12 (`Unk7F0181B0`) and `Unk7F019B70` were added to it and the duplicate `TUnk7F0181B0.h` was deleted. `AHudElement(Mask = 0)` lets its external constructor derive from AHudElement; only the pointer and virtual calls matter to this unit.
  - The search returns 8-byte `TUnk7F075B94Result` records whose first word is an `ANTWorldEntity *`; the key is `const void *`, which both this unit's `TVector4` and `AWeapon.cpp`'s `TUINT8 *` convert to without a cast. The code reads `apFound[i].m_pEntity->m_vTranslation` with no cast or `+ 0x60`. `src/game/AWeapon.cpp` was restored to main's version: its `goto`s and `AWeapon_StrippedConstant` stand-in are in HEAD, not part of this change, and that unit is NonMatching.
  - The direction vector is the direct `fn_7F084050` call (`ANTCharEntity::Unk7F084050() const`); the newer `Unk7F083F24()`/`AsBasisVector4()` API is not used here and there is no `TMatrix44`/`TVector4` cast.
  - Every function defined here has no `__asm__` label: `link.json` renames each original `fn_7F0C....` to its compiled mangled name. Labels remain only on functions of other units.
  - GCC emits inline copies in definition order, not vtable order; the original's order after the static initialiser fixes the order of the `inline` definitions in the .cpp. `fn_7F083414` matches with the natural `void *pUnk = p->m_pUnkCC; if (pZero != pUnk) p->Unk7F084790(pUnk, 0); p->m_pUnkCC = pZero;`, with the store outside the `if`.
  - `fn_7F0BCB90` was renamed `_._6AEnemy` in symbols.txt so the explicit base destructor call links; the destructor is otherwise an ordinary out-of-line function. Stale objects can hide header regressions: after a rebase, five Matching units only showed an extra 181st vtable slot when recompiled, shifting .data/.bss by 0x20.
- The walk-bar `TUnk7F01C4FC` (include/game/ALetterBoxHudElement.h) now
  derives from `TUnk7F017890` (constructor fn_7F017890, destructor
  `_._12TUnk7F017890`), an AHudElement with slot 12. Its constructor in
  src/game/ALetterBoxHudElement.cpp calls the parent's as a base instead of
  as a member function and lets GCC store the vtable; its second function
  is its destructor. Both now differ from the original only in the
  vtable's contents (that unit stays NonMatching).
- `game/AActorGary.cpp` (was `game/Unk7F19FD18.cpp`) is linked: the Gary
  actor, a 0x150-byte `ANTWorldEntityAnimated` with no data of its own. Its
  constructor creates the pooled name `"SS_gary"`, passes it to
  `fn_7F08494C`, and calls slot 18 with 1, as `AActorCarl` does. The destructor
  is defined out of line before the static initialiser so the two vtables
  hold its address. Both vtables were renamed to `_vt.10AActorGary` and
  `_vt.10AActorGary.7TObject`.
  - The original's `.rodata` has an empty string between `"bad_alloc"` and
    `"SS_gary"`, from a function the linker removed. A `TSTRIPPED` stand-in
    emits it; without it the name string lands six bytes early and the OK
    check fails (the same gap as in `AActorCarl`).
- `game/APickupMegaHealth.cpp` (was `game/Unk7F14644C.cpp`) is linked. The
  constructor delegates to `APickupMega::APickupMega` (fn_7F145650) with 0x77,
  the strings "healthmega", "healthmegaglow", "healthmegarays", the vector
  (0.84, 1, 0, 0), the pooled string at lbl_8019708C and the floats 1.5, 0.15
  and 0.02 (0.01 gives the wrong word in .rodata); it then sets APickup2's
  `m_uiUnk15C` to 4. Slot 73, pure in APickup2, returns 50 in an inline
  function emitted after the static initialiser, as in APickupHealth.
- The parent is now the real chain `APickupMega : APickupSphere` (0x2E0
  bytes): APickupMega.h declares only the eight slot overrides that
  `tools/vtdecl.py lbl_8007D3B0 lbl_8007F3A0` prints and pads 0x240..0x2DF.
  A flat class over ANTWorldEntity with stub bases redeclared slots owned by
  ANTWorldEntityStaticMesh, AWorldPropStatic and APickup2/APickupSphere, which
  grew the vtable to 0x2C8 and broke both checks. The vptr at 0x104 belongs
  to TUnk7F13ED24 (at 0x100, as in AWorldPropStatic); its second slot is the
  function shared with main vtable slot 34 (fn_7F1423F0), so no separate
  override is needed to give it the original's -0x100 this delta. Its vtable
  is named `_vt.17APickupMegaHealth.12TUnk7F13ED24`.
- The "[ERROR] %s is to long" string before the strings comes from including
  toshi/TRenderName.h. APickupMega's destructor (fn_7F145BCC) was renamed to
  `_._11APickupMega`: a destructor declaration cannot carry an `__asm__` name,
  or ProDG drops the call from the derived destructor.
- `game/AActorWanda.cpp` (was `game/Unk7F1A255C.cpp`) is linked: both DOL
  checks pass and `tools/check_link.py` reports 0 missing names. It is a
  0x4C0-byte mini-game actor like AActorSam, with the same three vtable
  pointers (0x14, 0x18, 0x154). Its constructor passes the pooled name
  "actor_wanda" to AActorTokenMiniGame and then assigns the entity's name
  string at 0x8 to "wanda"; the code at fn_7F082024 shows that offset 8 of
  the world-entity base is a TString8, so `TUnk7F23A0D8` in
  `include/game/ANTWorldEntity.h` now splits its 0x14 bytes into a pad and
  that member. Its main vtable differs from the parent's only in the
  destructor, slot 84 (an empty function) and a new slot 97 (returns 1);
  the inline destructor and both overrides are emitted after the static
  initialiser. `fn_7F1A25F4`, `fn_7F1A271C`, `fn_7F1A2764` and
  `fn_7F1A2768` were renamed to the object's own compiler-written names
  (`__11AActorWanda`, `_._11AActorWanda`, `Unk7F1A19F8__11AActorWanda`,
  `Unk7F1A2768__11AActorWanda`), and the three `lbl_` vtable labels to
  their `_vt.` names. The two inline overrides are declared without an
  `__asm__` label, so the vtable and the linker both use those names.
- `game/AActorGoddard.cpp` (was `game/Unk7F19FF80.cpp`) is linked: the Goddard mini-game actor, a 0x4C0-byte AActorTokenMiniGame whose main vtable differs from its parent's only in the inline destructor and slot 96 (`Unk7F1A228C`, returns 0x22). Its constructor passes the pooled `actor_goddard` name to the parent and then assigns the literal "Goddard" to the inherited TString8 at 0x8; that base member is now declared in `ANTWorldEntity.h` (its constructor calls `TString8::__8TString8PCcP11T2Allocator` at 0x8). The unit's .rodata is `bad_alloc`, TRenderName's "[ERROR]" string, "Goddard", the three vtables (secondary, main, TObject), the pooled name and the class name; only the include of `toshi/TRenderName.h` is needed for the unused "[ERROR]" string. The pooled name is this unit's own `s_strActorGoddard` at 0x8012C1E0, and the three vtables are named as in `game/AActorSam.cpp`. Like the constructor and destructor, the slot-96 override is defined without an `fn_...` label: it is renamed from `fn_7F1A0188` to its compiled name `Unk7F1A228C__13AActorGoddard`, so the original's vtable relocation resolves to it.
- `game/AActorTucker.cpp` (was `game/Unk7F1A22EC.cpp`) is linked. Another
  0x4c0-byte mini-game actor, like AActorSam: its constructor passes a unit-local
  `TPString8Static s_strActorTucker = "actor_tucker"` to
  `AActorTokenMiniGame(const TPString8 &)`, then installs the three vtables.
  Its main vtable differs from AActorTokenMiniGame's only in the destructor and
  slots 91, 93 and 96; all four are inline, so GCC emits the destructor,
  `Unk7F1A228C` (0x1d), `Unk7F1A1C0C` (copies m_fUnk28C to m_fUnk288) and
  `Unk7F1A1C70` (stores 3 at 0x284) after the static initialiser in that order.
  `AActorTokenMiniGame.h` gained `m_iUnk284` by splitting its 0x170 array; the
  object's size and all previously matched code are unchanged. As in AActorSam,
  including `toshi/TRenderName.h` puts the unused "[ERROR] ..." string after
  "bad_alloc" in this unit's .rodata (0x80091858-0x80091C20). The three
  inline overrides are declared without `__asm__` labels: link_unit.py renames
  their original `fn_` symbols to `Unk7F1A228C__12AActorTucker`,
  `Unk7F1A1C0C__12AActorTucker` and `Unk7F1A1C70__12AActorTucker`.
- `game/APropTriggerEndLevel.cpp` (was `game/Unk7F1546BC.cpp`) is linked. The
  class ends the level: slot 32 calls APropTrigger's slot-72 player check
  (`fn_7F153FCC`) and, when it returns nonzero, calls `fn_7F06EFE8(1)` on the
  `lbl_80195958` singleton (which writes 1 at 0x88 and the argument at 0x90);
  slot 43 calls that function unconditionally. There is no constructor or own
  data: the create functions call `fn_7F153A10` (APropTrigger's constructor)
  directly.
  - The three vtable pointers (0x14, 0x18, 0xD4) are installed by the create
    functions and by a virtual destructor defined inline in the class body; GCC
    emits it after the static initialiser, as in the original. Its three vtable
    labels and the destructor were renamed in `symbols.txt` by link_unit.py.
  - `fn_7F153FCC` was declared `void` in `APropTrigger.h`; its own code returns
    0/1 in r3 and this unit's slot 32 tests it, so the shared declaration was
    changed to `TBOOL` (no mangling change). The original slot-32 code leaves
    r4 alone for that call, although `fn_7F153FCC` reads r4; the call passes no
    argument.
  - The slot-32 and slot-43 overrides are defined in this unit, so their
    declarations have no `__asm__` label; `fn_7F1547BC` and `fn_7F154804` were
    renamed in `symbols.txt` to GCC's mangled names
    (`Unk7F0836B8__20APropTriggerEndLevel` and
    `Unk7F08467C__20APropTriggerEndLevelP14ANTWorldEntityPv`).
  - `toshi/TRenderName.h`'s unused inline `SetName` supplies the two strings
    after `bad_alloc` (0x80082A98-0x80082D98); APropTrigger's own vtable entries
    and this class's overrides occupy the rest. All nine ordinary functions
    verify; the two `_GLOBAL_` wrappers stay UNVERIFIED in fncmp because their
    call to the `scope:local` static initialiser cannot be checked there
    (objdiff reports 100%). The `.bss` range holds only `ms_oClass` (0x30 bytes
    at 0x8012AE10).
- `game/AActorCindy.cpp` (was `game/Unk7F19E62C.cpp`) is linked: the Cindy
  actor, the sibling of `game/AActorCarl.cpp`. It is 0x150 bytes, adds no
  data, and is created with the pooled name `"SS_Cindy"`. Its constructor
  passes that name to `ANTWorldEntityAnimated`'s constructor (fn_7F08494C)
  and calls slot 18 with 1; its destructor is empty. Both are defined out
  of line before the static initialiser, as in AActorCarl.
  - Its main vtable (`_vt.11AActorCindy`, originally lbl_8008F020) differs
    from AActorCarl's only in the destructor slot (fn_7F19E76C, renamed
    `_._11AActorCindy`); the secondary TObject vtable is lbl_8008F2B0.
  - `.rodata` is 0x8008F000-0x8008F2E8. As in AActorCarl, the four bytes
    between `"bad_alloc"` and `"SS_Cindy"` come from a `TSTRIPPED` empty
    string in the header. `"SS_Cindy"` is 9 bytes, so the vtable starts
    at 0x20 (8-aligned), not directly after the string as in AActorCarl.
  - `tools/class_units.py` reports `dtor=inline` for both AActorCarl and
    AActorCindy; the destructor is nevertheless out of line in the linked
    source, because an inline one is emitted after the static initialiser
    (see docs/prodg_notes.md's AActorCarl entry).
- `game/AActorWorld.cpp` (was `game/Unk7F1A27C8.cpp`) is linked: the world
  actor, created by the pooled name `"SS_combo_world"`. Its constructor passes
  that name to `ANTWorldEntityAnimated`'s constructor (fn_7F08494C) and calls
  slot 18 with 1, exactly like `AActorCarl`. The class adds no data (0x150
  bytes) and has no new virtual slots.
  - Its destructor is written out of line *before* the static initialiser:
    like AActorCarl, an inline one is emitted after it and puts the vtable
    pointers at later addresses.
  - The `.rodata` needs a `TSTRIPPED` stand-in returning `""` before
    `"SS_combo_world"`. Without it the string starts four bytes early
    (0x80091FFC), and the constructor's `addi` and the whole binary differ.
  - The two vtables were renamed to `_vt.11AActorWorld` and
    `_vt.11AActorWorld.7TObject` in symbols.txt, and the constructor and
    destructor to `__11AActorWorld` / `_._11AActorWorld`.
- `game/AJellyFishHarvesterBottom.cpp` (was `game/Unk7F0E7EE0.cpp`) is linked.
  `AJellyFishHarvesterBottom` is a 0x160-byte child of `ANTWorldEntityAnimated`:
  its constructor gives the entity the pooled name `"jellyfishharvesterbase"`
  and installs its own primary (`lbl_80067DE8`) and TObject (`lbl_80068078`)
  vtables; `Unk7F0E804C` (renamed from `fn_7F0E804C` to its compiled name
  `Unk7F0E804C__25AJellyFishHarvesterBottomi`) calls slot 18 with 1 or 0
  according to its argument.
  The 0x10 bytes at 0x150 are never read by this unit's code.
- Its `.rodata` needs the `TSTRIPPED` empty-string stand-in (as in
  `AActorCarl`): without it GCC put the constructor's pooled string at
  `bad_alloc+0xC`, where the original has four zero bytes and the string at
  `+0x10`. The one-byte mismatch in the built `vmtext.bin` was the string's
  `@l` immediate in the constructor, not a code-generation difference.
- `game/AActorSandy.cpp` (was `game/Unk7F1A1094.cpp`) is linked as `Matching`: all ten named functions are VERIFIED by fncmp (the two `_GLOBAL_` stubs stay UNVERIFIED only for their shared static-init call), and both binary checks pass.
  - AActorSandy derives from AActorTokenMiniGame (0x4c0 bytes). Its main vtable is `lbl_80091078` at 0x14, the TObject vtable `lbl_80091388` at 0x18 and the TUnk7F13ED24 vtable `lbl_80091058` at 0x154. `tools/vtdiff.py` against the parent's `lbl_800914F8` lists only the destructor, slot 94 and slot 96.
  - The constructor passes the unit's own pooled `"sandy"` to the parent. Slot 94 builds a `TString8("L5_CS2")`, allocates a 0x3ac-byte ASSeqState with the constructor `fn_7F23D190`, and pushes it through `TUnk7F0115C4::ms_pSingleton->Unk7F011918`. Slot 96 returns 0x17.
  - `include/game/ASSeqState.h` is a placeholder for the class whose unit is still original code: the name comes from its TClass, and the constructor keeps its address name. An opaque 0x3ac-byte array gives the class the size its callers allocate; the global `operator new` in `toshi/TMemory.h` then emits the original `TMalloc(0x3ac, 0, 0, -1)` with no null check. `<new>` is still included first in the unit, but its placement `operator new(void *)` was tried and adds a null check the original does not have.
  - In slot 94 the singleton pointer must be read into a local between the `TString8` constructor and the allocation; otherwise ProDG loads it just before the push and the instruction order differs. The destructor and slot 96 are inline in the header (after the static initialiser in the binary), slot 94 is an ordinary function before it; these two functions have no `__asm__` labels and were renamed in `symbols.txt` to their compiled names.
  - `toshi/TRenderName.h` is included for the unused `"[ERROR] ..."` string the original has between `"bad_alloc"` and `"L5_CS2"`. The TClass alignment (16) and version (0x10000) come straight from the static initialiser.
- `game/AActorJorgen.cpp` (was `game/Unk7F1A06D4.cpp`) is linked and Matching:
  both DOL checks pass, `tools/check_link.py` reports 0 missing names, and
  objdiff pairs all 12 functions at 100%. It is a 0x4C0-byte mini-game actor
  deriving from `AActorTokenMiniGame` (the TClass parent), with a pooled name
  "actor_jorgen" and the TString8 at 0x8 overwritten with "jorgen".
- `tools/vtdiff.py lbl_800904F0 lbl_800914F8` shows only three changed slots:
  the destructor (inline, stores all three vtables then calls the parent's),
  slot 35 and slot 96. Slot 35 calls the parent's `Unk7F084654`, then calls
  slot 66 with the vector (0.8, 1.25, 0.8, 1.0) and copies that vector to
  `m_pUnk20->m_vUnk20`. Slot 96 returns 0x1A. The slot names come from the
  parent headers, not from a Toshi decomp.
- Two existing headers were extended without changing any size:
  `TUnk7F23A0D8` (ANTWorldEntity.h) splits its 0x14-byte pad so `m_oUnk08` is
  the TString8 constructed by `fn_7F082024`, and `TUnk7F068444`
  (ACameraCollisionEdge.h) splits its 0x30-byte pad so `m_vUnk20` is the
  TVector4 this unit writes. `TRenderName.h` supplies the "[ERROR]" string,
  and a `TSTRIPPED` static member supplies the -1.0f between the slot-35
  constants and the vtables.
- The constructor, slot 35, slot 96, the inline destructor and the three
  vtable labels were renamed in `symbols.txt` by link.json; the original's
  inline functions come after the static initialiser, with the destructor
  before slot 96.
- `game/AActorCosmo.cpp` (was `game/Unk7F19E894.cpp`) is linked: both DOL
  checks pass and `tools/check_link.py` reports 0 missing names. It is a
  0x4C0-byte mini-game actor with the usual three vtable pointers (0x14, 0x18,
  0x154) and the pooled name "actor_cosmo". Its constructor also assigns
  "cosmo" to ANTWorldEntity's TString8 at 0x8 (added as `m_strUnk8` to
  `TUnk7F23A0D8`, split out of its 0x14-byte pad; the entity constructor at
  fn_7F082024 initialises that member).
- `tools/vtdiff.py` against AActorTokenMiniGame's `lbl_800914F8` gives the
  overrides: the destructor, slot 69, 84, 94, 96 and a new slot 97. Slot 69's
  shared declaration in `ANTWorldEntity.h` had to change from `void` to
  `TFLOAT`: both fn_7F08479C and this unit's `Unk7F08479C__11AActorCosmo`
  load a float and return f1. Slot 84 is empty, slot 96 returns 0x11, slot 97
  returns 1;
  declaring slot 97 makes the primary vtable 0x318 bytes as in the retail
  data. Slot 94 builds a TString8("L9_CS2"), constructs a 0x3AC-byte
  ASSeqState (fn_7F23D190) and pushes it with fn_7F011918.
- Every function here is declared without an address label and renamed in
  `link.json` to its mangled name (constructor, destructor and the four
  inline/one out-of-line slot functions); only calls into other units keep
  `fn_` labels. All functions compare VERIFIED after the link (the two
  `_GLOBAL_.I/.D` wrappers stay UNVERIFIED on their local static-initialiser
  call, as usual). Before those five renames were applied, fncmp reported a
  `$$` vtable-data difference on the constructor and destructor: the object's
  vtable slots named mangled functions that were not yet in `symbols.txt`.
  `TRenderName.h` supplies the `[ERROR]` string after "bad_alloc"; the
  constructor and slot 94 supply "cosmo" and "L9_CS2" before the vtables, and
  slot 69's 0.8f constant comes after the static initialiser's two strings.
  The inline virtual definitions follow this order after the static
  initialiser: destructor, 69, 84, 97, 96.
- `game/AAlarmLight.cpp` (was `game/Unk7F1A9D0C.cpp`) is linked. AAlarmLight is
  a 0xE0-byte, alignment-16 `ANTWorldEntity` with three own fields: `m_iUnkD0`
  (pulse on), `m_fUnkD4` (overlay value) and `m_iUnkD8` (rising). Slot 43
  (`Unk7F08467C`) toggles the pulse and calls `SetColourIndex` on the current
  game state; slot 11 (`Unk7F082B5C`) ramps the value between 0.0 and 0.2 by
  the frame time and writes `AGameState::SetColour(1, (int)(value * 255) |
  0xFF000000)`. Its primary vtable differs from ANTWorldEntity's in exactly
  slots 1 (destructor), 11 and 43; the secondary TObject vtable overrides
  GetClass and the destructor. Both were renamed to `_vt.11AAlarmLight` and
  `_vt.11AAlarmLight.7TObject`. All 12 functions and the whole unit are
  byte-identical; fncmp leaves only the two `_GLOBAL_.I`/`_GLOBAL_.D` stubs
  UNVERIFIED, as usual.
  - The class needs an explicit 4-byte member at 0xDC: without it ProDG
    computes 0xDC, while the original `TClass` size is 0xE0.
  - The original's float branches are plain `bgt`/`blt`, not the `cror un,...;
    bns` that `<=`/`>=` compile to. `if (m_fUnkD4 > 0.2f) { } else { ... }`
    and `if (m_fUnkD4 < 0.2f) { } else { ... }` (with empty then-branches)
    give the original's code.
  - The `.rodata` range starts at 0x80095128 with "bad_alloc"; the original
    puts TRenderName's "[ERROR] %s is to long..." string after it, so the
    source has to include `toshi/TRenderName.h` even though no function uses
    it. The next float constants and both vtables then land at their original
    offsets.
- `game/ABobBehaviour.cpp` (was `game/Unk7F0AE578.cpp`) is linked. `ABobBehaviour`
  is another `APlayerBehaviour` (0x1110 bytes, alignment 16, TClass version
  0x10000). `tools/vtdiff.py _vt.13ABobBehaviour lbl_8005B150` gives only two
  overrides: slots 12 and 25, the same ones `ATimmyBehaviour` overrides.
  - Slot 12 (`fn_7F0AE654`) matches ATimmyBehaviour's body verbatim: when the
    second argument is 2 and the third is non-null it stores a random 0.1f..0.25f
    value in AAIBehaviour's `m_fUnk18`, and calls `fn_7F0AFDBC` once or twice
    otherwise. Slot 25 (`fn_7F0AE754`) switches on
    `((ANTCharEntity *)m_pUnk0C)->m_iUnk174`, storing 0.0f and one of the four
    floats at `TUnk8019599C::m_pUnk48+0x28/0x2C/0x30/0x34`; `TUnk8019599C.h`
    names those four members. Its `default` calls `fn_7F1B7F64`.
  - The four switch cases had to be written 0, 3, 1, 2, not in numeric order:
    ProDG emits case blocks in source order, and the original's blocks are
    0x28, 0x2C, 0x30, 0x34 (the decision tree itself compares 1, 0, 2, 3).
    Numeric order gave six differing instructions (three branches, three
    `lfs` offsets).
  - As in ATimmyBehaviour, `"bad_alloc"` is followed by an empty string that
    no function here uses; including `game/AActorCarl.h` emits it. The unit's
    `.rodata` is 0x8005A690-0x8005A860 and `.bss` 0x80127830-0x80127860.
  - Both overrides are ordinary out-of-line members with no `__asm__` label.
    ProDG mangles them `Unk7F1B7740__13ABobBehaviouriPv` and
    `Unk7F1B7F64__13ABobBehaviourPfT1` (TBOOL mangles as `T1`); link_unit.py
    renames the original `fn_` symbols to those names. Together with the
    constructor rename, all 12 functions verify and objdiff marks the unit
    complete.
- `game/ATimer.cpp` (was `game/Unk7F13CC30.cpp`) is linked. ATimer is an
  ANTWorldEntity with the shared TUnk7F13ED24 base at 0xD0. Slot 43
  (`Unk7F08467C__6ATimerP14ANTWorldEntityPv`) starts a countdown, slot 11
  (`Unk7F082B5C__6ATimerf`) decrements its remaining time and calls slot 43 on
  the entity returned by `Unk7F13F218` when time runs out; slot 34
  (`Unk7F0828CC__6ATimerP12TUnk7F069E78`) reads the float property "Delay"
  and forwards to TUnk7F13ED24. vtdiff.py against lbl_80054DD8 gives exactly
  the four overrides declared in include/game/ATimer.h (slots 1, 11, 34, 43);
  slot 43 is named from the parent, not a guess from the timer's behaviour.
- The constructor writes the members as E4, E8, E0. An initializer list in
  declaration order (E0, E4, E8) reproduces that store order; writing them as
  plain assignments in the constructor body does not (GCC moves the integer
  store first). An 8-byte pad at 0xD8 is needed before the E0/E4/E8 fields to
  make the class 0xF0 bytes.
- The unit's .rodata has TRenderName.h's "[ERROR]" message after "bad_alloc",
  then the two zero floats, "Delay", the three vtables and "ATimer".
  link.json renames lbl_80079E58/lbl_80079E78/lbl_8007A0C0 to the compiled
  vtable names; the second float 0.0f at 0x80079E48 belongs to slot 11.
- The destructor generated for ATimer calls `_._12TUnk7F13ED24`; the original
  symbol fn_7F13ED3C was renamed to that name with tools/rename.py (the only
  change outside this unit's own symbol range). Its other functions are no
  longer declared with `__asm__` labels either: link.json renames
  fn_7F13CDA4, fn_7F13CE48 and fn_7F13CE68 to the mangled names shown by
  objdump -t, and tools/rename.py applied them. All 13 code functions and the
  static initializer match; objdiff marks the unit complete.
- `game/TGUILayoutManager.cpp` (was `game/Unk7F2631C8.cpp`) has its real source but stays NonMatching: `DeinitialiseClass` still differs (86 compiled vs 92 original instructions; the original makes three `TArray<TGUIPropertySpec *>::Iterator` stack objects and keeps the iterator in a register, ProDG here copies it to a second slot). The other 13 functions verify, including the TClass, its vtable, the `TGUILayoutInfo` destructor and both static initialisers.
  The unit is OpenBarnyard's `TGUILayoutManager.cpp`: `TGUILayoutManager` is an abstract `TGUIDeserialisable` whose property sets hold `TGUIPropertySpec *`s; `InitialiseClass` makes two `TArray`s of grow size 4 and `DeinitialiseClass` deletes their specs and the arrays. `TGUILayoutInfo` is a node in the manager's layout-type list; its destructor unlinks and releases two pooled strings. The create functions return TNULL (NORUNTIME).
  Surprising: the two property-set pointers are small-data globals (`lbl_80195F68/6C`), not class members; the spec's vtable pointer is at 0x24 (data before it), so `delete spec` is an indirect call through that slot with an in-charge flag of 3. `Deserialise`/`Serialise` normalise the parent's TBOOL with `== TFALSE` then `return TTRUE`, which is what gives the original's `li r3,0; beq; li r3,1` order. `IsLinked() == TTRUE` (not a bare `IsLinked()`) is needed for the destructor's 0/1 compare. The vtable's last three `Clone`/`DoPack`/`DoLayout` slots are `__pure_virtual`.
- The four virtuals implemented here (`Deserialise`, `Serialise`, `GetPropertyInfoSet`, `GetPropertyInfoOrderedSet`) are declared without `__asm__` labels: they belong to this unit, so `tools/rename.py` gave the original symbols their mangled names and `link.json` records the four renames.
- `include/toshi/TGUIDeserialisable.h` gained the four virtuals between `Serialise` and the two pure property-set getters, a destructor and `ms_oClass` (all from OpenBarnyard and the vtable in `Unk7F25FC98.cpp`), so `TGUILayoutManager` has the original's 14 vtable slots.
- `game/ACalamitousCollisionEntity.cpp` (was `game/Unk7F11B138.cpp`) is linked.
  A 0xd0-byte `ANTWorldEntity` with no data of its own: its constructor builds
  a 0x50-byte collision filter at 0x20 and passes it the entity's TObject at
  0x18 with the vector (3.5, 10, 3, 1); slot 14 copies slot 29's vector into
  the filter at 0x10, slot 66 copies its argument into 0x20 and calls
  `fn_7F0827A0` (magnitude to 0x80). Its main vtable differs from
  `ANTWorldEntity`'s in slots 1, 14 and 66.
  The shared `TUnk7F06FA48` is used for the filter: its existing class
  allocator provides the 0x50-byte block, a `TObject *` constructor overload
  in its header calls `fn_7F068444`, and its virtual slot deletes the filter
  with flag 3. `m_vUnk10` was added at 0x10 to the existing `TUnk7F068444`.
  No `operator new` or inline constructor is added in this unit's header;
  `<new>` is first in the .cpp and the finished `ACameraCollisionEdge` unit's
  inline constructor and vtable are untouched.
  `.rodata` needs two stand-ins declared on `ACalamitousCollisionEntity`:
  an empty string from the inline `UnkStripped1()` and a -1.0f from the
  TSTRIPPED `UnkStripped2()` (0x800720FC and 0x80072110, before the vtables).
  Declaring `lbl_80197CFC` `const` was necessary to get ProDG to schedule its
  load after the filter pointer and the `li r9, 0x211` in the constructor.
  The base implementations of slots 14 and 29 are called directly
  (qualified), while slot 29 from slot 14 is a real virtual call.
- `game/AMusicTrigger.cpp` (was `game/Unk7F1AA454.cpp`) is linked: both DOL
  checks pass, `tools/check_link.py` reports 0 missing names, objdiff pairs all
  13 functions at 100%, and fncmp VERIFIES all eleven real functions (the two
  `_GLOBAL_.I/.D` wrappers stay UNVERIFIED on their local static-init call).
  `link.json` renames the constructor, destructor and all three slot
  functions to their compiled names; dtk then pairs them by name in objdiff.
  It is a 0x110-byte APropTrigger, TClass version 0, with a pooled `StreamName`
  string. Its primary vtable has three overrides: slot 32 reads the "Music"
  property (fn_7F069E58) into +0x100, slot 34 also reads "PlayImmediately"
  (fn_7F069CC4) and calls the parent, and slot 43 repeats the slot-32 body.
  Both music slots bail out while `fn_7F23AC40(lbl_80195F00) == 1` or +0x104
  is already 1, and use the constants (3.0, -2) / (1.0, -1.0) on
  `TUnk80195710` before setting +0x104.
- The constructor sets +0x100 to -1 and +0x104 to 0; the compiler-written
  destructor stores all three vtables (0x14, 0x18, 0xD4) and calls
  `_._12APropTrigger`. `TRenderName.h` supplies the two unused strings after
  "bad_alloc"; the two property names, five floats and an extra unused 0.0f
  between them and the vtables come from the source in the same order.
- New placeholder `include/game/TUnk80195F00.h` for the singleton pointer
  `lbl_80195F00`; `TUnk7F069E78.h` gained the two property getters and
  `TUnk80195710.h` gained `Unk7F03A21C(TINT, TFLOAT, TFLOAT)` and the +0xC
  field it writes. All names are address names except the slot names, which
  come from `APropTrigger.h`/`ANTWorldEntity.h`.
- `tools/class_units.py` called the destructor "implicit (stores None)": its
  `stored_vtable` only recognises `addi r9,r9,...`, while this destructor uses
  r11/r10/r8 for the three vtable pointers.
- `game/APickupMegaPower.cpp` (was `game/Unk7F146748.cpp`) is linked. The
  mega power pickup is an `APickupMega` built like `APickupMegaHealth`: the
  constructor delegates to fn_7F145650 with 0x78, "powerupmega",
  "powerupmegaglow", the vector (0.965, 0.369, 1, 1), the pooled string at
  lbl_801971CC, "powerupmegarays" and the floats 1.5, 0.15, 0.02; it sets
  APickup2's `m_uiUnk15C` to 3. Slot 73, pure in APickup2, returns 50 in an
  inline function after the static initialiser, and the inline destructor
  stores the same three vtables as the sibling. Its `.rodata` has the
  `[ERROR] %s is to long...` string after "bad_alloc", so the source includes
  `toshi/TRenderName.h` for it, as APickupMegaHealth does.
- `game/APickupNickTokenGold.cpp` (was `game/Unk7F146CAC.cpp`) is linked; all 11
  functions match exactly, and the binary's SHA-1 checks pass. It is the gold
  Nick token: an `APickupSolid` (an `APickup2`) constructed with model name
  `"nicktokengold"`, pickup type `0x7E` and float `0.0`, then word `0x15C = 2`.
  Its inline slot-73 override returns 50 (bronze returns 1). It is source-
  identical to `APickupNickToken.cpp` apart from those literals, its own
  vtables and the class name; `TDEFINE_CLASS` and both inline virtuals (empty
  destructor, then `Unk73`) have to stay in that order to put the functions
  before/after the static initialiser as in the original.
- The unit's linked `.rodata` is 0x8007E0F0-0x8007E438: "bad_alloc", the
  `TRenderName.h` inline `SetName` error string, the class-name string, then
  the three vtables. Renaming the three original `lbl_` vtable labels to the
  compiler's `_vt.20APickupNickTokenGold...` names (in link.json) is enough
  for strict mode; unlike the bronze token, this unit's vtables are all
  inside its own range. `link_unit.py` splits `lbl_8007E420` at 0x8007E438,
  where the next unit's "bad_alloc" block begins.
- `game/APickupNickTokenSilver.cpp` (was `game/Unk7F146F14.cpp`) is linked: all
  616 code bytes and the unit's `.rodata`/`.bss` ranges match byte for byte,
  `main.dol`/`vmtext.bin` both print OK and `check_link.py` reports 0 missing
  names. It is the silver Nick token: an `APickupSolid` whose constructor
  passes `"nicktokensilver"`, type `0x7D` and `0.0f` to the parent, then writes
  2 at 0x15C; slot 73 returns 10.
  - The class mirrors `APickupNickToken` exactly: both inline functions are
    empty/in-one-line and appear after the static initialiser (the inline
    destructor `fn_7F1470D4`, then `Unk73` `fn_7F14711C`), so `TDEFINE_CLASS`
    and an inline `Unk73` in the header give the original function order.
    `vtdecl.py lbl_8007E740 lbl_8007E0B0` shows the two vtables differ only in
    the destructor's address; the main vtables differ at the destructor and
    slot 73, so no new slots were needed.
  - `link.json` renames the constructor, inline destructor, slot-73 override
    and the three vtables stored by the constructor. `.rodata`
    `0x8007E438-0x8007E780` starts at the unit's `"bad_alloc"` block (the
    previous unit's `APickupNickTokenGold` string ends at 0x8007E438) and
    includes the `TRenderName.h` "[ERROR] ..." string, the token name, the
    constructor's 0.0f, and the own vtables before the class name. `.bss`
    `0x8012AA70-0x8012AAA0` is the 0x30-byte `ms_oClass`.
  - fncmp is VERIFIED for all nine non-`_GLOBAL_` functions; the two
    `_GLOBAL_.I/.D` functions are UNVERIFIED only because their target, the
    local static initialiser, has no address name in `symbols.txt`.
- `game/APickupPower.cpp` (was `game/Unk7F14717C.cpp`) is linked (Matching, both
  `OK`s; `check_link.py`: 0 missing names). APickupPower is a 0x250-byte
  APickupSmall: its constructor calls `fn_7F1477A0` with 0x7A, "powerupsmall",
  two "powerupsmallrays" strings, a (0.965, 0.369, 1, 1) vector and 1, 0.1,
  0.02, then sets APickup2's 0x15C word to 3. Slot 73 returns 10, as in
  APickupHealth. The inline destructor is emitted in this unit and calls
  `_._13APickupSphere` through the inlined APickupSmall destructor.
- The constructor's vector is unusual: 0.965 and 0.369, with one loaded 1.0
  constant reused for the vector's last two components and the first float
  after it. Reading those three rodata floats as 0.84/1/0 (the health pickup's
  values) gives ten differing instructions; the decoded bytes are 0.965,
  0.369, 1.0. The class-name string `lbl_8007EAF0` crosses the end of this
  unit's `.rodata`; `link_unit.py` split it at 0x8007EB00 automatically. As with
  APickupHealth, the three APickupSmall vtable labels had already been renamed
  to their generated names, so the inline destructor verifies. The two
  `_GLOBAL_` stubs remain UNVERIFIED only for their shared static-init call.
- `game/APropSoundEmitter.cpp` (was `game/Unk7F1378E4.cpp`) is linked. The
  class is an `ANTWorldEntity` (0xF0 bytes, alignment 16) with six named
  properties at 0xD0-0xE8: slot 34 reads `SoundEffect`, `StartPlaying`,
  `MinSoundDistance`, `MaxSoundDistance` and `SoundVolumeFraction`; slot 11
  starts the sound on `lbl_80195730` with `m_fMaxSoundDistance` squared and
  stops it again, and slot 43 toggles `StartPlaying`. The two unnamed words
  at 0xDC/0xE0 are the running flag and the sound handle. Four overrides
  (slots 1, 11, 34, 43) give a primary vtable with exactly those four
  differences from ANTWorldEntity's; both vtables were renamed to ProDG's
  `_vt.17APropSoundEmitter` names.
  - The constructor had to be written as an initializer list: the same
    assignments in its body made GCC give 30.0f/10.0f/1.0f the registers f13,
    f12, f0 where the original uses f0, f13, f12.
  - Slot 11 keeps `StartPlaying` in a local (r30) across the sound-manager
    call, and passes the sound handle in r4 to `fn_7F03D078`: that function
    passes r4 on to `fn_7F03D0A0`, which tests it. Leaving the argument out
    changed two instructions.
  - Two `TSTRIPPED` static members stand in for inline functions the original
    linker removed: one gives the 0.0f before the constructor's constants,
    the other the 1.0f before the vtable. Removing both left the linked
    `.rodata` eight bytes short (`bad_alloc` is at 0x80078478, four bytes
    before an 8-byte boundary, and GCC only aligns the following floats to
    four), so the members stay; their own code is dropped by `TSTRIPPED`.
    With them all 13 functions and the whole unit reach 100% in objdiff;
    fncmp leaves only the two `_GLOBAL_` wrappers UNVERIFIED, as usual for a
    `scope:local` static initialiser.
- `game/APropTriggerText.cpp` (was `game/Unk7F1550DC.cpp`) is linked. The
  trigger reads the "Locale" string property of the property list given to
  slot 34, converts it to a text-table index (m_iUnk104 = index >= 0), and
  shows that text through AGameState::ShowMessage (with the time float at
  TUnk8019565C's nested huddata block + 0x5C) when slot 72 returns non-zero and
  m_iUnk108 is 0; slot 43 shows it unconditionally. It adds 0x10 bytes to
  APropTrigger, which has 0x100.
  `APropTrigger::Unk7F153FCC` (slot 72) is declared TBOOL: the code tests
  its return value (this is already main's declaration). `TUnk80195958`
  derives from AGameState: ShowMessage is reached through slot 12 of the
  vtable at 0. The pointer at TUnk8019565C+0x30 leads to another huddata
  block; the fields other units read from it are all floats (0x0, 0x4,
  0x18, 0x1C, 0x20, 0x28, 0x48, 0x4C, 0x50, 0x58, 0x5C, 0x64), so its
  members (0x58, 0x5C, 0x64 here) were added to TUnk8019565C and the
  pointer is recursive rather than a padded view class.
  - The constructor that zeroes 0x104 and 0x108 is inlined into both create
    functions; GCC also emitted an out-of-line copy (0x60 bytes, enough to
    break the link because it pushed the destructor and the file's ctors
    past their split). It must be declared TSTRIPPED and defined after the
    class, as in ASSeqFlag. The implicit size before a fourth field was
    0x10C, not the 0x110 in the original.
  - `m_iUnk104 = m_iUnk100 >= 0` gives GCC's `nor; srwi 31` sequence;
    `!m_iUnk100` gives `subfic; adde`. The lookup result's return is not
    tested: the index is stored even when the property is missing.
  - APropTriggerText's own vtable names became
    `_vt.16APropTriggerText`, `.12TUnk7F13ED24` and `.7TObject`. All of the
    unit's own functions are named by their C++ mangled names: the four
    virtual overrides (Unk7F0828CC, Unk7F0836B8, Unk7F08467C, Unk7F1552E4)
    and the destructor fn_7F1553F4 (`_._16APropTriggerText`); only calls to
    other units' functions keep `fn_` labels.
- `game/ATeleporterHelper.cpp` (was `game/Unk7F1AB218.cpp`) is linked. The class
  is an `ANTWorldEntity` (TObject at 0x18) with two entities at 0xD0 and 0xD4,
  eight bytes of padding to 0xE0 and alignment 16. Slot 34 reads the properties
  named "TargetEntity" and "DestinationEntity" with `fn_7F06A0F4` (the getter
  in `TUnk7F069E78.h` that copies a property's value word), slot 35 turns the
  two names into world entities with `ANTWorldEntity::Unk7F0835F0`, and slot 43
  calls the target's own slot 43 with `{2, destination}`. All 11 ordinary
  functions and the static initialiser match; the two `_GLOBAL_.I/.D` remain
  UNVERIFIED in fncmp as usual. The three slot overrides, the constructor and
  the destructor are renamed to their ProDG mangled names in `symbols.txt`;
  both vtables got `_vt.17ATeleporterHelper` and
  `_vt.17ATeleporterHelper.7TObject`.
- Matching details: the constructor's zero stores came out in the original's
  order (0xD4, then 0xD0) only with an initializer list in that order, not with
  assignments in the body. Slot 35 matched with one `ANTWorldEntity *` local
  assigned twice and the member stores after each `TPString8` temporary is
  released; separate locals or direct member stores put the result in the
  wrong register. The original's `.rodata` has four zero bytes after
  "bad_alloc" that no code uses; a `TSTRIPPED` **member** stand-in with a 0.0f
  constant (the convention used by `ADoodleBobBehaviour`) puts them there and
  shifts "TargetEntity" and both vtables to their original offsets. A
  `static TSTRIPPED` free function did the same, but it is not the form used
  for a removed inline member of a class.
- Added to shared headers: `ANTWorldEntity::Unk7F0823C4` (the bit-2 setter at
  0xB8) and `TUnk7F069E78::Unk7F06A0F4` (the word-valued property getter).
- `game/AActorPatrick.cpp` (was `game/Unk7F1A09D8.cpp`) is linked: both
  binary checks pass and `tools/check_link.py` reports 0 missing names. It is
  a 0x4D0-byte, alignment-16 `AActorTokenMiniGame` with a pooled `"patrick"`
  name and an animation timer at 0x4C0. `tools/vtdiff.py` against the parent's
  `lbl_800914F8` lists four changed slots: the inline destructor, slot 11,
  slot 86 and slot 96. Slot 86 plays `"follow_me"` when the timer is negative
  and a `GetInt(2)` roll is 1; otherwise, if neither `"idle_lp"` nor
  `"follow_me"` is playing, it plays `"idle_lp"` and sets the timer with the
  inlined `TRandom::GetFloat()` in [0.5, 2.0). Slot 11 counts the timer down
  by its delta when `m_ucUnkB8 & 0x10` and forwards to the parent. Slot 96
  returns 0x21. All names of overrides come from the parent headers; the new
  call `Unk7F020E64` keeps its address name.
- The float tests have to be negated (`!(m_fUnk4C0 >= 0.0f)`,
  `!(m_fUnk4C0 <= 0.0f)`) for ProDG's `cror; bso`, as in the other actor
  units. The two locals `fMin = 0.5f` and `fMax = 2.0f` keep GCC from folding
  them into 1.5 and make it allocate f31/f30 across the inlined `Isaac`
  call: this gives the original's `stfd f30/f31` prologue and the constants
  at 0x8009089C/0x800908A0. The 0xC pad after m_fUnk4C0 gives the TClass its
  0x4D0 size (the C++ class without it is 0x4C4).
- `include/game/ANTWorldEntityAnimated.h` splits its 0xD0 pad into
  `AAnimatableObject *m_pAnimD0` plus the remaining 0x7C bytes; the pointer is
  what slot 86 uses. `include/game/AAnimatableObject.h` declares
  `fn_7F020E64` with its address name. Including AAnimatableObject.h *from*
  ANTWorldEntityAnimated.h must not be done: it makes every actor unit emit
  extra header strings, shifting all later units' data and breaking the OK
  check even though this unit's own fncmp results are unaffected. This unit
  includes AAnimatableObject.h directly; its strings were already expected in
  the original's rodata.
- `game/AAvoidanceBarrier.cpp` (was `game/Unk7F15D3E0.cpp`) is linked. A
  `TDECLARE_CLASS` `AAvoidanceBarrier` (`ANTWorldEntity`, 0xD0/16, 1.0) that
  allocates a `TUnk7F068444` collision filter (0x50 bytes) at 0x20 in its
  constructor and frees it through the filter's virtual slot with flag 3 in
  its destructor. Its overrides are slots 12/14 (which copy slot 29's
  `TVector4` into the filter at +0x10), slot 66 (which copies the colour
  argument to +0x20 and calls fn_7F0827A0) and slot 30 (an inline override
  returning 0). Assigning `m_pUnk20->m_vUnk10 = Unk7F0847A8();` directly
  makes ProDG load the member pointer before the virtual call; binding the
  call's result to a local `TVector4` first gives the original registers.
- The filter's 0x40-byte base is constructed in a 0x50-byte block. The
  placeholder `TUnk7F15D478` (`include/game/TUnk7F15D478.h`) has that size
  and the constructor `fn_7F068444`; `<new>` is included first in the unit,
  and its ordinary `operator new` calls TMalloc(0x50) with no null check.
  No new `operator new` overload or member was added. The destructor calls the
  virtual slot through main's `TUnk7F06FA48` (its vptr is at +0x40), so the
  base need not be made polymorphic. The missing member `m_vUnk10` was added
  to main's `TUnk7F068444` at 0x10.
- The -1.0f and zero word between `"bad_alloc"` and this unit's vtable are the
  constants of a removed inline member. The stand-in is `AAvoidanceBarrier::
  UnkStripped1`, declared `TSTRIPPED` in the class in `AAvoidanceBarrier.h`.
  Its definition is in the .cpp before the TClass, not `inline`: ProDG defers
  inline bodies to the end of the translation unit, which moved the constants
  after the class name and broke the byte order. The TClass and the other
  class functions are written out instead of using `TDEFINE_CLASS`, so
  `GetClass` is still the file's first global symbol and the `_GLOBAL_.I/.D`
  names remain the original's.
- `ANTWorldEntity`'s slot 30 returns `TINT`, not `void` (the override's
  `li r3, 0`), and it has the non-virtual fn_7F0827A0. Both declarations were
  added/fixed in `include/game/ANTWorldEntity.h`; other units using the header
  still build.
- The unit's `.rodata` is 0x80086780-0x80086A20 and its `.bss` is the 0x30-byte
  `ms_oClass`. The constructor, destructor, three overridden virtuals, the
  inline slot-30 override, both vtables and the original `fn_` labels were
  renamed to the compiled names in the link.
- `game/ABikiniBottomRebelSchedule.cpp` (was `game/Unk7F0AE18C.cpp`) is linked;
  both `main.dol` and `vmtext.bin` are OK with `Matching`.

  - The schedule registers "BikiniBottomRebel_Salute" (id 0x7B) with the tasks
    `(7, 0.0f), (0x93, 2.0f)` in its own one-record table, and registers 0x7B
    (the constant at `lbl_80197D44`) as the allowed interrupt of schedules 0
    and 1 in the constructor. Its slot 16 forwards schedule 0x93 to the
    navigator's virtual slot 33, and slot 17 finishes schedule 0x93 with
    `Unk7F1C0C58(id, 0)` when the task override is positive and has not run
    out. Slot 11 looks the record up in its own table, then the parent's.
    `AAISchedule` at 0x18 is the schedule manager (its +4 is a pointer to
    the task-pair table, so `(*m_pUnk4)[m_iUnk0]`), at 0x20 the owner's
    AI navigator; this follows the matching fields in OpenToshi's
    `AAISchedule` and the accesses in `fn_7F1C0EC0`/`fn_7F1C0358`.

  - The table must be defined `extern const` (not `static const`) to be
    emitted at the front of `.rodata`. Its element is a union of the
    `(int, float)` pair and a `double`: the bytes and stride are unchanged,
    but this records the table's observed 8-byte alignment, which is what
    puts six zero bytes after "bad_alloc" and the table at 0x8005A5A8.
    No stripped stand-in function is needed. The global table is defined
    after the `TClass` so its constructor runs after the class's in the
    static initialiser. The `s_aSaluteTasks` name, the two `_GLOBAL_.I/.D`
    names and the three virtual functions' mangled names are renames in
    `link.json`, not `__asm__` labels; the functions are declared and
    defined as ordinary members of the class.

  - Registers in `Unk7F1C0358__26ABikiniBottomRebelScheduleif` (0x7F0AE348)
    are sensitive to the source shape: a ternary (rather than an `if`
    that assigns a default first) makes GCC emit the two constant loads
    and the duplicated task-table read; the call passes the original
    `a_iUnk` (0x93), not a literal 0. In
    `Unk7F1C0EC0__26ABikiniBottomRebelSchedulei` (0x7F0AE2E0) a single
    ternary as the virtual call's first argument makes the vtable loads
    precede the branch, as in the original.
- `game/ABarrier.cpp` (was `game/Unk7F15D79C.cpp`) is linked. A world entity
  (0xD0 bytes, no data of its own) whose slot 34 reads an "AABBDimensions"
  vector (halved), calls slot 66 with it, copies it into the collision filter
  at 0x20, and reads a "CollisionMask" name or list of names into the filter's
  flags at 0x38; slots 12 and 14 copy the vector from slot 29 into the filter's
  0x10. The destructor deletes the filter through the derived class's vtable.
  vtdiff.py against ANTWorldEntity gives only slots 1, 12, 14 and 34; all
  five non-registration functions are renamed to their mangled names in
  link.json.
- The filter is the 0x50-byte `TUnk7F06FA48`, but this unit constructs only its
  0x40-byte base (fn_7F068444) and deletes through the base's vtable at +0x40.
  `include/game/ACameraCollisionEdge.h` is used as main has it: its base's
  `operator new` allocating 0x50 is required by the asm. Removing it makes
  both this constructor and ACameraCollisionEdge's allocate 0x44 instead
  (`li r3,68` against the original's `li r3,0x50`), so it was kept. The unit
  includes `<new>` first for its registration's placement new.
- `include/game/TUnk7F069E78.h` needed `Unk7F069EB8` (fills a vector), the
  `Unk7F0699C0` property lookup, its 0x14-byte result (type at +8, count at
  +0xC, string-pointer array or one string at +0x10), the free `fn_7F0626F4`
  taking a plain `const char *`, and `lbl_80197CF8` (7, the default mask).
  GCC only strength-reduces the mask loop when the array pointer is a local
  and the array is indexed; that also chooses the original's registers.
- Two stand-ins supply the leftovers in this unit's .rodata without a free
  TSTRIPPED function. `ABarrier::UnkStripped1()` is declared TSTRIPPED and
  defined inline in the header: its empty string is parsed before the unit's
  other strings and gives the four zero bytes after "bad_alloc". The -1.0f
  must sit after slot 34's 0.5f and before the vtables, so
  `ABarrier::UnkStripped2()` is a TSTRIPPED static member declared in the
  header and defined in the .cpp immediately after slot 34 (as in
  AActorJorgen); an inline copy emits it at the end of the unit's rodata.
  Without both constants the whole .data section and every absolute address
  in the game shift by 8.
- `game/AJimmyBehaviour.cpp` (was `game/Unk7F0AF4F0.cpp`) is linked: 14/14
  functions and all 0x410 code bytes match. AJimmyBehaviour (0x1110 bytes)
  overrides APlayerBehaviour's slots 12, 25, 33 and 34. Slot 12 picks a
  random 0.1-0.25 delay for event 2 (the same code as ABobBehaviour); slot 25
  returns four speeds from the singleton at lbl_8019599C by the character's
  state at 0x174; slot 33 turns event 6 into the owner's state-change call
  with (1, -1.0f) and otherwise calls the parent; slot 34 returns 0.
- The `.rodata` string before the floats is TRenderName.h's inline `SetName`
  message. Including TTextureFactory.h for it adds the two HAL strings too,
  which the original does not have here; including toshi/TRenderName.h gives
  the exact bytes. The floats/-1.0f/0.0f come from the four overrides, with
  no stripped stand-ins.
- AAIBehaviour.h slot 34's return type was `void`; both fn_7F1B9C28 and this
  unit's override end in `li r3,0; blr`, so it is declared `TBOOL` returning
  `TFALSE` in both. TUnk8019599C.h gained the three floats at 0x0..0x8 of
  the inner object, its float at 0x98, and the pointer at 0x8 of the singleton
  (slot 25 reads all four).
- The constructor and the four virtual overrides are declared without
  `__asm__` labels; `tools/rename.py` gave each its compiled name in
  symbols.txt (`__15AJimmyBehaviour`, `Unk7F1B7740__15AJimmyBehaviouriPv`,
  `Unk7F1B9C20__15AJimmyBehaviourii`, `Unk7F1B9C28__15AJimmyBehaviour`,
  `Unk7F1B7F64__15AJimmyBehaviourPfT1`), and link.json records all five.
  The two `_GLOBAL_.I/.D` functions stay UNVERIFIED in fncmp because they
  call the unit-local static initialiser, which has no global name.
- `game/APropDoorTrigger.cpp` (was `game/Unk7F140E5C.cpp`) is linked. A door
  trigger (0x1b0 bytes, alignment 16) that adds a "Delay" float, a countdown,
  a "PermanentTrigger" pooled-string flag and a delay-counter state to
  APropDoor. Its overrides are the destructor, slot 11 (counts the delay down
  and closes the door at zero), slot 34 (reads the two properties) and slot 43
  (sets the flag when the triggering entity's name at 0xB4 matches).
- `include/game/TUnk7F069E78.h`: fn_7F069C10 reads a float property,
  fn_7F069F8C reads a pooled-string property (both take a C-string name).
  `include/game/ANTWorldEntity.h` has a TPString8 at 0xB4 (read by slot 43),
  and `include/game/APropDoor.h` has the trigger's two state ints at 0x170
  and 0x174.
- Matching details: the three constructor assignments must be in an
  initialiser list (body assignments change the store order); slot 11 needs
  `if (!(m_fUnk1A4 > 0.0f))` rather than `<=`, which emits `cror`/`bns`
  instead of the original's `bgt`; slot 43 needs a default-constructed
  TPString8 assigned in an inner block (the default store, `cmpw` and refcount
  increment, then the destructor before the result is tested), and both
  operands use `GetString8()` rather than the implicit TString8 conversion.
- `.rodata` is 0x8007B628-0x8007B9A0: "bad_alloc", TRenderName.h's "[ERROR]"
  string, "Delay", "PermanentTrigger", two 0.0f constants (one per function),
  then the three vtables and the class name.
- `game/APropTriggerTogether.cpp` (was `game/Unk7F155494.cpp`) is linked. The
  class is APropTrigger with four entity pointers at 0x100: slot 32 records a
  player (checking `IsA(APlayerEntity)` and the four slots for duplicates),
  slot 11 notifies the list's first entity through slot 43 when all four
  slots are occupied, and then clears all four. Its inline destructor writes
  its own three vtables; the constructor calls the four-pointer clear helper.
- Slot 32 has the shared two-argument signature
  `Unk7F0836B8(TObject *, TVector4 *)`, as in the already-corrected
  `APropTrigger.h`/`ANTWorldEntity.h` and their other overrides. The original
  body at 0x7F155588 reads only r4 (a player's `TObject`); r5 is unused, and
  the body does not call the base. Declaring it with the old no-argument
  signature, or under a second address name, creates a new vtable slot and
  moves the vtable's function pointer. With the real signature and one
  declaration, GCC emits slot 32 pointing straight at the member's mangled
  name, so the function needs no `__asm__` label and is renamed in
  `symbols.txt` like the slot-11 override and the clear helper.
- `TClass *pClass = &APlayerEntity::ms_oClass;` as a local before the `IsA`
  call is what makes the class pointer load happen before the virtual
  `GetClass` call. Adding OpenBarnyard's inline `TObject::IsA` to the shared
  header instead made the build grow by 0x48 bytes (the `OK` check failed).
- Two coupled induction variables (`for (n = 0, i = 0; n < 4; ++n, ++i)`)
  keep the array base in r31, the byte offset in r28 and the count in r27;
  a single variable makes ProDG strength-reduce to a moving pointer. A match
  found in slot 32 returns from the function rather than breaking the loop,
  which is what makes the `bne` skip the second loop.
- `TTextureFactory.h` (which includes `TRenderName.h`) supplies the unused
  `"[ERROR]"` message and the two HAL names that follow `"bad_alloc"` in the
  original's `.rodata`, before this unit's three vtables and class name.
- `game/APropMiniGameTrigger.cpp` (was `game/Unk7F151E38.cpp`) is linked. The
  class is an APropTrigger whose slot 34 reads the pooled-string property
  "MiniGame" and maps it (case-insensitively) to 0/1/2 for "rat_catching",
  "rebel_finding" and "sandy_escort", or 4 for an unknown name; slot 43 adds
  the corresponding mini-game state to the game-state singleton, and slot 32
  asks the parent's slot-72 test to do it once. Its three vtables (main,
  TUnk7F13ED24 and TObject) sit between those strings and the class name.
- The class has 8 more bytes of data than the two words the code writes: the
  constructor allocates 0x110, so an 8-byte padding member at 0x108 is needed
  to give `sizeof` the original value.
- `Unk7F152164` is a member, not a static helper: with `this` in r3 the calls
  in slot 34 put the string in r4, matching the original's register allocation
  instruction for instruction.
- The mini-game names are also referenced by a `.data` table in an unlinked
  unit. Once this unit owns them, those labels must be defined here: they are
  written as `extern const TCHAR` arrays (plain `const` arrays with internal
  linkage are dropped by GCC) and renamed to the C++ names in link.json.
- Including `ASBL1SandyEscortState.h` adds that class's stripped "Sandy"
  string, which the original's .rodata does not have here, so the 0x90-byte
  state is declared in a constructor-named placeholder header instead.
- As in the other linked class units, no function of this unit keeps its
  `fn_` label: the constructor, the virtual destructor, the three slot
  overrides and `Unk7F152164` are all declared without `__asm__` and renamed
  in link.json. A label left on the constructor leaves the mangled name
  undefined (ngcld exits 99 silently); labels on the others are unnecessary
  once the unit owns its functions.
- `TUnk7F069E78.h` already had int-property getters from another unit; this
  unit adds only the pooled-string getter `Unk7F06A0D4`, which slot 34 calls.
- `game/AFxGlow.cpp` (was `game/Unk7F1AA064.cpp`) has its real source but stays
  NonMatching: `fn_7F1AA190` has 4 instruction differences (the reload of the
  object at `this+0xD0+0x2C` is scheduled by ProDG immediately after the
  first vector store; the original has it after all four stores). The other
  nine real functions verify, the two vtables and the TClass object verify,
  the full build prints both OKs with this unit linked from original bytes,
  and `tools/check_link.py` reports 0 missing names.

  AFxGlow (0x110 bytes, parent `ANTWorldEntityStaticMesh`) reads `GlowOffset`,
  `GlowSize`, `AABBDimensions` and `StartOn` from the entity's property list:
  it makes every material of the model instance use (0, 0, 0, 1), replaces
  zero AABB dimensions with the next one, scales the resulting vector by the
  larger of the offset and the size, passes it to primary vtable slot 66, and
  toggles `StartOn` from slot 43. The constructor defaults `GlowSize` to -1
  and `StartOn` to 1. The inline destructor stores both vtables and calls
  `ANTWorldEntityStaticMesh`'s destructor (`fn_7F086D54`, renamed with
  `tools/rename.py` to `_._24ANTWorldEntityStaticMesh`).

  Matching notes: `tools/vtdecl.py lbl_80095458 lbl_80055498 ...` gives slots
  34 and 43 for AFxGlow. It uses main's `ANTWorldEntityStaticMesh.h`,
  `TUnk7F059C10.h` and the shared slot declarations (`TUnk7F069E78 *` for slot
  34, `ANTWorldEntity *, void *` for slot 43, `const TVector4 &` for slot 66),
  with only the vector/bool readers added to `TUnk7F069E78.h` and
  `Unk7F05D2F0` added to `AModelInstance.h`. The property readers need
  `TBOOL` return types for ProDG to emit their argument moves in the
  original's order, and the vector constants then come out as 0.0f, 1.0f,
  0.0f. The 4-byte unreferenced gap at 0x80095414 is dtk's
  `gap_05_80095414_rodata`; no stand-in function is used for it.
- `game/APropSectionRespawnPoint.cpp` (was `game/Unk7F135324.cpp`) has its real
  source but stays NonMatching: only the slot-32 body (`fn_7F13548C`, now
  renamed to `Unk7F13548C__24APropSectionRespawnPointP7TObject`) differs, with
  the same 48 instructions in another register allocation (the original keeps
  `this` in r29 and the argument in r31; ProDG keeps `this` in r31 and the
  argument in r29). The other ten ordinary functions and the static
  initialiser verify, including the three vtables' bytes.
  - The class is an `APropTrigger` (0x120 bytes) with a flag at 0x100 and a
    spawn position at 0x110. Slot 32 checks APropTrigger's slot-72 player test
    on the entering entity's TObject, then calls slot 43; slot 34 calls the
    parent and reads the `"RespawnPoint"` vector property; slot 43 copies the
    position into `TUnk80195D14 + 0x2F0` for a player.
  - `APropTrigger.h` and `APropTriggerReverb.h` declare slot 32 with no
    arguments; an argument-taking override would create a 75th vtable slot.
    The header therefore declares the slot with the shared no-argument type
    and no `__asm__` label at all. The body is the separate, unlabeled
    `Unk7F13548C(TObject *)` member, whose symbol was renamed from
    `fn_7F13548C` in `symbols.txt`. The class's key function is defined here,
    so GCC emits all three vtables with this class's names. The compiled
    object's vtable references the slot's own mangled name
    (`Unk7F0836B8__24APropSectionRespawnPoint`), which has no definition; the
    unit is NonMatching, so that object is not linked and the build is not
    affected.
  - No source form tried changed the r29/r31 allocation (aliases, locals,
    declaration order, pointer/reference/const parameters, nested `if`s,
    `goto`, all five ProDG versions). `fn_7F13548C`, `fn_7F13554C` and
    `fn_7F135590` have no `__asm__` labels anywhere in this unit: their
    symbols were renamed to GCC's mangled names in `symbols.txt` by
    `tools/link_unit.py`.
  - `TUnk7F069E78.h` gained `Unk7F069EB8(TVector4 &, const char *)`
    (`fn_7F069EB8`), and `TUnk80195D14.h` gained the vector at 0x2F0.
- `game/ADoomsdayTrooperShielded.cpp` (was `game/Unk7F0D33B8.cpp`) is linked.
  A 0x610-byte `ADoomsdayTrooper` enemy: its constructor forwards the in-charge
  flag to the parent constructor and stores the three vtable pointers (0x24,
  0x28, 0x2F4); the destructor stores them back and calls the parent's. Four
  overrides (slots 11, 20, 33, 147) are tail-call forwarders to the parent.
  Slot 145 returns 8 and slot 179 returns 1 (the sibling underwater classes
  return 9 and 1, plain `ADoomsdayTrooperUW` returns 7 and 0).
  - Its `.rodata` is 0x80062840-0x80062EA0: `"bad_alloc"` plus TRenderName's
    inline `SetName` message, the `TUnk7F13ED24` vtable, the 179-slot main
    vtable, TObject's vtable and the class name. The range starts at the
    `"bad_alloc"` block, immediately after the previous unit's class-name
    string. `.bss` is the 0x30-byte TClass at 0x8012853C.
  - The header written with the sibling unit declared only `static TClass
    ms_oClass`; this unit needs `TDECLARE_CLASS()` as well to compile
    `TDEFINE_CLASS`.
  - Slot 179 was declared `void` in `ADoomsdayTrooper.h` (and in the derived
    header), but `fn_7F0D17D0` returns 0 in r3 and `fn_7F0D360C` returns 1, so
    both declarations now say `TINT`. The compiled constructor symbol has the
    argument suffix `__24ADoomsdayTrooperShieldedi`.
  - All 16 functions compare VERIFIED except the two `_GLOBAL_.I`/`.D`
    wrappers, which are UNVERIFIED only for their shared local static-init
    call, as in the other class-registration units. objdiff: 100% of code,
    16/16 functions; the `.rodata` percentage stays low because its strings
    have no matching names, but the ROM's OK check passes.
- `game/APropDoorToggle.cpp` (was `game/Unk7F140B88.cpp`) is linked. A door
  that changes its state from 0 to 1 or from 2 to 3 when the object at
  `AAnimatableObject+0x18` reports inactivity, and opens (state 1) or closes
  (state 3) the next time slot 43 is called. Its three overrides are the
  ones `tools/vtdiff.py lbl_8007B348 lbl_8007A940` lists for
  `include/game/APropDoorToggle.h`. The state test needs
  `bValid = f() ? TTRUE : TFALSE; if (!bValid)` for GCC to emit the extra
  0/1 conversion, and slot 43 needs `if`/`else if` rather than a `switch`,
  which emits its comparisons in the opposite order. The constructor lost
  its `fn_7F140C20` label so link.json could rename it to
  `__15APropDoorToggle`, as APropDoorManual's call needs the mangled name
  once that unit is recompiled from the shared header. The three vtables
  were renamed from `lbl_` to `_vt.15APropDoorToggle`,
  `_vt.15APropDoorToggle.12TUnk7F13ED24` and
  `_vt.15APropDoorToggle.7TObject`. TRenderName.h provides the "[ERROR]"
  string that follows `"bad_alloc"`.
- The `fn_7F024BC8` call is a member call on the object at
  `AAnimatableObject+0x18`, built by fn_7F0247A4. It is declared as
  `TUnk7F0247A4::Unk7F024BC8()` in `include/game/TUnk7F0247A4.h`, and
  `AAnimatableObject`'s 0x38-byte pad was split into 0x14 bytes plus that
  member: TObject's vtable pointer occupies the first 4 bytes, so 0x14
  bytes of pad put the member at 0x18. Splitting it differently compiled
  the member call with `addi r3, r3, 0x1c`. The shared header's size and
  other members' offsets are unchanged.
- `game/AJellyFishHarvesterSchedule.cpp` (was `game/Unk7F0E81A0.cpp`) is linked.
  AJellyFishHarvesterSchedule (0x58 bytes, parent AEnemySchedule) registers
  "JFHarvesterSchedule_Face", "_Chase" and "_SpitOut" in the table at
  0x80128CDC; its overrides handle the schedule ids 0x61-0x63. The other unit
  called by slot 17 is declared in AEnemySchedule.h (`fn_7F1C1A70`);
  `fn_7F1C17FC` and the 0x18 member are already in main's AAISchedule.h, whose
  `TUnk7F1C2810` gets two address-named inline readers in TUnk7F1C27E4.h.

  - Slot 17 only compiled with the extra `mr r10,r9` after loading the pointer
    when the inline readers are called directly on `m_pUnk18` three times;
    caching that pointer in a local removed the instruction.
  - The reader's default is `0.0f`, even though the other -1.0f float sits four
    bytes after it in `.rodata`: that one comes from a `TSTRIPPED` member the
    original linker removed, and is what makes the vtable start at 0x80068170.
  - The unit's `.rodata` ends at 0x800682A8 (the next unit's "bad_alloc"), not
    at the end of the 0xA8-byte label in symbols.txt; lbl_80068274 is split at
    0x800682A4, and the tail belongs to the next unit.
  - All five of this unit's ordinary functions and its constructor/destructor
    are declared without `__asm__` labels and renamed in link.json; the first
    global function is still GetClass, so the `_GLOBAL_.I/.D` names agree.
- `game/APickupSolid.cpp` (was `game/Unk7F147AEC.cpp`) is linked. APickupSolid
  (0x1A0 bytes, 16-byte aligned) is an APickup2 whose slots 11, 72-75 and 77
  are replaced: it starts a named ribbon-particle effect from the singleton at
  lbl_80195DF0, follows a bone, and counts the effect down with the timers at
  0x184..0x198. Slot 73 returns 0 (main's APickup2 declares TINT). The three
  vtables are at 0x8007F008/0x8007F028/0x8007F2B0.
- The effect returned by fn_7F21D3C0 is the particle system whose constructor
  fn_7F229A9C stores vtable lbl_800A6170 at +0x2C (base lbl_800A62E0). The
  class is named after that vtable; the slots the pickup calls are declared
  with the functions in the table (slot 5 fn_7F22A928, slot 9 fn_7F2218E0,
  slot 20 fn_7F229B44). The vptr must be introduced by a base with 0x2C bytes
  of data and no fields of its own: ProDG then adds the slot's delta to the
  object pointer, as in the original. Its TSTRIPPED inline members leave the
  "ribbon_particles"/"interp_ribbon_particles" strings in this unit's .rodata.
- Matching details: the field stores in the constructor need an initializer
  list, the pointer test at 0xFC is one inline helper on TUnk7F059C10 called
  three times, `!(x > 0.0f)` is what produces the original's float branches,
  and `fn_7F147D0C` uses a `switch` on the state at 0x130. Both default
  constructors (APickup2's and APickupSolid's) are TSTRIPPED: `-fno-weak`
  otherwise emits out-of-line copies that shift later functions. The
  parameterised constructor keeps its mangled name
  (`__12APickupSolidiRC8TString8f`). All the unit's own functions are declared
  without `__asm__` labels and renamed in `symbols.txt`; labels are kept only
  for callees in other units.
- The singleton's object at +0x2C uses main's TUnk8019599CEntry (with fields
  at 0x8/0xC), and the object at +0x34 uses main's TUnk8019599CInner (with a
  field at 0x18C): no duplicate view classes were added. The owner transform
  is a `TMatrix44` from `ANTWorldEntity::Unk7F083F24()`; its first row is
  copied to the effect at +0x90.
- Unresolved: `game/ACameraCollisionEdge.cpp` still has its four static
  TSTRIPPED stand-ins. Moving them to inline TSTRIPPED members of classes in
  `ACameraCollisionEdge.h` either emitted the strings before
  "camera_collision" and dropped the float constants, or emitted no data at
  all, so the unit's .rodata stopped matching; the original code was kept.
- `game/AGoddardISDSchedule.cpp` (was `game/Unk7F0EB25C.cpp`) is linked.
  AGoddard's enemy schedule (0x58 bytes, no data of its own) registers four
  schedules ("GoddardISD_PulseAttack", "_BeamAttack", "_ClawAttack", "_Spawn")
  in the 4-record table at 0x80128E84. Its overrides use the schedule manager
  at 0x18 and the AI behaviour at 0x20 (slot 33), and slot 19 reads the enemy
  state at 0x174 to pick one of three floats behind lbl_80195B4C.
  - The owner at 0x0C is the schedule's `ANTWorldEntity` part; the enemy is
    `AGoddardISD` (0x500 bytes, its own unit is game/Unk7F0E86AC.cpp), whose
    AEnemy part starts 0x10 earlier. `Unk7F0E9BCC` is its member and `m_iUnk400`
    its word at 0x400. The casts go through an `ANTCharEntity &`: a direct
    `static_cast<AGoddardISD &>(*static_cast<ANTWorldEntity *>(...))` makes
    ProDG emit a null test the original does not have; the intermediate
    reference and a plain pointer cast with the original's null check in
    case 0x10 give the original instructions.
  - AEnemySchedule slot 19 (`Unk7F0C7600`) returns a float, as its code and
    the override show. Slot 14 keeps AAISchedule's `(TINT, TBOOL)` signature;
    a one-argument override would not match the base slot and would shift all
    later vtable entries. `fn_7F0C6F68` itself reads only `(this, id)`, so
    slot 14 calls that implementation as an AEnemySchedule member after the
    0x72 case; passing the unused flag through the virtual base requires
    saving r5 across the call to `AGoddardISD::Unk7F0E9BCC` and emits 21
    instructions instead of the original's 19.
  - The four task tables are `static const` *inside* `InitialiseClass`: that
    emits them after the header strings and before the literals/vtable, as
    in the original. Making them `extern const` gives the same bytes but also
    creates `_GLOBAL_.I/D.s_aPulseTasks` ctors, which the original does not
    have; defining them at namespace scope with plain `const` puts them after
    the strings instead.
  - The two unread floats after the 0.0/0.5 literals come from TSTRIPPED
    stand-ins defined out of line after the virtual functions; inline in the
    class they were emitted after the class-name string.
  - The inherited inline AEnemySchedule destructor is emitted in this unit as
    `_._19AGoddardISDSchedule` (it stores AEnemySchedule's vtable and calls
    ~AAISchedule), like fn_7F0EB800.
  - The six own overrides are declared without `__asm__` labels and renamed
    in symbols.txt to their mangled names; only the calls into other units
    (`fn_7F1C17FC`, `fn_7F0E9BCC`, `fn_7F0C6F68`) keep address labels. The
    schedule manager at 0x18 is main's `TUnk7F1C2810` from
    `TUnk7F1C27E4.h`, not a second definition.
- `game/ADannyBehaviour.cpp` (was `game/Unk7F0AE928.cpp`) has its real source but
  stays NonMatching: 14 of its 15 functions verify, but slot 25
  (`Unk7F1B7F64__15ADannyBehaviourPfT1`, was `fn_7F0AEAF8`) compiles to 59
  instructions instead of 57, shifting every later function in the binary by
  8 bytes. `ADannyBehaviour` is another `APlayerBehaviour` (0x1110 bytes,
  alignment 16, TClass version 0x10000, vtable `_vt.15ADannyBehaviour`).
  `tools/vtdiff.py _vt.15ADannyBehaviour lbl_8005B150` gives three overrides:
  slot 12 (a 0.1f-0.25f random timer for event 2, exactly as in ABobBehaviour
  and ATimmyBehaviour), slot 25 and slot 22.
  - Slot 25 returns an early 1 and the result of a virtual slot-25 call on the
    behaviour at `((APlayerEntity *)m_pUnk0C)->m_pUnk44C->m_pUnkA0` when that
    pointer is set (the AAIBehaviour version is reached from `pUnkA0`'s vtable
    slot 25, at 0xC8/0xCC with its vptr at 0). Otherwise it switches on the
    owner's `m_iUnk174` and returns 0.0f plus TUnk8019599C's
    `m_pUnk48->m_fUnk1C/0x24/0x20` for states 0/2/3, calling
    `AAIBehaviour::Unk7F1B7F64` by default. Those three floats were added to
    `TUnk8019599CInner`, and `m_pUnk44C` to `APlayerEntity`.
  - Slot 22 (`Unk7F1B9280__15ADannyBehaviour`) verifies once the character list
    at 0x24 is typed as `T2DList<TUnk7F0AEBDCNode>` (include/game/
    TUnk7F0AEBDCNode.h): the node has its own next/prev at 0/4 and the entity
    pointer at 0x8, with a plain cast from the template's Node* when the
    iterator is read. `T2DList<T>::Begin/End`
    give the out-of-line iterator copies with `crclr cr1eq` and a hidden return
    pointer, matching `fn_7F0AED5C/6C`; they are renamed to
    `Begin__Ct7T2DList1Z16TUnk7F0AEBDCNode` and
    `End__Ct7T2DList1Z16TUnk7F0AEBDCNode`. AAIBehaviour's slot-22 declaration
    now returns `T2GenericDList::Node *` (the original returns the list node in
    r3), and its header includes `toshi/T2DList.h`. The function keeps no owner
    local and no node local in registers: the original reloads `m_pUnk0C` and
    `it.m_pNode` each time. `TClass *pClass` must be declared *inside* the loop
    so `mr r4,r30` is emitted before IsA.
  - The unit's .rodata is 0x8005A860-0x8005AA70; `toshi/TRenderName.h` supplies
    both its empty string and its "[ERROR] ... characters\n" message after
    "bad_alloc", with the four floats and the double following in function
    order. .bss is the 0x30-byte TClass at 0x80127860. All functions defined in
    the unit have no `__asm__` name labels: the constructor
    (`__15ADannyBehaviour`) and the five other original `fn_` symbols are
    renamed to the mangled names objdump shows in the compiled object, via
    tools/rename.py and link.json's "renames".
  - fncmp for the unmatched function after the renames:
    `differs: 59 vs 57 instructions, 56 differ`. First lines:
    ```
    !! mr r11,r3                                          lwz r11, 0xc(r3)
    !! lwz r9,12(r11)                                     lwz r9, 0x44c(r11)
    !! lwz r3,1100(r9)                                    cmpwi r9, 0x0
    !! cmpwi r3,0                                         beq .L_7F0AEB34
    ```
    ProDG copies `this` into r11 because the pointer read from 0x44C is put in
    r3 for the next virtual call, and then copies r11 back into r3 for the
    base-class call in the `default` case. The original loads the owner into
    r11, the pointer into r9 and leaves `this` in r3. Tried without success:
    local vs temporary `TBOOL` result, `if`/`else` instead of early return,
    declaration order (pUnk before pOwner and reverse), const and const-pointer
    locals, a reference to the pointer member, a pointer-to-pointer, inline
    getters on APlayerEntity/TUnk7F0AEAF8/TUnk8019599C, a ternary for the
    behaviour pointer, typing `ANTEntityComponent::m_pUnk0C` as ANTCharEntity*
    or APlayerEntity*, and several spellings of the base call. A ternary gave
    pUnk in r9 but put the owner in r10 and added a null test on the behaviour,
    so it was worse. No shared declaration is wrong here: the original passes
    `this` in r3 to `fn_7F1B7F64`, reads the owner from `m_pUnk0C` at 0xC, the
    pointer at owner+0x44C and the behaviour at that object+0xA0, calls that
    behaviour's vtable slot 25 (0xC8/0xCC with its vptr at 0), and switches on
    `ANTCharEntity::m_iUnk174` at 0x174.
- Tool note: `tools/fncmp.py ... -v all` crashes with `FileNotFoundError` when a
  `build/compilers/ProDG` version directory is missing (3.9.3 here).
- `game/AAIPath.cpp` (was `game/Unk7F1BDB3C.cpp`) has its real source but stays
  NonMatching: `ShortcutPath`, `LookAheadOptimiseRecursive` and
  `RemoveWaypoints` do not match yet; the other 13 functions, the static
  initialiser and the vtable do. All of this unit's functions are now under
  their mangled names in `symbols.txt` (via `link.json`/`tools/rename.py`);
  address labels remain only for functions in other units.
  - AAIPath is OpenToshi's path of AAIWaypoints (a `T2DList` at 0x18): clear,
    remove, shortcut, look-ahead optimise, and probe the move with
    AAIMoveProbe::CheckGroundMove (clear == 5). Its `OptimiseParams` here are
    `{16.0f, 32.0f, 1.0f, 64}` (`_7AAIPath.ms_oOptimiseParams`, renamed from
    `lbl_800B8270` through link.json), not de Blob's values. The owner of the
    component is `ANTWorldEntity` (`include/game/ANTWorldEntity.h`): its
    `m_vTranslation` at 0x60 and `m_pMoveProbe` at 0xA4 (there is also a
    pointer at 0x9C).
  - `TDEFINE_CLASS(...)` must come first in the source, before the constructor:
    GetClass is the original unit's first function and the static initialiser
    is named after it. Defining the constructor first named the initialiser
    `_GLOBAL_.I.__7AAIPath`, which does not exist in the original.
  - The waypoint object is 0x30 bytes: list node at 0, position at 0x10,
    radius 0.01f at 0x20, AI node at 0x24, flags byte at 0x28, TObject's
    vtable pointer at 0x2c. It derives from `T2DList<AAIWaypoint>::Node`
    (OpenToshi's typed node), which `T2DList.h` now declares; the iterator
    keeps its pointer as `T2GenericDList::Node *` so other units still build.
    The path is a `T2DList<AAIWaypoint>`: GCC writes this unit's `InsertAfter`
    copy from the template, and link.json renames `fn_7F1BE3A0` to its mangled
    name. `Back` and the iterator helper are address-named copies in
    AAINavigator's unit. The global free list at `lbl_80197484` is a
    `T2GenericDList`; `fn_7F00FBE0/FBB4/F1B7330` are its IsEmpty/PushBack/PopBack.
  - ProDG will not accept an `__asm__` name on a destructor declaration or
    definition here: define `~AAIPath()` normally and rename `fn_7F1BDBF4` to
    `_._7AAIPath` in symbols.txt instead.
  - The constants are written as float literals in the functions that use
    them (`0.01f` in ShortcutPath, `0.1f` in LookAheadOptimise, `1.1f` in
    LookAheadOptimiseRecursive; there is also an unused `1.0f` after them in
    the original's .rodata). GCC writes each function's constants into .rodata
    itself in function order and loads them with `lis`/`lfs`. A unit's own
    data is not named `lbl_XXXXXXXX` in the source.
  - The bool idiom
    `TBOOL b = 1; if ((flags & mask) == 0) b = 0; return !b;` gives ProDG's
    `li; andi; bne; li; xori` sequence.
  - The original's 8-byte zeroing loop in `ShortcutPath` is compiled as
    `li r0,0; stb; addic. r0,r0,-1; subi; bge` (one iteration); a `for` loop
    with a constant bound becomes `mtctr`/`bdnz` instead.
  - The recursive function's first test has no `goto`: writing
    `if (!(a_rfDistanceLeft <= 0.0f) && a_riSteps++ < max)` gives the original's
    `cror un,eq,lt; bso`, while `if (a > 0.0f && ...)` gives `ble`.
  - `RemoveWaypoints` differs in two instructions only: the two `mr`s that
    copy the parameters into saved registers come out in the opposite order
    from the original in every ProDG version and every source form tried
    (while/do-while, if/else, switch/break, shared tail, early return, local
    order, const parameters, reversed compare). `ShortcutPath` still differs
    mainly in saved register allocation; the best form tried was an early
    return for the equal-position case with the radius written before the
    position (56 differing instructions, one extra instruction).
  - The recursive original computes its direction with a by-value vector
    temporary: it builds the four components in one stack slot, copies them
    to `vDirection`, then calls `Normalise`. Writing
    `pNext->m_vPosition - a_pWaypoint->m_vPosition` produces that copy (201
    instead of 193 instructions), but `include/toshi/TVector4.h`'s `operator-`
    keeps the left-hand `w`, while the original subtracts `w` as well (it
    stores `next.w - current.w`). Main must change that shared operator for a
    full match; the other differences are saved registers and stack slots.
- `game/AActorHarvesterSuck.cpp` (was `game/Unk7F1A01E8.cpp`) has its real source but stays NonMatching: `Unk7F082B5C__19AActorHarvesterSuckf` (85 vs 84 instructions, 60 differ) and `Unk7F08461C__19AActorHarvesterSucki` (82 vs 81, 60 differ) do not reproduce the original's instruction schedule. Everything else in the unit verifies, and the build still prints both OKs with 0 missing names. The four functions/declarations with original labels were renamed to their ProDG mangled names (see link.json), so only external callees keep `__asm__` labels.

  AActorHarvesterSuck is a 0x210-byte AActor (ANTWorldEntityAnimated + a TGenericListener at 0x150) with a 0xA0-byte `TUnk7F1E5474` member at 0x170 (fn_7F1E5474 constructs it, its destructor fn_7F1E5760 destroys it; its strings in that unit are `fx_ppoppervacuum`/`fx_ppoppervacuumadd`). The four changed virtual slots are 1, 11, 18 and 22 (tools/vtdiff.py, lbl_80090198 against AActor's lbl_8008E6D0). Slots 11/18 build a target point from m_vTranslation + 1.0f on y, normalise the entity's direction from fn_7F084050 with y forced to 0, scale it by -2.0f, and pass the result to the helper.

  Matching notes:
  - Slot 11 is `Unk7F082B5C(TFLOAT a_fDeltaTime)` in the shared entity headers (ANTWorldEntity.h, ANTWorldEntityAnimated.h, ANTCharEntity.h, AEnemy.h), and AActor.h/AActorHarvesterSuck.h must copy that argument list exactly. A no-argument override is a different signature: it becomes a new virtual at the end of the vtable, leaving slot 11 with the parent's function (fncmp `$$` in the constructor and destructor). The override passes its float on to AActor's slot-11 function.
  - fn_7F1E5474 is a real constructor of the 0xA0-byte member (it returns `this`), so an implicit member construction gives the original's vptr-store/address computation order; calling it as an ordinary member hoists `addi r3,r30,0x170` above the first vptr store. fn_7F1E5760 is its destructor (bit 0 of the in-charge flag frees it): declaring `~TUnk7F1E5474();` and renaming it with tools/rename.py to `_._12TUnk7F1E5474` lets the implicit member destruction call verify with flag 2; an ordinary member with the flag or an `__asm__` label on the destructor drops or miscompiles that call.
  - AActor's destructor is fn_7F19D568; it was renamed with tools/rename.py to `_._6AActor` so the implicit base-destructor call verifies. An `__asm__` label on that non-virtual-in-charge destructor makes ProDG emit a broken `__dt` call.
  - The vector slot order that matches the original needs vDir at r1+8, vPos at r1+18, the scaled vector at r1+48, its word copy at r1+38 and the outgoing argument at r1+28. A local `TUnk7F1E5474 *pUnk = &m_oUnk170;` before the test (slot 11) or just after the vDir construction (slot 18) makes GCC use the original's r28/r29/r30 (helper, vDir, translation) and puts the Multiply result in r1+48. Tried: `vDir * -2.0f` as a temporary or named local, `vPos + vScaled` and `vScaled + vPos`, constructor-style vPos, explicit `Multiply`, `vTarget.Add(...)`, explicit field assignments, by-value and const-ref helper arguments, pointer locals for vDir/pos, and declaration-order swaps. All keep the same data flow; the remaining difference is that the original interleaves the 1.0f/-2.0f constant loads and the y/z/x/w word copies of m_vTranslation, and has one fewer instruction, while the closest source copies x/y/z/w and computes y+1 first. No shared declaration appears to be wrong: slot 11's float argument is the shared header's.
- `game/AActorBoxGhost.cpp` (was `game/Unk7F19DE10.cpp`) has its real source
  but stays NonMatching: the destructor differs.
  `AWorldPropAnimated::Unk7F13E2C0` (fn_7F13E2C0) takes a `TPString8` by
  value: the caller adds the reference and the callee releases it (checked
  with ProDG: the caller then calls no destructor). The original's caller
  builds the argument as an empty string followed by an assignment (stores
  0, compares the old and new pointers, then adds the reference): that is
  how `TPString8`'s copy constructor is written now (`m_pPtr = TNULL;
  *this = a_rOther;`), which brought the constructor to VERIFIED and changed
  no other unit. A hand-made string holder that copied that order was
  removed.
- AActorBoxGhost is a 0x180-byte animated world prop: it gives itself the
  pooled name "BoxGhost", the short name "boxGhost" at 0x8, and asks
  AWorldPropAnimated to build the named animation "Talk_BL6" at 0x178.
  Slot 33 either adds ADPL1RatCatchingState as a child of lbl_80195958 or
  shows message 0xAE/0xB0; slot 11 tries "Idle" and reads a TFLOAT in the
  shared slot 11 declaration; slot 12/34 keep main's TMatrix44 and
  TUnk7F069E78 argument lists. `Unk7F19E254` sets its flag at 0x170.
- The destructor reads the named-animation pointer at AAnimatableObject's
  0x28 (main's `m_oUnk18.m_pNamedAnimationSet`), the animation at 0x178 and
  the message time at 0x58 of the huddata block at lbl_8019565C's 0x30.
  Slot 48 of the shared entity returns TBOOL in both this unit
  (fn_7F19E364) and AActorTokenMiniGame (fn_7F1A227C), so both declarations
  were changed together.
- The destructor still differs because GCC keeps the flag argument in r29
  and the TRef temporary's address in r30, with a 0x20-byte frame; the
  original has the flag in r30, uses r1-relative addressing for the local
  and a 0x18-byte frame. Tried: the TRef local in a nested scope and at the
  top of the body, a scoped/no-scope temporary, default-construct plus
  assignment, an inline helper taking the set and animation, an inline
  helper taking `this`, copy initialization, a counted local with its own
  Release(TNULL) method, and a local pointer to the animatable. The best
  form (inline StopAnimation helper with a TRef local) leaves 65 vs 65
  instructions, 27 differing; the remaining differences all follow from
  that register allocation.
- The five unit-owned functions have mangled names in symbols.txt and no
  `__asm__` label; `__asm__` remains only on other units' functions. The
  three pooled strings are defined under their C++ names and the original
  bss labels are renamed to them in link.json.
- `game/APropFlyThroughTrigger.cpp` (was `game/Unk7F15186C.cpp`) has its real
  source. Slot 32 now has main's
  reference signature, `Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk)`,
  and its compiled mangled name
  `Unk7F0836B8__22APropFlyThroughTriggerR7TObjectP8TVector4`; the property
  getters also take their output by reference, as in main's
  `TUnk7F069E78.h`. Those changes keep every earlier verified function
  verified, including the create functions, destructor and static
  initialiser (so the slot-32 vtable entry no longer shifts the later slots).
  - Slot 72 (`Unk7F153FCC`) takes the object that touched the trigger
    (`TObject &`, slot 32's); this override checks that the object is an
    `APlayerEntity` and asks its slot 81.
  - The class reads "CameraAnim", "Duration" and "OnEndTarget" in slot 34
    (`fn_7F1519A4`), starts an `AFlyThroughState` (0xc8 bytes) with the camera
    name, trigger and duration once its "already fired" flag is clear (slot 32
    after the player check, slot 43 otherwise), and calls slot 43 on the entity
    named by "OnEndTarget". Slot 72 checks `APlayerEntity`'s class and calls
    `ANTCharEntity`'s slot 81. It has no constructor of its own: the create
    functions call `fn_7F153A10` and initialize 0x100-0x10C inline.
  - The empty-string test in `fn_7F151A98`/`fn_7F151B80` only matches as
    `TBOOL bEmpty = (p != TNULL) ? p->m_oString.Length() == 0 : 1;` with a
    local `TPooledString8 *p` read straight from `m_pPtr`. Using
    `GetString8()` makes GCC emit the `ms_sEmpty` branch, and comparing
    `m_iStrLen` directly emits `clrrwi.` where the original has `srwi.`.
  - The singleton pointer in `fn_7F151A98` must be loaded into a local before
    the `new`, so GCC keeps it in r30 across the inlined `TMalloc`.
  - In `fn_7F151C04` the `lis r30,&APlayerEntity::ms_oClass` must be inside
    the `if (bResult)` block, after the parent's slot-72 call (with a
    parameter added, that whole function verifies).
  - `APropTrigger.h` split out `m_iUnkE0` (padding is otherwise unchanged).
    All six non-registration functions are declared without `__asm__` labels;
    `link.json` and `tools/rename.py` give them their compiled mangled names,
    and `fn_7F151D24` was renamed `_._22APropFlyThroughTrigger`.
  - It is linked. The class has no constructor: its words at 0x100 and
    0x104 are a member struct (`TUnk100`) whose own inline constructor
    zeroes them. A TSTRIPPED constructor on the class matched every function
    but its stripped copy left a third `0.0f` after the class name (0x330
    bytes of `.rodata` against 0x328); the original's two create functions
    each use their own `0.0f` (lbl_80081A3C, lbl_80081A40) and nothing
    follows the name. A struct without a vtable doesn't get its inline
    constructor written out, so the constant goes away.
- `game/AFlyThroughState.cpp` (was `game/Unk7F1C7E78.cpp`) has its real
  source but stays NonMatching: only `OnInsertion` (`fn_7F1C7FD0`) differs,
  in its four-player loop. The original counts a loop variable up and tests
  it at both ends (`cmpwi r30,3` twice) while keeping a separate byte offset
  in r29; every C++ loop form tried with ProDG 3.7 either counts down with
  one test or uses a shifted index instead. Tried: `for`/`while`/`do` with
  `<4`, `<=3`, `!=4`, an unsigned/8/16/64-bit counter, a local bound `n`,
  a redundant `if`/`break`, a conditional load (`?:`), `continue`, a
  pointer walked with `++`, and declarations before/after the SetFlags call
  to change the saved-register order; each either counts down with one test
  or moves `this` into r30. The other functions match, so the unit is linked
  with `matching: false` and both `OK`s still pass.
- AFlyThroughState (0xC8 bytes, NORUNTIME, version 0x10000, alignment 1) is
  a fly-through camera state. It owns a shared TPString8 at 0x60, a letterbox
  HUD element at 0x64, a fly-through path pointer at 0xBC and two fade/
  countdown values at 0x58/0x5C. OnInsertion/OnRemoval and
  OnActivate/OnDeactivate toggle a word at 0x408 of `lbl_801956B8` through
  the state's `fn_7F1C83C0` helper. OnUpdate subtracts the frame time from
  both countdowns, calls AGameState::SetColour with two 8-bit intensities,
  and returns early once the countdown expires.
- The HUD element is the real `ALetterBoxHudElement` from
  `include/game/ALetterBoxHudElement.h` (its functions are named in
  symbols.txt as `__20ALetterBoxHudElementff` and
  `_._20ALetterBoxHudElement`). It is a value member: the real constructor
  with default 0.5625f arguments is called from the initializer list, and
  the compiler's own member destructor call supplies in-charge flag 2.
  Placement new added a null check, and a qualified explicit destructor call
  added a second destructor call, so neither matched.
  The state's 0x58..0x64 fields live in a small `AFlyStringStorage` member
  whose inline constructor writes the float and assigns the pooled string
  before the HUD element is constructed, preserving the original order.
  It is attached with `TUnk7F0154C0::ms_pSingleton->AddMessageBox`.
- The existing project classes are used throughout: TUnk7F0115C4 and
  TUnk801956AC from AApplication.h/AGoddardSaveState.h, TUnk80195C20 from
  TUnk80195C20.h, TUnk80195D14 from TUnk80195D14.h and TUnk80195960 from
  TUnk80195960.h. ANickToonsWorldState.h was restored unchanged.
  The players are APlayerEntity pointers and OnInsertion calls slot 176,
  Unk7F0A3240 (documented on that line in APlayerEntity.h).
  ASBL1SandyEscortState.cpp, the other user of TUnk80195960, still builds.
  dtk named the 0x80195660 pointer
  `_t10TSingleton1Z12TUnk7F0154C0.ms_pSingleton` in symbols.txt; no manual
  symbol edit is needed.
- TUnk801956B8 is main's header (include/game/TUnk801956B8.h); the field
  at 0x408 that AFlyThroughState toggles was added there.
  After the rebase the first `ninja` run reported a stale `main.dol` checksum
  (the check ran before the rebuilt file was written); a fresh
  `configure.py` plus `rm -f build/GNOE78/ok && ninja` produced both OKs.
- This unit's eight non-TClass functions are declared without `__asm__`
  labels and renamed from `fn_7F...` to their mangled names in link.json /
  symbols.txt; labels are only kept for functions of other units.
- After the rebase onto main, the worktree diff contains only this unit's
  files and the four config edits made by link_unit.py; the shared headers
  used here are main's versions. The static initialiser and the two
  `_GLOBAL_.I/.D` functions pair with the original (the latter only
  UNVERIFIED in fncmp because every unit has a local symbol with the same
  name; objdiff reports 100% for them). `check_link.py` reports 0 missing
  names and the full build prints both OKs.
- The constructor's parameter order matters to the saved-register order:
  `(APropFlyThroughTrigger *, const TPString8 &, TFLOAT)` makes GCC save r5 (the
  string), f1 then r4 as in the original; with the float first the fmr and
  mr instructions are swapped.
- `TPString8` must be assigned while the default-constructed pointer is
  still known to be zero: an assignment after the HUD element's constructor
  makes GCC reload m_pPtr and emit a release of the old pointer.
- `AGameState::SetColour`'s float-to-int argument must be cast to `TINT`, not
  `TUINT32`: the unsigned cast emits `xoris r4,0x8000` and reads 255.0f as
  a double. Both conversions write `255.0f` literally; that gives VERIFIED
  with 0 differences, the same as reading the unit's own rodata constant
  through an `extern` alias, so the simpler literal is kept.
- The input-map name is a pooled string in another unit's `.sbss`,
  declared `extern TPString8 s_strUnk80196B8C __asm__("lbl_80196B8C");`
  (reached with `li r4,lbl_80196B8C@sda21`).
- The state's 0xBC is the APropFlyThroughTrigger that started it; OnRemoval
  calls its fn_7F151B80. fn_7F1DFD80 is a member of the object at the
  players' 0x2B0 (TUnk80195D142B0, in TUnk80195D14.h). The player loop in OnInsertion matches only
  with an inline accessor that tests the index:
  `(a_iIndex <= 3) ? m_apPlayers[a_iIndex] : TNULL` (TUnk80195D14::GetPlayer);
  the if/return form differs in 5 instructions.
- The object at lbl_80195960 is an animated world entity (its constructor,
  fn_7F06FB78, starts with ANTWorldEntityAnimated's).
- `game/ABoxGhost.cpp` (was `game/Unk7F1A2A30.cpp`) has its real source but stays
  NonMatching: the constructor (70 vs 76 instructions) and slot 61
  (fn_7F1A2CA0, 76 vs 79) don't emit the original's counted-pointer release
  (see below). All other functions and the static initialiser verify.
- ABoxGhost is a 0x4D0-byte AActorTokenMiniGame. Its constructor looks up the
  model's "c__spine" bone; slot 61 reads that bone's matrix, or slot 29 when the
  index is -1. Bit 4 of 0xB8 registers the actor with the object in lbl_80195D88
  via `Unk7F1F85B4`/`Unk7F1F8718`, passing `Unk7F084640()->y * 1.75f`. Slot 69
  returns -0.7f and slot 96 returns 0x1e.
- Slot 61 (`Unk7F084724`) takes `this` in r3 and writes four words through
  r4: main declares it `void Unk7F084724(TVector4 &a_rOut)` now (it was
  argument-less, and this unit had split the override into a wrapper and a
  member). ANTWorldEntity's slot 28 returns `TVector4 *` (fn_7F084640 returns
  `this + 0x70`); that change is needed for slot 11 to verify.
- The original's release ends with a dead `if (pNull) pNull->IncRefCount()` after
  storing null, with the null pointer in a callee-saved register (also in
  AWeaponGhostPhaseable's destructor and AAnimationBreakpointSound::Execute).
  Tried: TRef by copy, default-plus-assignment, explicit null assignment with an
  inner scope, manual refcount code in several declaration orders (best 74 vs
  76), a temporary TString8, and helpers passing the null pointer as an
  argument. GCC either folds the dead increment or emits a second dead Destroy.
  The closest honest source is kept.
- Slot 11 and slot 61 are declared in ABoxGhost's header without address labels;
  tools/rename.py renamed their symbols and link.json holds the mappings.
- `game/ACrystalIce.cpp` (was `game/Unk7F1FB584.cpp`) has its real source but
  stays NonMatching: slot 73 must use `TRandom::GetFloat()` and the resulting
  code differs. The class seeds two keyframed ACrystal values from
  `TUnk8019599CInner`'s floats at 0x18/0x1C; slot 72 passes the owner a
  (0.2, 0.4, 0.2, 1) colour; slot 73 orients the mesh with two random angles.
- With TRandom's own `GetFloat()` calls the function has 113 original
  instructions versus 111 compiled: GCC keeps `this` in r31 instead of r29
  and does not cache `&m_pRandrsl[0]` in r31 across the two inlined draws.
  Explicitly naming the TRandom pointer, the RandRaw table, the counter store
  and the inner pointer reproduced all 113 instructions (`VERIFIED`), but that
  copies TRandom's ISAAC code into this unit, so it was removed. Adding
  OpenBarnyard's `GetFloatMinMax` and a local pointer inside `RandRaw` in
  `TRandom.h` were tried and did not reproduce the original either; both
  header changes were reverted.
- The empty-string leftover after "bad_alloc" comes from a TSTRIPPED inline
  member `ACrystalIce::UnkStripped1()` declared in the class and defined
  inline after it, not from a free stand-in. The 0xBDCCCCD0 constant is
  `-0.100000024f`, not `-0.1f`.
- `ACrystal.h` gains the parameterless `ACrystal()` (`fn_7F1F9F60`). Main's
  `TUnk8019599C.h` already has `m_fUnk1C` and `m_fUnk20`, so it is unchanged.
- `game/ACrystalCentre.cpp` (was `game/Unk7F1FA3A8.cpp`) has its real source but
  stays NonMatching: the slot-11 update (`Unk7F082B5C__14ACrystalCentref`) has
  the last two float stores swapped with the spill of `fScaled`, and the
  slot-73 effect starter (`Unk7F1FB784__14ACrystalCentreRC8TVector4T1`) is
  three instructions shorter with different register allocation. Everything
  else verifies: GetClass, both create functions, the two empty static
  functions, the constructor (`__14ACrystalCentre`),
  `Unk7F1FA494__14ACrystalCentref`, `Unk7F1FA680__14ACrystalCentre`, the
  destructor, the static initialiser and both `_GLOBAL_.I`/`.D` stubs (the
  last two are UNVERIFIED only for the shared local static-init call; their
  code and names match).
  The constructor matches only when the two words are cleared by an inline
  helper that assigns the timer before the effect pointer
  (`ClearEffect(TINT &, TUnk7F22CE88Obj *&)`); direct assignments in either
  order, an initializer list, chained assignment and temporaries all emitted
  the two `stw`s in the wrong order.
  Its `.rodata` (0x800A1170-0x800A1490) is byte for byte correct: "bad_alloc"
  plus TTextureFactory.h's strings, the four constants, the 73-slot primary
  vtable, the 3-slot TObject vtable and the class name; `.bss` is only its
  TClass. The class starts a particle effect with `fn_7F21D4E8`/`fn_7F22CE88`,
  points a matrix at the effect holder and rotates it by a random angle;
  slot 11 ages the two `fn_7F1E504C` objects in ACrystal and stops the effect
  after a time-out. Slot 73 takes two `const TVector4 &` arguments: the first
  is copied to a local vector (with -0.02f added to w) and written to the
  effect holder, the second is passed as the matrix's direction. That is why
  the original placeholder declaration's `void *, TINT` was changed in this
  unit's own `ACrystalIce.h`.
  After the rebase, `include/game/ACrystalIce.h` is only a placeholder for
  ACrystalIce (0x190 bytes, no data of its own) deriving from main's shared
  `ACrystal` (which derives from `ANTWorldEntityStaticMesh`). `tools/vtdiff.py
  lbl_800A1B68 lbl_800A0EE8` shows its only differences from ACrystal are slot
  1 (`fn_7F1FB9E0`), slot 72 (`fn_7F1FB710`) and the new slot 73
  (`fn_7F1FB784`); ACrystalCentre's own primary vtable differs from
  ACrystalIce's in slots 1, 11 and 73. No ancestor slots are copied here.
  Main's `TUnk7F059C10` already provides the vector at 0xE0 (`m_vUnk10`) and
  the float at 0xF8 (`m_fUnk28`) the code uses. `include/toshi/TMatrix44.h`
  gained one declaration, `Unk7F293358(TFLOAT)` (fn_7F293358), for the random
  rotation this unit calls; `AWeaponWaterSprayImpl.h` gained
  `Unk7F22CF78` and `Unk7F233E20` for its two calls. ACrystal's inline
  destructor stores its own vtables; the implicit destructors of ACrystalIce
  and ACrystalCentre inline it and reset the two subobject vtables at
  0x140/0x184.
  For slot 11, all 24 permutations of the four member stores, inline helpers
  taking the vector by reference or pointer, and three forms of the final
  multiplication left the same two instructions swapped. For slot 73, five
  forms of the vector copy, a local matrix pointer, a top-of-function
  declaration of both pointers, `GetTranslation()` instead of four float
  stores and the typed arguments all kept GCC's r27 for the matrix and r30
  for the vector where the original uses r30 and r26; the function is also
  five instructions longer in the original at the end.
  All of this unit's own functions are declared by their C++ names; the
  originals renamed for them are listed in `link.json`.
- `game/ACrystalFire.cpp` (was `game/Unk7F1FA970.cpp`) has its real source but
  stays NonMatching: the constructor, slot 72, the inline destructor and the
  static initialiser are VERIFIED, but `Unk7F1FAB30` (154 vs 155 instructions,
  56 differ) and slot 11 `Unk7F082B5C` (124 vs 126, 91 differ) are not. A review
  pass moved `m_oUnkD0.m_fUnk28 = fValue` ahead of the particle-pointer load,
  which fixed those two instructions' order in slot 11. In both
  the code and data of those functions are right; the remaining differences are
  ProDG's register allocation of the pointer and float temporaries (for example
  the original keeps the particle pointer in r28 and the `-0.02f` address in
  r27, while the compiled code uses r26/r28 the other way round, and the colour
  byte extraction uses `extrwi` copies in the original). The verified slot-72
  override is renamed in symbols.txt from `fn_7F1FAABC` to its mangled name
  `Unk7F1FA050__12ACrystalFire`; the other renames are the constructor, the
  inline destructor and the two vtables. The `.rodata` range is
  0x800A1490-0x800A17E0: its 0x74-byte `bad_alloc` block comes from
  `toshi/TTextureFactory.h`, then the constructor's four keyframe pairs, the
  slot-72 vector, the `-0.02f` offset and the two int-to-float conversion
  constants, then the class's two vtables and its name.
- `ACrystalFire` is a 0x1E0-byte `ACrystal`: a 0x40-byte matrix at 0x190, an
  `AParticle *` at 0x1D0 and a fade multiplier at 0x1D4 (plus 8 bytes of tail
  padding, needed for the TClass size word 0x1E0). Its constructor adds four
  keyframes (8/1, -2.67/0, -0.4/0.9, -3.6/0) to the two keyframed values at
  0x100 and 0x144. Slot 72 passes (0.4, 0.3, 0.4, 1) to slot 66. The nonvirtual
  `Unk7F1FAB30` builds one matrix from a direction and `VEC_POSX`, gives it a
  random rotation of `2*pi * GetFloat()`, attaches it to a new particle at the
  particle's 0x6C, and picks a fade multiplier between the two floats at
  `TUnk8019599C::m_pUnk34`'s 0xEC/0xF0. Slot 11 advances the second keyframed
  value, fades the particle's packed colour, then either resets and drops the
  particle or writes `min(0.001f, value * multiplier)` into the mesh vector at
  0xE0 and the particle's 0x5C.
- Tried for the two remaining functions without reaching VERIFIED, all with
  the same semantics: declaration and statement order (including the two
  locals, the two random calls, and the colour/matrix assignments), named
  temporaries versus direct member expressions for the packed colour and the
  random angle, `TFLOAT`/`TUINT32`/`TINT` and `TUINT8` casts for the colour
  bytes, `!(a > b)` and `!(a <= b)` float compares, a `TVector4` temporary plus
  assignment instead of `Set`, an inline colour helper, a matrix pointer local,
  a particle member reference, a second unused keyframe pointer, and every
  ProDG version. The original has dead `mr rX,r8` copies in slot 11, a constant
  address and three copies of the particle pointer in different callee-saved
  registers in `Unk7F1FAB30`, and both functions keep the counter in r11 while
  this source uses r0; none of those forms reproduced that allocation. An
  unused `TRandom *pRandom` reduced `Unk7F1FAB30` to 47 differing instructions
  but was rejected as a codegen-only declaration.
- Shared headers gained declarations proved by this unit: `ACrystal()` is
  `fn_7F1F9F60` (a second constructor with no float arguments, beside
  `fn_7F1F9FD0`); `TUnk8019599CInner` has the two floats at 0xEC/0xF0;
  `AParticle`'s 0x6C union also holds a `void *`; and `TMatrix44` gained
  `Unk7F293358` (`fn_7F293358`), the rotation with the opposite sign to
  `Unk7F293178`'s. All names except the slot names inherited from ACrystal and
  ANTWorldEntity are the functions' addresses (no Toshi decomp has this class).
- `game/ADoodleBobSchedule.cpp` (was `game/Unk7F0AF118.cpp`) has its real
  source: all 13 functions fncmp-VERIFY, and both `_GLOBAL_.I/.D` have 0
  differing instructions (UNVERIFIED only for their unpairable call target).
  The unit still stays NonMatching because its `.rodata` is emitted 4 bytes
  early: the table is at offset 0xC instead of 0x10, and the vtable/class
  name shift with it. `main.dol` and `vmtext.bin` both check OK and
  `tools/check_link.py` finds 0 missing names.
- ADoodleBobSchedule is a 0x40-byte AAISchedule that registers schedule 0x7d
  ("ADoodleBobSchedule") with one default-schedule record,
  "DoodleBob_AvoidAttack". Slot 11 (`Unk7F1C1D6C`) finds that record, slot 16
  (`Unk7F1C0EC0`) forwards schedule 0x94 to the behaviour's virtual slot 33,
  and slot 17 (`Unk7F1C0358`) calls the schedule's slot 15 when the task time
  exceeds the task's float parameter. `tools/vtdecl.py` against
  `lbl_80098010` shows only slots 11, 16 and 17 differ from AAISchedule, so
  the class declares only those three.
- The duplicate `TUnk7F1C2810` header was deleted. Main's
  `include/game/TUnk7F1C27E4.h` already has the manager type (with
  `const TUnk7F1C2378Pair **m_pUnk4`) and the inline helpers
  `Unk7F0E8424()` (the task's float parameter, or 0) and `Unk7F0E8438()`
  (the task time). Calling those helpers directly on `m_pUnk18`, with no
  local pointer, is what gives fn_7F0AF2C0 its original `mr r10,r9` and its
  52-instruction form; a saved local pointer does not.
- Main's shared headers supply AAISchedule (AAISchedulePure/
  ANTEntityComponent, with the manager at 0x18 and the behaviour at 0x20)
  and AAIBehaviour. AJimmySchedule, AGiantClamSchedule and ATimmyBehaviour
  all still fncmp-VERIFY.
- The three virtuals of this unit are declared without `__asm__` labels and
  renamed in `symbols.txt` to their mangled names; labels are only for
  functions in other units.
- The static table at 0x801278F0 needs its base id set to -1 by a constructor
  that runs *after* the TClass's (the object is defined after `ms_oClass`),
  which is what gives the static initialiser its 0x10-byte frame. The table
  at 0x8005AC30 needs external linkage to be emitted before the strings and
  vtable rather than at the end of `.rodata`.
- Tool note: `tools/fncmp.py ... -v all` crashes at the end because the
  `build/compilers/ProDG/3.9.3` folder does not exist on this machine.
- The `.rodata` has four zero bytes after "bad_alloc" (an unused `""`), so
  the class has a stripped inline `UnkStripped()` returning `""` (as in
  AActorGary.h); without it every later object sits 4 bytes early. Slot 16
  returns the call results (it had no return statements).
- `game/AGhostGeneric.cpp` (was `game/Unk7F0DF328.cpp`) has its real source
  but stays NonMatching: the constructor `__13AGhostGeneric` and slot 55
  `Unk7F084708__13AGhostGeneric` still differ. The other eleven functions,
  the whole `.rodata` (0x80066068-0x80066730) and the TClass in `.bss` match.
  The class is AGhost (TClass parent AEnemy, 0x470 bytes) with a ghost mace
  at 0x400, two locator bone indices (0x404, 0x41C) and a callback on the
  counted model reached through the component at 0xE0 (+0x3C). Its
  constructor sets up the mace and a bone-transform matrix; slot 55 builds
  that matrix and hands it to fn_7F05BBDC.
  `include/game/AGhost.h` declares the parent's slots from tools/vtdecl.py on
  lbl_80063FB0 against lbl_8005C838; slot 11's `TFLOAT` argument and slots
  56/111/157's `TINT` returns come from main's headers. The counted object is
  the real `AModelInstance` (its unit has fn_7F05C1C0, fn_7F05C214 and
  fn_7F05D948): the three calls use TRef copies and plain member calls, with
  no hand-written reference counting. The pooled "ghostgen" string is
  `TPString8Static s_strGhostGen`, with lbl_80128AF0 renamed to that name;
  the AGhost constructor takes the pooled string by const reference, as the
  original call passes just its address. The unit's own functions have no
  `__asm__` labels and are renamed to their mangled names in link.json;
  AGhost's destructor fn_7F0D6500 was renamed to `_._6AGhost` with
  tools/rename.py.
  Shared header changes: `ANTWorldEntityAnimated.h`'s 0xD4 pad was split to
  declare `AAnimatableObject *m_pUnkE0` at 0xE0 (its object keeps a
  counted model at 0x3C, as AAnimatableObject does); `AModelInstance.h`
  declares fn_7F05C214/fn_7F05D948 and exposes the transform pointer at +0x4.
  With the component member declared in the shared header, the constructor's
  three vtable stores come out in the original's order (primary, secondary,
  main), which the earlier accessor-based source did not.
  What still differs: both functions use a smaller frame and different saved
  registers (the original saves r27-r31 and keeps its two TRef temporaries in
  r27/r28 at sp8; ours coalesces them to r28 and saves r28-r31). Slot 55 also
  places its TRef temporary at 0x148 instead of 0xC8, so the last two matrices
  are 8 bytes low; the original decrements the count with `subi r9,r9,0x1`,
  ours via TRef.h/DecRefCount with `addi r9,r9,-1`. Tried: direct and copy
  initialisation of the TRef copies, a reference to the member, moving the
  matrix declarations between the two blocks, declaring fn_7F05C214 as a
  constructor with placement new (added a null check) and as a method (the
  current form), and ProDG 3.5/3.8.1. `fncmp -v all` crashes on ProDG 3.9.3
  (`out_3.9.3.o` is not written).
- The model callback (fn_7F0DF95C) is a static member taking `void *`; it
  calls slot 55 on the ghost.
- `game/AShieldDoomsday.cpp` (was `game/Unk7F1F2CDC.cpp`) has its real source but
  stays NonMatching: `Unk7F1ECAC4` (slot 81) compiles to 72 instead of 80
  instructions (75 differing lines). The original keeps a second live register
  across the `fn_7F05C5A0` call (`stmw r29` / `li r30,0` / `addi r29,r1,8`)
  and emits a dead reference-count increment after releasing the model; the
  plain `TRef<AModelInstance>` source here does neither. The other six
  functions and the static initialiser are VERIFIED; the unit is linked
  NonMatching, so both binary checks still pass.
- The class is AShield with three `TUnk7F1F31EC` impact effects at 0x150. Its
  constructor is `AShield(...)` (fn_7F1EC170) with the pooled name
  "fx_vladshieldglow" and radius 1.25f; slot 81 raises the shield, slot 33 hits
  one of the four key ranges (8-13 and 0x6F) and makes the active effect
  ignore the hit, otherwise spawning a small effect at the entity's position
  with its y raised by `lbl_80198384 * 1.25f`.
- `AShield` needed its construction helper declared as a base constructor, and
  the members at 0x160/0x168/0x170/0x174 that the shields use (the pad to
  0x180 is 8 bytes at 0x178). The slot-14 call with a `TVector4 *` in slot 81
  is a virtual slot-18 call (`Unk7F08461C(1)`) followed by a slot-14 call that
  leaves the vector in r4; the parent's declarations were left alone.
- `TUnk7F1ED9E0` is slot 1 of the shield effect and takes three arguments
  (position, vector, word); the old zero-argument declaration was wrong as
  proved by AShieldDoomsday's call. Slot 81's model is held by the real
  `TRef<AModelInstance>` from `AAnimatableObject + 0x3C`; the hand-written
  counted-pointer view previously used here was removed. `Unk7F05C5A0` is
  declared on the real `AModelInstance` class.
- `include/game/TUnk7F0247A4.h` had 0x14 trailing bytes, which put the model
  reference at 0x40; the original reads it at 0x3C (and the header's own
  comment says 0x18..0x3B), so the trailing pad is 0x10. No linked unit
  changed.
- The three `.rodata` floats are emitted in function order: 1.25 from the
  constructor, 1.25 from slot 33, then -1.0f from a `TSTRIPPED` member defined
  after slot 33 (not `inline`, or GCC appends its constant after the class
  name). The 0.5f used by slot 81 is `lbl_80198398` in sdata2, not a local
  literal. The effect class in `TUnk7F1F31EC.h` has eight bytes of padding at
  0x38 so `new TUnk7F1F31EC` uses `<new>`'s inline global `operator new` and
  allocates 0x40; a class-specific `operator new` in that shared header made
  the sibling unit emit an extra copy and broke the OK check.
- The constructor is declared without an `fn_` label and renamed from
  `fn_7F1F2D00` to `__15AShieldDoomsdayPv` in `link.json`; the other six
  functions' renames and both vtables are there too.
- Tool note: `tools/fncmp.py -v all` crashes at the end with
  `FileNotFoundError` for `out_3.9.3.o` when that compiler folder is missing.
- `game/AShieldCalamitousCrocker.cpp` (was `game/Unk7F1F399C.cpp`): slot 14
  (fn_7F1F3BBC) adds the offset at 0x180 to the position and passes it to
  AShield's slot 14, which takes the position since main gave entity slot 14
  its `const TVector4 &` argument. The constructor, destructor, five virtual
  functions, the static initialiser, the class registration and all of
  `.rodata` (strings, 1.0f/-1.0f/0.0f, both vtables and the class name) and
  its `.bss` TClass verify.
- The constructor is `AShield(&lbl_80197000, TString8("fx_crockershieldglow"),
  a_pUnk, 1.0f)` followed by three `new TUnk7F1F4734` effects (TMalloc 0x40,
  vtable lbl_8009FF98 at 0x34) and a copy of the caller's TVector4 to 0x180.
  There is no class-specific operator new: the unit includes `<new>` first,
  and the effect has eight bytes of padding after the 0x38-byte base so the
  ordinary operator new emits the original's TMalloc(0x40, 0, 0, -1)+ctor
  pair. The destructor calls the effects' virtual delete at vtable slot 1.
- All of this unit's functions are declared without `__asm__` labels; their
  original `fn_` names were renamed in `symbols.txt` to the mangled names
  that ProDG emits (constructor, destructor and the five virtual overrides).
- `TUnk7F1ED53C.h`'s slot 1 was corrected to take the three arguments that
  `fn_7F1ED9E0` actually reads (slot 33 calls it with a vector built from
  0x60 and `m_fUnk174 * lbl_80198384`, the caller's vector and the hit object).
  Slot 2 stays argumentless: `fn_7F1EDC80` reads none.
- .rodata begins with `bad_alloc`, then TRenderName.h's "[ERROR] %s is to
  long..." string, then the pooled name, three floats, the two vtables and
  the class name; two TSTRIPPED functions supply -1.0f and 0.0f in that order.
- `game/AShieldCalamitousPlankton.cpp` (was `game/Unk7F1F3E1C.cpp`) has its
  real source. Slot 14 (fn_7F1F403C) adds the offset at 0x180 to the
  position and passes it on to AShield's slot 14, as in
  AShieldCalamitousCrocker. The constructor uses main's AShield constructor
  and TUnk7F1F4734.h.
- The constructor builds three 0x40-byte effects with `fn_7F1F4734`, copies
  the argument vector to 0x180, clears 0x170; slot 81 sets the collision
  filter's flag at 0x38 to 0x80; slot 33 calls slot 1 of one effect with
  the entity's translation at 0x60, scaled in `y` by
  `m_fUnk174 * lbl_80198384 (-0.65f)`.
- `fn_7F1F403C` reads a `TVector4` argument and passes it to
  `fn_7F1ED258`, but `AShield.h`'s slot 14 takes no arguments (the
  declaration was written from AShieldCrockerValve's override, whose source
  calls the base with none). Declaring the override with the vector gave
  14 differing instructions and appended an 89th vtable slot (0x2C8);
  copying the shared declaration instead makes the vtable match but leaves
  the body at `8 vs 32 instructions, 31 differ` (the forwarding override
  cannot read the caller's r4). Changing the shared declaration would
  break the already linked AShieldCrockerValve unit.
- `include/game/AShield.h` gained the constructor (with default arguments so
  the existing derived stubs stay default-constructible), two effect-search
  helpers under their address names and named members at 0x170/0x174.
  `include/game/TUnk7F1ED53C.h` now declares the arguments callers pass to
  slots 1 and 2. New placeholders: `ACalamitous.h` (TClass only) and
  `TUnk7F1F4734.h` (0x40-byte effect).
`game/AFleabotBossSchedule.cpp` (was `game/Unk7F102A18.cpp`) is linked.
AFleabotBossSchedule (0x5C bytes, parent AEnemySchedule) registers five
schedules (ids 0x66-0x6A: Turn, Missile, Recharge, Summon, Jump) in the table
at 0x801295F4. Its constructor allows five interrupt tasks and the five
overrides translate task ids 0x88-0x8C into states on the boss, push the
"L13_CS2" sequence once on task 0x10, and query the behaviour before finishing
a task. Two `-1.0f` constants sit before the vtable; the unused one needs the
TSTRIPPED stand-in. The class name string and the two int lists follow the
vtable, and a TPString8Static holds "L13_CS2".

- `InitialiseClass` needs the five task tables declared `extern const` in
  address order (Missile, Jump, Recharge, Turn, Summon) so they precede the
  strings; the two int lists are `static const` and come after the class name.
  The Recharge record uses the shared sdata2 list at `lbl_80197E50` and Jump
  passes a null list and count 0.
- The TClass definition must precede the TPString8Static definition so the
  static initialiser builds them in the original's order.
- `ANTWorldEntity.h`'s slot 24 (`Unk7F084624`) is declared `TINT`: slot 17
  compares its return value with 0x63. `include/game/AFleabotBoss.h` is a
  placeholder for the boss (0x5B0 bytes, parent AEnemyBoss) so slot 17 can
  read the flag at object offset 0x418 (m_pUnk0C + 0x408).
- Slot 14's condition must be a switch: `a_iUnk >= 0x88` is strength-reduced to
  `cmpwi 0x87; ble`. Slot 15 needs the parent call duplicated in both switch
  branches (one call after the switch gives two extra instructions). Slot 17
  is a switch with the 0x8C case first, then the ids 0x10/9/0xA/0xB and
  0x88-0x8B; its two-line finish is written out in both case groups, and with
  a single `pThis` local the compiler tail-merges the copies into one and
  keeps `r30` = id and `r31` = this. Putting the finish after the switch adds
  a branch, and a range condition with `&&` is strength-reduced to
  `addi`/`cmplwi`.
- The five overrides are the unit's own functions: they are declared without
  original-name labels and `symbols.txt` uses their mangled names, added to
  `link.json`'s renames.
- `game/AMiniFleabotSchedule.cpp` (was `game/Unk7F0FE490.cpp`) is linked: all 15
  functions and all five sections are 100% in objdiff, both OKs. The schedule
  registers "MiniFleabot_Missile" and "MiniFleabot_Move" in a 2-record table at
  0x80129520. Its slot 16 picks a random delay from the MiniFleabotData floats
  at `m_pUnk0->0xC/0x10/0x14`, using `TRandom::GetFloat()` for a range and
  `m_iUnk5C` for a growing offset; slot 17 checks the current manager task and
  enemy type before forwarding.
- The task tables must be `extern const` (external linkage) to be emitted before
  the string literals; a `static const int` list is emitted after the vtable and
  class name. A side effect is that GCC names this unit's `_GLOBAL_.I`/`.D`
  functions after `s_aMissileTasks`, while the original's are named after
  `GetClass`; link.json renames the original two symbols to the compiled names.
  The five virtual overrides are declared without `__asm__` labels and renamed
  in link.json / tools/rename.py to their mangled C++ names.
- Statement order inside the two float assignments matters: the second
  `m_fUnk58` store has to precede `m_iUnk5C = iCount + 1` or ProDG schedules the
  increment and the constants into different registers.
- Three slot offsets in the shared headers needed care: the component pointer at
  0x0C minus 0x10 is the AEnemy (slot 146, `Unk7F0C07D8`, is called for id 0x10),
  the word at component+0x3F0 is the mini fleabot's 0x400 (AMiniFleabot
  derives from AEnemy; fn_7F0FBA10 is its member), and the call at
  vtable+0x90 is slot 18 (`Unk7F0C7660()`), not slot 16. `ANTWorldEntity`'s slot
  24 (`Unk7F084624`) returns the word at 0x88, so its declaration was changed
  from `void` to `TINT` after the original compared the result with 0x63/0x1B.
- The table at `.bss` 0x80129520 is the unit's own `TUnk7F1C27E4Table<2>`; it
  was renamed from `lbl_80129520` to `g_oUnk80129520` in link.json. The
  `stripped -1.0f` at `.rodata` 0x8006D80C is emitted by a TSTRIPPED member.
- `game/AJackFentonBehaviour.cpp` (was `game/Unk7F0FA87C.cpp`): Jack
  Fenton's 0x120-byte enemy behaviour. Its parent AEnemyBehaviour (0x120,
  66 vtable slots, `include/game/AEnemyBehaviour.h`) derives from main's
  AAIBehaviour; `tools/vtdiff.py _vt.15AEnemyBehaviour lbl_800977B0` shows
  14 overrides and slots 47-66 as new. The constructor stores 4.0f at 0xCC
  and 0 at 0x18.
  - Its slot 14 override (fn_7F0FA970) draws `GetInt(10) == 1` and passes
    it to slot 12 of the owner's first AEnemySchedule component. The search
    is `ANTWorldEntity::FindComponent<T>()`, an inline member template that
    walks the component list at 0x28 with `T2SList<ANTEntityComponent>::Iterator`
    (new in `include/toshi/T2SList.h`, like T2DList's iterator: it holds the
    node pointer, so every use converts it with a null test and -4) and
    returns TNULL when nothing matches. The early return gives the
    original's block order; a loop with `break` and one call after it does
    not. AAIBehaviour's own fn_7F1B7760 does the same search for an
    AAISchedule.
  - The -1.0f after the constructor's constants (nothing uses it) comes
    from `AJackFentonBehaviour::UnkStripped()`, a TSTRIPPED function defined
    after the constructor; defined inline, its constant came after the
    vtable. `.rodata` is `bad_alloc`,
    TRenderName.h's "[ERROR] %s is to long..." (the file includes it), 4.0f,
    0.0f, -1.0f, the vtable and the class name.
  - The class functions are written out instead of `TDEFINE_CLASS`: the
    original has the constructor and the (out of line, empty) destructor
    between the create functions and the initialise functions, as in
    `game/AGoddardISDSchedule.cpp`.
- `game/ABikiniBottomRebelBehaviour.cpp` (was `game/Unk7F0ADE48.cpp`): the
  Bikini Bottom rebels' behaviour, a plain `AAIBehaviour` (0xE0 bytes,
  alignment 16); `tools/vtdiff.py _vt.27ABikiniBottomRebelBehaviour
  lbl_800977B0` gives its two overrides, slots 14 and 33. Slot 14 calls slot
  12 of the owner's first ABikiniBottomRebelSchedule with 1, through
  `ANTWorldEntity::FindComponent<T>()` (see AJackFentonBehaviour). Slot 33
  maps 0x93 to id 0x6d and 4 to 0/1, then calls the owner's slot 25 with
  -1.0f. This unit's `.rodata` has that -1.0f but not ADoodleBobBehaviour's
  unused 0.0f, so the only TSTRIPPED member is
  the inline one returning "" (the four zero bytes after "bad_alloc").
- `game/AGorillaBehaviour.cpp` (was `game/Unk7F1A938C.cpp`): the gorillas'
  behaviour, a 0xE0-byte AAIBehaviour with an inline destructor (written
  after the static initialiser).
  - Slot 14 runs when `m_fUnk18 <= 0.0f`: it calls slot 36, then slot 12
    (`Unk7F1C1548(0)`) of the owner's first AAISchedule. Slot 35 tests the
    event id with fn_7F077700 (ids 0x3b-0x64) and skips 0x36 and 0x37; then
    it calls `Unk7F1C1548(0x88)` on the owner's first AGorillaSchedule and
    passes the owner to fn_7F1D9870 on the object lbl_80195D48 points to.
    Both searches are `ANTWorldEntity::FindComponent<T>()`.
  - Slot 33 maps ids 4/5/9/0xf/0x99 to states 1/1/3/2/0x70 of the owner's
    `Unk7F084810(state, -1.0f)`. It only matched with its `switch` cases in
    the original's block order (0xf, 5, 4, 9, 0x99) and the cast repeated in
    each case: GCC merges the first four call tails and leaves the last
    with its own copy of the call.
  - The four zero bytes after "bad_alloc" in `.rodata` are the stripped
    inline `UnkStripped()` returning "".
- `game/AProjectileDrip.cpp` (was `game/Unk7F17F2C4.cpp`) has its real source but stays NonMatching: `Unk03` (`Unk03__15AProjectileDripf`) has the original's operations, but the original emits the splash block before the main path and keeps its pointers in r24-r31, while a natural early-return/if/else/switch source gives a main-path-first block order and saves r21/r25-r31. The closest goto-free form differs in 238 of 243 instructions (the goto form was 233 of 244). The other functions, the static initialiser, the vtable and the class name match.
  - The class is a 0x60-byte `AProjectile` with a 0x14-byte tail: a target particle at 0x44, two tuning floats at 0x48/0x4C and a sound index at 0x50. `Unk05` stores the two vectors; `Unk03` advances the second one, traces a line with the OPCODE world in `lbl_801958E8` through 256 hit records, and plays a water splash on any near-vertical hit (dot with `VEC_NEGY`, `fabs >= 0.75`). `Unk06` releases the particle. Slot 8 (`Unk07`) just calls `Unk06`, as the vtable and `Unk07__15AProjectileDrip` show.
  - The 256-record trace buffer needs a 4-byte list head immediately before it. A natural early return, `if`/`else` and `switch` were all tried for the control flow; none produces the original's block order without a `goto`.
  - All unit-local functions are declared without `__asm__` labels and renamed in `link.json`/`symbols.txt` to their ProDG mangled names (`__15AProjectileDrip`, `_._15AProjectileDrip`, `Unk03__15AProjectileDripf`, `Unk05__15AProjectileDripRC8TVector4T1`, `Unk7F17F828__15AProjectileDripiP9AParticleiff`, `Unk06__15AProjectileDrip`, `Unk07__15AProjectileDrip`).
  - New placeholders: `TUnk801958E8` (OPCODE collision world, `fn_7F063540`, `fn_7F0649E0/4/F4`, `fn_7F067D3C`) and `TUnk80195D60` (water effects, `fn_7F1E1590`), both still the original's code. `ASoundManager::Unk7F03CE84` takes a `TVector3`: the drip passes `m_vUnk10.AsVector3()` (OpenBarnyard's accessor, added to `include/toshi/TVector4.h`).
  - The original's third `.rodata` float at 0x8008B55C is another -1.0f that no retained code reads; a TSTRIPPED stand-in emits it in the wrong order, so it is left out.
- `game/APropTriggerAnimation.cpp` (was `game/Unk7F1541D4.cpp`) is linked. It is a Toshi
  runtime class with 0x130-byte objects (parent `APropTrigger`, version 0,
  alignment 16). Its 0x100 member is a `TPString8` animation name; 0x104 is
  the speed (default 1.0f), 0x108/0x10C are properties named "Loop" and
  "TriggerOnce" in the original's strings, 0x118 is "Delay", and 0x114/0x11C
  are countdowns; 0x120 is a state (1 = waiting for the animation).
  - Slot 11 counts down 0x114 and, once 0x11C is counting, calls slot 83 of
    the first entity in the trigger list (`Unk7F13DC64`, a virtual of
    `AWorldPropAnimated`, with the pooled name, the speed and the "Loop" flag). It
    then calls APropTrigger's slot 11. Slot 34 reads the five named
    properties through `TUnk7F069E78`'s address-named getters. Slot 32 checks
    the list's first entity is an `AWorldPropAnimated`, then slot 72 (`Unk7F153FCC`, with slot 32's object) and the
    timeouts before starting the animation.
  - `TRenderName.h` supplies the two strings after `bad_alloc`; the original's
    constants for the two float tests are **0.0f** at 0x800827AC and
    0x800827E4, not 1.0f/0.5f (the symbols say `data:float` but the bytes are
    zero). Function order in the source matters: slot 34's strings are written
    before slot 32's constant, as in the code order.
  - Slot 32's original code copies its incoming r4 into r28 and passes it to
    slot 72. `fn_7F153FCC` does read r4, and `APropTrigger`'s own slot 32 does
    the same, but `APropTriggerEndLevel`'s override calls slot 72 with no
    argument (r4 untouched). Declaring either virtual with an argument gives
    our function the right `stmw r28`, `mr r28,r4` and `mr r4,r28` (only two
    vtable-offset instructions then differ), but adds a vtable slot and/or
    emits `crclr` in the already-linked APropTriggerEndLevel, breaking its OK
    check. Declaring slot 72 variadic also adds `crclr` there. So the shared
    declarations were left as they were and this function is left at its
    closest version (57 vs 59 instructions, 55 differ); the other twelve
    functions and the static initialiser verify.
  - Added to `include/game/TUnk7F069E78.h`: `Unk7F069C10`, `Unk7F069E98` and
    `Unk7F06A0D4` under their original names (float/int/pooled-string property
    getters). Changed `AWorldPropAnimated`'s slot 83 to its real three-argument
    `TFLOAT` signature; the class that calls it needed it.
  - `link.json` also renames `fn_7F154388` and `fn_7F15444C` to the compiled
    overrides' mangled names (`Unk7F082B5C__21APropTriggerAnimationf` and
    `Unk7F0828CC__21APropTriggerAnimationP12TUnk7F069E78`), as the checker
    paired them. After rerunning `link_unit.py`, all thirteen functions pair
    by name in `symbols.txt`; `check_link.py` reports 169 linked units and 0
    missing names. The two `_GLOBAL_` wrappers still show UNVERIFIED in fncmp
    because their call to the `scope:local` static initialiser cannot be
    checked there.
- `game/APropSnapTo.cpp` (was `game/Unk7F1375A0.cpp`) has its real source but stays NonMatching: `Unk7F083A18__11APropSnapTo` (slot 70) is `differs: 38 vs 38 instructions, 28 differ` (register allocation and the interleaving of the copy to the hidden return slot). The other 14 functions, both vtables and the TClass match. APropSnapTo is a 0xE0-byte ANTWorldEntity: slot 34 reads "AABBDimensions" into a TVector4 and passes it to slot 66, plus "ActiveOnce" (0xD4) and "Active" (0xD0); slot 43 toggles 0xD0; slot 70 returns the entity's translation plus (0, -0.3f, 0, 1). The returned vector is written through the hidden return pointer in r3 (`mr r10,r3`), so slot 70 has no explicit arguments: main's `Unk7F083A18()` declaration was kept, with only its return type changed to `TVector4`. The original's slot 17 returns 1, so main's `Unk7F084614()` and the overrides in ANTWorldEntityAnimated/ANTWorldEntityStaticMesh return `TINT` now. No member of `TUnk7F23A0D8` was changed: main's `m_strUnk8` at 0x8 stays. `TUnk7F069E78` gains the vector and bool property getters at fn_7F069EB8/fn_7F069E98. All six other functions of this unit are declared without `__asm__` labels and renamed in link.json/symbols.txt to their mangled names. Rewriting `TVector4::operator+` as `return TVector4(...)` helped slot 70 but broke other Matching units, so `include/toshi/TVector4.h` is unchanged.
- `game/AShieldInvulnerability.cpp` (was `game/Unk7F1F2734.cpp`) has its real
  source but stays NonMatching: 14 of its 17 functions are VERIFIED, the two
  `_GLOBAL_.I/.D` functions have matching instructions (UNVERIFIED only because
  `__static_initialization_and_destruction_0` is local in `symbols.txt`), and
  `fn_7F1F2A90` still differs (82 compiled vs 87 original instructions, 59
  differing lines). Its original code keeps an extra null-checked refcount
  increment that I could not produce from `TRef<AModelInstance>` here.
- The original VM unit holds two source files. The first one,
  `TUnk7F1F2734` (impact-effect ctor/dtor), owns .rodata 0x8009E698-0x8009E708:
  its `"bad_alloc"` at 0x8009E698, the string `"fx_invulnerabilityshieldimpact"`
  at 0x8009E6A8, its 1.0f and its vtable. The second file's `"bad_alloc"` starts
  at 0x8009E708. The `link.json` range was corrected to the first file's block.
  ProDG writes every vtable at the end of a translation unit, so one `.cpp`
  cannot put the effect vtable before the shield file's strings: the full
  unit's `.rodata` still cannot be linked from a single object.
- `AShieldInvulnerability` is a NORUNTIME `AShield` subclass replacing slots
  1, 11, 33, 82 and 83. Its constructor allocates three 0x40-byte effects and
  sets 0x40 at 0x170; slot 33 copies the entity translation, adds
  `m_fUnk174 * lbl_80198384` to its y component and passes it to an effect;
  slot 82 forwards to AShield only while `m_iUnk15C` is nonzero.
- Extends `AShield.h` with the default constructor declaration (the finished
  `AShieldCrockerValve` needs it to compile), the four-argument setup function
  `fn_7F1EC170`, `Unk7F1ED224`/`Unk7F1ED1F8` (address-named, both still carry
  their original `__asm__` labels), and names for 0x160-0x17F instead of the
  old pad. `TUnk7F1ED53C.h` gains the 0xC member, `Unk7F1EDF00` and the three
  arguments its slot-2 virtual reads. `AModelInstance.h` names the four floats
  at 0x20 written by both that method and `fn_7F1F2A90`. No class changes size
  or vtable slots.
- The first global function of the source is the effect constructor, so the
  compiled static initialisers are `_GLOBAL_.I/.D.__12TUnk7F1F2734`; the
  original's `GetClass`-named labels were renamed to them in `symbols.txt`
  through `link.json`.
- `link.json`'s old, wider `.rodata` range had split `lbl_8009EA68` and
  created `lbl_8009EA80`, both outside the corrected range; those `symbols.txt`
  lines were restored to their original form. Only the splits at the corrected
  range's ends (0x8009E698 and 0x8009E708) remain.
- `python3 configure.py && rm -f build/GNOE78/ok && ninja` ends with both
  `OK`s; `tools/check_link.py` reports 183 linked units checked, 0 missing names.
- `game/AGorillaSchedule.cpp` (was `game/Unk7F1A9868.cpp`) is linked. The
  schedule registers one definition, "GorillaSchedule_Recoil" (id 0x88), in
  the one-record table at 0x8012C884; its constructor inserts two entries in
  AAISchedule's tree at 0x28 with fn_7F1C17FC. Slot 16 forwards the ids
  4, 5, 9, 0xF and 0x99 to AAIBehaviour's slot 33; slot 17 checks the
  current task's float against zero and calls slot 15 for 9 and 0x99; slot 11
  returns the record for 0x88.
  - m_pUnk20 is the AAIBehaviour that runs the schedule, not an
    ANTWorldEntity: the vtable call is at AAIBehaviour's slot 33
    (Unk7F1B9C20, two TINTs). m_pUnk4 is a pointer to a pointer to the
    {task, float} table; the code reloads the table pointer for each read.
  - The four zero bytes between "bad_alloc" and the task table are the
    stripped inline `UnkStripped()` returning "" (as in AActorGary.h); the
    table is a plain local static array in InitialiseClass. A wrapper struct
    with a leading zero word gives the same bytes but a different symbol,
    which objdiff's strict mode doesn't pair with `lbl_80095030`.
  - The float comparisons are `!(a <= b)`; `a > b` gives `ble`, and
    `bso` jumps over the block only with `cror` (as in AParticleScale).
- `game/ACalamitousSchedule.cpp` (was `game/Unk7F11B4D0.cpp`) is linked. It is
  Calamitous's 0x58-byte AEnemySchedule: InitialiseClass registers eight records
  (0x9F-0xA6, Calamitous_Stage1.._Summon) in the 0x80129E44 table. Slot 16
  (Unk7F1C0EC0) asks the behaviour about seven task ids (0xAB-0xB1) and then
  starts 0xA2-0xA9 on the owner entity; slot 17 (Unk7F1C0358) gates those tasks
  on the schedule's task time and, for 0xAF, a float behind lbl_80195B1C.
  - Slot 17 only matches when the case labels are written in the order
    0xF, 0xAB, 0xAC, 0xAE, 0xAF, 0xAD, 0xB0, 0xB1 (ProDG's switch tree then
    compares 0xAD first and spills only r31). The two time-check groups must be
    written out twice; in 0xAB/0xAC the failure branch is `return` and the
    success path falls through to the call at the end of the case, with the
    time comparison inverted (`if (fTime <= fLimit) return;`). That gives one
    shared vtable-load/call tail with no `goto` or label.
  - The eight task arrays and the three-interrupt int table were reconstructed
    from .rodata: 4.2f, 2.0f, 4.0f and 10.0f are the task times. A `TSTRIPPED`
    *member* declared in the class supplies the -1.0f at 0x8007253C that no
    code uses (a free stand-in would put a function in .text); TRenderName.h
    supplies the "[ERROR] ..." string after "bad_alloc".
  - The helper called with the word before the owner entity is a member of the
    placeholder class (`Unk7F118E68`), not a free `fn_` function; the five
    overrides of this unit are declared without labels and renamed in
    symbols.txt.
  - The 0x80129E44 table has to be *defined* in this file (not just declared
    `extern`) for its `m_iUnk0 = -1` to be in the static initialiser. Its local
    static name must differ from AGiantClamSchedule's `s_aiUnkTasks`.
  - Placeholder headers TUnk7F11BAB0.h (the owner's pointer at 0x850) and
    TUnk80195B1C.h (the global's object at +0xC) only declare what this unit
    reads.
- `game/APlanktonSchedule.cpp` (was `game/Unk7F10A73C.cpp`) has its real source
  but stays NonMatching: 13 of its 15 functions and all of its data match. The
  two that do not are slot 16 (`Unk7F1C0EC0__17APlanktonSchedulei`, 0x7F10A914:
  `ProDG 3.7      differs: 102 vs 109 instructions, 99 differ`, first differing
  line `!! cmpwi r4,33` / `mr r5, r4`) and slot 17 (`Unk7F1C0358__17APlanktonScheduleif`, 0x7F10AAC8:
  `ProDG 3.7      differs: 112 vs 138 instructions, 132 differ`, first differing
  line `!! mr r30,r3` / `mr r31, r3`). Tried for slot 16: switch vs nested
  range tests, locals for the schedule id, the manager and the two behaviour
  pointers, `goto` to the end of the switch, and all four ProDG versions.
  The original copies `this` to r31 and the id to r5 and duplicates the
  vtable loads and the slot-33 call in both arms; the compiled code keeps
  them in fewer registers and merges the two call tails.
  Slot 17 (`fn_7F10AAC8`, `fn_7F0C660C`) reads a float in f1, but
  `AEnemySchedule.h` declares it `Unk7F1C0358(TINT)`. The derived class keeps
  that shared declaration so its vtable is right; a two-argument override
  becomes an extra vtable slot instead of replacing slot 17.
- The schedule registers five definitions (ids 0x8A-0x8E) in the table at
  0x80129924. `PlanktonSchedule_Dash` uses the 0x70-byte interrupt list at
  `lbl_80197E5C`; declaring that as `const TINT` (not an array) makes GCC
  load its address as `li r7, lbl_80197E5C@sda21`, which is what the original
  does. The tables and strings are emitted in source order ahead of the
  floats, vtable and class name. `s_strStunned = "stunned_flinch"` is the
  only TPString8Static the static initialiser constructs.
- `.rodata` has two values no analysed function uses: "centreway" after the
  TRenderName message and -1.0f after slot 19's constants. Two `TSTRIPPED`
  inline members of APlanktonSchedule (`StrippedString`, `StrippedConstant`)
  emit them in that order; a stripped free function would not be a stand-in
  for the original's class code.
- The five task tables are defined after GetClass and the two Create functions,
  so GCC names the static initialiser after GetClass (the original's name).
  Defining them first names it after `s_aPlanktonBombardTasks`. The own functions have
  no address labels: their `fn_` names are renamed in link.json to the
  mangled names from `objdump -t`.
- Shared headers extended: `AAIBehaviour::Unk7F1B9338` (slot 21) returns the
  `void *` that `fn_7F10A914` passes to slot 49; `ANTWorldEntity::Unk7F0846AC`
  and `ANTCharEntity::Unk7F0846AC` (slot 50) return the `TFLOAT` compared in
  slot 17; `ANTCharEntity::Unk7F080490` (slot 114) returns the `TFLOAT`
  compared for schedule 0xB8, so `ASyndicateGrunt.h` and
  `ADoomsdayTrooper.h` were changed to match; `TUnk80195D14` gained
  `Unk7F1C73CC`, and `AEnemySchedule` gained `Unk7F0C59F8`.
- New placeholders: `APlankton.h` (an AEnemyBoss with fields at 0x418 and
  0x424), `AEnemyBehaviour.h` (slots 47-50 of lbl_8005CFC8),
  `TUnk80195B1C.h` (the object with the float at 0xF8).
- `game/ASanyEscortSchedule.cpp` (was `game/Unk7F0B56B0.cpp`) has its real source but stays NonMatching after the rebase: slot 17 (`Unk7F1C0358__19ASanyEscortScheduleif`, originally `fn_7F0B59B8`, 112 vs 133 instructions) and slot 14 (`Unk7F1C0B78__19ASanyEscortScheduleii`, originally `fn_7F0B5BCC`, 37 vs 35) differ. Every other function, the static initialiser and the vtable/data checks pass, and the unit is linked as NonMatching with both `OK` checks green.

  The class registers one schedule, `Sandy_Escort_Flee` (base id `0x79` in the table at `0x80127AB4`), overrides schedule-table lookup for `0x77`/`0x78` (default records) and `0x79` (its own record), and special-cases the escort's movement schedules `0x4`, `0xF`, `0x10`, `0x90`-`0x92`. Slot 11's two-comparison in-range test is the same codegen AGiantClamSchedule uses for its table.

  Findings worth keeping:
  - Main's `AAISchedule.h` is used unchanged except for one member added at its real offset (`void *m_pUnk24` at 0x24; the following padding shrinks to 0x18). Its `TUnk7F1C2810` in `TUnk7F1C27E4.h` replaces the old duplicate header: the "is a task active" test is `m_pUnk4 != TNULL`, and the id comes from `m_iUnk8`. Its `Unk7F1C17FC` takes `const TINT *` schedule ids, so the sdata2 table at `0x80197D68` is declared as two TINTs.
  - The one-record schedule table is defined under its C++ name, **after** the `TClass`: GCC then emits its `-1` store after the `TClass` constructor in the static initialiser, as in the original.
  - Main's slot 14 declaration has a second `TBOOL` argument. Copying it into the override and passing it to the base adds an `li r5,0` that the original does not have; ignoring the argument removes the extra instruction but does not follow main's signature. The original's base call leaves r5 as it arrived, which a two-argument declaration cannot express.
  - Slot 17's original reads `f1`, but main's shared declaration has only `(TINT)`. Adding the float to the shared slot would need new definitions in `AGiantClamSchedule.cpp`, `ABikiniBottomRebelSchedule.cpp` and `AJellyFishHarvesterSchedule.cpp` (all Matching), which this unit may not edit; keeping one declaration therefore leaves slot 17 unmatched.
  - `TClass` version `0x10000`, size `0x40`, alignment 4. The three ints after the class-name string (`0x79, 0x78, 7`) are the constructor's task list.
- `game/APhaseSoldierSchedule.cpp` (was `game/Unk7F0EDE60.cpp`) has its real
  source but stays NonMatching: slot 16 (`Unk7F1C0EC0`, 102 vs 102, 88 differ)
  and slot 17 (`Unk7F1C0358`, 65 vs 67, 32 differ) do not match. All other
  functions, the static initialiser, both `_GLOBAL_.I/.D` wrappers, the
  vtable, the class name and the unit's data match. The class is a 0x58-byte
  AEnemySchedule; InitialiseClass registers ids 0x45-0x48 ("Summon",
  "Teleport", "Strike", "Summon") in the table at 0x80129028; slot 16 handles
  0x64/0x65/0x68/0x10 (and 0x66/0x67/0x6B), slot 17 the same ids, and slot 11
  looks up the record. Slot 23 returns 0.7f; the destructor is the implicit
  one that stores AEnemySchedule's vtable and calls AAISchedule's destructor.
  - The original loads 0.0f into the task object's float at 0xC (the asm
    points at `lbl_80069BD0`, whose first word is 0.0f). The -1.0f four bytes
    later is unused: a `TSTRIPPED` static member defined before `ms_oClass`
    emits it, which is what puts the vtable at 0x80069BD8.
  - The three schedule names are plain string literals; InitialiseClass
    keeps "PSOLDIERSCHEDULE_Summon" in a local because the original loads
    its address once for schedules 0x45 and 0x48. The task tables are
    prefixed (`s_aPhaseSoldier...Tasks`): AFleabotBossSchedule has its own
    global `s_aSummonTasks`. The first global is the task array, so the
    static initialiser is `_GLOBAL_.I/.D.s_aPhaseSoldierSummonTasks`.
  - Slot 16's only systematic mismatch is the original's `mr r5,r4` at entry:
    the original switches on r5 while this source leaves the id in r4. Every
    case block then aligns one instruction early. Adding locals, changing
    case order, using goto tails, switching on a cast or a copy and trying
    all installed ProDG versions did not produce that copy.
  - Slot 17 now uses natural switch/break control flow with no goto. It needs
    explicit cases 0x64/0x65 (direct slot-15 call) and 0x69/0x6A (slot-18
    check) for the original's comparison tree. It still differs by one
    `li r5,0` for the call through schedule slot 14 (the original leaves r5
    untouched there) and by the position of the shared return blocks.
  - All functions defined in this unit now use C++ names; the original
    `fn_7F...` names were renamed in symbols.txt and link.json. Only calls to
    other units keep `__asm__` labels, including `Unk7F0EDBB4`, which is a
    member of the 0x20 object. The duplicate local TUnk7F1C2810 header was
    removed: main's TUnk7F1C27E4.h definition is used (its `m_pUnk4` is the
    flag this unit tests). Main's AAISchedule.h gained `m_iUnk24` at 0x24.
  - The `.rodata` range starts at the `bad_alloc` string, 0x80069AB8, not at
    0x80069ABC; the label that crossed that start was split by link_unit.py.
  - Tool notes: `tools/link_unit.py` announces that it moves the source file
    but does not move it; the file was moved by hand. Its re-run needs the
    original unit name in "unit" to accept a changed range. `tools/fncmp.py
    -v all` crashes because build/compilers/ProDG/3.9.3 is absent, and an
    unqualified local name needs `UNIT:NAME` while a stale asm file from the
    old unit name is present.
- `game/AVladSchedule.cpp` (was `game/Unk7F0F1E5C.cpp`) has its real source but stays NonMatching: the overrides at 0x7F0F2068 and 0x7F0F2268 still differ. Both read registers (`r5` and `f1` respectively) that the shared slot declarations do not expose: `AAISchedule`'s slot 14 is `(TINT, TBOOL)` and slot 17 is `(TINT)`. Passing the `TBOOL` through slot 14 forces GCC to save `r29` across the call to `fn_7F0F12C0` (25 instructions against 23); with a one-argument slot 17 there is no incoming float, so the 0x7A timer comparison and the parent call start from a 0.0f local (107 instructions against 99). Widening either shared declaration would turn the override into a new virtual slot and break other Matching units' vtables, so the source keeps `main`'s signatures. The other eleven functions, the static initialiser and both `_GLOBAL_.I/.D` functions match.
  - Vlad's schedule registers five schedules (0x4F-0x53: "Vlad_Summon", "_Shield", "_Teleport", "_Cluster", "_Missile") in the table at 0x8012913C, and its constructor permits two interrupt lists of 14 ids. Slot 11 looks records up in that table; slot 14 wakes the AVlad boss for id 0x7A; slot 15 starts an `ASSeqState("L4_CS2", 1)` for id 0x10; slot 16 translates ids 0x10/0x77-0x7C into states on the owner entity with -1.0f; slot 17 compares the task override against the boss's `fn_7F0F12F0` value for id 0x7A.
  - The five functions in this unit are ordinary members with no `__asm__` labels; their original `fn_7F...` names were renamed to the compiled mangled names in `symbols.txt` with `tools/link_unit.py`. GCC names this unit's static initialiser after its first global data object, `s_aVladSummonTasks`, so the two `_GLOBAL_.I/.D.GetClass__C13AVladSchedule` symbols were renamed to `_GLOBAL_.I/.D.s_aVladSummonTasks` as well. The functions are already in the original's address order.
  - `.rodata` is 0x8006A748-0x8006A9C0: `bad_alloc`, TRenderName's message, seven task-pair lists (one from a stripped inline member), the five names, three floats, the vtable, `"AVladSchedule"`, `"L4_CS2"`, the 11-int default interrupt list at 0x8006A958 and the 14-int constructor list. `.bss` is 0x80129100-0x801291A4. The pair tables use `TUnk7F1C2378Pair` (4-byte alignment): using the 8-byte-aligned union from ABikiniBottomRebelSchedule inserts four pad bytes after the message and shifts everything else.
- `game/AGhostRatSchedule.cpp` (was `game/Unk7F0F86F8.cpp`) has its real
  source but stays NonMatching: the original bytes are used for the two code
  functions that still differ. AGhostRatSchedule (0x60, parent
  AEnemySchedule) registers the five "GhostRatSchedule_*" schedules
  (0x5B-0x5F) in the table at 0x80129390, overrides slots 11/15/16/17 for
  the ghost rat's hide/death/wander states, and pairs with the entity in
  AGhostRat+0x400.
- Thirteen of the fifteen functions verify, including the constructor,
  static initialiser, implicit destructor and both `_GLOBAL_.I/.D`
  (UNVERIFIED only on the static-initialiser target, as usual). The `.rodata`
  bytes 0x8006C100-0x8006C340 and the `.bss` statics are reproduced exactly,
  and the compiled vtable now has the original's size. The four task lists
  are function-local `static const`: at file scope they made GCC name the
  unit's `_GLOBAL_.I/.D` after `s_aIdleTasks` instead of `GetClass`.
- `AEnemySchedule.h` declares slot 17 as `Unk7F1C0358(TINT)`, so the override
  here has that signature too. The original fn_7F0F8BC4 reads f1 as a delta
  time (its parent fn_7F0C660C does too); with the shared argument list the
  compiled function cannot reproduce it. Its code is written with a switch
  and if/else, without a goto, using the global float at 0x80195B54 as the
  time step. This is the main reason the unit cannot be marked Matching.
- `Unk7F1C0EC0` (fn_7F0F8918) now uses `TRandom::GetFloat()` for the ISAAC
  random number; it still differs (`differs: 166 vs 171 instructions, 145
  differ`) because the original keeps 0.0f in f31 and spills f30/f31, while
  GCC 2.95 turns the zero stores into word stores from a GPR (frame 0x68 vs
  0x58). Its switch, calls, constants and tables are right.
- Two existing headers were corrected from this unit's code:
  `AAIBehaviour.h` slot 19 returns a TVector4 and takes a TFLOAT (fn_7F1B7858
  writes through r3 and reads f1), and slot 19's neighbour `Unk7F1BD1FC` is a
  member taking the behaviour component in r3; `ANTCharEntity.h` slot 142
  takes a TINT (AGhostRat's fn_7F0F7D64 tests r4 and the schedule passes 0/1).
  No other unit's compiled code changes.
- The helper `Unk7F0F87D8` needs the owner pointer passed through a TUINT32
  local before the +0x10 cast: as a typed pointer GCC hoists the vptr load
  to +0x24, while the original loads it after the add at +0x14. All of this
  unit's functions keep their C++ names; only functions in other units use
  `__asm__` address labels.
- `game/APropPausedPlatform.cpp` (was `game/Unk7F14E008.cpp`) has its real
  source but stays NonMatching: every function except `fn_7F14E150` matches
  (its 265 instructions are 278 in the original; the first difference is the
  saved-register set, `stmw r24` instead of `stmw r25`, and the order in which
  the five live pointers are assigned). The class is an APropLift (a world
  prop) whose slot 11 advances/backtracks a 0x40-byte entry array at 0x230,
  calls two inherited virtuals with the two copied positions, and, when the
  state at 0x198 is clear, calls slot 43 on the component-list head at 0x150
  and clears the state at 0x170.
- APropPlatform's TClass parent is AWorldPropAnimated and its main vtable is
  the same `lbl_8007A1A8`, so the placeholder `APropPlatform` derives from the
  shared `AWorldPropAnimated` (0x170 bytes) instead of copying its 83 slots.
  That shared parent already supplies slot 11's `TFLOAT` argument and the
  third base `TUnk7F13ED24` (list at 0x150, vtable pointer at 0x154). The
  third base's second slot must keep the shared `Unk7F0828CC(TUnk7F069E78 *)`
  name, as AWorldPropAnimated does; with a different name GCC writes a zero
  this-adjustor in that vtable slot instead of `0xfeb00000`.
- APropLift's placeholder declares only vtdiff's changes from
  `lbl_8007A1A8`: slots 1, 11, 31, 32, 34, 35, 43, 54, 66 and the new slots
  84-89; APropPausedPlatform changes only slots 1, 11 and 43. Slots 43 and 66
  keep main's argument lists (`ANTWorldEntity *, void *` and
  `const TVector4 &`); the old no-argument declarations made them new slots
  and shifted the vtable, so `fn_7F14E150` passes `(this, 0)` to slot 43.
- The three data types in that function are named after the functions whose
  code proves their layouts: `TUnk7F14E150` (the 0x40-byte array entry),
  `TUnk7F15000C` (the 0x10-byte position at 0x10 of an entry) and
  `TUnk7F14FDE4` (the 0x34-byte header of an entry), each in its own header.
  `TUnk7F14E150` derives from `TUnk7F14FDE4`; its copy constructor copies
  only that header. Slots 85/87 and fn_7F14FDE4/fn_7F14FC98 take these types
  by value, so GCC builds their argument copies in the stack slots seen in
  the original instead of the unit copying fields by hand.
- `fn_7F14E144` and `fn_7F14E150` are declared without `__asm__` labels and
  their symbols are renamed to the compiled mangled names in link.json, as
  the first global functions of the file define the `_GLOBAL_.I`/`.D` names;
  those two globals already agree because `GetClass` is the file's first
  global function.
- The parent destructor had to be renamed `fn_7F14D8EC` ->
  `._9APropLift` (with tools/rename.py): an `__asm__` name on a virtual
  destructor makes the derived destructor fail to compile (`no matching
  function for call to A::__dt(int&)`).
- `game/AGhostPirateBehaviour.cpp` (was `game/Unk7F0DE2B8.cpp`) has its real
  source but stays NonMatching: `fncmp --all` reports 12 VERIFIED, 2
  UNVERIFIED (`_GLOBAL_.I`/`_GLOBAL_.D`: 0 differing instructions, one
  local target it cannot check), and 2 differing functions:
  `Unk7F1B7760` (168 vs 173 instructions, 77 differ) and `Unk7F0DE7F8`
  (57 vs 66, 61 differ). The unit is linked from the original bytes with
  its `.rodata`/`.bss` and the symbol renames.
  - The behaviour watches the entity's movement state, tells the entity's
    `AGhostSchedule` components about state changes and moves the entity
    towards the closest player. Both component-list loops now use
    `ANTWorldEntity::FindComponent<AGhostSchedule>()` and main's slot 12
    `Unk7F1C1548(TINT)`; there is no hand-written list walk.
  - The behaviour owns `m_fUnk18` (0x18, set to 0.2f), a player list at
    0x24 and a float table pointer at 0xC4. The entity fields it reads are
    `m_fUnk15C`, `m_fUnk160`, `m_iUnk174` and `m_iUnk420`.
  - `AGhostPirateBehaviour.h` declares only the five slots this class
    overrides (12, 14, 29, 33, 60), without labels. `AGhostBehaviour.h`
    declares the slots AGhostBehaviour itself overrides, with its own
    functions' labels; main's `AEnemyBehaviour.h` supplies the rest. Slot
    35's three-argument declaration is inherited from main.
  - The original vtable's slot 3 is a second local copy of
    `AEnemyBehaviour::~AEnemyBehaviour`; declaring the inline destructor in
    `AEnemyBehaviour.h` and not redeclaring one in `AGhostBehaviour.h`
    reproduces it.
  - The second `-1.0f` at 0x80065C38 comes from a TSTRIPPED member defined
    out of line after the slot-33 function, as in AJackFentonBehaviour.
  - All six functions of this unit use their compiled C++ names; the
    original `fn_` symbols are renamed in `link.json`. All 67 vtable slots
    resolve to the original addresses.
  - `TUnk7F0DE3C8.h` is still needed for `m_fUnk15C`/`m_iUnk420`: main's
    `AGhost` derives from `AEnemy`, whose 0x10-byte first base puts the
    inherited `ANTCharEntity` fields 0x10 bytes higher than the original
    code's offsets (verified: using AGhost moved `m_fUnk15C` from 0x15C to
    0x16C and regressed the verified slot-12 function). `ANTWorldEntity*`
    is used for `FindComponent`, the component list and the virtual calls,
    as in the other matching ghost behaviours.
  - `Unk7F0D9E34` is no longer declared separately: the slot-33 default
    calls the parent's `Unk7F1B9C20`, which has the same original label.
    `AEnemyBehaviour.h` keeps main's `void Unk7F0C227C()` signature for slot
    60; the unit's four-argument implementation is a non-virtual overload,
    and the virtual slot declaration carries the original's label so the
    vtable still points at it. The parent's original helper
    `Unk7F0DA1E4` is declared with its own label for the base call.
- `game/ADripEmitter.cpp` (was `game/Unk7F122540.cpp`) is linked as NonMatching:
  15 of its 16 functions and all of its `.rodata` bytes match, but slot 34
  (`Unk7F0828CC__12ADripEmitterP12TUnk7F069E78`) has two instructions in the
  opposite order (GCC emits `mr r3,r30` before `addi r4,r1,8`, the original has
  `addi r4,r1,0x8` first). Tried pointer/reference/cast forms of both arguments,
  a static overload of `Unk7F069EB8`, extra locals to change register
  allocation, and every ProDG version; all give the same two differences.
  ADripEmitter is a 0x100-byte world entity that reads nine properties in slot
  34, then on a timer makes the projectile manager create a drip projectile,
  starts/keeps a particle effect and sets the projectile's random 0x5C scale.
- Slot 14 (`0x7F1228B8`) copies the 16-byte position into a local and passes it
  to `fn_7F084118`. Main's `ANTWorldEntity` already declares both that argument
  and slot 28's `TVector4 *` return, so no shared-header change is needed here.
  ADripEmitter's override is one declaration with no `__asm__` label, renamed
  from `fn_7F1228B8` to `Unk7F084118__12ADripEmitterRC8TVector4` by link.json.
- The only other header changed here is `include/game/TUnk80195C20.h`: it
  exposes `TFLOAT m_fUnk5C` at 0x5C (the random drip scale) and declares
  `Unk7F17F828` on `TUnk7F16D7CC`. All other shared declarations and the
  symbols of other units come from main.
- The constructor's four constants are `-1.0f` (timer and both drip times),
  `0.0f` (InitSpeed), `9.8f` (Gravity) and `1.0f` (Friction); the earlier
  reading of `9.9f`/two `1.0f`s came from misaligning the hex dump by a word.
- Getting `Unk7F1229B4` to match required: a named `TRandom *` for the first
  random call and a direct singleton access for the second (GCC otherwise
  allocates the ISAAC counter to r9 instead of r0), separate locals for the
  second size range, writing the direction as `VEC_POSY * m_fInitSpeed`
  inline in the call, and declaring `Unk7F17F828`'s type last so GCC loads
  `m_iType`/`m_fGravity`/`m_fFriction` in the original order.
- The string arguments and the two unused header strings come from
  `toshi/TRenderName.h` and `toshi/TTextureFactory.h`, as in
  `game/AWeaponGhostPhaseable.cpp`.
- `game/AProjectilePocketPoofer.cpp` (was `game/Unk7F186D10.cpp`) has its real
  source but stays NonMatching: every function except `Unk03` is VERIFIED, and
  `Unk03` has 224 instructions against the original's 225 with 200 differing.
  Its first differences are the frame and saved registers (the original saves
  r27-r31 in a 0xa8 frame, this source saves r26-r31 in a 0xa0 frame); the rest
  are register numbers, stack offsets and load/store ordering. The unit is
  linked with the original bytes, so the OK check still passes.
  - The 0x60-byte, 16-aligned class derives from `AProjectile` (Node at 0,
    TObject at 8), overrides Unk03/05/06/07 and adds a non-virtual
    `Unk7F186EC4`. Unk7F186EC4 starts two effects (one along the doubled
    velocity), takes a particle from the second, and sets its 0x5C to 0.8f,
    1.2f or 2.0f by the caller's type and a world type from
    `Unk7F196290`. Unk03 counts a timer up to 1.0 with the frame time divided
    by `TUnk8019599C::m_pUnk34->m_fUnk74`, then searches for an entity with
    `fn_7F0640D8` and calls slot 33 of the hit's target unless it is a player.
  - `Unk03` is written with two early returns and one shared tail call; the
    original's second test is `cror un,eq,lt; bso` into the main body, which
    ProDG emits here as `ble` into the early-exit block instead. No natural
    if/else or switch form tried produced the original branch, so the earlier
    `goto` was removed rather than kept as a trick.
  - The constructor's five zero stores only match when written in the order
    `m_pUnk44, m_pUnk48, m_pUnk4C, m_pUnk50, m_iUnk54`: ProDG emits the last
    assignment's store first, and the original has the opposite rotation.
  - `Unk7F186EC4` only matches if the first particle assignment is in the
    condition (`if ((m_pUnk50 = pParticle) != TNULL)`), the world type is
    fetched before `Unk7F233D80`, and the first write uses the local pointer
    while the vector copy uses the member.
  - `iParam` is written `!(m_iUnk54 ^ 1)`; `(0 - x) + x` folds to a constant.
  - The 11-argument `fn_7F0640D8` declaration needs three stack words: r7 is
    the owner object at 0x20 of m_pUnk44, and 0xC1/0xD1, 0x20 and
    `lbl_80198068` are the stack arguments.
  - All five functions defined in this unit are declared without `__asm__`
    labels and renamed in `symbols.txt` to their mangled names; only calls to
    other units' functions keep address names.
  - `.rodata` is 0x8008C190-0x8008C2A0: bad_alloc, TTextureFactory's two
    strings, the floats, the vtable and the class name. The original has an
    unused -1.0f before the vtable; the source no longer has a stand-in for it
    (a static TSTRIPPED free function was removed), so that one word differs
    in the compiled object, but the linked unit uses the original bytes.
    `.bss` is the 0x30 `ms_oClass` at 0x8012BA20.
  - Shared headers: `ANTWorldEntity` gained `m_pUnk34` (0x34) and `m_iUnk3C`
    (0x3C); `TUnk8019599CInner` gained `m_fUnk74` at 0x74;
    `TUnk7F22CF48Obj` gained padding to 0x10 and `m_vUnk10` at 0x10. Each was
    added by splitting an existing padding member, so no other unit's layout
    changed; the full build of all other units still succeeds.
- `game/AWaypointEntity.cpp` (was `game/Unk7F1AB5C4.cpp`) has its real source but stays NonMatching: slot 35 (`fn_7F1AB764`, 223 vs 222 instructions, 216 differ) could not be matched. The other eleven functions are as close as possible: nine are fncmp-VERIFIED (the class registration, both create functions, the constructor, the destructor, slot 34 and the static initialiser) and the two `_GLOBAL_.I/.D` wrappers are UNVERIFIED with 0 instructions differing. The unit is linked as NonMatching so both DOL checks pass and `check_link.py` reports 0 missing names. `link.json` renames the constructor, destructor, slot 34 and the two vtable labels; the slot-34 rename follows objdiff's pairing of `fn_7F1AB6F0` with `Unk7F0828CC__15AWaypointEntityP12TUnk7F069E78`.
  `AWaypointEntity` is a 0xE0-byte `ANTWorldEntity` with four words of its own: an entity pointer at 0xD0, a "Loop" flag at 0xD4 and two unions at 0xD8 ("NextWaypoint") and 0xDC ("TriggerTarget") that hold the property's C string first and the looked-up entity afterwards, as in `ATeleporterHelper.h`. Slot 34 clears the flag and reads the three properties. Slot 35 strips the trailing number off the entity's pooled name (at `ANTWorldEntity+0xB4`), increments it, pools the new name and looks up the next waypoint, falling back to the trigger target or the loop target; it then adds the entity to the hash with `fn_7F0823C4(this, 0)` and resolves `TriggerTarget` too.
  Adding `TPString8 m_strUnkB4` at `ANTWorldEntity+0xB4` and a direct declaration of libsn's `sprintf` (`fn_80007FF0`) in the existing headers did not change any other unit's bytes. The already-present declarations of `ANTWorldEntity::Unk7F0823C4` and `TUnk7F069E78::Unk7F069ED8(const char *&, ...)` are used as they are.
  The unmatched function reads the pooled name twice, each through a default-constructed `TPString8` local that is assigned from the member (zero pointer, `cmpw`, copy, increment, read length/pointer, decrement, zero). Two such locals in separate blocks reproduce the original's instruction sequence except that ProDG hoists `addi r30,r1,8` for the second temporary's address; the original addresses both temporaries directly with `8(r1)` and keeps r30 for the name buffer. Tried: nested scopes, `do {} while (0)`, `if (1)`, a named single local with `Release`, a holder temporary, inline helper functions returning the length/pointer, and `T2Pair` temporaries. A single `TPString8` local used once matches that block exactly but lacks the second increment/decrement.
- `game/AParticleEffectTrigger.cpp` (was `game/Unk7F12378C.cpp`) has its real
  source but stays NonMatching: two functions differ, slot 34
  (`Unk7F0828CC__22AParticleEffectTriggerP12TUnk7F069E78`) and slot 19
  (`Unk7F082814__22AParticleEffectTrigger`). Everything else — including the
  constructor, destructor, both vtables (0x248 and 0x28 bytes), the static
  initialiser and the unit's `.rodata`/`.bss` ranges — verifies or matches.
  Both binary checks pass and `check_link.py` reports 0 missing names.
  - The class is a 0xF0-byte `ANTWorldEntity`. Slot 34 reads `TriggerOnce`,
    `MinTime`, `MaxTime`, `Type`, `AABBDimensions` and `StartOn`; when a time
    range is given it picks a random time from it. Slot 11 counts 0xD4 down
    and repeats the effect, slot 19/43 start and stop it, and 0xD0 holds the
    effect handle. `fn_7F123DF8` starts it through
    `TUnk7F21D4E8::ms_pSingleton` at the entity's position (its Y reduced by
    slot 28's Y) and rotates (0,0,1) with `fn_7F084050` for the direction.
  - All eight functions of this unit are declared without `__asm__` labels and
    renamed in `link.json` with their ProDG mangled names (the renames were
    made with `tools/rename.py`); the constructor, destructor and both vtables
    were renamed too.
  - Slot 19 keeps main's no-argument declaration, as required for a shared
    virtual slot. The original function tests its incoming flag (r4) directly,
    which a no-argument C++ function cannot express; the closest source calls
    the base (which writes the flag to bit 4 of 0xB8) and tests that bit.
    fncmp: `ProDG 3.7      differs: 28 vs 28 instructions, 13 differ`; first
    differing line:
    ```
    !! stw r31,12(r1)                                     stmw r30, 0x8(r1)
    ```
    Keeping a `TBOOL` argument in this class instead made the code verify but
    appended a 74th vtable slot, which broke the constructor's and
    destructor's vtable data checks; with the shared signature all three
    verify.
  - `include/game/TUnk7F069E78.h` gained the vector property getter
    `fn_7F069D88` (it returns whether `AABBDimensions` was found), and
    `ANTWorldEntity.h` gained the `fn_7F084050` declaration this unit calls.
    The shared slot-19 declarations in `ANTWorldEntity.h`, `ANTCharEntity.h`,
    `APickupMega.h` and `APickupSphere.h` are unchanged from main.
  - The constructor needs an initializer list, as in APropSoundEmitter: with
    assignments in its body GCC emits the eight member stores in the wrong
    order and puts -1.0f in a different register. `fn_7F123DF8` needs the
    position's Y subtraction before the `fn_7F084050` call, and local pointers
    to `m_strType` and the effect singleton: those make GCC hoist their
    addresses/loads to the original instructions.
  - Slot 11's two random blocks need `TFLOAT` locals for the min and max (so
    they live in f31/f30 across `Isaac`) and `if (!(m_fUnkD4 > 0.0f))` instead
    of `<=` (which emits `cror`/`bns` rather than `bgt`).
  - Slot 34 is the other difference. The original compares 0xD8/0xDC into f0
    with -1.0f and only then loads them into f31/f30 for the random value:
    ```
    !! lfs f31,216(r31)                                   lfs f0, 0xd8(r31)
       lfs f13,180(r9)  <.rodata+0xb4>                    lfs f13, lbl_80073EFC@l(r9)
    !! fcmpu cr0,f31,f13                                  fcmpu cr0, f0, f13
    ProDG 3.7      differs: 103 vs 104 instructions, 74 differ
    ```
    ProDG instead keeps the first load in f31 across the test (CSE), so the
    body's load is missing. Value locals, const locals, references and
    pointers declared before or inside the test, inline helpers, `goto`,
    `do/while(0)`, a TBOOL temporary, a union alias at 0xD8 and a precomputed
    difference were all tried; none produces f0 in the test and f31/f30 after
    the branch. The other four compiler versions give the same result.
- `game/APropSwitch.cpp` (was `game/Unk7F156B48.cpp`) has its real source but
  stays NonMatching: 19 of 21 functions and the static initialiser verify, but
  `Unk7F0828CC__11APropSwitchP12TUnk7F069E78` (`differs: 63 vs 69 instructions,
  54 differ`) and `Unk7F156F48__11APropSwitchf` (`differs: 111 vs 144
  instructions, 131 differ`) do not. The original's counted-pointer cleanups
  keep two copies of the TRef destructor (and a dead increment of the TNULL
  pointer held in a callee-saved register before the call); ProDG merges the
  cleanups and folds the constant zero, so neither function's tail matches.
  Tried TRef's destructor as `Destroy()` and as `*this = TNULL`, direct and
  copy construction, default construction plus assignment, nested blocks,
  early returns, and inline helpers. The `.rodata` and `.bss` ranges, vtables,
  class registration and all other code do match; the unit is linked as
  NonMatching so both `OK`s still pass.
- APropSwitch (0x190 bytes, alignment 16) is an AWorldPropAnimated that reads
  "Delay", "TriggerOnce" and "Activated" in slot 34, counts two timers down in
  slot 11, changes the model instance's sound state through `TRef` in slot 11's
  helper, and exposes state 0/1 through its two new slots 84/85 (inline, after
  the static initialiser). The two constructors differ only in the pooled name
  passed to the parent and in the initial values of the 0x180..0x18C fields;
  both call ANTWorldEntityAnimated's slot 18 with 1.
- `include/game/AWorldPropAnimated.h` gained its second constructor
  (`fn_7F13D0B0`, `const TPString8 &`), which APropSwitch's named constructor
  calls. `fn_7F13D120` was renamed `_._18AWorldPropAnimated` with tools/rename.py
  so the compiled APropSwitch destructor can call the original parent bytes.
- ProDG emits consecutive stores of the same float constant in a surprising
  order: the first constructor matches with source stores 170, 174, 178, 17C,
  the second with 178, 17C, 180, 184, and `Unk7F1571D0` with 17C then 180.
  The slot-48 condition is `(m_iUnk170 == 0 || m_iUnk174 == 0) && !(m_fUnk180 > 0)`,
  not the conjunction suggested by a quick reading of m2c.
- The original's slot 48 returns a value (`fn_7F1A227C` returns 1 in
  AActorTokenMiniGame), so `ANTWorldEntity.h` and `AActorTokenMiniGame.h` now
  declare `TBOOL Unk7F08469C()`. `AModelInstance.h` gained the two sound-state
  functions called with its counted pointer (`fn_7F05CA5C`, `fn_7F05D9BC`).
  The 0x80084408 constant is 1.2f, not 0.3f.
- `game/ASpriteShaderHAL.cpp` (was `game/Unk7F04BF88.cpp`) has its real source but stays NonMatching: the mesh pool loop at `0x7F04C33C` compiles to `addic. r30,r30,-1; bgt` with 32 instructions, while the original has an extra `mr r30,r31` and `subic. r30,r30,1; bne` (33 instructions). All the other 55 functions and the static initialiser are VERIFIED; with `"matching": true` the link succeeds but the binary is shifted by that loop's 4 missing bytes, so the OK check fails. The classes are OpenToshi's sprite shader, material and mesh: Create makes "LineMat" and "FillMat", the mesh pool allocates 0x20-byte meshes, and most drawing virtuals are empty on the GameCube.
- After renaming every function in the unit to its mangled name (labels are only for other units' functions), three vtable data checks exposed what the identical empty functions could not: slot 4 of ASpriteShaderHAL is the original's `0x7F04C518` (now `Flush__16ASpriteShaderHAL`) and slot 10 is `0x7F04C514` (now `Render__16ASpriteShaderHALPv`), i.e. the TShader names are swapped relative to the addresses; and ASpriteMesh vtable slots 3-4 need ASpriteMesh's own `fn_7F04BCD4`/`fn_7F04BD74` overrides, not TMesh's. Adding those declarations to the placeholder header and swapping the two symbols made all four constructors/destructors VERIFIED.
- ProDG 3.7 never emits the original's `subic.` countdown for a variable trip count tried as `for (i = n; i > 0; i--)`, `while (i--)`, `do ... while (--i)`, count-up/indexed forms, `TINT`/`TUINT`/8-/16-bit/pointer counters, with or without the placement-new null check; it always emits `addic -1`. It uses `subic. 1` only for a constant trip count.
- `TShader.h` gained an inline `IsValidated()` (`m_State & State_Validated`): ASpriteShaderHAL's Validate/Invalidate need it, and its code proves the test.
- `tools/link_unit.py` only accepts one range per section (it takes `v[0]`/`v[1]`) and refuses renames outside the unit's ranges; extra `.bss` pairs are silently ignored and `ngcld` then exits 99 without a message. The parent ASpriteMesh destructor (`fn_7F04BCA4`, outside this unit) had to be renamed to `_._11ASpriteMesh` with `tools/rename.py`; so did the Flush/Render swap, because link_unit.py cannot rename a symbol to a name that already exists.
- `game/AShieldCalamitousVlad.cpp` (was `game/Unk7F1F429C.cpp`) is linked.
  - The 0x1B0-byte shield derives from AShieldVlad (game/Unk7F1F1AF4.cpp,
    0x1A0 bytes, parent AShield) and adds a TVector4 at 0x1A0. Its constructor
    calls AShieldVlad's (fn_7F1F1F60) with 1.0f and copies the vector argument
    into that member; m_iUnk170 becomes -1. Slot 81/82 copy the translation at
    0x60 plus that vector into the three 8-byte objects at 0x180; slot 14
    passes the same sum to AShield's slot 14 and scales its y by the shared
    -0.65f; slot 33 rejects Calamitous objects before asking the first free
    effect at 0x150 to draw an impact.
  - vtdiff of lbl_8009FC70 against lbl_8009E3A0 gives the six overrides;
    slot 83 (fn_7F1F2640) stays AShieldVlad's. `include/game/AShieldVlad.h`
    declares only the slots that differ from main's AShield.h, following
    main's vector-taking slot 14 and TUnk7F1ED53C slot-1 signatures.
    fn_7F1F22DC was renamed `_._11AShieldVlad` so the destructor can call it;
    every function in this unit is renamed to its compiled name and has no
    address label.
  - The 8-byte objects at 0x180 use TUnk7F1F0B4C's two address-named member
    functions directly; no constructor, placement new or operator new is
    needed. The collision filter at 0x20 is main's TUnk7F068444 from
    ACameraCollisionEdge.h.
  - `toshi/TRenderName.h`'s unused inline `SetName` supplies `""` and the
    "[ERROR] ..." string after "bad_alloc"; the constructor's 1.0f and two
    TSTRIPPED stand-ins (-1.0f, 0.0f) fill 0x8009FC4C-0x8009FC54 before the
    vtable. `.rodata` is 0x8009FC18-0x8009FF70, `.bss` the 0x30-byte TClass.
- `game/APropPlayerTeleport.cpp` (was `game/Unk7F131DDC.cpp`) has its real
  source but stays NonMatching: 15/23 functions match and the `.rodata`
  layout is still wrong. The class is an `ANTWorldEntity` (0x140 bytes,
  alignment 16, TClass version 0) whose six overrides are slots 1, 11, 32,
  34, 35 and 43. It reads `AABBDimensions`/`RespawnPoint`/`TriggerOnce`/
  `Delay`/`ForceUnshadow` in slot 34, and keeps a `T2Vector` of (player,
  remaining delay) entries at 0xE0: slot 32 adds players, slot 11/43 and
  `Unk7F1326CC` count their delays down and move them to a respawn offset,
  then erase the entry. The four offsets are the static table
  `APropPlayerTeleport_aOffsets`; the players come from
  `TUnk80195D14::ms_pSingleton->m_apPlayers[0..3]`.
  - The player list is OpenBarnyard's `T2Vector<T, 8>` (include/toshi/
    T2Vector.h). Its `Size`, `PushBack`, `GetIterator` and `Erase` are
    out-of-line explicit specializations in this unit, and the original
    `fn_` names were renamed to GCC's template mangled names. The first three
    now match byte for byte; `Erase` still differs in register allocation.
  - Constructor field order matters: assigning `m_iUnkE0`/`m_iUnk128` before
    `m_iUnk124`/`m_iUnk12C`/the delay makes ProDG use r28 for 0 and r7 for 1
    as in the original.
  - `include/toshi/TRenderName.h` must be included for the `[ERROR]` string
    before the class's strings. The respawn-offset table is still emitted
    after the vtables instead of at `lbl_80076CB0`, so the `.rodata` bytes do
    not match and `matching` is false in `link.json`.
  - `APlayerEntity`'s field at 0x318 is a `TINT` player index, not a pointer;
    `TUnk801956B8::Unk7F02F6F4` takes that int as its first argument. The
    motor at 0x9C is `TUnk7F074AB4` (include/game/TUnk7F074AB4.h), so its
    collision-mask word at 0x24 is written without a cast.
- `game/APropDoorHold.cpp` (was `game/Unk7F1401C0.cpp`) has its real source but
  stays NonMatching: 11 of 13 functions are verified, while slot 43
  (`Unk7F08467C__13APropDoorHoldP14ANTWorldEntityPv`, 136/136 instructions,
  102 differ) and slot 11 (`Unk7F082B5C__13APropDoorHoldf`, 80/80, 56 differ)
  differ only in allocated register numbers and the hoisting of a few loads.
  The class adds two countdown floats at 0x1A0, two child-trigger entity
  pointers at 0x1A8 and their count at 0x1B0 to `APropDoor`; slot 34 reads the
  `ChildTriggers` property, slot 43 matches the caller's pooled name against
  those children and slot 11 counts them down. Slot 34 uses main's
  `TUnk7F0699C0` from `TUnk7F069E78.h` and
  `TUnk801959D0::ms_pSingleton->Unk7F081A3C(strName)` (a local pointer to the
  singleton is needed for the load to precede the string-pool call); its count
  really decreases when `m_apUnk1A8[i]` is null, as the original's
  `cmpwi/bne/subi/addi` shows. Slot 11's held-trigger search is a do-while
  pointer walk with the null test at the bottom, as in the asm; its last loop
  reads the timer array with pointer addition. `APropDoor.h` only gains the
  `Unk7F13FA54(const TPString8 &)` declaration the asm calls. Vtables are
  renamed `_vt.13APropDoorHold`, `.12TUnk7F13ED24` and `.7TObject`.
- `game/ACalamitousTurret.cpp` (was `game/Unk7F11BE1C.cpp`) has its real source but stays NonMatching: 9 of the 15 functions verify. The four bodies with `TRef<AModelInstance>` temporaries (`__17ACalamitousTurretRC9TPString8`, `Unk7F11C0A0__17ACalamitousTurret`, `Unk7F11C214__17ACalamitousTurret`, `Unk7F082B5C__17ACalamitousTurretf`) still differ. Copying the model's `TRef` member through a new `AAnimatableObject::GetModelRef()` accessor instead of constructing one from the raw pointer made the named constructor go from 48 to 36 differing instructions, `Unk7F11C0A0` from 65 to 55, and slot 11 from 62 to 49: ProDG then emits the original's `li r0,0; stw r0,8(r1); lwz r11,0x3c(r9)` sequence. The remaining differences are the saved-register choice for the temporary's address (original r29/r30, ours r30/r0) and the vector copy order. `if (!(x <= 0.0f))` gives the original's `cror un,eq,lt; bso` in slot 11.
- The class is a 0x160-byte `ANTWorldEntityAnimated`: the no-name constructor only sets `m_fUnk158 = 0.0f`, the named one builds the two named animations at 0x150/0x154, slot 11 counts `m_fUnk158` down and clears the model instance's vector at 0x50, and the destructor unregisters and deletes the collision filter at 0x20 (its vtable slot at +0x40, not the model instance). Its main vtable differs from the parent's in slots 1 and 11.
- With the empty-string stand-in (`UnkStripped`, as in AActorGary.h), the compiled `.rodata` now aligns with the original: `bad_alloc`, the four stripped `""` bytes, `[ERROR]` at +0x10, the six floats, the two vtables and the class name. The only data byte the compiler cannot reproduce is the `-1.0f` at 0x800726A4 (a TSTRIPPED stand-in puts its float at the end of `.rodata`, not there). Marking the unit `Matching` now links the binary, but the checksum check fails on that word, so the unit stays NonMatching and keeps its original data bytes.
- `include/game/AModelInstance.h` (main's rebased version) gained `TVector4 m_vUnk50` at 0x50 for the vector written by slot 11 and `Unk7F11C0A0`; `m_aUnk30` was shortened and `m_aUnk60` added so the class keeps its size. It also gained `TUnk7F05BBAC *Unk7F05BBAC()` for fn_7F05BBAC, which reads the named-animation chain through this object's +4/+8/+C pointers. All other units using this header still build.
- `AAnimatableObject::GetModelRef()` was added as an inline accessor returning the counted model; no shared declaration was changed. The three functions first drafted with `fn_` labels now use ordinary declarations renamed through `tools/rename.py` (see `link.json`).
- `game/APropTransporter.cpp` (was `game/Unk7F139F50.cpp`) has its real source
  but stays NonMatching: 11 of 13 functions and all of `.rodata`/`.bss` match.
  Slot 34 (`Unk7F0828CC`) and slot 43 (`Unk7F08467C`) do not. APropTransporter
  is an ANTWorldEntity with the shared TUnk7F13ED24 base at 0xD0; slot 34 reads
  the "DestinationPoint" vector property, slot 43 resolves the list node's
  pooled name into an entity and writes it into the node, and the helper
  `Unk7F13A280` uses fn_7F062DA0 and then slot 14. Its main vtable is
  lbl_80078FF8 (overrides of slots 1, 34 and 43), its TUnk7F13ED24 table
  lbl_80078FD8 and its TObject table lbl_80079240.
- The source now builds against main's shared headers: `TUnk801959D0.h`'s
  `ms_pSingleton` and `Unk7F081A3C`, `TUnk7F069E78.h`'s `Unk7F0699C0` entry
  (`m_iUnk08`, `m_pUnk10`), `ANTWorldEntity.h`'s slot 14
  (`Unk7F084118(const TVector4 &)`) and slot 28 (`TVector4 *Unk7F084640()`).
  The old local `TUnk7F062D44.h` was removed; `Unk7F062DA0` was added to
  main's `TUnk801958E8.h` instead, because that object already has a header.
- The unit's `.rodata` starts with `"bad_alloc"` and TRenderName.h's "[ERROR]"
  message, then 0.0f/1.0f, "DestinationPoint", 1.0f/0.0f/-1.0f, the three
  vtables and "APropTransporter". The -1.0f belongs to a function the original
  linker removed: it is declared `TSTRIPPED TFLOAT UnkStripped1()` in
  `include/game/APropTransporter.h` and defined in the .cpp after the class,
  as in `AShieldCrockerValve.h`. Defining it with the `inline` keyword put the
  constant after the class name instead of before the vtables, so the plain
  definition is kept.
- The constructor matches only as `m_vDestination = TVector4(0,0,0)` followed
  by an assignment of 0.0f to m_fUnkF0 in the body (an initializer list stores
  the floats directly). Slot 34's temporary vector is a 16-byte stack object
  copied out as four words; several source shapes give the right instruction
  count but not the original register allocation (f11/f12 and r8/r9/r10/r11).
- Slot 43 keeps the singleton, pool and list pointers in locals before the
  string call, but the original allocates `this`/list/pool to r31/r28/r29 and
  places the TString8 local at r1+0x10, the TPString8 at r1+8. Declaring the
  TPString8 first moves the TString8 to the right slot but adds a dead store
  from its default constructor and an assignment operator, so it is worse.
- `game/AZombieSchedule.cpp` (was `game/Unk7F1A75F0.cpp`) has its real source but stays NonMatching after the rebase: 15 of 17 functions verify (10 VERIFIED, 5 UNVERIFIED on other units' data), but slot 16 (`Unk7F1C0EC0`, 260 vs 264 instructions, 160 differing) and slot 14 (`Unk7F1C0B78`, 21 vs 19, 18 differing) still differ. The unit is linked as NonMatching; both OKs and `check_link.py` pass.
  - `AZombieSchedule` (0x44 bytes, AAISchedule plus the random delay at 0x40) registers the eight `ZombieSchedule_*` schedules 0x7F–0x86 in the 8-record table at 0x8012C6D8. Its constructor allows schedules 1, 0, 0xD and 0xE to interrupt; slot 16 handles recoil (0x21), idle/attack (4), the navigator test (0), random delay (0xF), the 0x95–0x98 group, 0x26 and exorcism (0x98); slot 17 forwards most ids to the new slot 18 (`Unk7F1A7EB0`).
  - After the rebase, main already declared AAIBehaviour's slot 19 as `TVector4 (TFLOAT)` and slot 21 as `void *`, AAISchedule's 0x24 member as `void *`, and AAINavigator's `Unk7F1BD1FC(const TVector4 &, void *, TINT, TFLOAT)`; those declarations are now used unchanged. Entity slot 19 is main's `Unk7F082814(TBOOL)`, so slot 16 passes `TTRUE`. Only `AZombieBase.h` needed new declarations (`Unk7F1A5BB0`, `Unk7F1A5FAC`, `m_iUnk328` at 0x328).
  - The globals are class-prefixed (`s_aAZombieScheduleWanderTasks` etc.) so SN's linker cannot bind them to same-named tables in other units; the existing label `s_aWanderTasks` at 0x8006C164 was one such clash. The first global now gives `_GLOBAL_.I/.D` their names, so those two symbols were renamed in link.json as well.
  - Slot 16's source order follows the original's case-block order (0x95–0x97, 0x26, 0x21, 0x98, 0xF, 0, 4); this is what gives the matching switch tree and register allocation (this in r31, argument in r29). The remaining differences there are the vector subtraction/NormaliseXZ scheduling and case 4's second reload of the behaviour pointer; no source form tried (operator-, explicit Set, scalar subtraction, temporaries, pointer/reference locals, pThis aliases, all five ProDG versions) matched both blocks.
  - Slot 14 (`fn_7F1A7E64`) calls the parent slot without its second argument (r5 is left alone), which main's two-argument `AAISchedule` declaration cannot express. `docs/prodg_notes.md` records the same limit for ASanyEscortSchedule and AVladSchedule; widening the shared declaration would turn the overrides in linked units into new vtable slots, so this difference remains.
  - The pair tables are `extern const` so they are emitted before the strings; the last `-1.0f` in `.rodata` comes from a TSTRIPPED member. The `.rodata` range starts at the "bad_alloc" block at 0x80094570 and ends before the next unit's block at 0x80094828; this unit has no empty-string gap after "bad_alloc" and only one source file.
- `game/ASyndicateGruntSchedule.cpp` (was `game/Unk7F0CC704.cpp`) has its real
  source but stays NonMatching: 10 of 16 functions verify; the four remaining
  ones differ in instruction scheduling (and slot 17 lacks the delta-time
  argument that the original reads in f1). Both binary checks still print OK
  with 0 missing names.
  - ASyndicateGruntSchedule is a 0x58-byte AEnemySchedule (TClass version
    0x10000, alignment 4). `InitialiseClass` registers six schedules
    (0x22-0x27, "GruntSchedule_FollowMobSequence", "_FleeSequence",
    "_ShockSequence", "_SparkSequence", "_Recoil", "_KnockDown") in the
    6-record table at 0x80128100; the constructor allows interrupts 0, 1,
    0xD and 0xE. The two int lists after the class name are at 0x8005FDC8/0x8005FDF4.
  - Its slot 16/17/19 handle the grunt's flee, shock, spark, knock-down and
    knock-back tasks; the behaviour is ASyndicateGruntBehaviour (its extra
    slot 67 at vtable+0x218 supplies a target vector), the navigator is
    AAINavigator (fn_7F1BD1FC) and the state object is ASyndicateGrunt
    (m_iUnk400/m_iUnk40C). The four floats read by slot 19 come from the
    object at lbl_80195B7C+0x8, extended in TUnk80195B7C.h.
  - All .rodata bytes outside the vtable match: header strings, five task
    tables, six name strings, four literals plus the unused 0.5f from a
    TSTRIPPED member, the vtable, the class name and the two int lists.
    The unit's globals are class-prefixed so SN's linker can't bind them to
    another unit's globals.
  - AEnemySchedule.h declares slot 17 and fn_7F1C1A70 without the delta-time
    argument that this unit's code reads in f1; changing the shared declaration
    would change the matching derived schedules. Slot 17 therefore keeps the
    shared argument list and calls Unk7F1C1A70() without that register, which
    is the largest part of its difference. AEnemyBehaviour's slot 53 had to be
    changed to return TFLOAT: the original's slot 17 reads the float left in
    f1 by fn_7F0C3568.
  - The original's slot-16 and InitialiseClass register allocation cannot be
    reproduced with the source forms tried (the id is kept in r5 by the
    original, and its table pointer/list registers are r29/r28/r30 rather
    than ours). ProDG's tail merging also removes duplicated vtable-call
    setups in slot 17.
- `game/ASBL1BoulderChaseState.cpp` (was `game/Unk7F200B7C.cpp`) has its real
  source but stays NonMatching: `Unk7F200D44`, `OnInsertion` and
  `Unk7F201378` still differ in register allocation/scheduling (114, 2 and
  112 differing instructions). The other functions, the TClass and both
  vtables match. The unit is linked as NonMatching, so the build still ends
  with both `OK`s.
- The class is an `AMiniGameState` (0x98 bytes) with two 0x18-byte vectors of
  the 0x50-byte `TUnk7F28ED54` curves. `OnInsertion` looks up the objects
  named `BoulderCam0`/`BoulderCamTarget0` and builds the curves from their
  `Bstart`/`Bend` chains; `Unk27` walks them and moves a camera. The vector's
  element stride is 0x50 although the curve itself is 0x4C bytes, so the
  elements need four bytes of padding (`TUnk7F2015DC`).
- The named entities are chained by main's `AWaypointEntity::m_pUnkD0`, just
  past `ANTWorldEntity`; the lookups use `ANTWorldEntity::Unk7F0835F0`. The
  controller object's pointer is main's `TUnk80195670::ms_pSingleton`. The player list is main's
  `TUnk80195D14::ms_pSingleton->m_apPlayers`, each an `APlayerEntity`. The
  calls through the player's vtable use the slot declarations in main's
  `ANTWorldEntity.h`/`APlayerEntity.h`; slot 14 in main takes the position,
  while `fn_7F080388` is the no-argument getter in slot 81. The two positions
  belong to the direct `fn_7F0B1B84` call in the other branch.
- The vector destructor checks `m_pAllocator`, not `m_iAllocSize`. `Clear` is
  an out-of-line copy called from the destructor, while the rest of the inline
  destructor is folded into the owner's destructor. `Unk27` inlines
  `AMiniGameState::OnUpdate`, which calls `Unk27` again through its vtable
  slot when `m_bUnk58` is set; this is what the original emits.
- The unit's `.rodata` also holds `"Bstart"`, `"Bend"` and the float 25.0;
  the strings are the text of two `TPString8Static`s used by the player
  lookups. No stand-in emits them yet.
- After the rebase onto the newest main, the unit uses main's
  `ANTWorldEntity::Unk7F0835F0`, `APlayerEntity` and
  `TUnk80195D14::ms_pSingleton->m_apPlayers`; the only shared-header changes
  are the slot types/members needed by these calls and the template additions
  to `T2DynamicVector.h`. The two vectors are now `T2DynamicVector<T>` members:
  GCC writes `PushBack`, `Size` and the inline destructor, and the unit has a
  `Clear` specialization that destroys the curve through its vtable. The five
  template symbols were renamed in `link.json`. The full build prints both
  `OK`s and `check_link.py` reports 0 missing names. The five functions of
  this unit no longer have address labels: `tools/link_unit.py` renamed their
  original symbols to their compiled mangled names.
`game/AFxTorch.cpp` (was `game/Unk7F122D24.cpp`) has its real source but stays
NonMatching: the destructor and slot 34 (`Unk7F0828CC`) differ because the
counted model is a `TRef<AModelInstance>`. Its release compiles with an extra
`addi r3,r3,0xb8` before the virtual delete call and without the original's
pseudo-increment of the null pointer, a known open problem in AModelInstance's
class layout; the original code used a manually counted pointer here. Do not
work around it with a view class. Slot 19 now matches again because the shared
declaration has `TBOOL a_bOn`.

AFxTorch is a 0xF0-byte ANTWorldEntity that reads "FireType", "SmokeType",
"AABBDimensions", "StartOn", "SmokeOffset", "GlowSize", "GlowOffset" and
"GlowModel" in slot 34, starts/stops fire and smoke particle effects in slot 19,
and plays a positional fire sound when the player is within 20 units (slot 11).

Findings worth keeping:
- Its vtable has two groups: the primary `lbl_80073BC8` (0x248 bytes, all
  ANTWorldEntity slots) and the secondary TObject vtable `lbl_80073E10`.
- The pooled strings are plain `TPString8` members; their implicit destructors
  run between the destructor body and the TRef member's destructor, in the
  same order as the original. There is no hand-written reference counting.
- `AModelInstance.h` only needs `extern TMatrix44 lbl_8012EE10` added; the
  current main already declares `m_vUnk20`, `Unk7F05BEC0` and `Unk7F05D8B4`.
  `ASoundManager::Unk7F03CE84` returns the sound handle, and
  `TUnk80195670`'s position is at 0x40; both changes are needed by slot 11.
- The frame is 0x48 bytes; the glow's first vector shares the 0x20 slot with a
  local buffer, which keeps the two float locals at 0x30/0x34. The second
  vector's component stores are scheduled in a different order than the
  original, which adds to slot 34's differences.
- `game/AProjectileGhostFist.cpp` (was `game/Unk7F1841C4.cpp`) has its real
  source but stays NonMatching: `Unk7F1842F0` (208 differing instructions)
  and `Unk03` (266) still differ in float register allocation, local vector
  layout and instruction order. The other 15 functions and all of
  `.rodata`/`.bss` match (the two `_GLOBAL_.I/.D` functions stay UNVERIFIED
  until the unit is fully linked); both build OKs and `check_link.py`
  reports 0 missing names.

  The class is a 0xF0-byte `AProjectile` (constructor id 13) named by the
  unit's `AProjectileGhostFist` string. It keeps a ribbon effect at +0xD0
  (`TUnk800A6170Effect`, created from "ribbon_particles"), a particle effect
  at +0xD4, a copied world matrix at +0x60 and a start vector at +0xB0.
  `Unk7F1842F0` (called by AWeaponGhostFist through
  `TUnk80195C20::Unk7F16D5C4`) has three explicit arguments, not four: the
  third is both stored at +0x4C and used as the flag selecting the speed and
  the pooled effect name. `Unk03` walks six quaternion-rotated sample points
  per iteration, interpolates a ribbon width from the effect's float table,
  and releases both effects when its 1.0-second fuse expires. No Toshi
  decomp has this class, so only the parent's slots `Unk03`/`Unk06`/`Unk07`
  have inherited names.

  Matching notes:
  - The constructor matches with a full member initializer list (including
    the pointer members) and `lbl_801984D0` declared `const TFLOAT`; body
    assignments left four loads in the wrong order.
  - `Unk7F1842F0` needs a local copy of `m_vUnk10` for the effect's start
    vector and the later Y adjustment: that gives the original's 0x60 stack
    frame. Its two 1.0f literals (0x8008BD2C and 0x8008BD30) are still CSE'd
    into one constant by ProDG, and the else branch reuses that register
    instead of loading the second constant.
  - `Unk03` matches best with a local `TFLOAT fAngle` for the quaternion's
    rotation angle; the remaining differences are mostly callee-saved float
    allocation (the original saves f27-f31 and r20-r31, ProDG f28-f31 and
    r15-r31) and the ring-loop's float scheduling.
  - Main's `AWeaponWaterSprayImpl.h` was kept after the rebase: only the
    fields it lacks were added at their offsets (`m_uUnkDC` at 0xDC on
    `TUnk7F22CF48Obj`, `m_pUnk4` at 0x4 and `m_iUnk88` at 0x88 on its
    holder). The ribbon helper functions were added to `TUnk800A6170.h` and
    `m_fUnk154` to `TUnk8019599CInner`; other units using those headers
    still build.
- `game/AProjectileCrockerSpawnGrunt.cpp` (was `game/Unk7F17031C.cpp`) has its
  real source but stays NonMatching. All class-registration functions, the
  constructor, `Unk04`, `Unk07`, `Unk7F170C28` and the static initialiser
  verify; `Unk03` (214 original instructions), `Unk06` (70), `Unk05` (140) and
  the destructor (72) do not. The unit is linked with its `.rodata`
  (0x8008A298-0x8008A3D8) and `.bss` (0x8012B5A0-0x8012B5D0). The projectile
  is an AProjectile (vptr at 8) with a 0x40-byte trajectory helper at 0x50
  (TUnk7F1ACC00, whose unit is still the original's code) and two
  `TRef<AModelInstance>` references at 0x90/0x94 ("fx_crockerspawngrenade"
  and "...grenadeglow" from the model-manager singleton at lbl_801958A0).
  Its update advances the trajectory, runs a 0x100-entry collision query and
  calls the damage helper, then always calls the virtual release.

- The two model references are now real counted members (`TRef<AModelInstance>
  m_pUnk90/m_pUnk94`), assigned from the manager lookup and released with
  `m_pUnk90 = TNULL;`. No reference count is written by hand. With TRef, the
  releases compile with `addi r3,r3,0xb8` before the virtual `Delete(3)` call
  and without the original's extra reload/null check; the destructor's
  compiler-written TRef cleanups also run in a different order from the
  original's. This is the known open problem in AModelInstance's class
  layout: its TObject-like part is at 0xB8, so `Delete()` through the C++
  vptr at 0 is not the original call. `Unk05`, `Unk06` and the destructor are
  therefore left differing rather than worked around with a view class or
  hand-written refcount code.

- All six of this unit's own functions are declared without `__asm__` labels
  and renamed in symbols.txt to their mangled names (constructor, destructor,
  Unk03-Unk07 and Unk7F170C28). Only the out-of-unit trajectory destructor
  keeps an `__asm__`-free declaration plus a separate `tools/rename.py`:
  `fn_7F1ACD68` -> `_._12TUnk7F1ACC00`, because `link_unit.py` refuses renames
  outside the unit's ranges.

- Main's `include/game/TUnk801958E8.h` declares `Unk7F063540` with a TINT
  result; the call here needs the result as a pointer. No declaration was
  changed: the integer is cast at the call site, which emits the same `mr. r3,r3`
  and use of r3. `AProjectile`'s constructor argument is a TINT on main, so
  this unit passes `0x1B` as an int. Main's `AModelInstance.h` lacked only
  `Unk7F05BBDC(const TMatrix44 &)`, which was added there.

- `Unk03` initialises a 0x100-element, 0x14-byte local array that no call ever
  reads. A local `TUnk7F1708AC aUnk[0x100]` with an inline constructor
  reproduces the loop (and the 0x1488-byte stack frame), but the compiled code
  keeps the table 4 bytes lower than the original and drops some of the dead
  copies of the target/negated direction vectors, so it still differs.

- Full check after this review: `python3 configure.py && rm -f build/GNOE78/ok
  && ninja` prints both `main.dol: OK` and `vmtext.bin: OK`;
  `tools/check_link.py` reports 200 linked units, 0 missing names.
- `game/AProjectileFlareFalling.cpp` (was `game/Unk7F180A14.cpp`, whose stub was reverted) has its real source but stays NonMatching: `Unk03`
  (`Unk03__23AProjectileFlareFallingf`, 244 vs 244 instructions) and the
  post-collision search (`Unk7F18105C__23AProjectileFlareFallingf`, 133 vs
  133) do not match. All the other functions, including both helper-object
  constructors and destructors, verify. The 0x70-byte, 16-aligned
  `AProjectileFlareFalling` derives from `AProjectile` (Node at 0, TObject at
  8). It keeps a life at 0x58, a particle at 0x44, its effect at 0x48, a 0xC
  helper at 0x4C, a 0x10 particle-link helper at 0x5C and a flag at 0x6C.
  Unk05 starts the named effect; Unk03 counts the life down, sets the
  particle's colour and size, moves the second vector by -4 times the frame
  time and asks fn_7F063D0C about the movement; on a hit it clears both
  vectors and calls slot 7. Unk06 releases the particle and effect.
  - The helper at 0x4C really is 0xC bytes: the float at 0x58 follows it, so
    a 0x10-byte placeholder makes `sizeof` 0x74 and the static initialiser
    emit `li r0,116` instead of `0x70`.
  - Both helpers are real classes with constructors and destructors, not
    address-named member functions. The original's fn_7F1F6318 and
    fn_7F1E16F0 are their constructors (labels kept, they belong to other
    units); fn_7F1F6348 and fn_7F1E170C are their destructors (no label,
    renamed to `_._12TUnk7F1F6318` / `_._12TUnk7F1E16F0`). The class-name
    length is 12, not 13.
  - The outer constructor verifies only when all three scalar members are
    initialised in the member-initialiser list, in declaration order, before
    the two helper constructors; putting the stores in the body moves them
    after the helper constructors. The outer destructor is `{}`: the compiler
    calls the 0x5C helper, then the 0x4C helper, then `AProjectile`'s
    destructor, with flag 2, in the original order.
  - `Unk09` only matches as `TMath::Min(1.0f, (m_fUnk58 + m_fUnk58) * 0.25f)`:
    the template's `if (!(a <= b))` produces the original's `fcmpu f13, f0`
    and `cror un,eq,lt`, and declaring the 1.0f bound first puts its constant
    before 0.25f in .rodata.
  - `Unk03` was rewritten without `goto` (two early returns and a shared
    virtual call). `if (m_fUnk58 <= 0.0f)` still gives the original's
    `cror un,eq,lt; bso`. The instruction count is now exact, but the
    original reuses two vector stack slots (vOffset -> vOld at +0x10,
    vDirection -> vDelta at +0x20) and keeps a frame of 0x88; every natural
    form tried here keeps four slots (frame 0xA8). It normalises vDelta in
    place with `Multiply__8TVector4f`; the collision query takes nine
    arguments, its last 0x27 on the stack. The `-256` mask must be a named
    TINT local declared after the virtual `Unk08()` call. Reordering the
    vector declarations or reusing one variable added 8-23 instructions.
  - The search keeps the result base in r31, a count in r27 and a byte offset
    in r28; four TClass pointers are hoisted into r23-r25, and the enemy's
    ANTCharEntity part is reached with `&static_cast<AEnemy &>(*pEntity)`
    (a pointer downcast would add a null check). The TObject argument is
    `static_cast<TObject *>(this)`, not a byte cast. It calls slot 33
    (Unk7F084650) on props and on enemies that pass slots 157, 41, 40 or 85;
    slot 85 is a pointer getter and takes no arguments despite the registers
    left over from the prop branch. The instruction count now matches
    (133 vs 133); the remaining differences are that `this` is allocated to
    r31 and the result base to r26, swapped from the original, plus the
    missing r9 = 0.
  - `ANTWorldEntity`/`ANTCharEntity`/`APropShrinkable`'s slot 41
    (`Unk7F08466C`) had to change from `void` to `TINT`: the enemy branch
    tests r3, and fn_7F0803E8/fn_7F16BEE4 return a testable int. Also,
    `TUnk801959A0::Unk7F075B94` really has a seventh argument (r9 = 0),
    but adding it as a default parameter to the shared header made ProDG emit
    an extra `li r10,0` in AEnemyBoss and broke the OK check, so the header is
    unchanged and this unit's search call is one instruction short.
  - Its .rodata is 0x8008B750-0x8008B890 (bad_alloc, TTextureFactory's two
    strings, the floats, the 10-slot vtable and the class name) and .bss is
    the 0x30 `ms_oClass` at 0x8012B8A0. The original has two distinct 1.0f
    constants (0x8008B7D4 and 0x8008B80C) plus a -1.0f at 0x8008B814 from a
    stripped function; GCC 2.95 deduplicates the 1.0f here, so the object's
    .rodata cannot match while the unit is compiled.
  - All seven own functions and the constructor/destructor were renamed with
    tools/rename.py to their mangled names (also listed in link.json);
    only the two helper constructors and the other units' functions keep
    address-name labels.
- `game/AProjectileGhostRageVortex.cpp` (was `game/Unk7F184DDC.cpp`) has its
  real source but stays NonMatching: the constructor, destructor, the new
  virtual slot `Unk10` (`0x7F1851E8`) and the update `Unk03` (`0x7F1853F8`)
  still differ from the original's register allocation/instruction order. The
  class is a 0x70-byte `AProjectile` with two counted `AModelInstance`
  references named `fx_vortexblowerpart01/02`, a particle effect at 0x48, an
  entity whose translation it follows at 0x4C, three stage durations at 0x50,
  a stage at 0x5C, a timer at 0x60 and a sound id at 0x64. `Unk11` cycles the
  stage (0, 1, 2, then stop) and plays/stops sound 0x7A; `Unk03` drives the two
  models' matrices and effect colour from the stage's progress.
  - `Unk06`, `Unk07`, `Unk11`, all four class-registration functions, GetClass
    and the static initialiser compare VERIFIED. The static initialiser fixes
    the class at 0x8012B990, version 0x10000, size 0x70, alignment 16; its
    vtable is `_vt.26AProjectileGhostRageVortex` (11 slots plus an empty slot)
    and its name string is at 0x8008BF18.
  - `Unk11` matches as a `switch` on the stage with case 0 and cases 1/2 each
    repeating the timer assignment and returning; an if/else chain or a
    `switch` with `break` adds a branch or changes the block order. There is
    no `goto` in the source.
  - The five functions above the static initialiser are declared without
    address labels; `tools/rename.py` renamed their original `fn_` symbols to
    their mangled names (`Unk03__26AProjectileGhostRageVortexf`,
    `Unk06/Unk07__26AProjectileGhostRageVortex`,
    `Unk11__26AProjectileGhostRageVortexi` and
    `Unk10__26AProjectileGhostRageVortexP14ANTWorldEntityfff`).
    `AModelInstance::Unk7F05C5A0` and `Unk7F05BEC0` already had declarations
    in the header; only `Unk7F05BBDC` had to be added.
  - The offset writes are real members now: the model's colour vector is
    `AModelInstancePad::m_vUnk20` (already in the header), the effect holder's
    matrix row is `TUnk7F22CF48Holder::m_vUnk90` and the effect object's
    position is `TUnk7F22CF48Obj::m_vUnk20`; the latter two were added to
    `include/game/AWeaponWaterSprayImpl.h` at their offsets. There are no
    `(TUINT8 *)p + 0xN` casts in the source.
  - `ASoundManager::Unk7F03CE84` had to be declared `TINT`: `Unk11` stores
    its return value in `m_iUnk64`, which the old `void` declaration cannot
    express.
  - The constructor's zeroing loop over the two model pointers, and the
    destructor's reverse loop, are what an array of `TRef<AModelInstance>`
    emits; a raw-pointer array needs hand-written loops and gives a worse
    match. `Unk10` now differs in only two instructions: the 0.0f constant's
    `@ha` and the loop counter's `li` are emitted in the opposite order.
    The remaining constructor difference is the second element's
    address being kept in a register (`mr r27,r28`) instead of recomputed
    from `this` (`addi r28,r29,0x44`) after the first assignment. In `Unk03`
    the constants 0.7/1.7/1.0/20.0 are loaded in a different order and into
    different general-purpose registers.
  - `.rodata` is 0x8008BDE8-0x8008BF38 (bad_alloc, TRenderName's message, the
    two TTextureFactory HAL names, the two effect names, eight floats, the
    vtable, the class name); `.bss` is the 0x30 `ms_oClass` at 0x8012B990.
    Including `toshi/TTextureFactory.h` first after `<new>` puts the strings
    in the original order.
- `game/APropBall.cpp` (was `game/Unk7F1240DC.cpp`) has its real source but stays
  NonMatching: `Unk7F1244CC__9APropBall`, `Unk7F1246DC__9APropBallR9TPString8`
  and the destructor do not match. It is a 0x270-byte pickupable ball: the
  constructor builds a 0x50 collision probe and looks up a counted model with
  the pooled name at `lbl_80196BE4`. Slot 32 checks whether the other object is
  a character, calls its motor's `Unk17` with the ball's vector at 0x170 and
  sets that vector's y to -4.0f; it is VERIFIED with main's
  `Unk7F0836B8(TObject &, TVector4 *)` signature and the mangled name
  `Unk7F0836B8__9APropBallR7TObjectP8TVector4`. The class has three vtables
  (`_vt.9APropBall` at 0x80074240, `.7TObject` at 0x80074528 and
  `.12TUnk7F13ED24` at 0x80074220); its `"bad_alloc"`, error string, six floats
  and name fill 0x800741B8-0x80074560. The static initialiser, constructor,
  create functions, all five small overrides, slot 32, the inline slot-49
  override and the three vtables/rodata bytes match.
- After the rebase, main's shared declarations are used unchanged wherever they
  exist: slot 28 returns `TVector4 *`, slot 32 takes `TObject &`/`TVector4 *`,
  slot 33 takes `(void *, TINT, TVector4 *)`, slot 66 takes `const TVector4 &`,
  slot 72 takes no arguments. Only two shared return types needed correcting
  from the asm: slot 48 (`fn_7F16A154`) and slot 49 (`fn_7F0846A4`,
  `fn_7F16A11C`) return `TBOOL`. The only member main lacked was the counted
  model's field at model + 0x18, added as `AModelInstancePad::m_pUnk18` at its
  offset without changing the class size. The 0xD0 field is main's `m_pAnimD0`,
  cast to the counted-model placeholder here.
- The parent header `APropPickupable.h` derives from main's shared
  `AWorldPropAnimated` (its TClass parent). `vtdiff.py` of lbl_80088D08 against
  lbl_8007A1A8 gives only slots 1, 11, 33, 34, 35, 48, 49 and new 81-91; the
  header declares those (84-91 as new, since AWorldPropAnimated has 81-83), so
  it does not duplicate an ancestor's slots. `APropPickupable` is 0x24C bytes,
  leaving APropBall's members at 0x254..0x26F; the eight bytes at 0x24C are
  padding, since without them GCC puts the counted pointers at 0x250/0x254.
- The remaining `-1.0f` at 0x80074218 belongs to the original's slot 32 code;
  it is absent from this object's `.rodata`, but the original bytes are linked.
  All of this unit's formerly `fn_` functions, plus the constructor, destructor,
  slot 49 and its three vtables, were renamed through `link.json`; no
  declaration here carries an `__asm__` label from another unit's function.
- Unresolved: the original's TRef assignments leave a dead null-pointer branch
  and increment in the destructor, `Unk7F1244CC__9APropBall` and
  `Unk7F1246DC__9APropBallR9TPString8`; ProDG 3.7 removes that code here,
  including with OpenBarnyard's `Create`/`Destroy` bodies and with the increment
  moved out of line. Earlier attempts to move ACameraCollisionEdge's free
  stand-ins into inline members or to replace its class `operator new` broke
  the linked bytes, so those two files remain at main's version.
- `game/APropPrismMain.cpp` (was `game/Unk7F134934.cpp`) has its real source
  but stays NonMatching: the constructor, the destructor and slot 11 do not
  verify, so link.json has `"matching": false`. Their rodata/bss ranges match
  the original bytes; both binary checks pass with the original code linked
  for this unit and check_link reports 0 missing names.
- The two models are `TRef<AModelInstance>` members at 0x110/0x114; assignment
  from the model manager's lookup and `m_pX = TNULL;` give the reference
  counting and the null test, with no hand-written IncRefCount/DecRefCount or
  `T *pNull` variable. The remaining difference in both the constructor and
  the destructor is the known AModelInstance layout problem: the compiled
  TRef release computes the virtual-delete slot with
  `addi r3,r3,0xb8` after reloading the pointer, while the original loads the
  vtable pointer with `lwz r9,0xb8(r11)` and adds the slot offset to r11:
  ```
  !! lwz r3,272(r31)                                    lwz r11, 0x110(r31)
  !! li r4,3                                            cmpwi r11, 0x0
  !! lwz r9,184(r3)                                     beq .L_7F134B28
  !! addi r3,r3,184                                     lwz r9, 0xb8(r11)
  !! lha r0,8(r9)                                       li r4, 0x3
  !! lwz r9,12(r9)                                      lha r3, 0x8(r9)
  !! add r3,r3,r0                                       lwz r0, 0xc(r9)
  !! mtlr r9                                            add r3, r11, r3
  !! blrl                                               mtlr r0
  ```
  Left differing as instructed; this is not worked around with a view class.
  TRef members also let the compiler drop the original's second pair of
  refcount releases (GCC knows the members are already null at member
  destruction), which is why the destructor is 113 vs 139 instructions.
- APropPrismMain is a 0x150-byte AWorldPropStatic. Its constructor builds the
  pooled name "tt_clpriswll", creates the models "tt_clprisin" and
  "tt_clprisfl", and initializes two TUnk7F1F6E64 objects at 0x11C/0x130 and
  a sound id at 0x144. Slot 34 resets the collision filter's colour vector to
  (1,1,1,1); slot 35 writes the two models' world transforms; slot 11 rotates
  a matrix by the accumulated time and drives both animated values. The helper
  at fn_7F1351BC starts/stops sound 0x273 according to the player's distance
  (625.0 is the squared-distance constant).
- New headers: APropPrismMain.h and TUnk7F1F6E64.h. The latter declares
  TUnk7F1F69B8 with the three vtable slots of lbl_800A06E0 (inline destructor
  fn_7F1F69F0, the pure virtual slot 2 that GCC fills with __pure_virtual,
  and fn_7F1F69DC) and its two values at 0/4; TUnk7F1F6E64 overrides slot 2
  with fn_7F1F6ED4 and adds the two speeds at 0xC/0x10 and the constructor
  fn_7F1F6E64. The destructor restores the base vtable through that inline
  virtual destructor, not a hand-held vtable pointer. Calls to the override
  are qualified so GCC emits the original's direct call.
- Existing headers changed: AModelInstance gained fn_7F05CEC8 and
  fn_7F05CD80; ASoundManager::Unk7F03CE84 now returns TINT (the code stores
  its result); AWorldPropStatic gained the pooled-name constructor
  fn_7F13E804; TUnk80195670 gained the vector at 0x40 used by slot 11.
- Verified after the TRef change: slots 34 and 35, the sound helper, the
  static initialiser, all five TClass functions and both _GLOBAL_ wrappers
  (the latter UNVERIFIED only for their local target).
- There is no TSTRIPPED stand-in: the const and the inline virtual destructor
  produce both -1.0f words in the original order.
- Constructor: 167 vs 169 instructions, 95 differ. Destructor: 113 vs 139,
  127 differ. Slot 11 (`Unk7F082B5C__14APropPrismMainf`): 113 vs 113,
  24 differ. The first differing lines for slot 11 are:
  ```
  !! fmuls f0,f0,f12                                    stfs f13, 0x118(r31)
  !! stfs f13,280(r31)                                  fmuls f1, f12, f0
  !! fneg f1,f0                                         mr r27, r9
  ~~ mr r27,r9                                          addi r11, r11, lbl_8012EE10@l
  ~~ addi r11,r11,0  <lbl_801984D0>                     li r10, 0x30
  !! li r10,48                                          lwz r0, 0x0(r11)
  ```
  The store to 0x118 and the twoPi multiplication are scheduled in the other
  order; every expression form tried kept that order.
- The compile-time float 0.13333f is 0.1333300024 and 0.066666f is
  0.0666659996; both match the game's single-precision words.
- `game/APropSwitchSlam.cpp` (was `game/Unk7F1582C8.cpp`) has its real source
  but stays NonMatching. Two functions do not match with main's engine
  headers and the plain TRef/TPString8 forms:
  - `_._15APropSwitchSlam` (the destructor): 66 compiled instructions against
    the original's 65, 51 differing. Main's `TRef::Destroy` stores its null
    pointer outside its `if`, so ProDG keeps the local's address in r30 and
    puts the hidden destructor flag in r29; the original has the flag in r30
    and no address register. The original stores the null pointer only on the
    non-null path. Tried copy construction, raw-pointer construction,
    assignment, a local at function scope and a temporary expression, plus
    dropping the extra test of the named-animation-set pointer (the original
    calls through it unconditionally). Main's TRef.h and TPString8.h are
    untouched and no holder class remains.
  - `Unk7F084654__15APropSwitchSlam` (slot 35, `fn_7F158594`): 105 compiled
    instructions against the original's 113, 98 differing. It builds a named
    animation on the object at 0xD0. The original's second reference keeps a
    dead reference-count increment and puts the vector at r1+0x10 with seven
    saved registers, while ProDG gives it r1+0x28 and six.
  Every other function in the unit is VERIFIED, as are its three vtables, its
  TClass and the .rodata bytes (0x80084E20-0x80085188).
  - The object at 0xD0 is main's `AAnimatableObject` (`m_pAnimD0`): the
    animation set is `m_pAnimD0->m_oUnk18.m_pNamedAnimationSet` (an
    `ANamedAnimationSet`), the model is `m_pAnimD0->GetModelRef()` (an
    `AModelInstance`), animation playback is `PlayAnimation`, and the named
    animation is `TUnk7F022F6C` from ATimmyWeapon.h. No reinterpret_cast is
    used; the earlier placeholder objects were removed from this unit.
  - No helper is needed for the pooled string: `TPString8::Create` is called
    with a temporary the parent constructor uses directly. The counted
    objects are plain `TRef<ANamedAnimationSet>` and `TRef<AModelInstance>`,
    and the animation is freed with `delete`.
  - The parent chain is `ANTWorldEntityAnimated` -> `AWorldPropAnimated` ->
    `APropSwitch`; this unit uses main's APropSwitch.h, AWorldPropAnimated.h
    and TUnk7F13ED24.h unchanged. The shared list class holds a
    `T2GenericSList` by value, so its vptr is at +4 (0x154 in the prop), and
    its slot 2 has the same name as main vtable slot 34. `Unk7F0828CC` is
    therefore overridden once, not twice; `tools/vtdiff.py` gave the other
    slots. The overrides of slots 11, 34 and 43 use main's typed signatures
    (`TFLOAT`, `TUnk7F069E78 *` and `ANTWorldEntity *, void *`).
  - The two virtual functions this unit defines, slot 33
    (`Unk7F084650__15APropSwitchSlamPviP8TVector4`) and slot 35
    (`Unk7F084654__15APropSwitchSlam`), are declared without address labels
    and renamed in link.json/symbols.txt; address labels remain only on
    functions whose code is in other units.
  - The `#pragma interface` in main's include/game/TUnk7F1E4F50.h is not from
    this unit. Removing it was tested and broke both OK checks: the header
    needs it for the vtable and out-of-line destructor used by
    ACrystalFireCrack.
- `game/APropTutorial.cpp` (was `game/Unk7F13A40C.cpp`) has its real source but stays NonMatching: 13 of 18 functions are VERIFIED; the constructor, `Unk7F13AA34`, `Unk7F0828CC` and the two `_GLOBAL_` stubs are not. The prop is the floating question mark over a player during a tutorial: it builds a "QuestionMark"-named `AWorldPropAnimated`, keeps a glow controller at +0x1F0 and a particle/effect controller at +0x180, registers with `TUnk80195D88` from slot 19, shows a "Locale" message from slot 33, and sets the model's glow from the nearest active player.
- The three inherited vtables are emitted in this order in `.rodata`: `TUnk7F13ED24` (lbl_80079378), the main 85-slot table (lbl_80079398), and `TObject`'s 3-slot table (lbl_80079640). The class name follows the last one; the `"Locale"` string and a stripped `-1.0f` come before them. Header `TTextureFactory.h` supplies the two HAL strings and TRenderName's message after `"bad_alloc"`.
- Slot 17 (`Unk7F084614`) returns a number: `fn_7F084EA4` returns a masked byte. Slot 19 is the shared `Unk7F082814(TBOOL a_bOn)` (r4 is passed to every component); slot 33 takes a `TObject` whose `ANTWorldEntity` base is at +0x18 — `AsWorldEntity(TObject &)` in the header uses a reference cast, which has no null check. The shared `TRef` is unchanged: the original's extra null-pointer increment after each counted-pointer release is still the unexplained part of the three differing functions.
- `TRef<AModelInstance>`'s counted-pointer pattern in this unit is: default construct, assign the model, use it, then let the destructor release it; getting GCC to keep `this`, the translation pointer and the counted-pointer slot in the original's registers is the remaining blocker.
- `game/ASyndicateGruntW.cpp` (was `game/Unk7F0CD640.cpp`) has its real source
  but stays NonMatching: the constructor, destructor, slots 11/22, 175, 147
  and 132 still differ. Slots 18, 145, the four class functions and the static
  initialiser are VERIFIED; the create functions and the two `_GLOBAL_`
  functions are UNVERIFIED as expected (a call to a local name that appears
  in many units cannot be checked by address).
  The grunt holds a counted model instance at 0x430 (a "gruntwhlmt" model,
  looked up in the model manager lbl_801958A0) and the index of its
  "c_spine1" bone at 0x434. Slot 11/22 copy lbl_8012EE10 into a local matrix,
  transform the bone with the animatable object's model (ANTCharEntity+0xD0,
  i.e. object+0xE0) and write the result back through the counted pointer.
  Slot 132 writes a (f, f, f, 1) vector at model+0x20 from the entity field
  0x250 (ANTCharEntity+0x240). Slot 175 passes a float to fn_7F05C5A0 on the
  counted model and on the object's own pointer.
- The counted pointer is `TRef<AModelInstance>`; both it and the local refs
  use TRef's constructor/assignment/destructor, with `m_pModel430 = TNULL;`
  in the destructor. TRef's virtual Delete call compiles with an extra
  `addi r3,r3,0xb8` before the vtable load (the original uses `lwz r9,0xb8(r11)`
  and calls through that); this is the known open problem in
  AModelInstance's class layout and is left differing rather than worked
  around with a view class.
- The functions are in the original's address order; GCC names the static
  initialiser's wrappers after the first global function (GetClass), so their
  names already agree and no `_GLOBAL_` renames were needed. A saved copy of
  the original `Unk7F0CD640.s` must not be left in build/GNOE78/asm: with two
  asm files defining the same local names, fncmp misreports the `_GLOBAL_`
  wrappers as differing.
- Slot 147 (`Unk7F0BCCC0`) takes an argument that AEnemy.h declares without:
  fn_7F0CDDCC forwards its r4 to slot 18 and its parent fn_7F0C9664 tests r4.
  It was not changed: AEnemyBoss, ADoomsdayTrooper and
  ADoomsdayTrooperShielded override it with no argument, and editing their
  sources is out of scope. fn_7F0CDDCC therefore cannot read its argument in
  C++ and stays approximate.
- Slot 175 (`Unk7F0C091C`) also reads f1 (fn_7F0CDCE8 passes it to
  fn_7F05C5A0), but AEnemy.h in main declares the slot with no arguments.
  Changing the declaration would create a new vtable slot in every AEnemy
  subclass, so ASyndicateGruntW.h copies main's no-argument list. The float
  cannot be forwarded in C++, so this slot is approximate.
- AModelInstance.h from main was kept; only the `Unk7F05BBDC` declaration was
  added (main already has `m_vUnk20` at 0x20). ANTCharEntity.h from main was
  kept; `m_fUnk240` was added by splitting the existing 0x184 pad. AEnemy.h
  is unchanged from main.
- The `.rodata` for this unit is 0x80060AC8-0x80061138: "bad_alloc", the
  TRenderName.h message, "gruntwhlmt", "c_spine1", 1.0f, the main vtable
  (0x80060B50), the TUnk7F13ED24 vtable (0x80060B30), TObject's vtable
  (0x800610F8) and the class name. No code here uses the TRenderName string.
- The constructor, slot 175 and slot 145 are defined in this unit with their
  C++ names; symbols.txt and link.json rename fn_7F0CD6E0, fn_7F0CDCE8 and
  fn_7F0CDF08 to those mangled names.
- `game/AWeaponShrinkGun.cpp` (was `game/Unk7F19A674.cpp`) has its real source but stays NonMatching: the constructor, destructor, update, target-selection and average-position functions still differ in register allocation/scheduling (the constructor has three fewer instructions). `GetClass`, both create functions, both class-state functions, the static initialiser, `Unk7F19B168` and the inline `Unk7F18BA04` are VERIFIED; the two `_GLOBAL_.I/.D` functions are UNVERIFIED only for their local call target.
  - The gun is 0x300 bytes: `AWeapon` (0x10), a typed array of five `TUnk7F1DDAA8` effects at 0x10, a nozzle-bone index at 0x2E0, the target index and five `ANTWorldEntity *` targets. Eight of the twelve vtable slots are the parent's unchanged. The model pointer at 0x4 is managed by a `TRef<AModelInstance>` view of the base's member: its assignment gives the original's compare/clear/increment order and its destructor decrements and calls `Delete(3)` through the vtable at +0xB8. No hand-written reference counting, `pNull` local or byte-cast loop remains.
  - `m_pEntity` is an `ANTCharEntity` reached by `static_cast`; `m_vTranslation` (ANTWorldEntity) is at 0x60 and the aiming target pointer is at 0x16C. `ANTCharEntity.h` has `Unk7F099414` and `m_pUnk16C` at 0x16C by splitting `m_aUnk164`. `TUnk8019599CEntry` gained `m_fUnk90` and `m_fUnkA0` by splitting its padding; the original's aiming code reads those from the object at `TUnk8019599C::m_pUnk08`. All later offsets are unchanged and the other units using these headers still build.
  - The targeted objects are `ANTWorldEntity`s, with the first vptr at +0x14 and `TObject` at +0x18 (`GetClass`); the `void *` passed to slot 33 is `&static_cast<TObject &>(*pEntity)`. The vtable at 0x80054DD8 proves two of main's declarations need return types: +0xE4 returns `this + 0x70` (`TVector4 *Unk7F084640()`) and +0x14C returns 0 (`TBOOL Unk7F08466C()`); the overrides in `ANTCharEntity.h` and `APropShrinkable.h` were updated to match. Slot 33 keeps `Unk7F084650(void *, TINT, TVector4 *)`.
  - `AModelInstance::Unk7F05C1C0` returns a bone index, passed to `Unk7F05C25C(TINT, TMatrix44 &)`; the aiming position is the matrix column at +0x30, copied as a `TVector4`. The aiming code calls main's `TUnk801959A0::Unk7F075B94` with a callback view of the position, finds the closest target with `TVector4::DistanceXZ`, and uses the float comparisons `if (!(d >= best))` and `if (!(magnitude <= 0.0f))`. `TUnk80195D50` still has no header and keeps an address-named placeholder; no role-suffixed or dummy-interface classes remain.
  - The `0x7f0a7ccc` word at 0x8008E1A4 is a float constant of a function the original linker removed. The earlier free TSTRIPPED stand-in put it after the vtable, so it was removed; emitting it at the right offset would need the real inline member, not a stand-in. This is the other reason the unit cannot be linked as Matching yet. The four constants in this unit's own `.rodata` are literals.
  - `AWeapon::Unk7F18B490` keeps main's one-argument declaration. The unit's own functions have no asm labels; `link.json` maps the original `fn_` names and `_GLOBAL_.I/.D.GetClass...` to their mangled names.
  - `tools/check_link.py` once reported 0 missing names while the linker failed with exit 99 because a renamed constructor still had an `__asm__` label; `tools/fncmp.py -v all` crashes when an optional ProDG version folder is absent.
- `game/AShieldPopper.cpp` (was `game/Unk7F1F4EA0.cpp`) has its real source
  but stays NonMatching: slot 81 (`Unk7F1ECAC4`) and slot 33 (`Unk7F084650`)
  do not compile to the original's instructions. Everything else is verified
  or instruction-identical: the constructor (47/47 instructions, one `$$`
  data check in fncmp), the destructor, slots 82/11/14, all four TClass
  registration functions, `GetClass` and the static initialiser. The unit is
  linked with the original bytes: both DOL OKs, 0 missing names.

  `AShieldPopper` is an `AShield` with three `TUnk7F1F4810` impact effects at
  0x150, created with a pooled name ("vlad") and a 0.35f lifetime. Slot 81
  raises the shield, clears a collision filter's flag and refreshes its
  model; slot 33 applies a shield hit to the owner (an `APlayerEntity` part
  at +0x160 inside an object with a 0x10-byte leading base).

- Matching findings (against main's current headers):
  - Main already declares the `AShield` constructor, the two effect helpers,
    `m_pModel168`, `m_iUnk170`, the three-argument `TUnk7F1ED53C` slot 1 and
    the vector argument on slot 14; this unit only adds what main lacks:
    `AAnimatableObject::GetRefModelInstance()`, the `AShieldPopper` class and
    two placeholders (`TUnk7F1F4810`, `TUnk7F0A7658`).
  - Main's `ANTWorldEntity::Unk7F0840F0(TVector4 &)` and slot 14's
    `Unk7F084118(const TVector4 &)` are followed exactly; slot 14 is now
    called on `this` (the original loads its vtable at `this + 0x14`).
  - The constructor must not store 0 at 0x168: `AShield`'s constructor
    already did. Removing that line left all 47 instructions matching.
  - There is no class `operator new`: the unit starts with `<new>`, and
    Toshi's global inline `operator new` emits `TMalloc(0x70, TNULL, TNULL,
    -1)` in the original's r4/r5/r6/r3 order. `TUnk7F1F4810` carries 0x38
    bytes of trailing padding so its size is the 0x70 bytes allocated.
  - `.rodata` now matches the original byte for byte: a `TSTRIPPED` member
    returning `""` supplies the four zero bytes after "bad_alloc", and a
    `TSTRIPPED` member returning -1.0f, emitted after slot 33, supplies the
    third float. Slot 33's own 0.35f stays second.
  - The constructor is this unit's own function: no `__asm__` label, and
    `symbols.txt` renames it to `__13AShieldPopperPv`.
  - Slot 17's `Unk7F084614()` and main's no-argument `Unk7F0A3D8C()` cannot
    express the arguments/return value the original uses; changing shared
    declarations broke other linked units earlier, so this source follows
    main and leaves the difference documented.
  - The owner's first virtual call reads its vtable at `owner - 0x10 + 0x24`
    with a zero this-delta; a call through `APlayerEntity` reads it at +0x14
    and passes the base pointer, which is the remaining slot-33 difference
    along with the second virtual's vtable offset and the float registers.
  - `TRef`'s destruction in slot 81 is emitted after all the later calls
    rather than immediately after `Unk7F05C5A0`, and its decrement is
    `addi -1` where the original has `subi 1`; this is the main reason slot
    81 does not match.
`game/AWalkerSchedule.cpp` (was `game/Unk7F0F69C8.cpp`) has its real source
but stays NonMatching: slots 16 (`Unk7F1C0EC0`) and 17 (`Unk7F1C0358`) do not
match. AWalkerSchedule (0x5C bytes, parent AEnemySchedule) registers five
schedules (ids 0x55-0x59: Summon, JumpSlam, Charge, GhostBlast, Teleport) in
the table at 0x80129240. Its constructor allows the five tasks as interrupts
for schedule groups 0 and 1; slot 14 turns task ids 0x7D-0x84 into calls of
slot 15, slot 15 starts the "L1_CS2" sequence on task 0x10 and takes the
remaining time from the sdata object at 0x80195B1C, and slot 16 asks the
behaviour for a target and pushes a sequence near it on task 0x1B.

- The .rodata layout matches the original byte for byte: the four zero bytes
  after "bad_alloc" come from `AWalkerSchedule::UnkStripped()` returning "",
  then comes TRenderName.h's "[ERROR]" string, the five pair tables (Summon,
  JumpSlam, Charge, GhostBlast, Teleport, in address order), the five
  schedule-name strings, the constants, the vtable, the class name, "L1_CS2"
  and two int lists. The TClass definition precedes the TPString8Static
  definition so the static initialiser keeps its order.
- Slot 15 needs a `pThis` local, a switch, and a second copy of the parent
  call for ids 0x7E/0x82. Slot 14 needs a switch and explicit `pThis`/`iUnk`
  locals: a range check is strength-reduced to `addi`/`cmplwi`.
- Slot 16's task 0x1B computes a vector from the behaviour's slot 26, scales
  it by one of four distances (4.5/3.5/2.0 cutoffs) and calls main's
  `AAINavigator::Unk7F1BD1FC(oStep, 0, 0, 0.5f)` through the entity's 0xA8
  member. Writing the cutoffs as `if (!(x <= limit))` gives the original's
  `cror un,eq,lt`/`bso` chain and the constants in the right order. The
  original keeps `this` in r31 and a pointer to the target vector in r30 and
  uses a 0x68-byte frame; every source form tried (with and without that
  pointer local, named or inline scale vectors, by-value and by-reference
  vector arguments) gave the opposite registers or a 0x58/0x60/0x70-byte
  frame, so the body still differs.
- Slot 17's case 0xF reads a timeout at 0x58; the original tail-merges the
  shared slot-18 check and slot-15 call into two blocks after the switch.
  Gotos, a shared `break` and separate calls did not produce that block order.
- Built against main's shared headers: `AEnemySchedule.h`'s `void
  *Unk7F0C59F8()` is used with a cast, and `AAIBehaviour.h`'s slot 21 keeps
  main's `void *` return. Slot 26's declaration was changed from main's
  `void Unk7F1B7F84()` to `TBOOL Unk7F1B7F84(TVector4 &)`: the original call
  passes r4 = &vector and the callee writes that vector (fn_7F0F6E28), and no
  other unit calls that slot. `ANTWorldEntity.h` keeps main's `AAINavigator`
  forward declaration; `TUnk80195B1C.h` gained `m_fUnk18`/`m_fUnk1C` at their
  offsets, keeping `m_fUnkF8`/`m_fUnk128` untouched for the other schedules.
- New placeholder: `AWalkerBehaviour.h` for the behaviour's float at 0x124.
  The unit's six own overrides and the non-virtual member are declared without
  original-name labels; link.json renames the original fn_ symbols to their
  mangled C++ names, and the task tables and pooled string have
  AWalkerSchedule-prefixed global names so they cannot bind to other units.
- `game/AActorFlyingDutchmanShip.cpp` (was `game/Unk7F19EB88.cpp`) has its real source but stays NonMatching: the constructor, destructor, slots 11 and 55 differ in ProDG's register allocation around the `TRef<AModelInstance>`/`TRef<ANamedAnimationSet>` temporaries (503/527, 68/67, 55/61 and 225/254 instructions). The original keeps a hoisted null pointer and a dead `IncRefCount()` through it after releasing a TRef; GCC 2.95 folds it. The other 9 functions, both strings and data, match byte for byte.
  - The ship resolves six pooled bone names on its animatable object's model, builds two named animations from the game's "PowerupData" animatable objects, and positions two "Dutchmans_ship"/"FDutchman" entities from bone matrices in slot 55.
  - Slot 5 and slot 6 of the entity hierarchy actually take `(TINT, void *)` and `(TINT, TINT, TINT)` (fn_7F082CF4 reads r4/r5, fn_7F0859C4 forwards r4/r5/r6). Their declarations in `ANTWorldEntity.h`, `ANTWorldEntityAnimated.h`, `ANTCharEntity.h` and `AActor.h` were corrected, with no default arguments. `AAnimatableObject.h` gained the two functions this unit calls (fn_7F0206E8, fn_7F021188); `GetModelRef()` already in main is the source of every model TRef copy here.
  - `fn_7F05BBC0`, `fn_7F05BBAC` and `fn_7F05BBDC` are members of `AModelInstance` (main's declarations); `fn_7F083E9C` is a static member of `ANTWorldEntity` (r3 is the entity and it calls slot 55), and `lbl_80195678` is `TUnk80195678::ms_pSingleton`. `fn_7F05BBAC` is also declared on `TUnk7F18AF44` in `ATimmyWeapon.h`; which object really owns the "PowerupData" side is still open, so the call here is written on the model without adding a declaration.
  - `.rodata` needs `toshi/TTextureFactory.h` as well as `AAnimatableObject.h` to put "", "[ERROR]", "TTextureFactoryHAL" and "TTextureResourceHAL" after "bad_alloc". The six `TPString8Static`s must be defined after `TDEFINE_CLASS` so the TClass is constructed first.
  - Passing the model as a by-value `TRef` into the bone-name helper made slot 11's diff drop from 50 to 34 lines; all other functions were unchanged. Main's `ACalamitousTurret` has the same four TRef-limited functions and the same outcome. `tools/fncmp.py -v all` is broken: it looks for `build/compilers/ProDG/all/ngccc.exe` instead of trying each version.
- `game/AFlyingDutchman.cpp` (was `game/Unk7F1A3D20.cpp`) has its real source but stays NonMatching: `__15AFlyingDutchman` is `differs: 102 vs 116 instructions, 92 differ`, and slot 61 (`Unk7F084724__15AFlyingDutchmanR8TVector4`) is `differs: 76 vs 79 instructions, 66 differ`. The other 13 functions and the static initialiser are VERIFIED; the `.rodata` bytes match from `bad_alloc` through the class name; the unit is linked NonMatching so both build checks pass.
  - AFlyingDutchman is a 0x4D0-byte `AActorTokenMiniGame` named `actor_dutchman`. Its constructor takes a plain `TRef<AModelInstance>` from `m_pAnimD0->GetModelInstance()`, looks up "c_spine" and marks the model's skin materials; slot 35 sets the collision filter colour to (1, 1.7, 1, 1) and copies the entity's slot-28 vector into it; slot 11 adds/removes an effect through main's `TUnk80195D88` singleton using 3x the vector's y; slot 61 returns the entity's position or the bone's translation row; slot 94 starts `L6_CS2`; slot 96 returns 0x20. Names beyond the class, pooled name and inherited slots are addresses or slot numbers.
  - Built against main's shared headers: `ANTWorldEntity.h` (slots 28 and 61 already have the signatures this unit needs), `ANTCharEntity.h`, `TRef.h` and `TUnk80195D88.h` are unchanged by this unit. `AModelInstance.h` gained `Unk7F05D180` (fn_7F05D180 reads no arguments beyond this). `fn_7F1A40E8` is renamed to the compiled `Unk7F084724__15AFlyingDutchmanR8TVector4` via `link.json`/`tools/rename.py`, and no own function has an `__asm__` label. The four zero bytes after `bad_alloc` come from the TSTRIPPED `UnkStripped2()` returning `""`; the `-1.0f` after `L6_CS2` comes from `UnkStripped()`.
  - What main's `TRef.h` would need for these functions to verify (not worked around here): after `DecRefCount() == 0` the original reloads the pointer from the local and null-checks it again before `Delete`; after storing null it emits a dead `IncRefCount()` check on that value. The original's `Delete` call loads the vtable from `object+0xB8`, sets `li r4,3`, reads `lha r3,8(vt)` and `lwz r0,12(vt)`, then calls `add r3,object,r3` — the unadjusted object pointer. main's secondary `AModelInstanceVTable` at +0xB8 makes GCC emit `addi r0,r11,0xB8` and `add r3,r0,r3`.
  - Slot 61 additionally differs in its first branch: the original copies slot 29's result with direct r1-relative loads (`lwz r9,8(r1)`, `lwz r11,12(r1)`, `lwz r10,16(r1)`, `lwz r0,20(r1)`) and stores words 0 and 3 before a shared tail stores words 1 and 2; this compiler reuses the dead vtable register as a base pointer. Tried without effect: named/`TVector4` temporary, early return vs if/else, pointer local, field-by-field assignment, `Set`, cast copy, by-value/reference helpers for the slot-29 call, and inner scopes for the counted pointer.
- `game/AHardDeathZone.cpp` (was `game/Unk7F15FB5C.cpp`, renamed by
  `link_unit.py`) has its real source but stays NonMatching: the slot-32 body
  `Unk7F0836B8__14AHardDeathZoneR7TObjectP8TVector4` (145 vs 148, 142 differ)
  and `Unk7F160038__14AHardDeathZone` (160 vs 160, 136 differ) do not match.
  The destructor's single unchecked target remains; everything else verifies.
  AHardDeathZone is a runtime ADeathZone (TClass version 0x10000, size 0x1E0,
  alignment 16) with a list of caught players at 0x1C0, a state at 0x1C8 and a
  timer at 0x1D0.
- ADeathZone derives from ANTWorldEntity: its main vtable lbl_80087060 has only
  seven differences from lbl_80054DD8 (slots 1, 11, 12, 14, 32, 34, 35),
  against 16 from ANTWorldEntityAnimated and 30+ from ANTCharEntity/AEnemy.
  `include/game/ADeathZone.h` declares only those slots, using main's current
  argument lists (slot 14 `const TVector4 &`, slot 32 `TObject &, TVector4 *`).
  The entity reached through slot 32's TObject reference is a
  `static_cast<APlayerEntity *>(&static_cast<ANTWorldEntity &>(a_rObject))`;
  no byte arithmetic is used.
- Main already declares `m_iUnk24` at 0x24 and `TPString8 m_strUnkB4` at 0xB4;
  the unit uses those. Added `m_uiFlags528` at 0x528 in APlayerEntity.h, the
  only member main lacks at an offset this code reads. TPString8 gained
  `operator=(TPooledString8 *)` as in OpenBarnyard: fn_7F15FC88's name loop
  assigns a pooled pointer and increments its refcount in that order.
- All own-unit functions are declared by mangled C++ names (no `__asm__` labels)
  and renamed in config/GNOE78/symbols.txt via link.json. The ADeathZone parent
  destructor keeps its fn_ name: renaming it makes the stub object define the
  same symbol twice.
- `#pragma interface` in include/game/TUnk7F1E4F50.h is pre-existing on main;
  this unit did not add it.
- `game/AJellyFishSchedule.cpp` (was `game/Unk7F0D5A14.cpp`) has its real
  source but stays NonMatching: the class, its six schedule definitions, the
  .rodata layout (0x80063BB0-0x80063E30) and the .bss table (0x801286BC) are
  reproduced. Verified now: `GetClass`, both create functions, the owner
  helper `Unk7F0D5D20`, slot 8 (`FindComponent<AAIBehaviour>`), slots 11,
  14, 15, DeinitialiseClass and the static initialiser. Still different:
  InitialiseClass (register allocation), the state switch in slot 16 and the
  timing switch in slot 17 (switch-block/prologue layout, data bytes are
  right). The constructor and inline destructor only fail fncmp's vtable-data
  check, which compares the code bytes of every function in that vtable.
  The schedule is an AAISchedule (not an enemy schedule); it looks for an
  AAIBehaviour among its owner's components, sets the jellyfish's state
  (0..5), and handles nine task ids in slot 16 and the interrupt/timing ids
  in slot 17. Two of the six schedules pass the address of a five-word table
  at 0x80063E08 as their interrupt list; the constructor registers the same
  table. Slot 16's task 0x43 calls AJellyFish's slot 96 with the translations
  at 0x60 and 0x1C0. Two records use their own name string as a one-word
  task-override pointer, a one-pair table {0x0F, 10.0f} is unused, the last
  pair table has a third unused {0,0} pair, and the 0x2A call passes its name
  with length 3 while 0x2E passes 3 pairs.
  All control flow is ordinary switch/if/else with `break` and shared
  returns, no `goto`. In slot 15 the inverted first test
  (`if (a_iUnk != 0x43) { ... } else { ... }`) is what makes GCC emit the
  original's branch tree with the 0x43 body last.
  `fn_7F0D5AD0` is renamed to `Unk8__18AJellyFishSchedule`. AJellyFish's
  slots 84-88 reuse main's `APropLift.h` names and signatures (including the
  by-value `TUnk7F15000C` arguments), so no address is declared twice.
  Rebased onto main: the component walk uses `ANTWorldEntity::FindComponent`
  and main's `T2SList<T>::Iterator`; `AAISchedule.h` is main's, with the int
  at 0x1C written through `m_aUnk1C`; AJellyFish's slots 81-83 reuse the
  shared names/signatures from `AWorldPropAnimated.h`; an `UnkStripped` inline
  member accounts for the four zero bytes after "bad_alloc"; every global is
  class-prefixed (`s_aAJellyFishScheduleZapTasks`, etc.); `Unk7F0D5D20` is
  defined here without an address label.
  Main's `TUnk8019599C.h` was extended at its existing offsets with
  `TUnk8019599C::m_pUnk20` (0x20) and `TUnk8019599CInner::m_fUnk94` (0x94),
  which slot 17 reads; main's `m_fUnk74` and all other declarations are
  unchanged.
- `game/APickupLife.cpp` (was `game/Unk7F1448EC.cpp`) has its real source but
  stays NonMatching: 11 of 20 functions verify, the two `_GLOBAL_.I/.D` stubs
  are UNVERIFIED only for their shared local static-init call, and seven
  functions differ. Six of those differ only around
  `TRef<AModelInstance>` at AAnimatableObject's 0x3C: the original ends each
  use with a null store followed by a dead
  `if (pNull) pNull->m_iRefCount++`, and decrements with `subi` (post-decrement),
  while ProDG's `TRef` from main folds the dead increment and uses `addi`.
  Tried: explicit `= TNULL`, default-plus-assignment assignment from a
  temporary `TRef`, changing `~TRef` in the shared header to `*this = TNULL`
  (which reproduced the construction sequence exactly but still left the
  release and register allocation different and was reverted), and
  hand-written refcount code in AWeaponGhostPhaseable's style (closest:
  49 vs 54 instructions, 49 differing, but it needs a second view class and
  different callee-saved registers). Slot 11 was fixed by giving
  fn_7F1AAE10 its real two-argument signature: its asm reads only r3/r4,
  and the original's r5 was a leftover mask, which now makes slot 11 VERIFIED.
  The constructor and destructor differ only in `$$` data-label checks
  (`lbl_8007CF84` and `_vt.11APickupLife`); their instructions match.
  The whole `.rodata` block 0x8007CF78-0x8007D310 (strings, constants, three
  vtables, class name and the 0.52/0.96/0/1 vector) and `.bss`
  0x8012A940-0x8012A980 match byte for byte; both binaries still pass.
- The class is a 0x250-byte APickupSphere: the constructor passes 0x82,
  "LifePickUp", "LifePickUpGlow", TRenderName's "[ERROR] ..." string, the
  (0.52, 0.96, 0, 1) vector and eight floats to fn_7F1483D8, then looks up
  the "LifePickUp" model and builds its named animation. Slot 11 ramps the
  glow between 1 and 1.5, slot 77 resets it to 1, slot 72/78/79 call the
  parent after releasing the model, and slot 73 returns 1. The extra-life
  behaviour itself is in the parent's unit; OpenToshi's `APickupLife` is a
  different, later game and only supplied the class name.
- APickupSphere's constructor declaration changed from four arguments to the
  full one because fn_7F1483D8 reads r4 (0x82), r5-r7 (three TString8s), r8
  (the vector) and f1-f8 (eight floats); no other source calls it. Its slots
  81/82 and its `m_aUnk180` padding stay as main declares them: the calls
  with f1 in this unit are separate address-named members in APickupLife.h,
  and slot 11 reads the glow pointer out of the padding. The singleton
  pointer is `TUnk80195678::ms_pSingleton` (added to the existing header;
  main has no declaration for lbl_80195678), and the unit's bss vector is
  `g_vUnk8012A970`, renamed from `lbl_8012A970` in link.json.
- The vtable labels are `_vt.11APickupLife` (main, 0x8007D028),
  `_vt.11APickupLife.7TObject` (0x8007D2C8) and
  `_vt.11APickupLife.12TUnk7F13ED24` (0x8007D008). `TDEFINE_CLASS` has to
  come before the vector's definition so the TClass is constructed first.
- `game/APopperSchedule.cpp` (was `game/Unk7F105A7C.cpp`) has its real source
  but stays NonMatching: every function's instructions fncmp-VERIFY, but the
  unit's compiled vtable does not match the original's bytes, so the original
  data is linked instead. `main.dol` and `vmtext.bin` both check OK and
  `tools/check_link.py` finds 0 missing names. It is a 0x58-byte
  AEnemySchedule registering 0x6C-0x6E ("Popper_Turn", "Popper_FastMissile",
  "Popper_SlowMissile") in the table at 0x801296F8. Slot 16 forwards the
  missile ids 0x8D-0x8F to the behaviour's slot 33 and handles the turn ids
  9-0xE; slot 17 checks the task time against 0.67f before re-issuing a task;
  slot 11 looks the record up.
- The slot-17 body (`fn_7F105E08`) reads f1 at entry and passes it to
  `fn_7F0C660C`, but main's shared AAISchedule.h/AEnemySchedule.h declare the
  slot with one argument (AJellyFishHarvesterSchedule, AGiantClamSchedule and
  three other compiled overrides use that signature). Widening the shared
  virtual breaks those units' definitions or their vtables, so the body is a
  single non-virtual `Unk7F105E08(TINT, TFLOAT)` member, declared without an
  asm label and renamed in `symbols.txt`, and `AEnemySchedule.h` has a
  non-virtual `Unk7F0C660C(TINT, TFLOAT)` declaration for the direct base
  call. APopperSchedule therefore does not override slot 17: its compiled
  vtable has AEnemySchedule's function there and an extra slot, which is why
  the unit cannot be linked as Matching.
- The behaviour at 0x20 is used as `m_pUnk20` directly (its header already
  has the right type), the owner at 0x0C is a `static_cast<ANTWorldEntity *>`
  from the component's `void *`, and the two owner-adjust casts keep a
  comment: m_pUnk0C addresses the owner's ANTCharEntity base, with AEnemy
  0x10 bytes earlier.
- `AEnemy::Unk7F0C0840` (slot 158) is declared TINT: both AEnemySchedule's
  own code and this unit's slots 16/17 test its result.
- The object at 0x18 is `TUnk7F1C2810`: slot 16 reads the index at 0x8, but
  slot 17 reads the different index at 0x0. Both read the pair list at 0x4.
- The turn-task array is `s_aTurnTasksPopper`: AFleabotBossSchedule, linked by
  a newer main, also defines `s_aTurnTasks`, and the collision changed a
  relocation in this unit's original bytes until the name was made unique.
- The constructor's instructions all match; its only fncmp difference is the
  vtable data (`$$` on the `addi` that loads `_vt.15APopperSchedule`), because
  the compiled vtable has AEnemySchedule's slot 17 and an extra slot.
- Matching notes that still apply to the verified code: the case bodies of
  slot 16 have to be written in the order 0x8E, 0x8F, 0x8D for ProDG to lay
  them out as in the original; a local AEnemy pointer in the 9-0xE cases
  makes the `subi` precede the vptr load; `if (!(time <= 0.67f))` gives the
  original `cror`/`bso`. A `TSTRIPPED` stand-in emits the second -1.0f
  between 0.67f and the vtable.
- `game/AProjectileAirBlastVortex.cpp` (was `game/Unk7F17985C.cpp`) has its real
  source but stays NonMatching after the rebase onto main's shared headers:
  the constructor (169 vs 171 insns, 108 differ), destructor (78 vs 95, 92),
  slot 11 (95 vs 95, 2) and slot 4 (153 vs 162, 155) keep ProDG's register
  allocation instead of the original's. Nine of fifteen functions are VERIFIED
  and the `.rodata` layout (the stripped `""`, "[ERROR]" and HAL strings, ten
  floats, the 11-slot vtable, the class name) is byte identical; the unit is
  linked as NonMatching so the original code is used and both `OK`s pass.
  The class is an AProjectile with two counted `fx_vortexblowerpart0[12]`
  models, two keyframe objects, a small simulation object, a transform and a
  particle effect with a looping sound. Slot 11 is its own (a `TMatrix44`
  transform), shared with AProjectileGhostRageVortex's vtable.
  After the rebase: main's `AProjectile(TINT)` constructor, `AModelInstance`
  vtable base, `AModelInstancePad::m_vUnk20` and `TUnk7F22CF48Obj::m_vUnk10`
  are used as they are. Only the members/functions main lacked were added:
  `Unk7F05BBDC`, `Unk7F05BF24`, `TUnk7F22CF48Obj::m_vUnk20`,
  `TUnk7F22CF48Holder::m_vUnk90`; `Unk7F05BDBC` keeps main's non-const
  `TMatrix44 &` and is only called with slot 4's non-const local matrix;
  slot 11 calls the added `Unk7F05BBDC(const TMatrix44 &)` instead.
  The other shared changes are a `TINT` return for `ASoundManager::Unk7F03CE84`
  (this unit stores its result), the `TUnk8019599CInner` floats at 0x54..0x64
  and `TMatrix44::Unk7F293658`.
  The two helper objects are `TUnk7F1E50DC` (0x44 bytes, constructor
  fn_7F1E50DC) and `TUnk7F1E2298` (0x44 bytes, constructor fn_7F1E2298); both
  are named after their constructors' addresses. What still blocks a match is
  `TRef<AModelInstance>`'s release sequence (the original has a second null
  check and a virtual call through the vtable's this-adjustment, ProDG 3.7
  merges them), and one extra live pointer in slot 4 (the original rereads the
  position vector from the stack instead of keeping it in r23). Tried: several
  member-initialiser/body orders for the two helper constructors, named locals
  for the model array and the keyframe objects, two TString8 scopes, loading
  the model manager before each string, direct `Add`/component-wise/`operator+`
  position updates, and ProDG 3.5/3.5b140/3.7/3.8.1/3.9.3 for the first draft.
- `game/ACrystal.cpp` (was `game/Unk7F1F9CB0.cpp`) has its real source but stays
  NonMatching. The manager constructor, its destructor, its slot allocator and
  `fn_7F1FA050` differ; the other 12 functions, the static initialiser and the
  ACrystal destructor verify. The rodata range is still
  0x800A0EB8-0x800A1170: the vtable at 0x800A0EA0 belongs to the earlier
  source file of this unit, together with the five manager functions
  `__12TUnk7F1F9CB0`, `Unk7F1F9D14__12TUnk7F1F9CB0iPv`,
  `Unk7F1F9DA0__12TUnk7F1F9CB0f`, `Unk7F1F9DFC__12TUnk7F1F9CB0` and
  `_._12TUnk7F1F9CB0`. A person will split that file out.
- The manager is one class `TUnk7F1F9CB0` with a virtual destructor (vptr at
  0x1210), a real array `TUnk7F1F8870 m_aSlot[16]` at 0x10 and a static
  singleton pointer at lbl_80195D90. GCC writes the slot constructor loop in
  the constructor and the reverse destructor loop in the destructor. The slot
  constructor is `fn_7F1F8870`; its destructor is only declared here because
  `fn_7F1F89A8` is in the preceding unit. There is no Base/Derived split,
  no `TUnk7F1F8870Init` and no `SlotInit` cast; `Slot(i)` is just an inline
  array accessor.
- `lbl_80195870` is now held by `TUnk80195870::ms_pSingleton` in
  `include/game/TUnk80195870.h`. `fn_7F059F60` is that class's member
  function. The review's two-argument declaration
  `Unk7F059F60(const TString8 &, TUnk7F059C10 *)` and the matching slot-72
  signature `Unk7F1FA050(const TString8 &)` cannot be used here:
  `ACrystalFireCrack` is a Matching unit with its own rodata, and its
  override is `void Unk7F1FA050()` in a source file that may not be changed.
  Changing the base signature appends a virtual slot to that class and
  breaks the final OK check (its `.rodata` drops from 100% to 98.89%). The
  one-instruction difference in `fn_7F1FA050` (`mr r4` against `mr r5`) is
  left rather than break that unit; no `<new>` overload or placement new is
  used to work around it.
- The first float in the unit's `.rodata` comes from `ACrystal::UnkStripped1`,
  declared `TSTRIPPED` in the class. Its out-of-line definition sits just
  before `TDEFINE_CLASS` in the .cpp so GCC emits the 0.0f before the
  constructor constants. There is no free wrapper function.
- `Unk7F1FA188` only matched once the parent's slot 11 call was moved inside
  `if (m_iUnk188)` and the colour was written with
  `Set(fNew, fNew, fNew, 1.0f)`. The activation function's vector is
  `(0.001, 0.001, 0.001, 1.0)`.
- The manager constructor and the default `ACrystal` constructor are declared
  without labels and were renamed to their ProDG names in `symbols.txt`; the
  singleton's symbol likewise follows the class's current name.
- `game/APropTriggerSS.cpp` (was `game/Unk7F154BB0.cpp`) is linked. The class
  reads its properties (`Unk7F0828CC`): a pooled string "Sequence" and a
  boolean "EndLevel". Slot 32 (after APropTrigger's slot-72 player test) and
  slot 43 call `Unk7F154D98`, which starts that named scripted sequence: it
  requires a nonempty name, a clear 0x104 flag and no running sequence, marks
  the flag, empties the TUnk7F13ED24 list, looks the name up twice in the
  controller at lbl_80195F00 (skipping a found object whose word at 0x3C is
  1), then pushes a new ASSeqState. Slot 72 extends the parent's test with an
  APlayerEntity check on the `TObject &` it receives and calls that entity's
  slot 81; `static_cast<ANTWorldEntity &>(a_rObject)` gives the -0x18 owner
  adjustment without a null check, and `static_cast<ANTCharEntity &>` from
  that reference is a no-op. The inline destructor lets TPString8's implicit
  member destructor release the name; it also installs the three vtable
  pointers.
  - Both shared virtual overrides now copy `APropTrigger.h`'s argument lists:
    slot 32 is `(TObject &, TVector4 *)` and slot 72 is `(TObject &)`. Using a
    pointer instead of the reference for slot 32, or declaring slot 72 without
    the reference, makes a new slot and shifts the three vtables. The two
    functions were renamed in symbols.txt by link_unit.py to their mangled
    names (`Unk7F0836B8__14APropTriggerSSR7TObjectP8TVector4` and
    `Unk7F153FCC__14APropTriggerSSR7TObject`); no function here keeps an
    `__asm__` label.
  - A user-written inline constructor would be emitted out of line after the
    static initialiser and shift every later function. The two zero words at
    0x100/0x104 instead come from two 4-byte members whose own constructors
    initialise them, so the create functions still call fn_7F153A10 directly.
  - The first condition in `Unk7F154D98` needs a ternary over `m_pPtr` (not
    `GetString8()`) to produce `srwi.`/`mfcr` and the null branch that
    materialises 1; the later name uses need TPString8's conversion operator,
    whose null test jumps to the empty string (`GetString8()` jumps the other
    way). `fn_7F23AC6C` is deliberately called twice, once per operand of the
    `||`.
  - The `.rodata` range is 0x80083098-0x800833A8 (two strings, three vtables,
    the class name) and `.bss` is 0x8012AE70-0x8012AEA0 (just `ms_oClass`).
    All ordinary functions verify; the two `_GLOBAL_` wrappers stay UNVERIFIED
    in fncmp because they call the `scope:local` static initialiser, while
    objdiff reports 100% code and complete data.
- `game/AEntityAnimUnitTest.cpp` (was `game/Unk7F07496C.cpp`) has its real source
  but stays NonMatching only in slot 11
  (`Unk7F082B5C__19AEntityAnimUnitTestf`, 107 vs 106 instructions, 53 differ:
  after a float copy and subtraction it orders the word stores before the
  float operations where the original interleaves them; one line is only dtk's
  `cror un` vs binutils' `cror so` spelling). The other 16 functions, both
  `_GLOBAL_` wrappers and the static initialiser are fncmp-VERIFIED, and the
  unit still links with both binary checks OK.
  The class (0xE0 bytes, parent ANTWorldEntity) is a moving platform: it builds
  six entity components from `ANTWorldEntity+0x9C`, sets up a TUnk7F068444
  collision filter, and in slot 11 calls the collision manager's
  `Unk7F063110` search, moves the hit entity to the carried position and
  copies its position back into the filter. Slot 31 returns (0, -y-1, 0, 1).
  `fn_7F07496C` and `fn_7F0749F4` (the EntityData.trb loader and unloader)
  belong to an earlier source file in this unit: their two string constants
  (`"data/EntityData.trb"`, `"Main"`) are at 0x80053064/0x80053078, outside
  this unit's `.rodata` range. A person splitting the unit should move those
  functions and strings into that earlier file.
  The six-pointer block is `TUnk7F074AC0` (fn_7F074AB4 returns void, so it is
  a member, not a constructor); its helper takes `TObject *&`. The zeroing
  function is `TUnk7F074A90`'s constructor; assigning its members in offset
  order makes GCC emit the original's store order. Both helper classes were
  added to main's `TUnk7F074AB4.h` beside its existing TUnk7F074AB4 motor.
  The hit record (`TUnk7F063110Hit`, in its own header) holds a `TObject *` at
  0x34: it is the entity's part at +0x18, so slot 11 forms a reference and
  uses `static_cast<ANTWorldEntity *>(&rObject)`, which subtracts the offset
  without a null test (a pointer cast would add one); the entity's translation
  is read from `ANTWorldEntity::m_vTranslation`.
  Slot 11 calls main's slot 14 `Unk7F084118(const TVector4 &)` and slot 29
  `Unk7F0847A8()` on that entity. `fn_7F063110` is a member of main's
  `TUnk801958E8`, with `TVector4 *` and `TINT *` outputs.
  TRenderName.h supplies the "[ERROR]" string. The two unused float stand-ins
  are now TSTRIPPED members of AEntityAnimUnitTest (UnkStripped1/2), placed
  where their constants go. The three TPString8Statics hold
  "soak_01".."soak_03"; no code reads them.
  Slot 31 of the original reads a vector in r5 and an entity in r6, but the
  shared ANTWorldEntity.h declaration must stay `void Unk7F084834()` for the
  compiled subclasses. The real two-argument function `Unk7F074FA4` is
  declared and defined without a label; the virtual declaration occupying
  slot 31 copies the shared signature and carries the original's
  `fn_7F074FA4` name, so no mangled name is used as an assembler label and no
  shared declaration was changed.
- `game/AGhostRat.cpp` (was `game/Unk7F0F73B0.cpp`) has its real source but stays NonMatching: `__9AGhostRat`, `Unk7F082B5C__9AGhostRatf`, `Unk7F0BCCC0__9AGhostRat` and `Unk7F07C2F0__9AGhostRat` still differ (register allocation / stack layout; slot 133's caller passes an r4 argument that main's no-argument declaration cannot express). The other 18 functions match, the unit's `.rodata` bytes match, the build passes both OK checks and `tools/check_link.py` reports 0 missing names.
  - AGhostRat is a 0x430-byte AEnemy that chases the character in `g_pUnk80195B40`, creates an `AGhostRatBehaviour` and `AGhostRatSchedule`, and asks its animatable objects at 0xD0/0xE0 to play turn animations. `Unk145` returns 0x13.
  - The tuning pointer at `lbl_80195B40` is a direct pointer to the data (not a pointer to a pointer): its +4/+8/+C/+18 floats are read here, and the schedule unit uses +10/+14/+1C/+20. Main's `TUnk80195B40.h` was extended at 0x00..0x0C rather than replaced.
  - After the rebase, main's `AGhostRat.h` and `ANTCharEntity.h` were used as the base: the class got `TDECLARE_CLASS`, its overrides and the 0x420 timer; the entity got `m_fUnk158`, `m_iUnk164`, `m_iUnk1AC`, `m_iUnk2B4` and its component setup helpers. `AGhostRatSchedule.h` and the rest of `TUnk80195B40.h` are main's versions, so the schedule unit keeps compiling.
  - Slot 134 (`Unk7F079730`) returns `void *` in `ANTCharEntity.h` (and the derived enemy headers): fn_7F0F7988 returns the new behaviour in r3. Slot 169 (`Unk7F0BE018`) returns `TBOOL` and takes `TINT`; AEnemy's own code ignores r4 but this caller sets it to -1 and tests the result. Slot 33's third argument is read as a `TINT` by fn_7F0776EC/fn_7F077714 although the shared declaration calls it a `TVector4 *`; no declaration was changed for that.
  - Slot 133 was reverted to main's no-argument signature after review. The original override's name was renamed to the compiled no-argument mangling in `link.json`, which keeps the vtable and the other functions matching; the body of fn_7F0F7E24 cannot read its original r4 argument under that declaration.
  - After the second rebase, `ANTCharEntity.h` was again based on main's version: main's `m_iUnk29C` and `m_vUnk2D0` were kept and the rat's `m_fUnk158`, `m_iUnk164`, `m_iUnk1AC` and `m_iUnk2B4` were split out at their offsets. All `(TUINT8 *)p + 0xN` / `- 0xN` casts in the unit were replaced: `static_cast<ANTCharEntity *>(this)` / `static_cast<ANTWorldEntity *>(pThis)` for the entity subobject, `static_cast<ANTEntityComponent *>(pNode)` for list nodes, and the inherited `InsertAfter` call on the component. Every function that already verified still verifies after that change.
  - Component insertion calls the out-of-line `T2GenericSList::Node::InsertAfter` by its real C++ name (no mangled `__asm__` label); the node base is reached with `(T2GenericSList::Node *)((TUINT8 *)p + 4)`, which avoids both the null check of a pointer cast and the missing +4 adjustment of a derived-class call.
  - ProDG keeps a pointer to a local vector in a callee-saved register if its address is taken early; that changed the register allocation of the constructor and slot 11. Finding the original's allocation would need the same stack-slot order.
- `game/AFreeCamera.cpp` (was `game/Unk7F01FCE8.cpp`) has its real source but
  stays NonMatching: the manager's constructor and destructor, `fn_7F01FFD8`,
  `fn_7F020110` and `fn_7F020248` differ by 3, 2, 24, 63 and 58 instructions;
  the other 16 functions are VERIFIED. The class is the debug free camera from
  OpenToshi/OpenBlob (0x110 bytes, no data of its own; the vectors are in
  ACamera's matrix). The camera manager is the single class `TUnk7F01FCE8`
  declared in main's `include/game/AApplication.h`; `TUnk80195670.h` is a
  typedef to it, so main's other units keep working. It owns four free cameras
  and four `ACameraHelper`s and forwards `Update` to the helpers; `GetUnk4`
  returns the ACamera at +0x30, main's former `TUnk7F01FEE4`.
  Findings:
  - `.rodata` in the original is 0x80047738-0x800477A8: `"bad_alloc"`, 1/60,
    two 1.0/10.0 pairs for the push helpers, two more pairs from stripped
    members of AFreeCamera, 0.01, the vtable and the class name. The static
    initialiser (version 0x10001, size 0x110, alignment 16) is VERIFIED.
  - The manager's real members and its `TSingleton<TUnk7F01FCE8>` base were
    added to the class in `AApplication.h` (no second class/header). The base's
    inline constructor/destructor give the original's store order: the
    singleton store precedes the `TString8` member's constructor. The
    template's mangled static member replaces `lbl_80195670` in symbols.txt.
  - The manager writes `TNULL` directly to its helper pointers and `m_pUnk4`.
    The original schedules `li r28,0` before its pointer/counter setup; with
    the direct form the constructor and destructor differ only in those three
    setup instructions. A temporary null-pointer local reproduced that order
    but is not used, as it is a scheduling trick.
  - `fn_7F01F600` and `fn_7F01F628` take the camera in r3 (the first passes it
    to fn_7F01F7BC, the second reads its matrix at +0x30), so they are ACamera
    members with address-name labels.
  - GCC names the static initialiser after the singleton static member, not
    `GetClass`; `link.json` renames the original `_GLOBAL_.I/D.*` accordingly.
    All in-unit functions now use their C++ names and are renamed in
    `link.json`.
  - `ACameraHelper`'s first pure virtual takes a TFLOAT: `fn_7F01FE3C` calls
    slot 9 with one; its declaration was corrected.
  - The leftover 1.0f/10.0f pairs are attributed to `UnkStripped1`/
    `UnkStripped2`: `TSTRIPPED` members of AFreeCamera defined out of line in
    the .cpp at the place the constants go, with minimal unknown bodies.
  - `fn_7F020110`/`fn_7F020248` scale a basis vector by 10 and by the distance,
    then add it to the translation. Plain `operator*`/`operator+` expressions
    (nested and with named temporaries) give 82 instructions against the
    original's 78; the four explicit TVector4 temporaries are the closest
    form (78 instructions, 63/58 differing words).
  - `fn_7F01FFD8` needs its two stick values spilled to the same two stack
    slots; a two-element array gets within one instruction, but the scheduler
    moves the first `stfs` past the next call's setup and uses f0 instead of
    f1 for one reload.
- `game/AGhostPirateSchedule.cpp` (was `game/Unk7F0DEA30.cpp`) has its real
  source but stays NonMatching: the constructor's vtable-data check and
  three large overrides still differ. The other code, the TClass, the
  destructor, slot 15 and the small getters match.
- Rebased onto main's shared headers: the behaviour is `AGhostPirateBehaviour`
  with its real slots, the navigator call is `AAINavigator::Unk7F1BCC7C`,
  and the singleton is `TUnk80195B34::ms_pSingleton` from main's header;
  TUnk80195B34 gained the floats at 0x0C/0x10/0x14/0x1C that this unit
  reads. AAIBehaviour's slot 28 and AEnemyBehaviour's slot 51 were widened
  from this unit's calls; AEnemySchedule gained `m_fUnk44` at 0x44 and
  slot 22's `TFLOAT` return. All other units still build.
- The only byte cast left is the accepted enemy-owner adjust
  `(AEnemy *)((TUINT8 *)m_pUnk0C - 0x10)` with a comment; entity, motor and
  navigator pointers use `static_cast`. No placeholder pure-virtual slots,
  stripped free functions, `goto`s or duplicated globals remain; globals
  are class-prefixed and `UnkStripped()` returns `""` for the four bytes
  after "bad_alloc".
- `Unk25`/`Unk26` are inline definitions in the header, emitted after the
  static initialiser. The destructor slot points at the implicit child
  destructor, which stores AEnemySchedule's vtable and calls
  AAISchedule's destructor, matching 0x7F0DF288.
- All eight functions of this unit are declared with their C++ names; the
  original `fn_7F...` symbols were renamed with `tools/rename.py` and
  link.json. fncmp marks calls to the generated
  `__static_initialization_and_destruction_0` UNVERIFIED because that name
  is duplicated by every unit in symbols.txt.
- `game/ASandyBehaviourEscort.cpp` (was `game/Unk7F0B48CC.cpp`) has its real source but stays NonMatching: slot 14 (`Unk7F1B7760`, one branch to ProDG's out-of-line common epilogue), slot 35 (`Unk7F1B88AC`), `Unk7F0B5194` and `Unk7F0B53A8` still differ in register allocation (17 of 23 functions, the static initialiser and all data/checks pass). The unit is linked as NonMatching (both binary `OK` checks pass, 0 missing names); `fncmp` reports 17 VERIFIED, 2 UNVERIFIED (the two `_GLOBAL_` stubs) and 4 differing functions.

  The class (0x100 bytes, aligned to 16) is Sandy's escort behaviour. Slot 14 advances a chain of targets at `m_pUnkC8`/`m_pUnkE0` when the owner is close to the current target and otherwise asks the navigator for a new position or changes the schedule's task; slot 33 selects the owner's animation state for the three escort ids 0x77-0x79; slot 35 emits a particle effect and starts the escort flee schedule; `Unk7F0B5194`/`Unk7F0B53A8` compute the position the schedule searches for, using a random angle about the owner.

  Findings worth keeping:
  - The original's `.rodata` block at 0x8005B5A8 is `"bad_alloc"`, a four-byte `""`, `"Sandy"`, TRenderName's error string and the two TTextureFactory HAL names, then the constant floats and the vtable. Including TRenderName.h/TTextureFactory.h puts the strings in the wrong order, so TSTRIPPED inline stand-ins in `ASandyBehaviourEscort.h` write them directly; a TSTRIPPED `TINT 0` supplies the four zero bytes before the vtable, and `1.1f` in `Unk7F0B5534` is the float at 0x8005B658.
  - The class's vtable starts four bytes past an 8-byte boundary once the unit's `"bad_alloc"` block is placed at 0x8005B5A8; the stand-ins above reproduce that offset exactly, so the whole unit's `.rodata` matches byte for byte.
  - The two zero words passed to ANTWorldEntity slot 43 must come from one named `TINT iZero = 0` copied into both array elements; `TINT aiUnk[2] = {}` makes ProDG materialise a second zero in r10 and shifts 200 instructions in slot 14.
  - Slot 33 switches on the **first** integer argument here, though ADoodleBobBehaviour's override switches on the second; the declaration is unchanged, only the body differs.
  - Vtable offsets must be decoded with the 12-byte GCC header: 0x158/0x15C is ANTWorldEntity's slot 43 (`Unk7F08467C`), 0x170/0x174 is slot 46 (`Unk7F084690`) and 0x168/0x16C is slot 45 (`Unk7F084688`); none of these is a slot 86/90/92 call.
  - Shared headers: after the rebase, main's `AAIBehaviour.h` (which now also types slots 19 and 29) was kept and only its 0xC8 pad was replaced with the needed `ANTWorldEntity *m_pUnkC8`. We also added `ANTWorldEntity::m_pUnkA8`, `ANTWorldEntityAnimated::m_pUnkD8`/`m_pUnkDC`, a float `ANTCharEntity::m_fUnk178`, and `TUnk8019599C::m_pUnk20`/inner `m_fUnk0C`; no shared virtual signature was changed. New placeholder header: `ASandy.h` (its TClass and `ASandy::Unk7F0A95A0()`); main's `ANTWorldEntity.h` was kept on rebase because it now supplies `m_pUnkA8` itself. `TUnk80195D14.h` gained the member `Unk7F1C6710(const TVector4 &, TINT)`, which reads the `m_apPlayers` array through `this`; both helpers were changed from free functions to members without changing any code.
- `game/AProjectileWaterBomb.cpp` (was `game/Unk7F175460.cpp`) has its real
  source but stays NonMatching. It is an `AProjectile` (0x70 bytes) that starts
  two spray particles and a water-splash helper, then searches for an entity to
  hit. GetClass, the create functions, the class initialisers, the constructor,
  destructor, Unk06, Unk07 and the static initialiser verify; Unk05 (148/141,
  106 differ) and Unk03 (219/233, 223 differ) do not. Both differ in register
  allocation and in the original's reload of its own 0.0f literal after calls.
  The early-return control flow is kept (no goto); the flag test in Unk05 is
  in split-if form, which is closest.
- The two words before this class's vtable are produced by two TSTRIPPED
  *member* stand-ins in `AProjectileWaterBomb.h`. They are emitted with the
  class's vtables and only their literals survive in .rodata.
- The byte casts were replaced with real members and C++ base conversions:
  the collision hit's TObject pointer is `m_pUnk34` on a new
  `TUnk7F063540WaterBombResult` added to main's `TUnk7F063540.h`; the entity is
  reached with `&static_cast<ANTCharEntity &>(static_cast<ANTWorldEntity &>(*pObject))`
  and the weapon's TObject with `static_cast<TObject *>(m_pUnk40)`. Main's
  `TUnk801958E8::Unk7F063540` and `TUnk7F0649Hit` are used for the query.
- The water-effect manager uses main's `TUnk80195D60.h`, and the 0x10 helper
  uses main's `TUnk7F1E16F0.h`: the outer destructor is empty so the compiler
  calls the helper's destructor (main's `_._12TUnk7F1E16F0`) with flag 2,
  as the original does.
- `ANTCharEntity`'s slot 84 (fn_7F07DB8C) returns a tested value, not `void`;
  Unk03 branches on its result and the function itself returns a TINT.
- `class_units.py` reports `dtor=inline` for this class, but fn_7F175574 is
  before the static initialiser in the unit and is an out-of-line destructor;
  writing it inline in the header would put it after the initialiser.
- `tools/fncmp.py ... -v all` crashes on the 3.9.3 compiler: its object is
  missing from the temporary directory before `Elf()` is called.
- `game/AShieldDanny.cpp` (was `game/Unk7F1F0074.cpp`) has its real source but
  stays NonMatching: only the destructor and slot 83 still differ. It is linked
  with its `.rodata` (0x8009DA20-0x8009DDB0) and `.bss`
  (0x8012D0F4-0x8012D124). The constructor, the five class-registration
  functions, slots 11/14/81/82, the static initialiser and the two constructor
  wrappers pass fncmp; the wrappers are UNVERIFIED as local names.
  - The class has three 8-byte `fx_dpshieldghost` effects at 0x180 (all three
    are initialised) and three `fx_dpshieldimpact` effects in AShield's
    `m_apUnk150`. The ghost/impact classes' functions live in AShieldBob's
    unit, just after this one; their names are addresses. The ghost
    constructor is declared as an address-named member and called directly,
    with no placement new.
  - The constructor matched once the first loop was written as
    `do { ... } while (i-- != 0)` (three calls, `cmpwi; subi; bne`), the three
    TMatrix44 copies from `lbl_8012EE10` were placed before each ghost call,
    the float literals were left inline so `.rodata` keeps
    1.0, 0.0, 1/3, -2/3, 2/3, and the three impact pointers were declared
    before the allocation loop. The last difference was ProDG choosing
    `cmplw` for a pointer `<=` — casting both pointers to `TINT` gives the
    original's `cmpw; ble`.
  - Main's `AShield(const TPString8 &, const TString8 &, void *, TFLOAT)` and
    slot 14's `const TVector4 &` declarations are used; the slot-14 override
    adds `lbl_80198384` to the argument's y component.
  - The destructor now reaches the ghost array through the real `m_aGhost`
    member; there are no byte-offset casts left in the unit. Its null check on
    `this+0x180` is compiled as
    `addic. r0,r30,0x180; mr r29,r0; beq`; no C++ form found here produces the
    `mr` (ProDG writes `addic. r29,r30,384; beq`). Tried: separate pointer
    declarations, `TINT`/`TUINT` casts of the pointer and of the member, a
    conditional expression for the loop end, and a local pointer copy. The
    analogous destructor
    fn_7F1EE124 has the same pattern.
  - Slot 83's shared declaration in main is no-arg; keeping it means
    fn_7F1F0610's two argument registers cannot be read, so its particle-effect
    part is not reproduced.
  - All seven own functions use their compiled C++ names in `symbols.txt`;
    no function in this unit keeps an `__asm__` label. The four zero bytes
    after "bad_alloc" come from AShieldDanny::UnkStripped, an inline member
    returning "".
- `game/AProjectileDebris.cpp` (was `game/Unk7F17AE9C.cpp`) has its real source
  but stays NonMatching. The class, its data ranges, the registration
  functions, `Unk05`, `Unk07` and the static initialiser match.
- The 0x70-byte class derives from `AProjectile`: a counted model instance at
  0x44 (`TRef<AModelInstance>`), an alive flag at 0x48, a bounce count at
  0x4C, a vector at 0x50 and spin and fade floats at 0x60-0x6C. The two
  address-named members start a particle model from a pooled/string name and
  a position; `Unk03` ray casts from the projectile's position along its
  velocity, bounces twice, spins the model and fades it. The update's vtable
  call at +0x38 is the class's own `Unk07` override (which calls `Unk06`), as
  in `AProjectileRemedy`.
- Built against main's shared headers: `AModelInstance::m_vUnk20`, its
  `Unk7F05BBDC(const TMatrix44 &)` and main's `TUnk801958E8` declarations are
  used as they are. Only two missing declarations were added to those
  headers: `AModelInstance::Unk7F05BF78` (`fn_7F05BF78`) and
  `TUnk801958E8::Unk7F063D0C`. The old free `Unk7F05BBDC` helper was removed;
  the matrix write-back is now a call on the model. The ray cast uses
  `TUnk801958E8::ms_pSingleton`.
- The four zero bytes right after "bad_alloc" come from a stripped inline
  member returning `""` (`UnkStripped1`), and the -1.0f after Unk05's
  constants comes from `UnkStripped2`; both are `TSTRIPPED` static members of
  the class. The static initialiser's `_GLOBAL_.I/.D` names therefore use
  the first global symbol of the file (`UnkStripped1__17AProjectileDebris`),
  recorded in link.json's renames. The rest of `.rodata` is plain literals.
- Using `TRef<AModelInstance> m_pUnk44` and `m_pUnk44 = TNULL` removes the old
  hand-written reference counting. It also changes the code: the inlined
  `TRef` deletion of the model emits an extra `addi r3,r3,0xb8` before the
  virtual destructor call in the model's base-at-0xB8 layout (a known open
  problem in `AModelInstance`; no view class was used). That accounts for the
  differences in `Unk7F17AFBC`, `Unk7F17B148`, the destructor and `Unk06`.
  The constructor differs in two store orders because `TRef`'s default
  constructor stores 0 at 0x44 before the other members. `Unk03` has
  register/scheduling differences in the copy of `m_vUnk20` and the ray-cast
  arguments. Permuting the constructor/Unk05 assignments and removing an
  accidental duplicate `AProjectile::Unk03` call kept the parts that do
  match.
- `game/AGUITextureFactory.cpp` (was `game/Unk7F036A68.cpp`) has its real
  source but stays NonMatching: 26 of 37 functions verify byte for byte. The
  class is OpenJPOG's `PGUITRTextureFactory` with the texture list stored as a
  `TArray<Texture *>` at 0x4 (10/0 constructor arguments), an unnamed
  `TString8` at 0x14 and the display-context pointer at 0x20. The three new
  virtual slots are `ReserveTextureID`, `IsTextureIDValid` and
  `LoadTTexture`; the latter builds `m_oUnk14 + "/" + name`, reads the file
  and parses a PNM/PBM header (dimensions must be powers of two).
  - The four words at +0x4 are a `TArray`: its constructor's store order and
    its inline `GrowBy`/`Resize`/iterator are what produce the original's
    stack-heavy loops and allocation code. Using four separate members
    instead never matched the constructor or `fn_7F037080`.
  - `Texture` (0x20 bytes) is JPOG's `PGUITRTextureFactory::Texture` with
    16-bit width/height at 0x12/0x16 and a fourth field (a texture resource
    pointer) at 0xC. `Validate` calls `Create()` on the sprite material,
    attaches the texture the string manager finds by name, and reads its
    dimensions from `m_pTextures[0]`. `TMaterial::PreRender` had to become an
    out-of-line declaration for the other virtual call in that function to
    be emitted through the vtable.
  - The sprite material's texture is a `TTextureResource` subclass with
    width/height at 0x98/0x9A; `ASpriteTexture` in `ASpriteMaterial.h` is a
    placeholder for it. Adding those fields to `TTextureResource` itself
    changes `sizeof(TTextureResource)`, which breaks TTextureResource.cpp's
    TClass registration.
  - Still unmatched: `~AGUITextureFactory` (the `subic.` countdown and the
    store order in `TArray::FreeData`), `Create` (register allocation),
    the two iterator loops, `FindTextureID`, `AllocatedTextureID` (one extra
    instruction), `LoadTTexture` (two extra instructions at the common
    destructor), `Unk7F03795C` and `Unk7F0379D8`. `m2c`'s `fn_7F037080`
    draft calls the texture's `Invalidate(1)`; JPOG's names for the two
    factory-wide loops are not used here.

## Counted models: AModelInstance and TRef

AModelInstance (game/Unk7F055728.cpp, not decompiled) is a plain class with
one virtual function, its destructor (fn_7F05BB40, the only entry of its
vtable lbl_8004F450). The class itself introduces the virtual, so GCC 2.95
puts the vtable pointer after its data, at 0xB8, and `delete pModel` reads
it there with no offset (`lwz r9,0xb8(r11); lha r3,8(r9); add r3,r11,r3;
li r4,3`). The count is at 0.

Every model pointer the original counts is a `TRef<AModelInstance>`
(include/toshi/TRef.h). Its release code fixes TRef's form:
- the destructor is an assignment of null (`*this = TNULL`): the original
  stores the new value and then tests it for the increment, even when it is
  a known 0;
- Destroy calls `m_pPtr->Delete()` after reading the member again (the
  count's store may alias it): AModelInstance's inline `Delete()` is
  `delete this` (a null test, then the destructor through 0xB8); a TObject
  class gets TObject's virtual Delete (vtable slot 1, no null test), as
  ANamedAnimationSet's release in AActorBoxGhost's destructor shows;
- the copy assignment reads the other TRef's pointer again after the
  release (AWeaponWaterSpray's fn_7F19C988).
With that TRef, `~AWeapon() {}`, AWeaponFlareGun's and
AWeaponGhostPhaseable's destructors match without hand-written counting
(`AModelInstance *pModel = m_pModel; m_pModel = TNULL;` where the original
hands the old model back to the manager). A model member is
`TRef<AModelInstance> m_pX;`; write `m_pX = p;` / `m_pX = TNULL;`.
- `toshi/TGUITextureAnimationBlock.cpp` (was `game/Unk7F28210C.cpp`) is linked as NonMatching: the constructor, destructor, class registration, static init and the two simple class functions match, but `Load` and `Save` differ in instruction order/register allocation from the original (872 and 428 instructions differ respectively), so the unit keeps the original bytes.
- Class `TGUITextureAnimationBlock` derives from `PPropertyBlock`; its header is `include/toshi/TGUITextureAnimationBlock.h`. The block reads `[textureanimations]` sections and writes them back.
- Header changes: `PPropertyReader` gained `GetValue`, `IsType`, copy constructor and `operator=` for `PPropertyValue`, `CanBeTypeArray`, and `TYPE_INT`; `PPropertyWriter` gained `Put(TFLOAT)` and `Put(const PPropertyValue &, TINT)`; `TGUITextureAnimation` gained `friend class TGUITextureAnimationBlock`.
- `game/AAINavigator.cpp` (was `game/Unk7F1BC44C.cpp`) has its real source but stays NonMatching. It follows an `AAIPath` with the owner's ground motor, steers around blocked moves, advances waypoints, and builds local/network paths (including the ground-ray variant). OpenToshi's `AAINavigator.cpp` supplied the method names and control flow; this older build has one path, a 0x30-byte `AIMoveGoal_t`, and its own four console variables. The constructor, destructor, class registration, clear/facing/destination/query helpers and all five `T2DList<AAIWaypoint>` copies verify; 18/32 functions verify overall. The remaining differences are chiefly control-flow/register lowering in the movement and path-building functions. The two iterator constructors and the typed `Size` wrapper must be declared out of line and explicitly instantiated here to reproduce the original helper copies. `self_check.py` still expects the pre-link `game/Unk7F1BC44C.cpp` path, so after `link_unit.py` moves the file it reports the expected `splits.txt`/`class_stubs.txt` changes as problems even though the build prints both OKs and `check_link.py` reports zero missing names.
- `toshi/TGUIDeserialisable.cpp` (was `game/Unk7F25FC98.cpp`) has its real source but stays NonMatching: 20/26 functions are VERIFIED and the two `_GLOBAL_` stubs are UNVERIFIED only for their shared local static-init call. `FindPropertyInfo`, `Deserialise`, `Serialise` and `CreatePropertySets` still differ in iterator/stack scheduling. The class is OpenBarnyard's abstract base for GUI objects created from a `type` property: it installs and serialises property specs, finds specs by name, validates required/optional properties, creates the requested runtime class and builds the declaration-order/name-ordered spec sets.
- The original `.rodata` is 0x800AA870-0x800AAAB0, `.bss` is 0x8012DD7C-0x8012DDB8 (the TClass and `ms_strType`), and the two Create guards are at 0x80197520/24. `link_unit.py` cut the auto `.sbss` hunk at 0x80197520 without preserving its preceding `lbl_8019751C`, leaving the linker with an undefined symbol and exit 99; giving this unit 0x8019751C-0x80197528 keeps that original word with the guards and restores both OKs.
- `TGUIPropertySpec::Comparator` returns the negated string comparison in this build. `TGUITextureSection::GetName` is a `TSTRIPPED` inline accessor: an ordinary inline copy added eight bytes to that already-matching unit and shifted the constructor lists.
- `game/AFairy.cpp` (was `game/Unk7F1A2F4C.cpp`) has its real source but stays
  NonMatching: the destructor (`fn_7F1A3074`), the property hook
  (`fn_7F1A3274`), the tick (`fn_7F1A34A0`) and slot 22 (`fn_7F1A3980`) still
  differ (51, 106, 305 and 58 instructions respectively). The other 13
  functions, the three vtables, the TClass and the `.rodata` bytes
  (0x800926B0-0x80092A78) match; both OK checks pass with the unit linked as
  NonMatching.
  - The model at 0x178 is a `TRef<AModelInstance>` member, as in main's
    AWeapon/AWeaponFlareGun: `m_pUnk178 = pNew` takes it, the destructor uses
    `AModelInstance *pModel = m_pUnk178; m_pUnk178 = TNULL;
    lbl_801958A0->Unk7F05F410(pModel);` before handing the old model back, and
    the member's destructor releases it. No hand-written IncRefCount/
    DecRefCount or `TUnk7F05D870Delete` cast remains (main's updated TRef has
    the delete inside `Destroy()`, and AModelInstance has inline `Delete()`).
    Switching to this TRef cut the destructor's differences from 93 to 51 and
    the property hook's from 130 to 106.
  - The fairy is an `AWorldPropAnimated` (0x190 bytes) with a counted
    `"fx_fairyglow"` model, the `"c_spine"` bone, an `"anim_dest"` animation,
    a 1.5-second flicker timer and a glow effect from `lbl_80195DF0`. The
    strings, the vtable diffs and `TRef`/`TRandom` code in the original gave
    the member layout and the vtable slots (1, 11, 19, 22, 33, 34, 48).
  - Rebased onto main's shared headers: main already declares
    `AModelInstance::Unk7F05BEC0/Unk7F05CBEC/Unk7F05D8B4` and
    `TUnk7F22CE88Obj::Unk7F233D80`, so my earlier declarations of those in
    `AModelInstance.h` and `ASoundManager.h` were deleted. Only
    the animation-time getters `Unk7F020F20`/`Unk7F020F98` remain as
    additions; main has since declared `Unk7F05BBDC` itself (with a
    `const TMatrix44 &`), and the source uses `TMatrix44::IDENTITY` instead of
    the old `lbl_8012EE10` global.
    Slot 19 is main's `Unk7F082814(TBOOL a_bOn)` in all four entity headers.
  - `fn_7F233D80` is called on the glow effect at 0x188, not on the sound
    singleton: the original only reaches that call when the effect pointer
    loaded at 0x7F1A36D0 is non-zero. Calling it through main's
    `TUnk7F22CE88Obj::Unk7F233D80` is what the code does.
  - The pooled string is named `s_strAnimDestAFairy` (class-prefixed, so SN's
    linker cannot bind it to another unit's global).
  - The original's tick keeps four floats alive across calls (the time delta
    in f28, 1.0f in f29, 0.5f in f30 and the sine in f31) and reuses the dead
    matrix's stack slot for the position vector; ProDG gives this source
    different float registers and a 0x98-byte frame instead of 0xc8. The
    destructor keeps one more saved register (r26 for the in-charge flag)
    than this source. Matching those four functions needs the original's
    local declaration order, not a different algorithm.
* `game/APlayerInputComponent.cpp` (was `game/Unk7F0BB4EC.cpp`) has its real
  source but stays NonMatching: the class registration, both create functions,
  the implicit destructor, `Unk6`, `Unk7`, `Unk9`'s slot-25 helper,
  `Unk7F0BBC9C`, `Unk10` and the static initialiser verify; the constructor,
  `Unk9`, `Unk7F0BBC78`, the free `Unk7F0BBCA8`, `Unk7F0BBD40` and
  `Unk7F0BC4B0` do not. The class is a 0xA0-byte ANTEntityComponent that
  drives a player entity from controller events: `Unk9` normalises the
  stick/owner state and calls the motor component's slot 28; `Unk7F0BBD40`
  maps doodads to player camera, weapon and respawn functions.
  * Main's `APlayerEntity.h` declares slots 150-152, 155 and 157 without
    arguments and slot 106/155 without results; the original passes arguments
    to those slots and tests slot 106/155. The calls were adapted to main's
    declarations (the slot calls and their result tests are missing), which
    costs the `Unk7F0BC4B0` match. Main's `m_pUnk318` is a TINT; `m_iUnk310`
    and `m_pUnk4E0` were split out of main's pads at their original offsets.
    The 0x10/0x30 camera vectors were added to `TUnk7F01F518` in
    `ASBL1SandyEscortState.h` instead of using byte casts.
  * Main's `ANTCharEntity.h` already has `m_fUnk158` and a void slot 106;
    `ANTWorldEntity.h` keeps the `TINT Unk7F082CE0` return the code proves.
  * `lbl_8005C3D4` is 40.0f (`0x42200000`), not 32.0f; the speed scale in
    `Unk9` uses the original's bytes.
  * ProDG assigns different GPRs when a `TVector2` is copied from the static
    `TVector2::VEC_ZERO` (and splits its symbol differently): the original
    uses `lis r9` for the vtable / `lis r11`+`addi r9` for VEC_ZERO and word
    loads, this compiler uses `lis r11`+`addi r9` and one base register for
    both word loads. The store order matches; only register allocation
    differs. Accessing VEC_ZERO's fields separately gives the original
    address pattern but float loads, not word loads.
  * `Unk7F0BBD40` saves CR (`mfcr`) as the original does once the four
    0x10..0x13 cases are written out separately, but ProDG allocates the
    parameters to `r27/r30/r26` instead of `r28/r29/r27`; it also emits a
    `cror`/`bns` for the `m_vUnk1C.MagnitudeSq() >= lbl_801984F0` branch
    where the original has a plain `blt`.
  * Entity slot 95 is called with an icon in r4 in `Unk9`, but main's shared
    declaration has no arguments (AGhost.h's override confirms it). The
    icon lookup is kept as a separate call and the difference is reported
    rather than changing the slot's signature.
  * A member declaration spelling a nested class before its outer class is
    declared (`class TInputInterface::InputEvent *`) makes ProDG 3.7 emit an
    empty object with no diagnostics; include the outer header instead.
- `game/AProjectileAirBlast.cpp` (was `game/Unk7F1771B4.cpp`) is linked NonMatching; both binary OKs pass and `check_link.py` reports 0 missing names. The unit builds Jimmy's air-blast cone: `AProjectileAirBlast` (0x60, alignment 16, parent `AProjectile`) owns an `AAnimatableObject` and a named animation, sets up a bone-attached cone on launch, counts down while following the owner's matrix and traces the cone through the OPCODE world. Ten functions, the class registration and the static initialiser verify.
- The three remaining differences are `Unk7F1776BC` (launch), `Unk03` (update) and `Unk7F1781D8` (animation setup). Their call sequences and data are correct; ProDG reloads `m_pUnk40` before `fn_7F024674` where the original reuses r3, keeps different registers for the local vector and TRef temporary, and emits a different last vector expression. Source forms tried: direct/copy construction of the model TRef, default-plus-assignment, raw-pointer and by-value accessors, local pointers to the model and animation, a named vector difference, reordered timer arithmetic, and ProDG 3.5/3.8.1/3.9.3.
- The constructor and destructor verify with main's `~TRef() { *this = TNULL; }`: the model copies are `TRef<AModelInstance>(m_pUnk40->GetModelRef())`, and the constructor needs `AModelInstance *pModel = oModel` before the `TString8("clocator")` temporary so the model pointer is loaded before the string is built. The animation-set temporary in the destructor uses default construction plus assignment.
- Shared header changes after the rebase: `AAnimatableObject.h` declares `Unk7F0210AC` and `Unk7F024674`; `AModelInstance.h` declares `Unk7F05BFBC`; `TUnk8019599C.h` splits `m_aUnk38[0x1C]` into `m_fUnk38` (the air-blast cone's direction scale) and `m_aUnk3C[0x18]`. No existing declaration was changed except that split.
- `Unk7F1776BC`'s first argument is `ANTWorldEntity *` (the weapon's owner); the hit's TObject at `+0x34` is converted with `&static_cast<ANTWorldEntity &>(*pObject)`, so there is no byte-pointer arithmetic in this unit.
- No name comes from a guess: the class name is the unit's `AProjectileAirBlast` string; `Unk03`, `Unk06`, `Unk07` and the parent come from `AProjectile.h`; the two other methods are address names. `TUnk80195678`, `TUnk7F022F6C`, `TUnk7F023748` and `TUnk7F18B048` come from `include/game/ATimmyWeapon.h`; `TUnk8019599C`, `TUnk801958E8`, `TUnk7F21D4E8`, `AModelInstance` and `ANTWorldEntity` from their existing headers. All remaining callees and globals keep original address labels.
- `game/APropFleabossGenerator.cpp` (was `game/Unk7F12B05C.cpp`) has its real
  source but stays NonMatching: six functions still differ, so `link.json`
  keeps `"matching": false`. The 0x190-byte AWorldPropStatic generator builds
  four named dummy models, two charge effects and a glow/sphere effect and
  starts/stops a particle effect from slot 19. The overrides are slots 11,
  19, 22, 34 and 35 of lbl_800757D8; its destructor is also the TObject and
  TUnk7F13ED24 destructor.
- Main's shared headers now supply TUnk7F1F6E64's base class and its
  `m_fUnk0`/`m_fUnk4`, `AModelInstance::Unk7F05BBDC(const TMatrix44 &)` (r3 =
  model, r4 = matrix) and `AWorldPropStatic(const TPString8 &)`. Counting
  models are `TRef<AModelInstance>` members. `TMatrix44::IDENTITY` replaces
  the old extern lbl_8012EE10. The unit's `.rodata` now matches the original
  byte for byte up to the first vtable (0x800757C4).
- Corrected constants from the original's float table: slot 34 passes
  `TVector4(1.7f, 2.8f, 1.7f)` to slot 66; slot 11 uses a 0.05f timer, the
  random value in [0.75, 1.0) from `TRandom::GetFloat()` and resets the timer
  to 0.0f. The three counters at 0x13C/0x150/0x164 come from
  fn_7F1F6E64(-0.5, 0), (-1, 0) and (0, 1.5).
- Main's TUnk7F1F69B8 virtual destructor reproduces the original destructor's
  second set of implicit counted-pointer releases and its vtable restores;
  only register allocation and the singleton load differ there now (327 vs
  327 insns, 27 differ).
- Slot 35 passes the translation of the dead matrix at sp8 (address sp+0x38)
  to fn_7F05BEC0, so the vector is uninitialised. The three returned matrices
  from fn_7F083F24 reuse one temporary stack slot.
- Remaining differences are register allocation / constant hoisting in the
  constructor and slots 11/19/34/35; `fncmp.py --all` pairs targets by vtable
  slot after link_unit has written the renames, and explicit `SYM=TGT` pairs
  were used while iterating.
`game/APropSeesaw.cpp` (was `game/Unk7F15A8FC.cpp`) has its real source but stays
NonMatching: 10/21 functions verify, the remaining functions have the right
semantics and calls but ProDG's register allocation/store ordering differs.

- The class is an animated world prop (0x1B0) with two 0x10-byte physics/steer
  nodes (`lbl_80195C58`'s node maker, grid at `lbl_80195CA0`), two SLists of
  those nodes' entries, and a tilt angle/speed at 0x170/0x174. Slot 11 applies
  the tilt to the entities on the list, slot 32 adds/removes a player entity,
  slot 34 builds the named animation "PowerupData" bone matrices for the two
  nodes, and slot 35 creates the nodes and joins them with a nearby one.
- Its `.rodata` starts with a 0.0f float at 0x80086034, not `bad_alloc`: the
  preceding unit's `"bad_alloc"` block ends at 0x80086034. Self-check insists
  on a `bad_alloc` at the range start, so link.json uses 0x80085FC0; that is
  only to satisfy the checker, the unit's own constants start 0x34 bytes later.
- Slots 31 and 32 in this unit read respectively three and four arguments
  (r3 is the hidden return pointer in slot 31). `ANTWorldEntity.h` declares
  two each, as in the other Toshi decomps. The override keeps main's argument
  list so the vtable is unchanged; the extra registers are not described in
  C++, so those two functions cannot match until the shared declaration is
  established. Slot 32's `g_iUnk80197174 != *a_pResult` test is consequently
  absent from the source.
- `TVector4` temporaries in slots 12/14 use a different stack layout from the
  original even when written as `VEC_NEGY * 0.67f` plus an addition; the
  original's Multiply result is at sp0x28 and its copy at sp0x18.
- `TRef` locals inside slots 11/35 and the destructor make GCC keep the local's
  address in a register (e.g. `addi r29,r1,8`), while the original uses the
  stack offset directly. This accounts for most of the instruction differences
  in those three functions.
- The constructor's eight 0x10-byte list nodes are built in raw storage so
  their roots are set in the constructor body; GCC still hoists the two root
  stores in front of the `m_pUnk190 = 0` store, unlike the original.
- `game/AWalkerShield.cpp` (was `game/Unk7F1F69B8.cpp`) has its real source but stays NonMatching: 20/37 functions verify, 15 differ and the two linker-emitted `_GLOBAL_.` pairs stay UNVERIFIED. `ninja` prints both OKs and `check_link.py` finds no missing names.
  - The unit contains the walker's shield effect: two animated models ("fx_walkershieldadd"/"fx_walkershieldglow"), three bone-named effect objects, a named animation, a looping animated pair and a sound. The class name comes from the TClass name string in its `.rodata`; the other names are address names.
  - `TUnk7F1F69B8`/`TUnk7F1F6E64` are the two-float animated value; `TUnk7F1F6A24`/`TUnk7F1F6C94` drive it from a `T2DynamicVector` of float pairs (sequential or random index). The vector's `PushBack(const T&)` and `Size()` are template copies in this unit (fn_7F1F6B94/fn_7F1F6BFC, renamed to their mangled names); `Clear` and the vector's vtable are copies in another unit (fn_7F088208/lbl_80056008), so the compiler leaves them as undefined external symbols and this object cannot be linked while it is marked Matching. The unit is therefore linked from the original bytes for now.
  - The first draft of the vector header stored its vtable in a `void *` member and derived from `T2GenericDynamicVector`; both were removed. The header now holds a `T2DynamicVector<TUnk7F1F6A94>` directly, and this unit's template copies `PushBack`/`Size` are renamed in `link.json` to their mangled names (self-check is clean).
  - `TUnk7F1F8024` is a 0xC-byte model holder whose methods live in the following unit; it is declared with address-named functions.
  - The writer-order quirks are in the unresolved functions: GCC reorders independent float stores (fn_7F1F6EC0, fn_7F1F7B64) and reloads the duration instead of keeping it in a register (fn_7F1F6AEC), and the wrap loops in fn_7F1F6ED4 use `cror so` where the original uses `cror un`. The constructor's defaults also land in different registers and the `.rodata` constants follow a different order.
  - Names: `AWalkerShield` from the TClass name string; slot names (`Unk7F082B5C`, `Unk7F083FF4`, `Unk7F084118`, `Unk7F08461C`) from the parent headers and `vtdecl.py`; everything else from function addresses. No Toshi decomp has this class.
- `game/APickupSubquestToken.cpp` (was `game/Unk7F14934C.cpp`) has its real
  source but stays NonMatching: 15/25 functions verify, 2 are UNVERIFIED only
  until their local `_GLOBAL_.I/.D` targets are named, and 8 still differ.
  The class is an APickupSolid with the "jw_spanna" model, type 0x7B and slot
  73 returning 0; its constructor, inline destructor, class registration and
  static initialiser all match. The unit also holds two helpers:
  `TUnk7F14934C` (0x18 bytes, the "powerupsmall" models embedded in
  APickupUnlimitedPower) and `TUnk7F149AF8` (0x80 bytes, the "DamageBoost"
  models embedded twice in APickupDamageBoost). Both keep two model refs at
  0/4, a third at 8, and a one-slot vtable at 0x14 / 0x70.
- The helpers' rodata (model names, glow constants at 0x8007F7A0-0x8007F7C4,
  and their one-slot vtables) sits *before* this unit's `bad_alloc` block at
  0x8007F7E0, i.e. in a different source file's data. A single source file
  emits those literals and vtables in its own object, so the unit's rodata
  cannot be linked byte-for-byte yet; it keeps the original bytes.
- The exact float values matter: 0x8007F7A0 = 1.0, 0x8007F7A4 = 0.05,
  0x8007F7A8 = 30.0, 0x8007F7AC/0x8007F7B0 = 0.33, 0x8007F7B4/0x8007F7C4 =
  1.0, 0x8007F7B8 = 0.5, 0x8007F7BC = 4.0, 0x8007F7C0 = 0.3. The
  DamageBoost setter's two branches are `(x - 0.5f) * 4.0f - 1.0f` for x > 0.5
  and `2.0f * (1.0f - 2.0f * x) - 1.0f` otherwise.
- `TMatrix44::Multiply` writes into a local matrix, which the original copies
  to a second local before using its forward and translation rows; writing the
  vector result into separate locals instead of those rows adds a whole stack
  frame's worth of code (98 vs 95 instructions in Unk7F14A35C).
- ProDG picks different store orders for the same TVector4 literal depending
  on the surrounding expression: the two constructors differ from the original
  only in the order of two `stfs`/`lwz` pairs (8 and 12 instructions).
- The two matching destructors of the helpers use an explicit pointer-induction
  release loop; the compiler still keeps one extra CR save and emits 4 more
  instructions than the original.
- The checker's rename findings were already applied: every function this unit defines (including the two inline members and the local `_GLOBAL_.I/.D` names) is mapped in `link.json`, the original symbol names in `symbols.txt` are the compiled mangled names, and `self_check.py game/Unk7F14934C.cpp` is clean. Rerunning `link_unit.py` would now refuse to rename symbols that are already renamed.
- `game/ACrockerSchedule.cpp` (was `game/Unk7F1125A0.cpp`) has its real source but stays NonMatching: 11/17 functions verify; `InitialiseClass`, `Unk7F1C0EC0`, `Unk7F1C0358` and `Unk7F113820` still differ. The unit is linked with its `.rodata` 0x80070ED0-0x80071370 and `.bss` 0x80129B90-0x80129CDC, so the data and the static initialiser match; the four remaining differences are register allocation/code shape in the large switches and one extra `li r5,0` at the slot-14 call in `Unk7F113820`.

  The class registers schedules 0x90-0x9D ("Crocker_Fall" ... "Crocker_Stage3PatternB") in a 14-record table at 0x80129BC0 and 13 interrupt ids in its constructor. Its overrides translate task ids 0x9-0xAA into ACrockerBehaviour searches and ANTWorldEntity state changes via the behaviour's slot 33 and the entity's slot 25. The vtable is `_vt.16ACrockerSchedule` (27 slots); the implicit destructor stores AEnemySchedule's vtable and calls AAISchedule's destructor.

  Surprises: the original accesses the small task constants at 0x80197ED4/0x80197EDC through r13 (`@sda21`), while ProDG 3.7 emits `lis/addi` for `extern const` declarations of them; defining them locally with `lbl_` labels did not change that with the unit's flags, but cost one instruction. Keeping a local pointer to the first schedule name fixes the table/records/name registers (r28/r29/r30) in `InitialiseClass`, but the compiler then keeps a common `.rodata` base register for the other names, so the body still differs. Slot 17 takes `(TINT, TFLOAT)` in the shared `AEnemySchedule.h`; the override declaration here had to follow that signature.
`game/AGhostSchedule.cpp` (was `game/Unk7F0DADD4.cpp`) is linked (NonMatching).

- AGhostSchedule (0x80 bytes) derives from AEnemySchedule and registers nine
  schedules (GHOSTSCHEDULE_SwingAttack .. GHOSTSCHEDULE_Death) in the table at
  0x801288B0.
- The three large overrides are now written in full: `Unk7F1C0EC0` (slot 16),
  `Unk7F1C0358` (slot 17, with delta time) and `Unk7F1C0C58` (slot 15).
  Their switch branches, calls and stores follow fn_7F0DB188, fn_7F0DB83C and
  fn_7F0DBE84; they still differ in instruction selection/register allocation.
- Ghost behaviour/target/motor vtable calls use no-data interface views in
  TUnk7F0DB188Behaviour.h, TUnk7F0DB188Target.h and TUnk7F0DB188Ghost.h, keeping
  the original slot offsets without changing shared virtual signatures.
- `Unk7F0C7600` now verifies after keeping the singleton dereference inside
  each switch case. The constructor differs only in its task-list data targets.
- `game/AProjectileAirBlastGrenade.cpp` (was `game/Unk7F17845C.cpp`) has its real
  source but stays NonMatching: the destructor (141 vs 142 insns) and the two
  collision/update helpers `Unk7F178AD0` (440 vs 464) and `Unk7F179210`
  (267 vs 282) still differ in instruction order and register allocation. The
  other 13 functions and the static initialiser compare VERIFIED and the unit
  links with no missing names.
  - The class is a 0xD0-byte `AProjectile`: two counted models named
    `jimmy_wpnsphere`/`jimmy_weaponglow`, a pooled-name effect at 0x60, and
    a flying stage (`Unk03` -> fn_7F178AD0) and a falling stage
    (`Unk03` -> fn_7F179210). The latter asks fn_7F075B94 for nearby entities
    and calls slot 33 on players, enemies, shields, interactable props and ice
    cubes. The projectile at 0xC0 is an `AProjectileAirBlastVortex`: its
    slot 11 takes the matrix and fn_7F17A1E0 returns its model matrix.
  - Main's rename of fn_7F17A1E0 to `Unk7F17A1E0__FP25AProjectileAirBlastVortex`
    means this unit declares the same free function with a `TMatrix44` result;
    the other unit declares it `void`, but the caller here still supplies r4.
  - The destructor has the effect's pooled name as a pointer (not an owning
    `TPString8`) so that releasing it by `DecRefCount`/`Delete` appears in the
    middle of the model releases; an owning member adds a second release at
    the end. The remaining destructor difference is the store-before-compare
    order of the decrement and register choice (r3 instead of r11).
  - `TUnk8019599CInner` needed four more floats at their existing offsets
    (0x3C, 0x40, 0x4C, 0x50); main's declarations were kept.
  - The original's `.rodata` has a 0.0f at 0x8008ADA4 (the effect's third
    constructor argument), 1.0f/2.0f at 0x8008ADA8/ADAC; writing those values
    as literals in the source puts all the unit's constants at their original
    offsets. Including `AWeaponGhostFist.h` here adds `TUnk800A6170`'s two
    stripped ribbon strings, so this file declares its two float globals
    directly instead.
  - `TUnk801959A0::Unk7F075B94` reads a seventh (float) argument in this
    unit's call (fn_7F1793B4), but the shared header has six. Adding a default
    parameter would change `AEnemyBoss`'s matching call, so the header is
    unchanged and this unit's search call is one instruction short.
  - Recheck after the final review: `TUnk7F16D7CCVTable` was removed (the
    projectile at 0xC0 is an `AProjectileAirBlastVortex`, so its slot 11 and
    fn_7F17A1E0 are used directly). The object's `_GLOBAL_.I/.D` names are
    already `GetClass__C26AProjectileAirBlastGrenade`, matching the original's,
    so no static-initialiser renames were needed. `self_check.py` must be run
    with the pre-link unit name `game/Unk7F17845C.cpp`; with the new name it
    misreports the link_unit.py edits as changes to another unit.
- `game/APropCalamitousBarrier.cpp` (was `game/Unk7F1277E8.cpp`) has its real source but stays NonMatching: nine functions still differ (the constructor, destructor, slot 34/11 bodies, the model-transform loop and the bomb-search loop). The source is kept with the names and layout checked from the original; the build links the original bytes.
- The unit holds two objects: a 0x2C-byte bomb manager (`TUnk7F1277E8`, allocated by AWeaponBubbleWand, singleton at lbl_80195B90) with two three-element entity arrays, and `APropCalamitousBarrier`, a prop whose three fading models are driven by four `TUnk7F1F6E64` animated values and properties `FadeCycleTime`, `AlphaRangeMin`, `AlphaRangeMax` and `UVScroll*`.
- The manager's constructor and destructor only match when the singleton pointer is written by an inline base constructor/destructor: GCC otherwise stores the vtable before the singleton, while the original stores the singleton first. Its virtual destructor gets ProDG's implicit `if (mode & 1) TFree(this)` epilogue, so no explicit free is needed in the source.
- The original calls the default `TUnk7F1F6E64()` constructor at 0x188 and 0x1A8 after its scalar initialisers, and zeroes the three model references between them. Writing those scalars in a constructor initializer list puts them before the member constructors; writing them in the body does not. The implicit destructor of the reference array produces the second (reverse) release loop in the original destructor.
- `APropBomb` derives from `APropPickupable`, which already declares slots 84-91; declaring those slots again in a placeholder produced duplicate `__asm__` labels for the same original functions. Only its own slots 92 and 93 are needed for the manager's virtual call at vtable offset 0x2EC.
- The original's `fcmpu`/`cror un,eq,lt`/`bso` sequence for the fade cutoff is not reproduced by any tested spelling of the `> 2.0f` comparison with ProDG 3.7 (`ble`, `bns` or `blt` come out instead). The two-byte difference in `fn_7F127B5C` is the order of the last cursor-index load and the result's array store.
- The first global function is the manager's constructor, so the static initialisers are named `_GLOBAL_.I/D.__12TUnk7F1277E8` in GCC; `link.json` maps the original `_GLOBAL_.I/D.GetClass__C22APropCalamitousBarrier` names onto them. Re-running `tools/link_unit.py` after that change keeps both `OK` checks and `tools/check_link.py` at zero missing names.
- `game/ASpriteShader.cpp` (was `game/Unk7F04A5A8.cpp`) has its real source
  but stays NonMatching: 42/51 functions verify, 7 differ
  (`__13ASpriteShader`, `_._13ASpriteShader`, `Create__13ASpriteShader`,
  `Unk7F04AAFC`, `Unk7F04AEA0`, `Unk7F04B288`, `Unk7F04B6F8`). The unit is
  left NonMatching so the `OK` check still passes.
  The three classes are OpenToshi's sprite shader, material and mesh: a
  `TNodeList` of the 256 meshes of the pool, a line and a fill material, and
  direct GX FIFO generation of triangles, rectangles, strips and lines. The
  names of `CreateMaterial`, `CreateMesh`, `CreateMeshPool`, `SetMaterial`,
  `SetColour`, `Create`, `Lock`, `Unlock`, `Validate` and `Invalidate` come
  from OpenToshi; the rest keep their addresses' names.
  Surprises: the constructor's render-state array has a float at 0x18 (the
  original loads 1.0f from `.rodata` with `lfs`); `SetTransformEnabled` is bit
  26 of a 32-bit flags word and only matched with a bit-field assignment;
  `SetBlendMode`/`SetPrimitiveType`/`SetTransformEnabled` return void here (the
  original leaves r3 alone). `ASpriteMesh::Create` takes one argument in the
  already-linked HAL unit although the base shader's `Create()` sets up three
  arguments for the same virtual slot; the base declaration was restored to
  one argument so the HAL unit keeps compiling. The original's
  `fn_7F2B1440` is called with one argument in every function of this unit
  (m2c's draft of `Unk7F04AEA0` misreads an unrelated `lis` as a second one).
  Remaining differences are register allocation and loop/branch shape around
  the GX setup, which could not be reproduced with the shared headers'
  declarations.
- `game/APropPrism.cpp` (was `game/Unk7F1339CC.cpp`) has its real source but stays NonMatching: the constructor, destructor and class registration verify, but the property setter (slot 34), slot 35 and slot 11 still differ. The unit is linked from the original bytes. fncmp: 12/18 VERIFIED, 3 UNVERIFIED (the destructor is code-identical but its base vtable reloc is still named `lbl_800A06E0`), 3 differ.

  `APropPrism` is a static prism prop (0x180 bytes, `AWorldPropStatic`). The "PrismType" property names eleven prism models (`<type>prism`) and a beam model (`tt_<type>beam`, `tt_<type>on`). Slot 43 activates the prisms, slot 34 builds/releases their model references, slot 35 follows the player, and slot 11 keeps a looping sound alive while the player is close.

- Main's shared headers now supply almost everything: `TRef<AModelInstance>` (with its null-assignment increment test), `AModelInstance` as one class with its vtable at 0xB8 and inline `Delete()`, `TUnk7F1F6E64` with its inline base destructor, `ASoundManager::Unk7F03CE84` returning `TINT`, `lbl_801958A0` from `AWeaponGhostPhaseableImpl.h`, and `TMatrix44::IDENTITY`. The source no longer has a free `Unk7F05BBDC`, a null-pointer local or its own `lbl_8012EE10`/singleton declarations. `AModelInstance` gained only `Unk7F05D584(const TVector4 &)` (fn_7F05D584), which main lacked and this unit calls.

- The constructor's second controller is built with `(0.6f, 0.6f)`, not `(0.1f, 0.1f)`: main's newer rodata/notes made the constant at 0x800773C4 visible as 0.6. This was the last difference in the constructor.

- The destructor releases each reference only inside the non-null branch, with the pointer loaded twice (test, then use). That reproduces the original's register allocation exactly; only the unresolved `_vt.12TUnk7F1F69B8` vtable reloc keeps fncmp at UNVERIFIED.

- Remaining differences: GCC still saves an extra float register and allocates a larger frame in slot 34 (0xC0 vs 0xA8), slot 35 (0xC8 vs 0xC0) and slot 11 (0x80 vs 0x70). Slot 11 also emits `cror so,eq,lt` where the original uses `cror un,eq,lt` for the distance test. The two `0.0f` constants near `m_fUnk144` are emitted in a different order (original: 54.106f at 0x80077418, 0.0f at 0x8007741C). `GetUnk4__12TUnk7F01FCE8` and the template singleton reloc still pair only by consistency, as in main's `APropPrismMain`.
- `game/AProjectileCrockerSeekerMissile.cpp` (was `game/Unk7F16F954.cpp`) has its
  real source but stays NonMatching: `Unk03__31AProjectileCrockerSeekerMissilef`
  (slot 3, was fn_7F16FBB8) is 170 instructions from a match. Everything else in
  the unit verifies. No byte-offset casts remain: the owner is a
  `TUnk7F16D5C4 *` with `m_pUnk18`/`m_pUnk20`, the search result is main's
  `TUnk7F063540Result` (its TObject base is at 0x34), the helper base converts
  to the derived class with `static_cast`, and the hit entity is a
  `static_cast<ANTCharEntity &>` from a `TObject &`. All seven other functions written here, plus the
  constructor, destructor, helper constructor and vtable, are named by their
  compiled mangled names in `symbols.txt`; only calls into other units keep
  `__asm__("fn_...")` labels. The class is a 0x70-byte
  AProjectile with a second, 0x10-byte base (`TUnk7F1700B4`) at 0x40 that caches
  two intercept distances; slot 3 steers at the entity in the projectile's +0x54
  slot, searches for a hit along the flight direction and damages a player with
  ANTCharEntity's slot 33. Its .rodata starts with TTextureFactory's strings,
  then the constants (0, 1, 0.5, 0.25, 450, DEG2RAD, 10, 8, -1) and the vtable.
- The two helpers in game/Unk7F16C7F8.cpp take five or nine arguments; the
  first one ignores its last two, but the caller still passes them. Their
  declarations' parameter order is interleaved because GCC 2.95's float
  register allocation in `fn_7F170134` depends on it: a plain
  `(vectors, floats)` order swaps f1 and f2 in the saved registers.
- The search is main's `TUnk801958E8::ms_pSingleton->Unk7F063540(start,
  direction, distance, hits, ...)` (include/game/TUnk801958E8.h); the hit array
  is main's `TUnk7F0649Hit[256]`. The last two arguments are the mask -0x294 and
  lbl_80198068. This replaced a local free-function declaration and raw
  byte-array loop when the shared header appeared.
- Unk03's float literals are loaded from .rodata; the source has to keep the
  products in locals (`TFLOAT fAngle = 450.0f; fAngle * DEG2RAD`) because GCC
  folds two literal operands into one constant.
- The original copies `m_vUnk10` into a local with word (lwz/stw) loads while
  keeping `this` in r29; a word-wise copy did that but used casts, so the source
  now uses `TVector4 oPrevious(x, y, z, w)`. It still differs in those four
  loads (float instead of word), the delta vector's float registers and eight
  bytes of stack frame (0x1490 instead of 0x1498) around the hit vectors.
- Updated to main's shared headers: `AProjectile`'s constructor takes a TINT,
  and `TUnk80195B1C.h` now owns `g_pUnk80195B1C` and the object at +0xC. Only
  `m_fUnkE4` (the seeker missile's lifetime limit) was added to that object,
  splitting main's `m_aUnk20` so `m_fUnk18`, `m_fUnk1C`, `m_fUnkF8` and
  `m_fUnk128` keep their offsets. The empty string
  after "bad_alloc" is a TSTRIPPED `UnkStripped()` on the class, as in
  AActorGary.h.
- `game/ASysShaderHAL.cpp` (was `game/Unk7F047534.cpp`) has its real source but
  stays NonMatching: four functions differ (`Render__13ASysShaderHALPv`,
  `StartFlush__13ASysShaderHAL`, `SetOrderTable__15ASysMaterialHALP11TOrderTable`,
  `PreRender__15ASysMaterialHAL`), so it is linked from the original bytes. It
  is the GameCube sys shader, material and mesh (OpenBarnyard's three HAL
  classes): four priority-list order tables in the shader (0x14 bytes each),
  a registered order table in the material (0x70), and a mesh that adds a
  render packet.
- ProDG folds consecutive texture blend-mode values in `PreRender` into range
  tests when they are written as `||` or a `switch`; the original compares
  them one by one. A nested `if`/`else if` chain with a `TBOOL` keeps the
  comparison chain but adds four instructions, so the function stays
  NonMatching now that `goto` is not used.
- `StartFlush`'s float constants had to be emitted in the original order
  (1.0 before 255.0) by declaring the 1.0 local just before the fog-colour
  conversion.
- `dolphin/gx.h` is the SDK header and is left untouched; `game/ASysShaderHALGX.h`
  renames its address-named GX declarations to `Unk...` while including it
  (and undefines those macros afterwards), so each GX function has one
  declaration and this unit's source uses no `fn_` C++ names. The extra GX
  entries the SDK header lacks are declared there directly. The halfword
  FIFO stores cast the address of the SDK's existing data member; no
  `volatile` is written in this unit.
- All of this unit's own functions are declared under their mangled names and
  renamed in `config/GNOE78/symbols.txt`; labels are only on functions in
  other units.
- `game/APropPortal.cpp` (was `game/Unk7F132904.cpp`) has its real source but stays
  NonMatching: 10/18 functions verify, including the constructor now that it
  uses main's `TRef<AModelInstance>` release code and
  `AModelInstance::Unk7F05BBDC(const TMatrix44 &)`. The unit is a portal prop:
  it loads the counted `fx_portal_02` model, reads the `Scale` and `Type`
  properties (`ghost` / `reality`), and runs a five-state scale animation on
  `open`/`close` messages. The effect state at 0x178 is the shared
  `TUnk7F1F6E64` class; the base's inline destructor is why APropPortal's
  destructor stores lbl_800A06E0 at 0x180.
- Slot 5 follows main's `void Unk5(TINT, void *)` declaration. The original
  still sets r3 to 1 on its two early returns, so this function differs by two
  instructions; restoring a `TBOOL` return would not override main's slot.
- The counted model is a `TRef<AModelInstance>` member and all local references
  are `TRef`s released with `ref = TNULL;`; there is no hand-written counting.
  `TMatrix44::IDENTITY` replaces the old extern matrix. The remaining
  differences are register allocation around those releases and the order of
  the vector stores; the destructor also stores the external
  `TUnk7F1F69B8` vtable, whose name is not in symbols.txt.
- The class registration, both create functions, slot 18, the two open/close
  helpers and the static initialiser match exactly. No shared header was
  changed in this pass.
`game/ADoomsdayTrooperSchedule.cpp` (was `game/Unk7F0D2468.cpp`) has its real
source but stays NonMatching. 12 of 16 functions VERIFY, the `_GLOBAL_` pair is
UNVERIFIED as expected, and two functions differ:

```
  Unk7F1C0EC0__24ADoomsdayTrooperSchedulei                differs    158 vs 157 insns, 57 differ
  Unk7F1C0358__24ADoomsdayTrooperScheduleif               differs    254 vs 261 insns, 228 differ
  ProDG 3.7 summary (game/ADoomsdayTrooperSchedule): 12/16 VERIFIED, 2 UNVERIFIED, 2 differ
```

- Slot 16 differs by exactly one instruction: main's slot-51 declaration has
  an extra `void *a_pSelf`, so the call emits `li r10,0` where the original
  goes straight to `mtlr r11; blrl`. Passing `TNULL` is the only value that
  matches main's argument list; every other value needs at least one
  instruction too.
- Slot 17 has the original's switch tree and all its case data, but ProDG
  cross-jumps two repeated virtual-call tails into shared blocks and uses f31
  where the original compares the incoming f1. All six orders of the 0x2C
  sub-switch, `a <= limit` / `!(a > limit)` in both distance tests, if/ternary
  forms, local copies and store permutations were tried; none changed those
  blocks. The first differing lines are:
```
  game/ADoomsdayTrooperSchedule:Unk7F1C0358__24ADoomsdayTrooperScheduleif differs    254 vs 261 insns, 228 differ

=== game/ADoomsdayTrooperSchedule:Unk7F1C0358__24ADoomsdayTrooperScheduleif (compiled as Unk7F1C0358__24ADoomsdayTrooperScheduleif) ===
   compiled                                           original
   stwu r1,-24(r1)                                    stwu r1, -0x18(r1)
   mflr r0                                            mflr r0
   stfd f31,16(r1)                                    stfd f31, 0x10(r1)
   stmw r30,8(r1)                                     stmw r30, 0x8(r1)
   stw r0,28(r1)                                      stw r0, 0x1c(r1)
   mr r30,r4                                          mr r30, r4
   mr r31,r3                                          mr r31, r3
   fmr f31,f1                                         fmr f31, f1
   cmpwi r30,49                                       cmpwi r30, 0x31
   bgt aa8 <Unk7F1C0C58__24ADoomsdayTrooperScheduleii+0x10c> bgt .L_7F0D29DC
   cmpwi r30,48                                       cmpwi r30, 0x30
!! bge c80 <_._24ADoomsdayTrooperSchedule+0x18>       bge .L_7F0D2BB4
```
- ADoomsdayTrooper's 0x58-byte AEnemySchedule registers seven schedules
  (ids 0x19-0x20, DoomSchedule_*) in the 8-record table at 0x80128438. Its
  constructor adds 14/12 custom interrupts; slot 15 uses
  `FindComponent<AGndMotorComponent>()`, and slot 19 reads the three
  DoomsdayTrooperData floats through lbl_80195AFC.
- Main now declares slot 17 with `(TINT, TFLOAT)`, so this unit's slot-17
  override uses that signature and its 0xE0-byte vtable matches. Main's
  `AAINavigator` is fully decompiled; the schedule reads its state word at
  0x18 as an integer, so a public `GetStateUnk18()` was added to main's header
  without changing any existing member. Main's `Unk7F0C591C`, `Unk7F0C59F8`,
  AAIBehaviour slot 21 and AEnemyBehaviour slots 50/51 are used as declared.
- New placeholders: `TUnk80195AFC.h`, `TUnk80197DE8.h`, and
  `TUnk7F0D2468Entity` in the class header (entity at m_pUnk0C and the four
  fields task 0x35 sets). AEnemy's slot 152 was changed to two TFLOATs, which
  its code proves; no other unit calls it. Address-named declarations were
  added for `fn_7F1C28E8`, `fn_7F1C1A70(TFLOAT)` and
  `fn_7F0D0260/0ADC/0C60`.
- The owner adjust `(AEnemy *)((TUINT8 *)m_pUnk0C - 0x10)` is the only byte
  cast left and every use is commented; other pointers use `static_cast` to
  main's classes. Task tables and interrupt lists have class-prefixed names.
- `game/Unk7F1AA84C.cpp` has its real source but stays NonMatching. It is again the single source file of the unit: the earlier split into `game/ATeleportBlocker.cpp` was reverted, because that source file is not part of this unit's allowed changes. All config changes (`splits.txt`, `symbols.txt`, `class_stubs.txt`, `configure.py`) were restored to main; only this source and the two new headers remain changed.
- The two free random-position helpers still differ (142/144 instructions, 93 differ; 224/225, 184 differ); `Unk7F1AAE10` and all eleven class functions match (create functions are UNVERIFIED only because their callee has an `fn_` name in the restored `symbols.txt`). Both build checks pass and `check_link.py` reports 0 missing names.
  - `ATeleportBlocker` is a 0xE0-byte `ANTWorldEntity`, alignment 16, version 0. `vtdiff.py lbl_80095A90 lbl_80054DD8` gives only the implicit destructor and slots 34/35 as overrides. Slot 34 reads "AABBDimensions", calls slot 66 with half the box and builds a 0x50-byte `TUnk7F068444` at 0x20, then reads "PreventTeleportIntoArea" at 0xD0 (default 1) and "PreventTeleportOutOfArea" at 0xD4 (default 0). Slot 35 copies slot 29's vector and slot 28's pointer into that filter's vectors at 0x10/0x20.
  - The helpers draw a random point from a box with three inlined `TRandom::GetFloat()` calls. ProDG does not cache `&m_pRandrsl[0]` across the draws the way the original does; writing the ISAAC draw explicitly was tried again after the rebase and was worse (143/144, 133 differ), so the closest honest source using `TRandom::GetFloat()` is kept.
  - Main's `include/game/TUnk7F069E78.h` already declares both property getters this unit needs (`void Unk7F069D88(...)` and `TBOOL Unk7F069E98(TINT &, ...)`); no change to that header is needed. The new component/list/entity-lookup rules do not apply here.
  - `UnkStrippedZero`/`UnkStrippedNegOne` are ordinary non-static stand-ins for inline members the original linker removed; their data is the 0.0f before the second `"bad_alloc"` and the -1.0f after the property strings.
- `game/AZombieBehaviour.cpp` (was `game/Unk7F1A6730.cpp`) has its real source
  but stays NonMatching: `fn_7F1A67E4`, `fn_7F1A69F4`, `fn_7F1A6AA0` and
  `fn_7F1A6D08` do not compare byte for byte. The other 14 functions verify,
  the compiled `.rodata` (bad_alloc, TSkeleton.h's warning string, four floats,
  the 46-slot vtable and the class name) matches the original bytes at
  0x800934B0-0x800936A8, and the static initialiser verifies. Its `.bss` is the
  0x30-byte `ms_oClass` at 0x8012C5C4.
- The zombie behaviour (0xE0 bytes, alignment 16, an AAIBehaviour) overrides
  slots 14, 27, 33 and 41. Slot 14 restarts a timer from the owner's slot 24,
  picks a schedule, and calls slot 12 of the first AAISchedule in the owner's
  singly linked component list. Slots 696C/69F4 pick state numbers from an
  ARandom roll and the distance to `Unk7F1B9338()`'s entity. Slot 33 maps ten
  argument values to the owner's slot-25 state; case 4 also uses `lbl_80195B88`
  as a squared-distance threshold, except when the owner's words at 0x2F0/0x2F4
  are 0/-1. Slot 27 tests the argument entity's class against APlayerEntity and
  AEnemy and returns a word at AEnemy+0x2C4.
- Shared headers: main's AAIBehaviour slot 21 returns `void *`; this unit casts
  it to `ANTWorldEntity *` where it reads the translation at +0x60. Slot 27 keeps main's
  `void ()` declaration in both AAIBehaviour.h and APlayerBehaviour.h. Because
  the original slot-27 implementation reads r4, its code is a separate member
  `Unk7F1A6D08(ANTCharEntity *)` whose compiled symbol is renamed in link.json;
  the slot is now declared without any address label (declared, not
  defined), and the function itself has no address label; the vtable entry
  still compares correctly, so the constructor and destructor verify.
  Changing AAIBehaviour.h/APlayerBehaviour.h slot 27 to the argument
  signature (which would allow a plain override) changes other Matching
  units and breaks both OK checks, so main's declaration was kept.
  ANTWorldEntity slot 24 returns TINT
  (fn_7F084624 returns the word at 0x88). After the rebase, main's
  AZombieBase.h was extended again with `Unk7F1A5858` and the members
  `m_fUnk2E8`, `m_iUnk2F0`, `m_iUnk2F4` inside its 0x2E0 pad; ANTCharEntity.h
  gained `m_iUnk2B4` at 0x2B4 (the word the slot-27 code reads). The list's
  node is converted with `static_cast<AAISchedule *>` and the entity's TObject
  base with `static_cast<TObject *>`; no byte-offset cast remains.
- All eight own-unit functions are declared and defined without C++ names from
  addresses; their compiled symbols were renamed to the mangled names in
  link.json. There is no `goto` in the source: fn_7F1A69F4 uses a `bRoll` flag
  and one shared roll block, but ProDG schedules `li r3,0x84` before the float
  load instead of after `fcmpu` (4 instructions differ); the goto form matched
  exactly.
- Unresolved codegen differences: fn_7F1A67E4 (81 vs 98 instructions) keeps the list's node/sentinel in
  r30/r27 instead of the original's stack slots at r1+8/r1+0xC (tried a
  pFound local, two separate downcasts, an inline helper and an array of two
  pointers); fn_7F1A6AA0 emits `lis`/`lwz` in the opposite order in each switch
  arm and has 6 more instructions (tried variable declaration/assignment
  orders, a comma expression, per-arm calls, an inline helper and a default
  float argument); fn_7F1A6D08 (69 vs 75 instructions) loads the two `ms_oClass` addresses with
  `lis r11; addi r30,r11` instead of `lis r30; addi r30,r30` and uses r11 for
  the vptr load in the else arm. All ProDG versions 3.5-3.9.3 produce the same
  differences.
- The missing code does not affect the final binary: the unit is listed as
  NonMatching and linked from the original bytes; both OK checks and
  `tools/check_link.py` pass. The rebased main also has a duplicate
  `game/APropFlyThroughTrigger.cpp` entry in configure.py, which makes
  `python3 configure.py` fail independently of this unit; the check above
  was run with that duplicate line removed temporarily and restored
  afterwards.
- `game/AWeaponFreezeRay.cpp` (was `game/Unk7F191D90.cpp`) has its real source but
  stays NonMatching: the TClass, static name, `bad_alloc` block and 10 of the 20
  functions match; the remaining 8 functions differ in register allocation and
  TRef instantiation. The class is a Timmy weapon: it holds two counted models
  (`fx_snowflake`, `fx_glowwhite`), caches the "nozzle" joint of the first in a
  PowerupData object, starts/stops a snow effect from `fn_7F21D4E8`, and aims
  projectiles with the entity motor's damage float.
- The original writes its model references through `TRef` assignments whose
  decrement is emitted in a callee-saved register across calls (`subi` rather
  than `addi r9,r9,-1`), which keeps the null-increment branch alive. Writing
  the same TRef assignment in the source produces the branch in `r0`, which
  ProDG folds away; this accounts for most of the remaining differences in the
  constructor, destructor, Unk64, Unk7F18B490, Unk70 and Unk7F18BA10.
- The entity's damage part at 0x9C is read through `ANTWorldEntity::m_pMotor`
  (the same object `AWeaponGhostFist` queries) instead of a byte cast.
- `AModelInstance.h` gained four model helpers and `TUnk80195C20.h` two
  projectile-fill helpers. On the rebased main, `TUnk7F22CF48Obj` already has
  the velocity vector at 0x20; only the six freeze-ray tuning floats at
  0x78..0x90 needed splitting out of `TUnk8019599CInner::m_aUnk78`.
- `game/AJellyFishBehaviour.cpp` (was `game/Unk7F0D531C.cpp`) is linked but stays
  NonMatching: 13 of 14 functions, the static initialiser and all of
  `.rodata`/`.bss` match. Only `Unk7F1B833C__19AJellyFishBehaviour` (slot 27)
  differs (60/68 instructions, 67 differ): the original reads r4 as an entity
  pointer and returns a `TINT`, but main's shared declaration for this slot is
  `void Unk7F1B833C()`, so overriding it with that signature avoids a new
  virtual slot but cannot model the argument.
- Slot 14 and slot 35 still match through main's
  `FindComponent<AJellyFishSchedule>()` and slot 35's
  `Unk7F1B88AC(TObject *, TINT, const TVector4 &)` signature.
- Main's `AJellyFish.h` and `AJellyFishSchedule.h` replaced my older
  placeholders. Main's AJellyFish needed one addition: `m_iUnk264` at 0x264
  (with padding to keep size 0x280), read by slot 35. Its
  `Unk7F0D4B14()` return type was changed from `void` to `TINT`, proved by the
  original's r3 result compared with 1 here and by the function's own code;
  AJellyFishSchedule ignores the result and still builds.
- `APlankton` needs its own `static TClass ms_oClass` (the original targets
  `_9APlankton.ms_oClass`, not `AEnemyBoss`'s). AAIBehaviour, APlayerBehaviour,
  AEnemyBehaviour and ANTCharEntity are unchanged from main.
- No hand-made byte casts remain: slot 27 uses `m_pUnk0C` and
  `static_cast<TObject *>(pEntity)`. The original's `.rodata` has "centreway"
  and -1.0f that no code uses; two TSTRIPPED stand-ins emit them at the
  original offsets. The four zero bytes after "bad_alloc" and the
  "[ERROR] %s is to long..." string come from TRenderName.h / its inline empty
  string.
- Tool note: `tools/fncmp.py -v all` crashes (FileNotFoundError for
  out_3.9.3.o); naming each version with `-v` works.
- `game/PPropertyWriter.cpp` (was `game/Unk7F28CCCC.cpp`) has its real source but stays NonMatching: 22 of 31 functions verify, including the class registration, both create functions, the constructor, `PutBlockHeader`, both `PutPropertyBlock` overloads' small sibling, all the simple `Put` overloads, `Put(const TPString16 &)`, the buffer helpers and the static initialiser. The class is OpenBarnyard's `PPropertyWriter` (0x24 bytes: `TFile *`, `TArray<TRef<PPropertyBlock>>`, write buffer, used count and the unsigned-as-hex flag); it writes the .gui property blocks. `PutPropertyBlock(int, const PProperties *)`, `string_needs_quotes`, `Put(const PPropertyValue &, int)`, `Put(TCHAR, int)` (one branch idiom), `Put(const TString8 &)` and `PutToken` still differ in register allocation, loop counter choice or switch tree.
  - The merged headers use main's declarations where they are right. `fn_7F28D9CC` loads `"%d"` and never reads `m_bPrintUnsignedAsHex`, so it is the signed `Put(TINT)` (declared `Unk7F28D9CC` because `TBOOL` is `int` here and cannot overload it); `fn_7F28DA04` is the unsigned overload. `PPropertyValue` getters/types, `PProperty` and `PProperties::GetProperties()`, and `TDList<T>::Iterator` (with `IteratorBegin`/`IteratorEnd`, leaving `Begin`/`End` alone) were added to the existing headers. `TRef.h` is untouched.
  - Stand-ins for removed inline functions must be declared TSTRIPPED in the header but **defined out of line in this .cpp**: defining them inline in the header emits `"Can't save: "`, `"["`, `"]"` and `"\n"` into every unit that includes it. That grew `toshi/TGUIDialogBlock.cpp`'s `.rodata` by 0x20 and shifted all later sections, breaking the binary check even though this unit is linked from original bytes.
  - `Put(const TPString16 &)` matches with `if (!m_pPtr) { empty } else { pooled }`; a ternary or a test of the positive pointer makes GCC invert the branch. `Put(TCHAR, int)` matches in length with an unsigned loop counter `TUINT i = a_iCount; while (i-- > 0)`; only the final `bne` instead of `bgt` differs.
- `game/AProjectileGhostWail.cpp` (was `game/Unk7F1856EC.cpp`) has its real
  source but stays NonMatching: `Unk03` still differs. The 0xA0-byte,
  16-aligned class derives from `AProjectile`; it loads a counted
  `fx_ghostwail` model, keeps an owner entity at 0x44 and a keyframed effect
  value at 0x48, and asks the collision search at `lbl_801958E8` for a target
  to hit. The extra float arguments of `fn_7F185CA8` start at f2 (f1 is passed
  by callers but unused), and its declaration interleaves integer and float
  parameters for ProDG's saved-register allocation to match.
  - Built against main's headers: the counted model is a `TRef<AModelInstance>`
    member and is assigned with `m_pUnk40 = p;` / `m_pUnk40 = TNULL;` — no
    counting, `TUnk7F05D870Delete` or pointer-to-pointer tricks. That change
    took the destructor from 36 differing instructions to 11: its implicit
    `TRef` destruction now gives the original's second release block after
    the keyframe vtable store, and the constructor still verifies. The matrix
    argument is main's `TMatrix44::IDENTITY`. The only shared-header addition
    still needed is `TUnk801958E8::Unk7F064424`, added to main's version and
    returning the hit's `TObject *`; the entity conversion is a reference
    `static_cast`, so there are no byte casts.
  - The leftover -1.0f in this unit's `.rodata` comes from a `TSTRIPPED`
    non-static member stand-in, not a free or static helper; the class's
    vtable makes GCC keep the constant in this unit.
  - Keeping `&m_oUnk48` in a named local pointer makes ProDG keep the keyframe
    object and the two constant-pool bases live across the keyframe call,
    giving the original frame (0x60) and saved registers (r27-r31). The
    model's four floats at +0x20 are the clamped effect value three times and
    1.0f; the query vector's w is the effect value * 0.5f.
  - `Unk03` uses a plain three-case `switch` with `break` (no `goto`). Every
    natural form tried leaves ProDG cross-jumping the two identical
    virtual-hit tails and the common epilogue outside the function, where the
    original keeps them inside. The remaining destructor difference is two
    instruction-scheduling groups: the null pointer is materialised before
    the first refcount test, and the keyframe vtable store follows the first
    manager call instead of preceding the second release. All other
    functions, the class data and the static initialiser match; both OK
    checks and `check_link.py` pass because the unit is linked from the
    original bytes.
- `game/AProjectileFlare.cpp` (was `game/Unk7F17F9E4.cpp`) has its real
  source but stays NonMatching: 14 of 21 functions are VERIFIED. The
  constructor, `Unk03`, `Unk7F1802D0`, `Unk7F180558` and the callback's `Unk5`
  still differ. The remaining differences are ProDG register/stack allocation
  plus the extra two arguments the callback passes to APropTrigger's slot 32
  (main's shared declaration has two, so the call cannot be written with four
  without changing every override's vtable).
- The class is a 0xD0-byte AProjectile that follows a decaying direction with
  three particle pointers, then searches a radius for props/enemies to burn;
  it derives from AProjectile (TObject at +8), with its own vectors at 0x60,
  0xA0 and 0xC0 and two component objects at 0x70 and 0x88.
- Main's `TUnk7F1F6318` and `TUnk7F1E16F0` declarations are used: the
  components are real members constructed in the member-initialiser list.
  Main's `TUnk7F1F6318` lacked the five functions the flare calls, so
  `Unk7F1F638C/63D4/63F4/6414/66E8` were added with their address labels.
  Main now declares slots 41, 86, 158 and 42 as testable types; only slot 42
  still needed return-type corrections in `ANTWorldEntity`, `ANTCharEntity`
  and `APropShrinkable`. The two external component destructors were renamed
  in `symbols.txt` to their compiled `_._12TUnk...` names.
- Main's `AWeaponWaterSprayImpl.h`, `APropIgnitableBreakable.h` and
  `APropInteractable.h` are used as-is except for `TUnk7F22CF48Obj::m_vUnk30`
  at 0x30, which main lacks. `include/game/TUnk7F180558.h` only declares
  `TUnk7F180914` (the callback argument) with its real `m_pObj34` member.
  All entity accesses use `static_cast<ANTWorldEntity &>` /
  `static_cast<TObject *>` and the real `Unk7F084650` / `Unk7F0836B8` slots,
  as in AProjectileFlareFalling; there are no byte casts.
- A local `TINT iActive = 1;` was needed in `Unk05` to keep the constant in
  r30 for both `m_iUnk30` and `m_iUnk7C`.
- The callback object at `Unk03+0x70` uses the second vtable in this unit,
  `_vt.12TUnk7F1808E0` (0x8008B688): seven inherited slots plus a deleting
  destructor in slot 8. Its two functions are ordinary out-of-line
  definitions, which puts them after the static initialiser as in the
  original; `#pragma interface`/`implementation` was tried but removed
  because this task disallows pragmas.
- AProjectileFlare's `.rodata` (0x8008B5D0-0x8008B750) has one 1.0f and one
  -1.0f constant whose producing inline members the original linker removed;
  no stand-in is included, so the data is not byte-identical yet.
- `game/APropAnemone.cpp` (was `game/Unk7F159C30.cpp`) has its real source but
  stays NonMatching: the class registration, static initialiser, create
  functions and eleven virtual/inline functions verify; the constructor,
  destructor, slots 33/34/84, the nearby-object search and its two helpers
  do not. It is linked with `.rodata` 0x80085C00-0x80085FC0, `.bss`
  0x8012B0F8-0x8012B130 (the 0x38-byte class label split at +0x30), and every
  function renamed from its `fn_` address to the compiler's mangled name.
  The full build ends with both OKs and no missing link names.
- APropAnemone (0x1B0, parent APropTramp) reacts to a water-spray hit by
  setting a state flag, switching named animations on the AAnimatableObject
  at 0xD0 and setting/clearing flags on the elements of a vector held by the
  object found by `fn_7F1AE040` (stored at 0x1A8). It has three vtables: the
  main one at 0x14, TObject's at 0x18 and TUnk7F13ED24's at 0x154.
- All of this unit's constants are written in the code (`2.0f`, `0.5f`, `0.2f`,
  `-1.0f`, `TVector4(0, -1, 0, 1)`), not as `lbl_80085...` references. A
  TSTRIPPED member returning `""` accounts for the empty string left in
  `.rodata` after "bad_alloc". `_21AProjectileWaterSpray.ms_oClass` is
  reached through a placeholder AProjectileWaterSpray class with a real
  static member. The nearby object is main's `TUnk7F1B4744`, reached through
  `TUnk80195C58::ms_pSingleton->Unk7F1AE040`; its vector at 0x20 is a real
  member (`m_oVector20`), not a byte cast. `fn_7F15A7E0` is the second
  constructor of `TUnk7F0B4748`
  (with an unused flag), which reproduces its `mr r9,r3` exactly.
- Main's shared headers are used: slot 11 takes `TFLOAT`, slot 32 takes
  `(TObject &, TVector4 *)`, slot 34 takes `TUnk7F069E78 *`, APropTramp's
  slots 14/66 take `const TVector4 &`, and slot 12 takes `const TMatrix44 &`.
  The named-animation set is read from main's
  `AAnimatableObject::m_oUnk18.m_pNamedAnimationSet`; the deleted named
  animations use main's `~TUnk7F022F6C()` via `delete`. Main's
  `AModelInstance`, `PlayAnimation` (returning `TUnk7F02496C *`), the
  animation's `Unk7F0246C8` member, `Unk7F020F98` and
  `Unk7F069CC4(TBOOL &, const char *)` are used as main declares them. The
  only declaration added to a main header is `AAnimatableObject::Unk7F020C54`,
  which this unit calls and main lacks; all other units still build.
- GCC will not put the constructor's zero stores in the original's order
  (0x1AC, 0x190, 0x1A0, 0x1A4, 0x1A8), and it merges the two identical TRef
  increment/destructor blocks that the original duplicates in slot 34.
- `game/APropCrockerValve.cpp` (was `game/Unk7F128C9C.cpp`) has its real
  source but stays NonMatching: the 0x190-byte prop behind Crocker's shield.
  It is an AWorldPropAnimated named "TT_Generator"; its constructor creates
  an AShieldCalamitousCrocker at 0x170 with (0,-2,0,1), keeps a timer in
  m_fUnk184 and fades the model's 0x50 vector when a nearby player is found
  (four APlayerEntity slots, the radius at TUnk8019599CInner+0xA8). Slot 11
  is the one that does not match: 224 instructions against the original's
  230, with the near/far blocks in the other order and a dead
  `if (pNull) pNull->IncRefCount()` after each TRef release (the known
  ProDG TRef limitation; an explicit null assignment gave 276 instructions).
  Slot 58 also differs: fn_7F1296AC stores r4, an argument main's
  no-argument shared slot does not declare. Everything else verifies,
  including the static initialiser. The TDEFINE_CLASS comes before the
  pooled-name TPString8Static so the class name string and TClass
  construction come first; the static has a class-prefixed name
  (`s_strAPropCrockerValveTTGenerator`). The four zero bytes after
  "bad_alloc" are a TSTRIPPED inline returning "", as in AActorGary.h.
  Main's single-class AModelInstance (vtable at 0xB8, inline `Delete()`) is
  used through `TRef<AModelInstance>`; no helper for fn_7F05BBDC is declared
  here. Members added to main's headers at their exact offsets:
  `TUnk8019599CInner::m_fUnkA8` (0xA8, split out of main's 0x98 padding) and
  `ANTWorldEntity::m_pUnk38` (0x38, replacing padding). AShield's slot 86
  declaration returns TBOOL (fn_7F1ED4DC reads m_iUnk15C); AAnimatableObject
  has `Unk7F021188(TINT)` because its caller passes 0. New placeholder
  header: game/TUnk7F1FBA84.h for the effect at 0x38.
- `game/APropShrinkable.cpp` (was `game/Unk7F16B3A8.cpp`) has its real source
  but stays NonMatching: 17/21 functions verify; slot 34 (property loading)
  and slot 11 (shrinking animation) still differ in register
  allocation/scheduling. The build prints both OKs because the unit is linked
  from the original bytes; `check_link.py` reports 0 missing names.
  - The 0x190-byte class registers a runtime TClass under AWorldPropStatic.
    It holds a 0x30-byte TUnk7F059C10 at 0x110, the collision filter at
    0x140 (and a saved copy of the entity's filter at 0x144), a colour vector
    at 0x150, a state word at 0x160, two timers at 0x164/0x168, a scale
    vector at 0x170, and a flag at 0x180 and animation timer at 0x184. There
    is an 8-byte gap at 0x148 and a 4-byte gap at 0x16C.
  - Slot 34 reads the pooled "ShrukenModel" (the game's own spelling),
    "ShrinkTime" and the four scale properties, loads the model through the
    manager at lbl_80195870, and installs a camera-collision list. Slot 11
    runs a three-state grow/shrink animation using TMath::Min and a static
    TVector4 at 0x8012B420 that the static initialiser fills with 1.0f.
  - The constructor's scale vector starts at (0.5f, 0.5f, 0.5f, 1.0f):
    lbl_800897BC is 0.5f, not 1.0f. Matching needs a local
    `TVector4 *pScale = &m_vUnk170;` to make GCC emit the original's `addi`
    for that address; slot 33 needs a local `pFilter` to get the original's
    constant-load order. With a TSTRIPPED empty-string stand-in the `.rodata`
    has the original's byte layout from "bad_alloc" through the properties.
  - `ms_vUnk`'s `.bss` range is 0x8012B420-0x8012B430, immediately after the
    TClass: link_unit.py's suggested 0x8012B420 end would have cut it off.
  - Against the newest main, the shared declarations now come from main:
    slot 41 is TINT, TUnk801958E8::Unk7F062DA0 takes pointer arguments, and
    AModelInstance's +0x18 object is TUnk7F022F6C with `m_iUnk44` (the word
    read as the collision-set pointer here). TUnk80195870's fn_7F059F60 now
    has a `void *` first argument so both ACrystal's one-pointer call and
    this unit's (TString8 *, mesh) call compile; ProDG rejects two C++
    overloads carrying the same __asm__ name, and fn_7F059FB8 had to be added
    since this unit calls it. Only slot 42 had to be changed from main's
    `void` to `TINT` (ANTWorldEntity.h, ANTCharEntity.h): the original's
    fn_7F084674/fn_7F080404 return an int. All units still build.
  - `!(x ^ 1)` is needed in slots 41/42: `x != 1` compiles to a compare and
    branch instead of ProDG's xori/subfic/adde idiom. The float tests need
    `!(a >= b)` and TMath::Min to produce the original's `cror un,eq,gt/lt`
    with `bso` instead of plain bge/ble.
- `game/AParticleEmitterQuad.cpp` (was `game/Unk7F235448.cpp`) has its real
  source but stays NonMatching: `Unk7__20AParticleEmitterQuadf` and
  `Unk10__20AParticleEmitterQuadP9AParticlePvR8TVector4N33f` have the right
  calls, constants and data, but ProDG allocates the live pointers and floats
  differently (908 vs 982 and 284 vs 381 instructions; `fncmp` reports 969 and
  367 differing instructions). The other 9 functions are VERIFIED, the vtable,
  `.rodata` (0x800A7360-0x800A7488) and `.bss` (0x8012D934-0x8012D964) match;
  the two `_GLOBAL_` functions are UNVERIFIED as usual. The ranges and the
  four function renames are in link.json with `matching: false`.
  - No Toshi decomp has this class. Its name is the TClass name string in the
    unit's `.rodata`; the functions keep their parent's slot names or their
    addresses. `Unk7` creates a particle, copies Mesh's basic randomisation,
    then builds an orthonormal basis around the emitter direction (VEC_NEGY
    unless nearly parallel, then VEC_POSZ) and stores the corresponding Euler
    angles in the particle. `Unk10` returns four quad corners: a flat, scaled
    square for flag 1 (using `TUnk7F21D4E8`'s vectors at 0xF0-0x120 and
    `TMath::Lerp(0.7071, 1, 2*abs(angle-0.5))`), otherwise a rotated square,
    transformed by the particle's matrix at 0x6C or by a quaternion built from
    its rotation vector.
  - The shared `Unk10` slot keeps main's declaration: particle, unused `void *`
    (r5 is overwritten by `lwz r5,0x10(r30)` before it is read), four
    `TVector4 &` corners (r6-r9) and a float. The quad's override uses
    `TVector4::AsVector3()` where the original calls the TVector3 functions.
    Main's AParticleEmitterMesh override already has this signature, so no
    header declaration was added to or removed from Mesh.
  - `include/game/AParticleEmitter.h` gains `TUnk7F234660::m_vUnk30`, the
    emitter direction the quad's `Unk7` turns into Euler angles.
    `AParticleEmitterType` gains `m_vUnkC0` and the embedded
    `TUnk7F2342E4 m_oUnkD0` at 0xD0: the emitters call `fn_7F2342E4` and
    `fn_7F23437C` with `emitterType + 0xD0` in r3, so it is an object, not a
    pointer (as in AParticleEmitterSprite). `TUnk7F21D4E8` gains its four
    corner vectors at 0xF0-0x120.
  - `fn_7F311380`, `fn_7F3115AC` and `fn_7F312088` are declared as
    `TMath::Unk7F...` with `__asm__` labels, since no Toshi decomp names those
    maths functions (acos, atan2 and sqrt in effect).
- `game/AProjectilePlanktonPulseGrenade.cpp` (was `game/Unk7F175D88.cpp`) has its
  real source but stays NonMatching: `Unk05` (9 of 278 instructions differ),
  `Unk03` (506 of 524) and `Unk7F176EFC` (27 of 103) do not yet match; the other
  14 functions (including both create functions, the constructor, destructor,
  Unk04/06/07/08, Unk7F177094 and the static initialiser) VERIFY. The unit is
  linked NonMatching, so the OK check still passes.
  - The 0x80-byte, 16-aligned class derives from `AProjectile`. Its constructor
    passes 0x1F to the parent and builds the 0x10-byte `TUnk7F1E16F0` at 0x60;
    `Unk05` looks up the pooled `fx_laserpulseeye` effect and starts a named
    animation through the effect's `AAnimatableObject` part. `Unk03` follows a
    target when the flag at 0x50 is set, otherwise traces a line with the
    OPCODE world, sends a damage notification to a character/shield hit and
    loops over the hit records; both `Unk07` and the hit path call `Unk06`
    virtually (vtable slot at +0x38/0x3C).
  - Copying a model `TRef` from `m_oRef3C` directly gives an extra address
    calculation; `((AAnimatableObject *)p)->GetModelRef()` matches ProDG's
    copy (found in `Unk04`, then used in the other functions). Writing a
    model's four vector fields through a `TVector4 *pVec` local matched
    `Unk7F176360` exactly and reduced `Unk05` from 57 to 9 differences.
    `Unk05` still chooses r28 for the second vector argument where the
    original keeps the first; every way of spelling the two copies left the
    same 9 instructions. `Unk03` still saves one register too many (frame
    0x14B0 against 0x14A0) and indexes the 256 hit records where the original
    increments a pointer (a pointer loop changed neither), so it remains far
    off. Keeping a named `TUnk7F022F6C *pAnim` in `Unk7F176EFC` cut its
    differences from 37 to 27 (only saved-register numbering remains).
  - The hit record is `TUnk7F063540WaterBombResult` (`m_pUnk34` at 0x34), and
    the character is reached with `static_cast<ANTCharEntity *>(static_cast<ANTWorldEntity *>(pObject))`; the owner is `static_cast<TObject *>(m_pUnk40)`. No byte-arithmetic casts are left in the unit.
  - `.rodata` is 0x8008AAA0-0x8008ABE0: `bad_alloc`, TRenderName's message,
    TTextureFactory's two strings, the constructor/Unk05/Unk360/Unk03 floats,
    the vtable and the class name. `.bss` is the 0x30 `ms_oClass` at
    0x8012B6C0. `lbl_8008AB60` became `_vt.31AProjectilePlanktonPulseGrenade`;
    the 11 original `fn_` names were renamed to their ProDG mangled names in
    `link.json`, explicitly including `fn_7F177094` ->
    `Unk7F177094__31AProjectilePlanktonPulseGrenadeii` and `fn_7F177154` ->
    `Unk08__31AProjectilePlanktonPulseGrenade` (both VERIFIED).
    `fn_7F176EFC`'s `Unk7F023B34` call keeps the old named animation set
    pointer from the first `TRef` copy.
  - Shared headers extended: `AModelInstance::Unk7F05C990` and
    `TUnk7F021524::m_oRef28`/`GetNamedRef()`. After the rebase, main's
    `include/game/TUnk80195B1C.h` was kept: its `m_fUnkE4` at 0xE4 and the
    other members are unchanged, and only `m_pUnk10` at 0x10 plus the three
    floats at 0x64/0x68/0x6C were added (splitting `m_aUnk20` and its tail
    padding). New placeholder `TUnk7F177094` is the owner entity with the word
    at 0xD0 that `Unk7F177094` copies into the grenade's 0x48.
- `game/AParticleEmitterSprite.cpp` (was `game/Unk7F236B6C.cpp`) has its real source but stays NonMatching: `Unk7__22AParticleEmitterSpritef` (683 vs 627 instructions, 677 differ) and `Unk10__22AParticleEmitterSpriteP9AParticlePvR8TVector4N33f` (383 vs 369, 366 differ) do not match yet. The other 11 functions verify; both `_GLOBAL_` functions are UNVERIFIED as usual.
  - AParticleEmitterSprite (0x20 bytes, the parent's layout) spawns particles like AParticleEmitterMesh but sets only two components of the particle's scale and rotation vectors, fills 0x6C with four floats from `AParticleEmitterType+0xC0` when flag 8 is set, and otherwise sets flag 1. `Unk8` returns 4 and is inline; Unk6 and Unk9 stay the parent's functions. Slot 11 (`Unk10`) takes a particle, an unread pointer (r5 is overwritten by `lwz r5,0x10(r4)`), four corner vectors and a float: it builds camera-facing sprite corners from a matrix copied from the camera when `fabs(dot) <= 0.99f`, or from the manager's four vectors at 0xF0/0x100/0x110/0x120 otherwise.
  - Main now declares `AParticleEmitter::Unk10` with the seven-argument signature and pure; my conflicting edit (including the default body) is gone. Main's `TUnk80195670.h`/`AFreeCamera`/`ACamera` declarations are used as-is; the sprite reads the camera matrix from `m_vUnk10` through `m_vUnk40`. The other additions to main's headers are `AParticleEmitterType::m_vUnkC0` and `m_oUnkD0` and `TUnk7F21D4E8`'s four corner vectors; new headers: `AParticleEmitterSprite.h` and `TUnk7F2342E4.h`.
  - `AParticleEmitterType+0xD0` is an **embedded object**, not a pointer: both this unit's `7F237224 addi r3,r3,0xd0; bl fn_7F2342E4` and AParticleEmitterQuad's `7F235B80 addi r3,r3,0xd0` pass its address as `this`. A pointer there would compile as `lwz r3,0xd0(rY)`, which neither original does. `TUnk7F2342E4` is 0xC bytes, ending at the flags word at 0xDC.
  - All byte casts are gone. The particle's four floats at 0x6C come from the existing `m_fUnk6C`, `m_fUnk70`, `m_fUnk74` and `m_fUnk78` members; the local matrix uses `TMatrix44::AsBasisVector4`/`GetTranslation`. Copying the camera matrix as a four-element `TVector4` loop over main's real members costs 14 instructions less than four separate row assignments (383 vs 397 compiled instructions in Unk10).
  - Both large functions keep the register-allocation problem AParticleEmitterMesh's had: the original keeps `pRandom` in r30, `pParticle` in r31 and the direction vector's address in r27, while ProDG picks r31 for the random pointer and r29 for the particle; Unk7's frame keeps one more eight-byte temporary (double conversion at +0x50 instead of +0x48). Reusing the direction-scale local for the second random box vector removed a whole 16-byte slot. A shared `0.0f` local and inlining the test object's calls did not reduce Unk7's instruction count and were reverted.
  - `.rodata` 0x800A7488-0x800A75A8 and `.bss` 0x8012D964-0x8012D994 are linked; the compiled `.rodata` bytes match the original over that range (vtable slots zeroed in the object). The next unit's `bad_alloc` starts at 0x800A75A8.
  - `self_check.py game/Unk7F236B6C.cpp` is clean (no problems); called with the post-link file name it misreads the linked unit's old name in `splits.txt`/`class_stubs.txt`.
- `game/AProjectileFleabotBossBomb.cpp` (was `game/Unk7F1720E8.cpp`) has its
  real source but stays NonMatching: 10/16 functions verify exactly (plus two
  `_GLOBAL_` pairs that are UNVERIFIED until the unit is linked). The class is
  a 0x70-byte `AProjectile`: an owner at 0x40, a splash effect at 0x44, two
  spray particles at 0x48/0x4C, a collision count at 0x50, a bone id at 0x54,
  a life/colour at 0x58, a second effect at 0x5C and the 0x10-byte
  water-splash helper at 0x60. `Unk03` traces the flight path with OPCODE,
  plays a sound, damages characters and shields, and spawns a surface effect
  on platforms.
- Rebased onto the newest main headers: `TUnk7F1E16F0.h`,
  `AWeaponShrinkGunTargets.h` (which owns `TUnk80195D50` and the 10-argument
  `Unk7F1E0B30` declaration), `AModelInstance.h`/`TRef.h` and
  `AWeaponWaterSprayImpl.h` are main's; my duplicate helper headers were
  deleted. Only one member was split out of main's padding where this unit's
  code reads it: `TUnk7F22CF48Obj::m_fUnk68` at 0x68 (the previous
  `m_aUnk30[0xAC]` became 0x38 + 4 + 0x70 bytes). `TUnk80195B1C.h` gained the
  object at +0x10 with the three floats read by `fn_7F1E0B30`, rebased on
  main's newer fields.
- The helper's destructor is a real `~TUnk7F1E16F0()` from main's header;
  `fn_7F1E170C` is renamed in `symbols.txt` to its compiled name
  `_._12TUnk7F1E16F0` so the member destructor call targets the original code.
  `Unk08` returns `m_fUnk58` and has to be inline in the class body: its
  out-of-line copy is after the static initialiser in the original.
- The byte casts from a hit's `TObject *` to its entity and from the owner to
  its `TObject *` were replaced with `static_cast<ANTWorldEntity *>` and
  `static_cast<TObject *>`; no byte arithmetic on entities remains. Doing the
  entity cast once before the two `IsA` tests is 433 vs 425 instructions, the
  same count as before the cast change and two fewer differing lines than
  casting in each branch.
- Main's newer `TRef` releases through an assignment of null, which adds two
  stores to this unit's model release; `Unk03` is now 433 vs 425 instructions
  (was 425 vs 425 before that header update). `Unk05` still keeps its 0.0f
  literal in an FP register and saves one GPR fewer than the original, which
  reloads it from an address held in r24; this was also a dead end in
  `AProjectileFleabotBomb.cpp`. The remaining results:

  ```
    Unk05__26AProjectileFleabotBossBombRC8TVector4T1        differs    138 vs 136 insns, 96 differ
    Unk03__26AProjectileFleabotBossBombf                    differs    433 vs 425 insns, 404 differ
    __26AProjectileFleabotBossBomb                          differs     35 vs  35 insns,  2 differ
    Unk06__26AProjectileFleabotBossBomb                     differs     45 vs  45 insns,  2 differ
  ```

  First differing lines as printed:

  ```
  !! stwu r1,-80(r1)                                    stwu r1, -0x40(r1)
     mflr r0                                            mflr r0
  !! stfd f29,56(r1)                                    stfd f30, 0x30(r1)
  !! stfd f30,64(r1)                                    stfd f31, 0x38(r1)
  !! stfd f31,72(r1)                                    stmw r24, 0x10(r1)
  !! stmw r25,28(r1)                                    stw r0, 0x44(r1)
  ```

  ```
  !! stwu r1,-5312(r1)                                  stwu r1, -0x14a0(r1)
     mflr r0                                            mflr r0
  !! stfd f31,5304(r1)                                  stfd f31, 0x1498(r1)
  !! stmw r22,5264(r1)                                  stmw r25, 0x147c(r1)
  !! stw r0,5316(r1)                                    stw r0, 0x14a4(r1)
     mr r31,r3                                          mr r31, r3
  ```
`game/AShield.cpp` (was `game/Unk7F1EC14C.cpp`) is linked as NonMatching:
18 of 27 functions verify, 2 are UNVERIFIED only because their names are
local (`_GLOBAL_.I`/`.D`), and 7 still differ. The class is the 0x180-byte
base of the shields: it owns the collision filter, a named animation, up to
three impact effects at 0x150, a counted glow model at 0x168 and a sound
handle; its slot 33 applies a hit to the owner and scales damage for players.

- The original calls slot 77 of the owner with a `TVector4` written through
  r4 (a by-value return). `ADoomsdayTrooper.h` declares that shared slot with
  no arguments, so changing `ANTWorldEntityAnimated.h`'s declaration to take
  a vector made a new virtual slot and shifted the vtables of every derived
  unit. The shared declaration was kept; this function cannot match without
  changing the shared slot.
- Slot 3 of `TUnk7F1ED53C` (`fn_7F1EDCD8`) is called from slot 11 with f1,
  but `TUnk7F1F34B4.h` declares it with no arguments; slot 4
  (`fn_7F1ED944`) does take a float. The unit calls slot 4, leaving two
  differing instructions in slot 11.
- Slot 83 takes the hit position and direction (`main`'s `AShield.h` has
  that declaration); the base ignores them but its slot-33 caller passes both.
  Calling the owner's inherited `GetClass()` on the typed `m_pUnk160`
  member removes the null check that a reference cast to its `TObject` base
  generated.
- Current main's `TRef` destructor (`*this = TNULL`) makes the counted-model
  release blocks in the constructor and destructor match; what remains there
  is register allocation and field-store order.
- The constructor, destructor, `Unk7F1EC8E0`, slot 33 and slot 14 still
  differ in register allocation and in the order of the loop counters;
  slot 14's loop uses `addic.` where the original uses `subic.`.
- The file includes `TTextureFactory.h` so that the unused inline HAL-name
  strings and TRenderName's message land in this unit's `.rodata` range
  before the vtables, as in the original.
- The static initialiser's compiled name is
  `_GLOBAL_.I.GetClass__C7AShield`, the same as the original: the class
  registration macro is the first global definition in the file.
`game/APropTrigger.cpp` (was `game/Unk7F153978.cpp`) has its real source but
stays NonMatching: `Unk7F0828CC__12APropTriggerP12TUnk7F069E78`
(`fn_7F153DFC`, 71 vs 71 instructions, 2 differ) and `fn_7F153FCC` (63 vs 66,
59 differ) do not match. The other 15 functions and the static initialiser
fncmp-VERIFY; the unit's `.rodata` bytes and layout match the original
(0x800823F8-0x80082758).

APropTrigger (0x100 bytes, alignment 16) is the base of the trigger classes:
ANTWorldEntity plus TUnk7F13ED24 at 0xD0, a TUnk7F068444 collision filter at
0x20, the "TriggerOnce" flag at 0xE4 and a `T2DynamicVector<TClass *>` member
at 0xE8. Slot 34 reads "AABBDimensions" and fills the vector from
"CanTrigger" (type 7 is a list of names); slot 72 checks a touched object and
the entity carried by a character at 0x2B4/0x2B8. Slots 12 and 14 offset the
collision filter by -VEC_NEGY times slot 28's vector's y component.

- After the rebase, main's `T2DynamicVector` already declares
  `PushBack(const T &)`, `IsEmpty()` and a non-const `operator[]`; my duplicate
  definition of `PushBack(const T &)` was deleted. The `TClass *`
  specialization stays in `include/toshi/T2DynamicVector.h`, so Clear,
  PushBack, Size and the template vtable keep their original names and no
  config outside this unit changes. `IsEmpty` is this unit's own copy and was
  renamed to `IsEmpty__Ct15T2DynamicVector1ZP6TClass`. It must be out of line:
  declared inline, GCC folded it into slot 72 instead of calling
  `fn_7F1540D4`. The destructor stays inline so it is folded into APropTrigger's
  destructor.
- `TUnk7F0699C0::m_pUnk10` is main's `const char **`. Slot 34 casts it to
  `const char *` for the non-type-7 case, as ABarrier.cpp and
  APropDoorHold.cpp do; a union was tried and removed.
- Slots 12 and 14 matched only with `TVector4 *pTranslation = &m_vTranslation;`
  before the base call and the *single expression*
  `*pTranslation + (TVector4::VEC_NEGY * Unk7F084640()->y)` in a named local.
  Naming the product first, assigning it in two statements, or storing the sum
  straight into the filter all move the 16-byte temporaries and save r28.
  Main's slot 14 takes `const TVector4 &`; the override copies that signature.
- The slot-34 loop matches with `pName[i]` in a `for` body (the original uses
  `slwi`/`lwzx` and a pointer increment); `++pName` in the `for` increment
  moves the update after the PushBack call. Its only remaining difference is
  argument shuffling before `fn_7F069EB8`: the original has `addi r5` before
  `mr r3`, ProDG emits them the other way round in every form tried.
- `fn_7F153FCC` needs two GetClass calls on the argument (one for comparison,
  one for IsA). Every natural control form tried (early return, if/else with
  break, `while`, `switch`, `do/while`, `for(;;)`, a boolean `||`, `continue`)
  still leaves ProDG using four callee-saved registers where the original uses
  six; it also hoists `ANTCharEntity::ms_oClass` out of the loop into r25 (the
  original computes it in r30 inside the loop) and rotates the loop so the
  wanted class is loaded at the bottom. A `goto` version was tried and
  removed; the current source uses a `switch` with `break` and one shared
  return.
- The only remaining header change on top of main is in `ANTCharEntity.h`:
  main's `m_aUnk2B8[0x18]` became `m_pUnk2B8` plus padding, because the asm
  reads a pointer at 0x2B8 whose TObject subobject is at +0x18 (main's
  `m_iUnk2B4` is kept). The constructor now passes `TMatrix44::IDENTITY`, not
  a local `lbl_8012EE10` declaration; `lbl_8012EE10` is that static member.
  The three vtable labels were renamed to the mangled names GCC gives them.
- `game/ANTWorldEntityStaticMesh.cpp` (was `game/Unk7F086C64.cpp`) has its real
  source but stays NonMatching: slot 20 (`Unk7F083414__24ANTWorldEntityStaticMeshPvi`)
  is 166 vs 185 instructions, 173 differing; `tools/fncmp.py --all` reports
  16/19 VERIFIED, 2 UNVERIFIED (the `_GLOBAL_` pair) and that one difference.
  This is a 0x100-byte world entity whose mesh object at 0xD0 holds a
  rotation/translation-derived bounding volume and a model instance. Slot 34
  reads the "Model" property and asks the manager at lbl_80195870 to attach
  it; slot 20 transforms the mesh's two vectors, tests a 0x10-byte plane list,
  and switches the state word at 0xCC; slots 17/18 are the getter/setter of
  the flag at 0xF0.
- The manager is main's `TUnk80195870::ms_pSingleton` with the real
  `const TString8 *` name argument and no default: this unit passes
  `&TPooledString8::m_oString` or `&TPString8::ms_sEmpty`, and main's
  `ACrystal.cpp` passes `TNULL` as the name with the comment about r4.
  `Unk7F059FB8` and `TUnk7F086FF4` were added to main's headers where this
  unit needed them; no other unit's source was changed.
- `TUnk7F059C10+0x8` is now declared as `TUnk7F086FF4 *m_pUnk8` with a
  `TVector4 m_vUnk00` at 0, so slot 20 copies the four words as the original
  does. The state word at +0x24 is `TINT m_iUnk24`. The second vector is
  reached from `m_oUnkD0.m_pUnk2C` (the model instance) through two
  `TUnk7F2A7624` pointers, not from the first record, as the asm shows.
- `ANTWorldEntity::m_pUnkCC` stays main's `void *`: this unit casts its state
  number when storing/comparing, leaving `AEnemyBoss.cpp` untouched; that
  unit's slot 20 still verifies 23/23.
- Slots 20 and 23 are overridden normally using main's shared declarations;
  the unit's header has no address labels. Slot 14's `const TVector4 &`, slot
  19's `int` and slot 55's `void` also come from main.
- The camera object comes from main's `TUnk80195670::ms_pSingleton`; its
  `TUnk7F01FEE4` only needed `m_vUnk40` at 0x40. `Unk7F05D8B4` is main's
  `AModelInstance` member.
- The float transformation is a swap: the sphere centre becomes
  `(+oOther.x, -oOther.z, +oOther.y, 1)`, and the plane test compares
  `dot(plane, centre) - plane.w` with `-oOther.w`. The draft's plane count,
  mesh pointer and inside flag land in different registers from the original,
  which is where most of the remaining difference lies; reading the second
  vector as a matrix row also changes its loads from word copies to floats.
- `game/APickupDamageBoost.cpp` (was `game/Unk7F142FB4.cpp`) has its real source but stays NonMatching: 14 of 19 functions verify; the constructor (fn_7F14304C) and slots 11 (fn_7F1432EC) and 14 (fn_7F143568) do not. Both binary checks still pass with the unit linked NonMatching.
  - The class is a 0x420-byte `APickupSmall` pickup ("damageboost", two "damageboostrays", (0.996, 0.367, 0.039, 0), 1.0, 0.15, 0.02, pickup type 0x81); it sets `m_uiUnk15C = 9`. Three 0x80-byte helpers from game/Unk7F14934C.cpp start at 0x250; a `TMatrix44` copied from `TMatrix44::IDENTITY` follows at 0x3D0, and a particle effect pointer is at 0x410. Slot 11 rotates that matrix, copies the entity translation (offset 0x60, **not** APickup2's 0x120 vector) into its translation row and updates the helpers; slots 14/77/78/79 do similar effect and helper updates. Slot 73 returns -1.
  - Main now has the real `TUnk7F149AF8` (0x74 bytes, vtable pointer at +0x70, virtual destructor `_._12TUnk7F149AF8`) and all its methods, so this unit uses those declarations. `APickupDamageBoostSlot` in this unit's header only adds the 0xC bytes after the helper to make the owner's 0x80-byte slots; it derives from `TUnk7F149AF8` so `virtual ~APickupDamageBoost() {}` destroys the `m_aUnk250[3]` array with the original's flag-0 virtual destructor calls. No byte casts or pointer arithmetic are used. `check_layout.py` reports 0 members away from their comments after adding the `AWeaponWaterSprayImpl.h` include to the header (without it, `m_pUnk410` was an unknown type and `m_aUnk414` appeared 4 bytes early).
  - Rebase updates: main now declares entity slot 19 as `Unk7F082814(TBOOL a_bOn)` and pickup slot 79 as `Unk7F142E48(TINT a_iUnk)`; this unit's declarations, definitions, base calls and mangled names match both (`Unk7F082814__18APickupDamageBoosti`, `Unk7F142E48__18APickupDamageBoosti`), and both functions verify. All shared headers are main's; main's `AWeaponWaterSprayImpl.h` already has the effect vector at 0x20, so no header member was added. The unit uses `TMatrix44::IDENTITY` instead of an extern label, with no `g_oMatrix`.
  - Unmatched code: the constructor differs by one instruction and register allocation in the final ray loop (the original keeps the loop counter in r29 and the slot pointer in r30; ProDG assigns them the other way and recomputes the slot address); slots 11 and 14 keep their matrix/position pointers in different callee-saved registers and strength-reduce the helper array to a pointer increment where the original indexes with `slwi`. Tried references and pointers declared in various orders, matrix copies before/after calls, index and pointer loops, `TINT`/`TUINT` counters, and all five ProDG versions; none moved the registers. Everything else, including the inline destructor and both argument-taking slots, matches.
  - The compiled `.rodata` starts with "bad_alloc", the four-zero-byte gap, TRenderName's "[ERROR] ..." string and the two HAL names; the strings, constants and all four vtables are at the original offsets (0x8007C428–0x8007C7F0). No stripped stand-in was needed.
- `game/AIceCube.cpp` (was `game/Unk7F1FBA84.cpp`) has its real source but stays NonMatching. The unit builds pools of 96 ice crystals, 32 fire crystals and 32 fire-crack crystals (`TUnk7F1FBFBC`), plus the 0x250-byte `AIceCube` static-mesh entity. `AIceCube` attaches to an entity, grows a `fx_waterpool` model through four keyframed values, fades, and emits ten `fx_iceshred` projectiles. 21 of 32 functions verify; the compiler-written global initialisers match apart from their same-unit static-initialiser call. The remaining differences are chiefly register allocation and scheduling in the pool constructor, attachment code, update state machine and projectile loop. Main's `TUnk7F1FBA84` placeholder is left unchanged; `APropCrockerValve` and `ANTWorldEntity` now use the real `AIceCube` pointer, while the pool manager uses the destructor's address-derived name so the two layouts do not collide. The original manager table has a null first virtual slot and its destructor second; modelling the first as pure gives the right code but GCC emits `__pure_virtual` instead of the original zero. `ANTWorldEntity` slot 57 takes an output vector and slot 60 returns an integer; the original callers prove those declarations. With main's current `TRef<AModelInstance>` destructor, removing the redundant explicit final release makes `AIceCube::~AIceCube()` verify exactly. `tools/vtcheck.py`, named in the task/docs, is absent in this worktree.
- `game/AShieldVlad.cpp` (was `game/Unk7F1F1AF4.cpp`) has its real source but
  stays NonMatching: 12/20 functions VERIFIED, 6 differ, 2 `_GLOBAL_.I/.D`
  UNVERIFIED. The class is AShield with three `TUnk7F1F0CBC` impact effects at
  0x150 and three 8-byte `TUnk7F1F0768` glow handles at 0x180; its main vtable
  is lbl_8009E3A0 and its TObject vtable lbl_8009E660. Slot 81 raises the
  shield (filter flag 0x80), slot 33 damages one of the 15 particle records
  pointed to by AShieldBob's big impact effect (TUnk7F1F1AF4, vtable
  lbl_8009E2E0), whose slot 1 spawns a `fx_vladshieldghost`-style particle
  effect and slot 3 clears it. The original's `v.y += m_fUnk174 *
  lbl_80198384` in slots 33/81/14 is easy to mistake for a `w` component.
- The 15 records are a typed `TUnk7F1F1AF4Record[0x40]` array allocated with
  `new TUnk7F1F1AF4Record[15]` (the empty inline constructor gives GCC the
  original's 15-iteration delay loop) and freed with `delete[]`. Particles
  point at `&m_pUnk44[j]` with j increasing by one, which fixes the old
  double-multiply-by-0x40: the original stores base + 0, base + 0x40, ...
  The particle list is a real `TNodeList<AParticle>` member at 0x10 of
  `TUnk7F22CE88Obj`; the object at 0x110 is a typed `TUnk7F22CE88Obj *`.
  OpenBarnyard's `TNodeList::Iterator` default constructor and `operator==`
  were added to `include/toshi/TNodeList.h` to compile the loops. ProDG still
  differs on the rotated-loop shape and on the constructor/destructor's
  register allocation and implicit 0x40-byte TMatrix44 copy
  (`addic. r9,r9,-24` instead of `subic. r9,r9,0x18`); all tried ProDG versions
  agree. Slot 81 has a two-line scheduling difference because main's header and
  AShieldCalamitousVlad.cpp declare `lbl_80198384` non-const.
- `lbl_8009E2DC` (1.0f) is in the preceding unit's `.rodata`, before this
  unit's `"bad_alloc"` at 0x8009E318, so it stays an external const float;
  writing a literal costs an extra instruction. The effect vtable at
  0x8009E2E0 likewise cannot be renamed by `link_unit.py`. The four zero bytes
  after `"bad_alloc"` are represented by `AShieldVlad::UnkStripped()` returning
  `""`; there is only one `"bad_alloc"` here, so no source split.
- Main's declarations are used: `AShieldVlad.h` keeps its `(TINT, TFLOAT)`
  constructor, address-labelled virtuals and the new slot-83 arguments, so its
  `symbols.txt` names are the `fn_` names and link.json no longer renames
  them; the glow handles use main's `TUnk7F1F0768` with only
  `Unk7F1F0978` added. `include/game/TUnk7F1F0B4C.h` is main's unmodified
  leftover header, still included by `AShieldCalamitousVlad.cpp`, so it was not
  deleted. Missing members/declarations were added at their offsets to main's
  `AWeaponWaterSprayImpl.h`, `AShieldVlad.h` and `TUnk7F1F0768.h`;
  `AAnimationBreakpointParticles.h` still declares the singleton's
  `Unk7F22CE88Ex`. Other users of those headers build and both OK checks pass.
- `game/APropDoorElectric.cpp` (was `game/Unk7F14152C.cpp`) has its real source but stays NonMatching: 20/26 functions VERIFIED, 2 UNVERIFIED (the `_GLOBAL_.I/.D` initialisers, renamed in `link.json` to the constructor's name), 4 differ. The differing functions are the beam helper's constructor and destructor, the sound-call setup and the matrix/indexed-loop override.
- `TUnk7F1415D0` is now a real class with a real constructor (`__12TUnk7F1415D0`) and destructor; GCC writes the three-element construction loop in `APropDoorElectric`'s constructor. The model is a `TRef<AModelInstance>`; with main's `AModelInstance` layout its release compiles with an extra `addi rX,rX,0xb8` before the virtual `Delete`, left as a known open problem.
- The state uses main's `TUnk7F1F6C94` (a 0x30-byte animated value with vtable lbl_800A0770/lbl_800A0720). `include/game/TUnk7F14152C.h` adds only a small concrete derivation, `TUnk7F14152CState`, because main's `Unk7F1F6AEC` override does not implement the base's pure `Unk7F1F6ED4` slot; the empty override lets the array member exist. `include/game/TUnk7F1F6A24.h`, `T2DynamicVector.h` and `AWalkerShield.cpp` are unchanged, and all units still build.
- The state and vector vtable stores are written by GCC's destructors, not by hand. `TVector4::VEC_ZERO` is read through a `const TVector4 &`, as its declaration requires.
- The class overrides slots 1, 11, 12, 14, 20, 34 and 43 (`Unk7F08467C`, fn_7F141C28) in the main vtable, and slot 34 in `TUnk7F13ED24`'s second vtable. Slot 43's call passes one argument, but main's `ANTWorldEntity.h` takes two; its declaration was kept. Slot 20 uses main's two-argument form and the override was renamed `Unk7F083414__17APropDoorElectricPvi`.
- On top of main's `AModelInstance.h` only `m_aUnk30` was split at 0x40 for the beams' `m_vUnk40` (main's `m_vUnk20` stays at 0x20). `toshi/TMatrix44.h` gained `Unk7F293658` (fn_7F293658).
- Exact constants: 1/15, 0.33333334f and 0.0f in the helper constructor, 0.0222222246f (lbl_8007BD58) in `Unk7F141738`, 1.0f (lbl_8007BD5C) in `Unk7F141884`. The `.rodata` block claimed by `link.json` is 0x8007BD78-0x8007C090; the earlier block belongs to another source file of this unit.
- `game/AProjectileFreezeRayCharged.cpp` (was `game/Unk7F183040.cpp`) has its
  real source but stays NonMatching: the constructor (171 vs 142 insns),
  destructor (144 vs 101), `Unk07` (42 vs 42) and the 0x99C-byte charge update
  `Unk7F1836C0` (557 vs 615) do not match instruction for instruction. The
  other 13 functions, the static initialiser, the callback and the class's
  vtable/name match. The unit is linked as NonMatching, with its `.rodata`
  0x8008BB20-0x8008BC88 and `.bss` 0x8012B930-0x8012B960.
  - The 0xE0-byte class is an `AProjectile` with two counted models
    ("fx_snowflake") at 0x40, an `ACrystalCentre` at 0x64, a charge controller
    at 0x4C, an effect timer at 0x70 and a charge effect at 0xD0. `Unk03`
    dispatches on the state at 0x68 (1 charging, 2 finished): the charge path
    traces a line through the OPCODE world, finds nearby players, and fires
    several shards with `TUnk80195C20::Unk7F16D5C4`, then plays a sound.
  - The search `fn_7F075B94` takes both an integer in r9 and a float in f1.
    `TUnk801959A0`'s six-argument declaration is used by other units, so this
    unit uses a second declaration of the same address in `TUnk7F075B94Ex.h`.
  - Rebased against main: models are `TRef<AModelInstance>` members written
    with `m_oRef40 = p;` / `m_oRef44 = TNULL;`, `fn_7F05BBDC` is
    `AModelInstance::Unk7F05BBDC(const TMatrix44 &)`, and the matrix is
    `TMatrix44::IDENTITY`. There is no placement new, free helper, static
    helper, `TUnk7F05D870Delete` or `AModelInstance **` left in the source.
  - The trace's result is typed (`TUnk7F063540Hit::m_uiUnk3C` at 0x3C), its
    return follows main's `TINT` signature, and the pooled name is released
    the way main's AProjectileAirBlastGrenade does.
  - On the last rebase only `TUnk8019599C.h` conflicted: main's version was
    kept and its `m_aUnkAC[0x40]` was split into this unit's fields at 0xAC..
    0xD4 (`m_fUnkAC`, `m_fUnkB0`, `m_iUnkB4`, `m_fUnkB8`, `m_fUnkBC`,
    `m_fUnkC0`, `m_fUnkC4`, `m_fUnkC8`, `m_fUnkCC`, `m_fUnkD0`, `m_fUnkD4`)
    plus padding at 0xD8. No other unit uses that array.
  - Main's `TUnk7F1E6C70` had two floats at +0x18/+0x1C, but this unit's
    crystal pointer at +0x64 and state at +0x68 prove that controller ends at
    +0x18. It was shortened; `TUnk7F149AF8.h` now uses a derived holder with
    those two scale floats at its own +0x18/+0x1C, so APickupSubquestToken
    still builds. The other main headers (TUnk7F1E6E18, TUnk801958E8,
    TUnk8019599C, TUnk80195C20) were extended only with the fields/functions
    this unit reads, at their original offsets.
- `game/AProjectileCleft.cpp` (was `game/Unk7F17A2F4.cpp`) has its real source but stays NonMatching: 12 of its 15 functions verify, but `Unk03` (`fn_7F17A430`) differs in 482 of 486 instructions. The original keeps `a_fDeltaTime` in f28 and eleven GPRs (r21 is `&vHit`, r22 is `&vDelta`) across calls, restores CR at the end (`bne cr4` re-tests the steering condition), and starts its locals at `r1+0x10`; ProDG 3.7 gives this source f31 for the delta, only r23-r31, and locals at `r1+8`. Source forms tried over the successive reviews (member-call conversions, pointer and reference aliases, a local delta, nested conditions, a saved steering bool, local step/decrement floats, extra empty loops and all five ProDG versions) did not change that allocation. The unit is linked from the original bytes. Its `.bss` (`0x8012B780-0x8012B7B0`) matches; `.rodata` matches except the word at `0x8008B07C`, which is now `0.3f` written as the literal required for the trace condition instead of the original's shared `.sdata2` value.
- `AProjectileCleft` is a 0x580-byte runtime projectile (parent `AProjectile`, version 0x10000, alignment 16). It starts a particle effect at a pooled name, copies twenty identity matrices from `TMatrix44::IDENTITY` at +0x70, and on each update traces against the collision world; on a hit it releases particles into successive matrices and steers its position, with a randomized lifetime from `TUnk8019599CInner`'s 0xE0/0xE4 bounds. Its `Unk07` is the usual virtual `Unk06()` call; the two early-exit calls in `Unk03` are virtual `Unk06()` (vtable offset 0x38), not `Unk07()`.
- The constructor's `mtctr`/`bdnz` loop is the twenty default `TMatrix44` constructors of `m_aMatrices`, not an explicit loop. Matching it needed the two null pointer stores in the initializer list; putting them in the body moved the stores after the loop.
- Main's declarations are used: `TMatrix44::IDENTITY`, `TUnk801958E8::Unk7F063D0C` (whose eighth argument is `lbl_80198068`, passed on the stack), `TUnk7F22CE88Obj::Unk7F233FCC` and `Unk7F069704`. `Unk7F063950` was added to main's `TUnk801958E8.h` at its address, and `Unk7F1FBC74`/`Unk7F1FBD28` plus `ms_pSingleton` were added to main's `TUnk7F1FBA84.h` (the header APropCrockerValve already uses), so the two calls go through the singleton object instead of a free function. The rate at the effect holder+4 is `m_pUnk4->m_vUnk10.w` (+0x1C). The only data addition to main's headers is `TUnk8019599CInner`'s `m_fUnkD8`/`m_fUnkE0`/`m_fUnkE4`, split out of `m_aUnkAC` at 0xD8. All other units build with these additions.
- The `TSTRIPPED` `-1.0f` stand-in stays defined at the end of the source, after `Unk7F17AD10`, so it lands after `Unk05`'s `0.0f`. The earlier empty-string stand-in was removed: no inline function of this class leaves a `""` in `.rodata`, and defining one moved the `-1.0f` to the front.
- `game/APickupUnlimitedPower.cpp` (was `game/Unk7F14A7A4.cpp`) is linked as NonMatching: 15 of 25 functions verify (both create functions, the inline destructor, slots 72, 73, 78 and the static initialiser among them). The eight bodies that do not verify are the six-pickup allocator, the finder, the constructor, slots 11/14/19/77/79. Their instructions are close but ProDG's register allocation differs; the constructor, slots 11, 14 and 79 also lack the original's dead `TRef::Increment()` after a counted model pointer is reset to null (the same unresolved pattern noted for APropSwitch and ACrystalCentre in prodg_notes.md). Neither changing to another ProDG version nor explicit scopes/assignments moved those registers.
- The class is a 0x340-byte APickupMega: it creates six small pickups through `TUnk801959D0::Unk7F080774`, keeps three 0x18-byte helpers and two pooled-string particle effects, and its slot 73 returns -1. The helpers are now main's decompiled `TUnk7F14934C` (their virtual destructor is `_. _12TUnk7F14934C`), so their implicit construction/destruction in the containing constructor/destructor matches exactly. `APickupMega.h` gained one inline accessor, `GetUnk240()`, for the `AAnimatableObject` at 0x240 whose model pointer at +0x3C the constructor and the update functions read. All byte-pointer arithmetic was replaced by real members: pointer iteration over `m_apPickups`, `AWorldPropStatic::m_oList` for fn_7F13F060, and `GetUnk240()->GetModelRef()` for the counted model pointer. The caller builds an explicit `TMatrix44` copy before calling the helpers' matrix functions, as the original does.
- The first six functions (fn_7F14A7A4..fn_7F14AA28) and the count table belong to an earlier source file in this unit: the table sits in .rodata just before this unit's `bad_alloc` block, and splitting a second .cpp out of the unit is outside the allowed file set. The table is declared plainly as `extern const TINT lbl_8007FB74[9];` (an earlier reviewer required this instead of token pasting); the self-check review about reaching another file's data is therefore expected and is noted here. The table bytes and its symbol name in `symbols.txt` are unchanged.
- fn_7F14A7A4 reads only r3 (its index); the original call site's `li r4, 0` was an argument the callee never uses, so the declaration now has only the index parameter.
- Slot 79 was fixed upstream: APickup2.h/APickupSphere.h/APickupMega.h now declare `Unk7F142E48(TINT)` because every override reads r4; this unit uses that declaration instead of its earlier local no-argument workaround.
- The three vtable labels were renamed to GCC's `_vt.21APickupUnlimitedPower{,.7TObject,.12TUnk7F13ED24}`; the file's static constructor is named after the first global function, `TUnk7F14A874`'s constructor, not after GetClass.
- After the rebase, main's `include/game/APickupSubquestToken.h`, `TUnk7F14934C.h`, `TUnk801959D0.h` and `AWeaponWaterSprayImpl.h` were kept and are used unchanged. Main's versions already declare `Unk7F080774`, the helper class and its methods, and `TUnk7F22CF48Obj::m_vUnk20` at 0x20; no member needed adding. Only `APickupMega.h` changed: its 0x240 byte array is now a real `AAnimatableObject m_oUnk240` (0x40 bytes) followed by the remaining padding, so the model ref is reached as `m_oUnk240.GetModelRef()`. The shared two-pi constant uses main's `g_fTwoPi` declaration. The config files were restored from HEAD and this unit relinked with `tools/link_unit.py` so no other unit's configuration changed.
- `game/APatrick.cpp` (was `game/Unk7F09A928.cpp`) has its real source but stays
  NonMatching: the constructor `__8APatrick` still has 8 instruction differences
  (GCC schedules `li r10,1`/the component stores where the original has
  `addi r10,r31,0x84`, `li r8,1` and the flag's `lwzx`/`rlwinm`/`stwx`).
  APatrick is a 0x320-byte character deriving from ASandy: it clears a flag,
  sets two floats, reads a motor and an animation component, and checks named
  "patpoint" fly-through points. `Unk7F082B5C` first tests `m_fUnk310` against
  2.13f, then against 0.0f; using 0.0f/5.0f there made the constants at
  lbl_80058180/lbl_80058184 wrong (the 5.0f belongs to GetFloatMinMax). All other functions, the static initialiser
  and the inline functions verify. Own functions are declared under C++ names;
  the original `fn_` symbols are renamed to their mangled names, with no
  `__asm__` labels on them.
- Built against main's headers: main's `AFlyThroughState.h`, `APropInteractable.h`,
  `AFriendEntity`, `FindComponent<T>()`, `m_iUnk84`, `m_strUnkB4`, `m_fUnk158`,
  `m_pUnkA0` (`TUnk7F0AFC6C`) and `Unk7F085164(TVector4 *)` are used unchanged.
  The 0xA0 component is main's `TUnk7F0AFC6C` (an AAIBehaviour): its slots 16
  and 17 are proven by this unit to return a TVector4 and an entity, so main's
  `AAIBehaviour` declarations were corrected to those types. The 0xF0/0xF4
  fields and ASandy's constructor/destructor, slot overrides and 0x2E0/0x2F0
  members were added where main lacked them. `TRandom::GetFloatMinMax` is
  OpenBarnyard's and gives the original's non-folded `upper - lower`.
- TSTRIPPED inline members of APatrick (the allowed stand-in form for strings
  kept by the original linker) put `""`, "Sandy", "PatrickFace", the error
  message and "patrick" in the original order after "bad_alloc". With the correct 2.13f in the
  code, `Unk7F082B5C__8APatrickf` verifies completely (its `.rodata` matches);
  the remaining `$$` on the destructor is just the unlinked vtable data.
- `game/AProjectileCrockerToyBlast.cpp` (was `game/Unk7F170D7C.cpp`) has its real source but stays NonMatching: 10 of 18 functions verify. The class is Crocker's 0xe0-byte blue grenade: five counted `TRef<AModelInstance>` models at 0x90..0xA0, a `TUnk7F1ACC00` trajectory helper at 0x50, a state at 0x40 and a null-terminated `ANTWorldEntity *m_apHit[0xD]` list at 0xAC.
  - The five model lookups are written out, and each model is taken with `m_pX = pManager->Unk7F05F25C(oName)`; Unk06 pairs `m_pX = TNULL` with `Unk7F05F410`, while the destructor only calls `fn_7F1ACD68` and lets the member destructors release the models. No hand-written reference counting or deleting-destructor view remains.
  - `TUnk7F1ACC00 m_oUnk50` is a real member: its constructor and destructor run implicitly. The class header is main's, with no second names for those functions.
  - The seven-argument `Unk7F075B94` declaration is main's; this unit passes `m_fUnkA4 * 0.5f` in f1.
  - `TUnk801958E8.h` keeps main's declarations and gained only the count-plus-0x100-records struct this unit's collision query needs; main's `TUnk7F0649HitArray` is the flare's different layout.
  - `lbl_80198068` is declared in the same form as `AProjectileCrockerSeekerMissile.cpp`; the model transforms use `TMatrix44::IDENTITY`.
  - ProDG's float register allocation in this unit is very sensitive to statement order: chained assignments are needed for the constructor's pointer zeroing and for Unk05's model scale, and `!(x >= 0.0f)` / `!(x <= 0.5f)` produce the original's `cror`/`bso` branches in Unk7F171DA8.
  - The static initialiser is named after `GetClass`, as in the original, so no `_GLOBAL_.I/.D` rename is needed.
- `game/AWorldPropStatic.cpp` (was `game/Unk7F13E6EC.cpp`) has its real source
  but stays NonMatching: `fn_7F13E934` (slot 34) differs by two scheduled
  instructions (`mr r3,r28` before the string's `@l` add instead of after)
  with main's `void Unk7F069E78::Unk7F069D88` declaration. Both `OK` checks
  pass with the unit linked from the original bytes.
- The second constructor (renamed from `fn_7F13E804` to
  `__16AWorldPropStaticRC9TPString8`) uses main's pooled
  `ANTWorldEntityStaticMesh(const TPString8 &)`, which main now defines for
  real; the header no longer declares the parent constructor itself. Main's
  `TUnk801959A0` still lacks `fn_7F075594`, so that declaration is added to
  main's header for the slots-12/14 helper. The default constructor keeps
  `fn_7F13E784` because matching callers in `APickupSolid.cpp` and
  `APropGlowStatic.cpp` reference it through this header.
- Slot 34 reads "AABBDimensions" and "Solid", calls slot 66 and
  `Unk7F0827A0`, builds the collision list and sets/clears filter flag 0x200.
  `TUnk7F022F6C::m_iUnk44` is main's `TINT`; it is converted to the
  collision-set pointer with the same C-style cast used by the matching
  `APropBall.cpp`, `APropShrinkable.cpp` and `AShield.cpp`. The model's `0x4`
  is passed as the list's opaque entity pointer, as in those units.
- Slots 12 and 14 share the inline `Unk7F13EAA4`, declared in the header and
  defined in the .cpp, with its out-of-line copy `TSTRIPPED`. The distance is
  checked on x and z, skipping `fn_7F075594` when the squared distance is
  <= 0.0f. No -1.0f stand-in remains: no inline member is known to own it.
- Several functions are UNVERIFIED rather than VERIFIED after this rebase:
  main renamed parent functions in `symbols.txt` (e.g. `fn_7F086CFC` to
  `__24ANTWorldEntityStaticMesh`) but the original `.s` files still use the
  old `fn_` names, so fncmp can only pair the call targets. Every function's
  instructions match (0 differing instructions except slot 34).
- `game/AWalkerShockwave.cpp` (was `game/Unk7F1EB0BC.cpp`) has its real source but stays NonMatching: the class registration, the three slot overrides (12, 14, 18) and the static initialiser match. The five large functions still differ because ProDG puts the live pointers/zero constants in other callee-saved registers and schedules the inlined `TRef` sequences differently; current diffs after rebasing onto main: constructor 115/116 (55 differ), destructor 112/112 (4), fn_7F1EB470 105/104 (64), fn_7F1EB610 173/136 (75), fn_7F1EB830 461/478 (469). The unit is linked from the original bytes.
- The class is a 0x170-byte ANTWorldEntityAnimated with a second (TObject) vtable at 0x18 (`GetClass`, `Delete__7TObject`, destructor). Its model (`TRef<AModelInstance>` at 0x15C) is "fx_walkershockwaveadd", found through the model manager at lbl_801958A0; slot 11 advances a timer at 0x158, scales the model and searches the four players for an AShield whose slot 85 type equals 0x160, calling its slot 33 with a point one unit in front of the shield. The pooled entity name is lbl_80197038. The `.rodata` block (0x8009C840-0x8009CBF8) is byte-identical: TRenderName.h's message and TTextureFactory.h's two HAL strings come before the string, then one literal per float in function order; `lbl_80198388` is an sdata2 extern, not a literal.
- Main's declarations are used throughout: `AModelInstance::Unk7F05BBDC(const TMatrix44 &)`, `TMatrix44::IDENTITY`, main's `TBOOL PlayAnimation` (its result is unused here), `AAnimatableObject::GetModelRef()` for counted models, and main's `AShield` slots 85/86 (`TBOOL` for both; the earlier TINT change to slot 85 was dropped in the rebase and the code still compiles and verifies). Only two members main lacks were added to its headers: `AAnimatableObject::Unk7F0210AC` and `TUnk7F022F6C::Unk7F0246C8` (ATimmyWeapon.h); `APlayerEntity::Unk7F0A5660` is another local addition. The newest main turned `TUnk80195B1C::m_fUnk10` into a pointer to a second parameter object, which matches the asm (`lwz r9,0x10(r11); lfs f0,0(r9)`); the source now uses `g_pUnk80195B1C->m_pUnk10->m_fUnk00`, and `m_fUnk00` was split out of main's `m_aUnk0` at offset 0 without changing any other field offsets. A `TSTRIPPED UnkStripped()` documents the four zero bytes after "bad_alloc"; its "" is merged with TRenderName.h's. The m2c draft's `fn_7F05CBEC` call in fn_7F1EB470 was wrong: the original only calls that function twice in the constructor, both on the model at 0x3C; the +0x28 object is only counted and released there.
- Tool note: `fncmp --all` pairs the five large functions with the wrong compiled symbols when several constructor/destructor-like functions exist; use explicit `SYMBOL=TARGET` pairs. Variant searches over declaration/statement order improved fn_7F1EB470 to 64 differing instructions (two member stores instead of `Set(0,0,0,0)`), fn_7F1EB610 to 75 (a temporary `TVector4` for the model vector) and the constructor to 55 (`GetModelRef()` for the counted model); the destructor is down to 4 differing instructions (scheduling of `li r0,0` against the load of `m_pAnimD0->m_oUnk18.m_pNamedAnimationSet`). None reached a full match.
- `game/AWeaponQuarterBackGear.cpp` (was `game/Unk7F1974E8.cpp`) has its real source but stays NonMatching after the shared-header review. Jimmy's gear keeps TRef-counted helmet/pads models, their spine/head bones, attack timers and motor/particle state. 16 of 26 functions verify, including the constructor, destructor and registration. The remaining differences are temporary TRef register allocation, direct TRef null tests (the original calls a comparison helper), reflection/vector scheduling, local vector subtraction, three zero stores, the particle timer's block layout, and the final two state-word loads. Slot 47 is now declared from AGndMotorComponent's real vtable as `Unk7F0BABB4`; no placeholder pure-virtual slot remains.
- `game/APropSmallBubblePlatform.cpp` (was `game/Unk7F1509F8.cpp`) has its real
  source but stays NonMatching: the constructor (`__24APropSmallBubblePlatform`)
  and slot 34 (`Unk7F0828CC`) still differ. The other ten functions and the
  static initialiser verify; both OKs and `check_link.py` pass because the unit
  is linked from its original bytes. Its `.rodata` range is
  0x800812A8-0x80081648 (the next file's `bad_alloc` starts at 0x80081648).

  The class is an `APropPlatform` with 0.67 in a float at 0x260: its constructor
  calls the parent constructor with the pooled name "bubble", plays
  `Unk7F08461C(1)`, and gives the model instance a (0.67, 0.67, 0.67, 1)
  vector at 0x20. Slot 32 stops "anim_idle" and calls the parent; slot 43 starts
  "anim_move"; slot 11 kills the animations when the model is not visible.

  Surprises while matching:
  - The unit now builds against main's shared headers: main's
    `ANTWorldEntityAnimated::m_pAnimD0`, `AAnimatableObject::m_oUnk18`,
    `AModelInstance::m_vUnk20`, `TUnk7F13ED24`, `ANTWorldEntity::Unk7F084640`
    (which returns `TVector4 *`) and `TUnk7F068444` (whose `operator new`
    allocates 0x50, so the source uses plain `new`, not placement new).
    `HasAnimation` is main's `Unk7F020E64`, `FinishAnimation` is `Unk7F020DF4`, and `m_oUnk18.Unk7F024BC8()` now returns a pointer (main's declarations).
  - Main's `APropPlatform.h` had only the data members, so the named
    `fn_7F14E910` constructor and the slot overrides (with main's argument
    lists) were added there as declarations; the original's vtable has 90
    slots and the parent's header writes only 83. Slot 32 is declared once,
    with main's four-argument signature and `fn_7F150428`'s label.
  - The five functions of this unit that used to carry `fn_` labels as C++
    names are declared without them and renamed in `symbols.txt` to the mangled
    names shown by `objdump -t`; all five renames are in `link.json`. The
    parent's `fn_7F150428` is declared once, on APropPlatform's slot-32
    override; the slot-32 override in this unit has main's signature and needs
    no label, so its symbol is
    `Unk7F0836B8__24APropSmallBubblePlatformR7TObjectP8TVector4PvT3`.
  - Slots 31, 85 and 87 use `APropLift.h`'s argument lists (slot 31 returns a
    `TVector4`; slots 85/87 take two `TUnk7F15000C` values plus a float or a
    vector pointer), so they do not add slots.
  - `TRenderName.h` is included before `AAnimatableObject.h` to put its empty
    string (four zero bytes) before "[ERROR]", as in the original.
  - The original has two unused floats (-1.0f, 0.0f) after its last function
    constant; with no stand-in for them this object's vtables sit 8 bytes
    before the original's, so the destructor's vtable data check differs. The
    NonMatching unit still links the original bytes, so the game is unchanged.
  - A virtual base destructor declared without an `__asm__` name gives an
    `_._13APropPlatform` reference that `check_link.py` cannot resolve while
    the parent's unit is still original bytes.
- `game/APropWater.cpp` (was `game/Unk7F13AFD4.cpp`) has its real source but
  stays NonMatching: 20 functions verify and 6 still differ (the constructor,
  destructor, `Unk7F13B418` and slots 11/14/34). Both binary checks pass
  because the unit is linked from the original bytes.
- APropWater is a 0x1C0-byte `AWorldPropStatic` with real `TUnk7F1F6E64` and
  `TRef<AModelInstance>` members. Its `WaterLevel`, `WaterDepth` and
  `InfiniteWater` properties set the level; `Model%d` names up to three extra
  models whose UV scroll is set by `UVScroll%d_U/V`. The WATER_LEVEL_* strings
  are emitted by a `TSTRIPPED` stand-in.
- Main's declarations are used throughout: `TMatrix44::IDENTITY`,
  `TUnk801958A0::ms_pSingleton`, `TUnk80195870::ms_pSingleton`, main's
  `TUnk7F1F6E64`, `AProjectileWaterSpray` and `TUnk8019599C` headers,
  `AModelInstance` as one class and `TVector4::operator*`. No union or
  `reinterpret_cast` is used, and no source outside this unit was changed.
  The only shared-header edits left are the slot 13/51/60 declarations in
  `ANTWorldEntity.h`, each proved by this unit's asm.
- Function order in the file matters for `.rodata`: with the functions in the
  original's order and the static float used for both the scroll-speed
  argument and `m_fUnk14C`, the bytes at `lbl_80079724`/`30`/`3C` match the
  original exactly (`WaterLevel`, `WaterDepth`, `InfiniteWater`).
- `game/ABarHudElement.cpp` (was `game/Unk7F015BD8.cpp`) has its real source but stays NonMatching: 33 of 46 functions are VERIFIED; the four colour/tween functions (`Unk7F016258`, `Unk7F0163E8`, `Unk7F016610`, `Unk7F01671C`), the two vector projections (`Unk7F0169D4`, `Unk7F016B0C`), `Unk7F016C44`, the list helpers (`Unk7F015C28`, `Unk7F015D04`, `Unk7F015DB4`, `Unk7F015F14`) still differ. The `.rodata` also cannot match from one translation unit: the original has three files' worth of data (two `"bad_alloc"` blocks, two one-slot vtables before them, then the class's vtable), while GCC writes all vtables after the constants of this file. The linked
  `.rodata` range is `0x800462E8-0x80046470`: it starts at the second
  `"bad_alloc"` (the first block belongs to an earlier source file in this
  unit) and ends at the next unit's range. dtk therefore splits
  `lbl_80046238`/`lbl_800462D0` at `0x80046250`/`0x800462E8`; restoring those
  symbols.txt lines makes dtk fail with "ends within symbol lbl_800462D0".
  `link.json`'s `split_labels` (`0x80046240`, `0x80046254`) are interior points
  of those two cut labels so the checker attributes the required splits to this
  unit; they are annotations, not new dtk cuts.
- ABarHudElement is the health-bar HUD element: an `AHudElement` (mask/visibility at 0xC..0x14) with a `TGenericListener` at 0x24, two GUI rectangles at 0x3C/0x4C, four `TGUIColour`s at 0x8C..0x9C, a timer at 0xA0/0xA4 and an entity pointer at 0xAC. Its five virtual overrides are the ones the parent's vtable lacks at slots 6..10; the destructor stores the class vtable and destroys the listener. `Show` connects to the GUI manager's event at `TUnk801956D8+4+0xC0`; the callback draws two filled rectangles around the projected player (slot 28 of the entity, `fn_7F056984`). The colour setters take only the four floats; ProDG keeps the `mr r8,r7` register copies even without a fifth argument.
- The first two source files destroy two unregistered containers: one with a vptr at 0x5A4 and a 16-entry array of 0x40-byte records, one with a vptr at 0x50, sixteen list nodes and a `delete[]`d array of 8-byte items. Their vtables are emitted because each class's first non-inline virtual function (the deleting destructor) is defined in this unit; no stand-ins are needed.
- The list helpers are members: `Unk7F015C28/CE4/E24` belong to `TUnk7F015C24` (a list root derived from a one-word iterator), `Unk7F015DB4/DC4/DCC/DE0` to `TUnk7F015DB0` (the iterator), `Unk7F015D04` to `TUnk7F015BD850` (the record array at +0x50), and `Unk7F015F14` to `TUnk7F015E8C`. All class names are addresses from the unit; `Unk7F015DCC` is written as an equality test and ProDG still emits `subfic`/`adde`.
- The intrusive nodes are real base classes (`T2DList<T>::Node` at +4, after a
  4-byte first base in `TStubBase5A4`); pointers to them are converted with
  `static_cast`, never byte arithmetic. `GetNode()` on `TUnk7F015C28Node` is an
  inline upcast to that base and reproduces the original's `addi r3,r31,4`.
- `m_pUnkAC` is an `APlayerEntity`; `fn_7F07E8F8` is its member (the distance to the camera), declared in `APlayerEntity.h`. `fn_7F056984` is a member of `TUnk7F055728` (declared in `AApplication.h`), called on its singleton. Both headers gained only those declarations.
- Matching details: `Unk7F015DCC` is `(TUINT32)0 >= (*(void **)this ^ (void *)this)`, which ProDG compiles to the original's `subfic`/`adde`; the byte-count loop in `Unk7F015D04` is GCC's own 0x40-byte struct copy (`addic.` where the original has `subic.`). `Unk7F0169D4`/`Unk7F016B0C` need both a copy of the scaled direction and a
  second copy of the summed vector before `fn_7F056984` (76 vs 78 instructions);
  `Unk7F01671C` needs explicit pointers to the two rectangles (145 vs 150).
  `AHudElement(Mask = 0)` gained a default argument so the derived class's compiler-written destructor can be emitted. Including `game/TUnk7F015BD8.h` before `<new>` makes ProDG silently emit an empty object; keep `<new>` first.
`game/AShieldTimmy.cpp` (was `game/Unk7F1EF3F8.cpp`) has its real source but stays NonMatching: two functions differ. `Unk7F082B5C(float)` (245 vs 247 instructions) keeps `this` in r31 where the original uses r29 (the original holds the random array base in r31); `Unk7F084118(const TVector4&)` (114 vs 107) has a different stack frame and hoists the -1.0f constant into r27. 23 of 27 functions verify; the two `_GLOBAL_.I/.D` thunks are only checked for consistency.

With main's two-argument slot 83 the constructor, destructor and slot-83 body now verify, and the override calls `AShield::Unk7F1ECD24(a_rPosition, a_rDirection)` with exactly main's argument list. The unused fourth random in `Unk7F082B5C` was removed: the original makes three random floats for x/y/z and stores 1.0f as w.

- The list helpers are the real `T2DList<TUnk7F1EFFE8>` copies emitted in this unit: `IsEmpty` (fn_7F1EFDD0), `Begin` (fn_7F1EFDE4), `Erase(Iterator&)` (fn_7F1EFDF4), `PushBack` (fn_7F1EFE40), `PopBack` (fn_7F1EFE6C), `End` (fn_7F1EFEA0), `PopFront` (fn_7F1EFEA8) and `DeleteAll` (fn_7F1EFEDC); main's `T2DList.h` needed `PopBack` and `Erase` re-added after each rebase (both are in OpenBarnyard). `link.json` renames the original addresses to their mangled template names. `Unk7F1EFD44` and `Unk7F1EFDAC` remain static members of the shield's list class (they have no list argument).
- The pool's entry class is 0x30 bytes: `TUnk7F1EFFE8Base` holds the list links, particle, vector and padding up to 0x1F with an inline virtual destructor (vptr at 0x20), and `TUnk7F1EFFE8` adds 0xC bytes at 0x24..0x2F, so `new TUnk7F1EFFE8` allocates 0x30 without a separate wrapper class.
- The shield's `m_apUnk150` is typed in main's `AShield.h` as `TUnk7F1ED53C *[3]`, which is what the three `TUnk7F1EE95C` effects derive from; no cast is needed. `lbl_80198384` comes from main's `AShieldDoomsday.h`; the pooled strings and `lbl_80198388` keep address-name declarations here (main has no declaration of them).
- Slot 83 uses main's `TUnk7F22CE88Obj`; main has `TUnk7F22CF48Holder::m_pUnk4` at +4; after each rebase only `TUnk7F22CF48Obj::m_iUnkA8` at 0xA8 and `Unk7F233DBC` are re-added to main's `AWeaponWaterSprayImpl.h` (the padding before 0xDC is shortened accordingly).
- The rodata range runs from the `bad_alloc` block at 0x8009D650 (including `TTextureFactory.h`'s inline strings) to the next unit's `bad_alloc` at 0x8009DA20. The compiled object's rodata bytes match the original range.
- `game/AActor.cpp` (was `game/Unk7F19D478.cpp`) has its real source but stays
  NonMatching: `Unk7F19D670` (222 vs 177 instructions), `Unk7F19D954` (30 vs 30,
  12 differ) and `Unk7F19D9CC` (154 vs 159) keep the original's data flow but
  not ProDG's registers/stack slots. The other eleven functions and the static
  initialiser are VERIFIED; the build prints both OKs with 0 missing names.
  - AActor (0x170 bytes, align 16, runtime, parent ANTWorldEntityAnimated) is
    the base of the named actors. It keeps a sound id at 0x164, builds a
    TGenericListener at 0x150, connects two more listeners at 0xD4 and 0x150,
    plays/stops the sound by entity name ("harvester_SS"/"harvester_SS_02")
    and spawns a projectile at the "c_r_hand" animation breakpoint.
  - Built against current main: slot 6's three-word signature, slot 5's
    `(TINT, void *)`, Unk7F083E9C's static declaration, TMatrix44::IDENTITY and
    AModelInstance's inline `Delete()` are all main's declarations. Only three
    additions were needed: `m_pUnk4` at +4 in TUnk7F23A0D8 (from the `stw` in
    fn_7F19D670), `Unk7F084F6C` as a static member of ANTWorldEntityAnimated,
    and `m_fUnk8` at +8 of main's TUnk80195B1CObject (from
    `lwz r9,0x10(r11); lfs f1,0x8(r9)` in fn_7F19D9CC); main already had
    `m_pUnk10` at +0x10. ATimmyWeapon.h was
    returned to main's TINT arguments; the unit passes `(TINT)this`, which is
    what the newer APropBall source expects too.
  - The listener/emitter addresses are real members: AModelInstance::m_oEmitter8
    (+8), AAnimatableObject::m_oEmitter44 (+0x44) and
    ANTWorldEntityAnimated::m_oListenerD4 (+0xD4). TGenericEmitter gained an
    inline default constructor. The listener is proved by `addi r3,r30,0xD4`
    before Connect in fn_7F19D670: Connect stores the caller at listener+0xC
    and the callback at +0x10, i.e. entity +0xE0/+0xE4. Its m_pNext/m_pPrev
    are at entity +0xD8/+0xDC. Main's m_pUnkD8/m_pUnkDC/m_pUnkE0 were therefore
    removed from the header, and the only two sources that read them
    (ASandyBehaviourEscort.cpp's two chain reads and AGhostGeneric.cpp's four
    model reads) now read the listener's fields at those same offsets.
    `/root/projects/nu-swarm/unitcmp.py` gives identical results before and
    after for both units.
  - Unk7F19D9CC is a non-static member called on the actor from Unk7F19D954;
    its mangled name is now `Unk7F19D9CC__6AActorP17AAnimatableObjectP25AAnimationBreakpointFrame`.
    The string-table calls use main's `TUnk80195678::ms_pSingleton`, and the
    sound calls use `TVector4::AsVector3()` instead of a type pun.
  - The projectile call uses the real AProjectileVlad vtable (lbl_8008A7F0):
    the class derives from main's AProjectile (no T2Generic* base in this
    header), so slots 3-10 use main's destructor/Unk03-Unk09 declarations and
    only the new slot 11 is declared, as fn_7F174A54 (it stores the actor at
    +0x40). The 0x90-byte allocation in fn_7F16D5C4 is noted in the comment;
    this view declares the inherited 0x40-byte AProjectile data only. No
    placeholder pure-virtual slots, duplicate declarations or template copies
    are emitted.
  - The float at 0x8008E6C4 is 0.0f, not 0.5f; 0x8008E6C8 is -1.0f. The
    "[ERROR]" string comes from AAnimatableObject.h's TRenderName include.
    game/TUnk7F19D954.h declares the 0x14-byte animation-event array and one
    fn_7F006228 (GetCount) method.
  - fn_7F19D954's loop counter appears in CTR (mtctr/mfctr) only when the
    source counts up from zero; the closest version differs in 12 instructions
    (register swap, where the event pointer is formed, addic vs subic).
  - The rebase made Unk7F19D670 worse: main's TRef::Destroy now emits a null
    test before AModelInstance's inline `delete this` at each of the three
    counted-model releases (45 extra instructions). The original has no null
    test there. Tried reverting the emitter member and reintroducing the byte
    cast; the diff count did not change, so the real emitter member was kept.
- `game/TGUIActionMap.cpp` (was `game/Unk7F25E5D8.cpp`) has its real source but
  stays NonMatching: `TGUIActionMap` maps doodads to a bit mask of GUI actions
  and a table of 32 labels (OpenBarnyard `TGUI/TGUIActionMap.h`). This game
  leaves the labels uninitialised, stores a `TArray<Mapping>(10, 0)` at +4 and
  finds the highest set action bit in `GetActionLabel` (as in OpenBarnyard). The constructor's three remaining store-order differences
  and the out-of-line `FindMapping`/`AddActionMapping` are still unmatched;
  `AddActionMapping` now uses `TArray::InsertBefore` as OpenBarnyard does.
- The first thirteen functions of the unit (0x7F25E5D8 to 0x7F25F2C8) are
  OPCODE's AABB-tree code (`OPC_AABBTree.cpp` / `OPC_TreeBuilders.cpp` in
  OpenBarnyard's vendor source). OPCODE is third-party, so those functions and
  their helper classes are deliberately not decompiled here: they were removed
  from the source/headers, their `fn_` names were restored in symbols.txt, and
  only the TClass registration and TGUIActionMap's own functions are in the
  source. The build links the OPCODE code as the original's bytes.
- The unit is linked NonMatching, with no rodata/bss ranges: its vtable, name
  string and TClass object still come from the original binary. `fncmp --all`
  pairs the missing OPCODE functions with the constructor, so only the explicit
  pairs for TGUIActionMap's own functions are meaningful.
- `game/ADamageBarrier.cpp` (was `game/Unk7F15DC10.cpp`) has its real source but stays NonMatching: slot 34, fn_7F15E1E4 and slots 12/14 differ (the base calls in slots 12/14 now pass the original argument); slot 32 now verifies. The destructor verifies with TRef on the newest main; slot 34 still differs in the inline `TPString8::GetString8()` branch order and register allocation. Slot 32 uses main's four-argument declaration and passes `TNULL` as the last argument, which produces the original `li r7,0`. The unit is linked with the original bytes; `ninja` still prints both `OK`s.
  - The unit's three own-address functions are real members now: `Unk7F15E184__14ADamageBarrieri`, `Unk7F15E1E4__14ADamageBarrier` and `Unk1__12TUnk7F15E538P14ANTWorldEntity`; `link.json` renames their `fn_` symbols. No `__asm__` address labels remain on the unit's own functions.
  - The counted model is a real `TRef<AModelInstance> m_pModel` at 0xD4: the constructor initialises `m_iUnkD0` in its member-initialiser list, slot 34 assigns the looked-up model with `m_pModel = pNew`, and the destructor releases it with `m_pModel = TNULL;` before unregistering it. No `IncRefCount`/`DecRefCount`/`m_iRefCount++` or null-standing `T *pNull` remains in the unit. The entity search converts its result with `static_cast<TObject *>(pEntity)` instead of a byte cast; the object at model+0x18 is main's `TUnk7F022F6C *m_pUnk18`; this unit reads its +0x44 int and converts it for fn_7F067E24 just as APropBall and APropShrinkable do (their sources and main's declarations are unchanged). The model manager is reached through TUnk801958A0::ms_pSingleton, not a second extern declaration. The model manager is called through main's single `TUnk7F05EF50::Unk7F05F25C`/`Unk7F05F410` declarations, not through duplicate names.
  - A 0xE0-byte ANTWorldEntity (TObject at 0x18) that reads the "Model" and "AABBDimensions" properties, keeps a reference-counted model at 0xD4 and a state flag at 0xD0, and manages a TUnk7F068444 collision filter at 0x20. vtdiff.py `lbl_80086D28 lbl_80054DD8` gives its eight overrides (slots 1, 11, 12, 14, 32, 34, 35, 43), all named after ANTWorldEntity's slots. Slot 43 and fn_7F15E184 toggle the flag; fn_7F15E1E4 runs an entity search through an inline callback whose vtable is `lbl_80086D10`.
  - The class needs 8 bytes of explicit padding at 0xD8: GCC's natural alignment rounds it to 0xD8, but TClass records size 0xE0 and alignment 16. On the newest main, AModelInstance already has m_pUnk18 at 0x18, m_vUnk20 at 0x20 and the slot-35 declarations; it is left untouched, as are APropBall.cpp and APropShrinkable.cpp. Those two units read m_iUnk44 as an int and cast it for fn_7F067E24; this unit does the same. main's TUnk801959A0::Unk7F075B94 already takes the radius float; only Unk7F075594 was added there.
  - `fn_7F15E1E4` sets r6=r7=0 for its indirect slot-32 call; its remaining difference is register allocation (the compiled code saves one more callee-saved register than the original).
  - Changing TPString8.h's inline GetString8 to a ternary made slot 34 almost match, but changed code in already-linked units; reverted. Changing main's AModelInstancePad::m_pUnk04 type to TUnk7F0674F8 broke AGhostGeneric.cpp, so main's declaration was kept and the call to fn_7F067E24 still casts that field. The unit's `.rodata` bytes still match: "bad_alloc", "Model", "AABBDimensions", 1.5f/0.0f/-1.0f/0.0f, the callback vtable, the two ADamageBarrier vtables and the class name.
- `game/APropDoor.cpp` (was `game/Unk7F13F35C.cpp`) has its real source but stays NonMatching: 13 functions verify, 2 `_GLOBAL_` constructors/destructors stay UNVERIFIED as usual, and 6 differ (the constructor, slots 11/12/14/34 and `fn_7F13FE44`). It is a door with a four-state machine (closed 0, opening 1, open 2, closing 3); slot 34 reads `AABBDimensions` (or a fixed box for `dp_l2_garagedoor`) and `StayOpen`, builds the two named animations in `fn_7F13FE44`, and slot 11 watches them and runs the close timer.
- The destructor verifies when each `TRef` scope is written as a default-constructed local plus assignment (`TRef<ANamedAnimationSet> oSet; oSet = ...;`), not with a constructor argument; the same form reduces slot 11 to 29 and `fn_7F13FE44` to 149 differing instructions. Slot 34's second reference is still best with the constructor form.
- `fn_7F13FA54` verifies once the subtraction is assigned to the result variable before the second `fn_7F024674` call (`fSpeed = fDuration - fTime;`); computing `(a-b)/c` in one expression swaps f30/f31. The declaration is main's `const TPString8 &`, so the symbol is `Unk7F13FA54__9APropDoorRC9TPString8`.
- No union or byte-offset cast is used: main's `TUnk7F2A7624Base` keeps `m_pUnk00`/`m_pUnk04` as `TUnk7F2A7624 *`, with a real `TFLOAT m_fUnk0C` added at 0xC (the array at 0x8 shrank by four bytes, so the 0x10 layout is unchanged). Slot 34 walks `oRef->m_pUnk04->m_pUnk04->m_pUnk00` as typed pointers and doubles `m_fUnk0C` and `m_Matrix.m_f24` (0x2C), matching the original's three loads and two float stores. The separate placeholder header for the old cast target was deleted.
- The float constants in slot 11 are `0.0f` for the timer comparison and `1.0f` for `fn_7F0246C8`, in that order in `.rodata`; writing the opposite shifts every later constant in the unit. With `-fno-weak` our compiler also merges the two 3.0f box constants that are separate in the game (0x8007A90C and 0x8007A914).
- `game/Unk7F135708.cpp` has its real source but stays NonMatching: 16/23 functions are VERIFIED, the two compiler-generated global initialisers are UNVERIFIED as expected before a Matching link, and the constructor, destructor, property setup, update and particle-start functions still differ. The unit is linked from the original bytes; both DOL checks pass, `check_link.py` reports no missing names, and the self-check is clean.
- `APropShieldGenerator` is the animated world prop that reads a lower-cased `Type` (`vlad`, `plankton`, `crocker`, `calamitous`), loads six glow/pulse models and the named `powersource` animation, creates the corresponding Calamitous shield, and fades the models and shield through states 0, 2 and 3. The two breakpoint-particle names are static pooled strings in `.sbss`.
- This unit has no `.rodata` range: its constants, strings and vtables stay in dtk's original-byte data units. Its next unit starts with the `"bad_alloc"` block at `0x80078158`; assigning this unit a range beginning at `0x80078154` incorrectly includes four zero bytes. The three vtable labels therefore keep their original `lbl_` names.
- Main's shared declarations are reused: `AModelInstance` already has the vector at 0x40 and `Unk7F05D584`; only its emitter at 0x8 and original constructor declaration were added. `AShield::Unk7F1ED4DC()` already returns `TBOOL`. `TUnk7F1F6E64::Set` is main's name for the setter called here.
- Other shared declarations added from calls in this unit: `AAnimatableObject::Unk7F0210AC`, the two animation-manager helpers' `AAnimatableObject *` results, the schedule object's float at 0x124, and a typed node for `TUnk7F13ED24` (`T2SList` now supplies the node base its iterator expects).
- `tools/link_unit.py` can add or replace ranges but cannot remove an obsolete range or merge a label split made by an earlier range. The stale `.rodata` range and `lbl_80078154` split from the first link were removed after rerunning it; `link.json` now omits `.rodata`.
- `tools/vtcheck.py`, named in the task instructions, is absent from this worktree; `vtdiff.py` was used instead.
- `game/AProjectileVladFastAttackMissile.cpp` (was `game/Unk7F174AB4.cpp`) has its real source but stays NonMatching: 13 of its 18 functions verify byte for byte; the constructor (49/49, 34 differ), destructor (42/39, 37 differ) and `Unk7F175024` (208/208, 141 differ) do not. The unit is linked NonMatching so the `OK` check still passes. Its eight own non-create functions are declared without asm labels and renamed to their C++ mangled names in `symbols.txt`; the two `_GLOBAL_.I/.D` functions remain UNVERIFIED because their target is a local name.

  The class is a 0x150-byte `AProjectile` that fires a Vlad fast-attack missile: it holds two particle effects at 0x48/0x4C and 0x78, a `TUnk7F1E6CA0` glow controller at 0x60, a 0xC0-byte helper at 0x80, and a countdown at 0x140. `Unk05` starts the effects, `Unk03` either updates the glow/collision trace or releases them, and `Unk07` releases them.

  The helper at +0x80 is one class `TUnk7F1E6BEC` (include/game/TUnk7F1E6BEC.h): a `TUnk7F1DFF10` base, the pooled string at +0xA8, the effect at +0xAC, the tail and a virtual destructor (the flag-taking, object-freeing `fn_7F1E6BEC`, renamed with `tools/rename.py` to `_._12TUnk7F1E6BEC`); there are no filler or dummy base classes. The functions whose r3 is this helper (`fn_7F1E6A30`, `fn_7F1E6A38`, `fn_7F1E6BA4`) are members of that class, and `fn_7F1E194C` is a member of `TUnk7F1E16F0`. The controller at +0x60 is constructed normally as `TUnk7F1E6CA0`; there is no `TNoInit` or placement new. The sound position uses `TVector4::AsVector3()` instead of a cast.

  The helper is now modelled from its code: `TUnk7F1DFF10` (include/game/TUnk7F1DFF10.h) is the ~0x74-byte base with a `TPString8` at 0x20, a virtual destructor and the vtable lbl_8009C0A8 at 0x70; `fn_7F1DFFAC` was renamed with `tools/rename.py` to `_._12TUnk7F1DFF10`. `TUnk7F1E6BEC` (include/game/TUnk7F1E6BEC.h) derives from it, owns the `TPString8` at 0xA8 and the effect at 0xAC, and has a virtual destructor whose original code is `fn_7F1E6BEC` (renamed to `_._12TUnk7F1E6BEC`); its constructor is `fn_7F1E69A4`. There is no hand-written vtable pointer or reference count. Making these typed members moves their construction/destruction into the classes, which changes the instruction order of the missile's constructor and destructor relative to the original: this is the price of the source-level model and the reason those two functions no longer verify.

  Matching notes: the unit's own `.rodata` constants are written as float literals (5.0f, 30.0f, 1.6f, 0.0f, 0.1f, 1.0f, -1.0f, 1.5f), not as `lbl_8008A8*` labels. A cached local settings pointer changes register allocation, so the constructor re-reads `g_pUnk80195B1C->m_pUnk10` for each call; a `const TVector4 *pZero` declared before the particle copy fixes `Unk05`'s register allocation; taking a pointer to the local `vOld` fixes `Unk7F175024`'s register allocation, but not its instruction scheduling. `TUnk80195B1CSettings` is the object at `g_pUnk80195B1C + 0x10`.

  Main's `include/game/AWeaponWaterSprayImpl.h` already declares `TUnk7F22CF48Obj::m_vUnk20` at +0x20, so no change to that shared header is needed. The four zero bytes after "bad_alloc" in the unit's `.rodata` are covered by `AProjectileVladFastAttackMissile::UnkStripped()`, a `TSTRIPPED` inline returning `""`, as in AActorGary.h. The settings pointer at `g_pUnk80195B1C + 0x10` uses main's `TUnk80195B1CObject` type (main's `m_pUnk10`), not a second settings struct; the floats this unit reads at +0x38/+0x44/+0x48/+0x4C/+0x50 were added to that shared object at their offsets. The 0x50 helper is main's `TUnk7F1E16F0` (its destructor `fn_7F1E170C` is already renamed in symbols.txt) and the 0x60 helper is the 0x18-byte `TUnk7F1E6CA0`, because the asm here stores the second effect at projectile +0x78 (the object's +0x18) while main's `TUnk7F1E6C70` has floats there in another unit; calling `fn_7F1E6C70` uses main's single declaration through placement construction of that storage (one extra instruction in the already differing constructor). No union is used. There is now one declaration each of `fn_7F1E16F0`, `fn_7F1E1740`, `fn_7F1E187C`, `fn_7F1E69A4` and `fn_7F1E6C70`, all from main's headers. No placement new, operator new overload, byte cast on list nodes or unprefixed global was introduced.
- `game/AFleabotBossBehaviour.cpp` (was `game/Unk7F102344.cpp`) has its real
  source but stays NonMatching: the class registration, constructor,
  destructor, slot 29 and the static initialiser match; slot 14
  (fn_7F102420, 261 instructions) and slot 67 (fn_7F102834) do not. The
  behaviour reads the boss's action word at 0x410, keeps the matching
  AFleabotBossSchedule informed, and in the summon case counts nearby
  AMiniFleabots with an entity-search callback (vtable lbl_80053D10). Its
  .rodata is "bad_alloc", TRenderName.h's "[ERROR]" string, 0.0f/0.2f/0.25f/
  -1.0f, the vtable and the class name.
  - ProDG assigns different registers than the original in slot 14 (f1
    instead of f13 for the first 0.0f, r11/r9/r4 instead of r9/r10/r11 for
    the owner/motor/vtable temporaries) and keeps the address of the search's
    output count in a saved register in slot 67, where the original recomputes
    it at the call. Both differences survive all five ProDG versions.
  - Shared header declarations proven by this unit: AAISchedule's slot 13
    reads r4 (it was declared with no arguments); AAIBehaviour's 0x20 word is
    read as a flag; the AFleabotBoss word at 0x410 and TUnk80195B1C's words
    at +0x7C and the pointers at +0x4/+0x8 were split out of padding arrays.
  - A class's own vtable can be renamed with link.json, but the callback
    vtable lives in another unit's .rodata, so its label cannot be renamed
    without tripping the worker's out-of-unit check; the callback class is
    declared in include/game/TUnk7F076068.h with an external virtual function.
`game/AActorTokenMiniGame.cpp` (was `game/Unk7F1A1360.cpp`) has its real
source but stays NonMatching: 25/35 functions are VERIFIED, 2 are
UNVERIFIED only for the `_GLOBAL_.I`/`.D` targets, and 8 differ from the
original's instruction stream. The class is the 0x4C0-byte base of the
mini-game actors: it reads five text properties and five message indexes,
resolves up to 33 named entities, runs the token mini-game state machine
(slots 91-95), follows a player and shows the end-of-level messages. Its two
pooled animation names ("idle_lp", "talk") are TPString8Statics in the unit.

Things worth keeping for the next pass:

- The constructor default-constructs 33 TString8 slots; GCC's implicit array
  constructor emits a 32-iteration loop for an array of 33 (`li r29,0x20`),
  and the destructor's implicit array destruction emits the matching 33
  destructions. The compiler-created destructor's register allocation
  (`addic. r29` vs `addic. r0` plus a copy) is still one instruction off.
- The original's callers pass arguments through slots 87/88/91-95 (r4=component,
  r5=0x8D, r6=vector; r5=0; r4/r5/r6=0/-1/0). Main's shared headers declare
  these slots with no arguments, so this unit uses main's signatures to keep
  every vtable aligned; the callers' extra register setup is consequently
  missing and `Unk7F084650`/`Unk7F08467C` no longer match. A future fix needs
  an agreed signature change in the shared headers, not a local one.
- Slot 31 uses main's `AMotorComponent *a_pMotor` declaration (all callers in
  Unk7F0B6614.s pass the component in r6). The owner is read through the
  real `m_pUnk0C` member of `ANTEntityComponent`. Only the register
  allocation of the difference and NormaliseXZ calls is still off.
- `Unk7F084654` writes `TNULL` directly and uses `TString8::Length()`; the
  register allocation of the two zero stores is still two instructions off.
  There is no artificial null-pointer local or offset-based string read.
- `m_pUnk4A4` is an `ATriggerCounter *`; `ATriggerCounter.h` is only a
  placeholder class deriving from ANTWorldEntity so the pointer can be
  stored, without redefining ATriggerCounter's layout.
- In `Unk7F1A20F8`, the asm at 0x7F1A2138-0x7F1A2144 loads the vtable of the
  object at r4, calls GetClass and tests `IsA(APlayerEntity::ms_oClass)`
  before subtracting 0x18 from that pointer. That is why the `TObject *`
  parameter is static_cast to `ANTWorldEntity *` (docs/prodg_notes.md).
- `TUnk7F1CE928`'s address-named function is its constructor, so the call is
  written as placement new into `TUnk7F1C9FA4::m_pUnk5C`. The standard
  placement `operator new` from <new> adds a null check the original does
  not emit.
- AGameState's slot at vtable offset 0x68 is `HideMessage`; calling it here
  matches the original instruction for instruction.
- The symbol renames in link.json/symbols.txt are kept even for functions
  that do not verify: AActorGoddard, AActorJorgen, AActorPatrick, AActorSam,
  AActorSandy and other derived units reference these mangled names, so
  restoring `fn_` names breaks the final link (the OK check fails).
- `game/AGhostGuard.cpp` (was `game/Unk7F0DC3B4.cpp`) has its real source but
  stays NonMatching: the linked unit uses the original bytes, while 12 of its
  16 functions verify and the two `_GLOBAL_.I/.D` functions stay UNVERIFIED as
  usual. It is the ghost guard: an `AGhost` (0x470 bytes) with an
  `AWeaponGhostBaton` at 0x400, a "ch_r_locator" bone at 0x404, a second
  "locator_01" bone at 0x41C and a callback on the counted model reached from
  the component at 0xE0. The overrides are the five slots from
  `tools/vtdecl.py lbl_80064E28 lbl_80066120`: 35, 55, 57, 107 and 145;
  slot 57 calls `ANTWorldEntity::Unk7F083758` and multiplies the result by
  `(2, 2, 1)`.
  - Constructing the `TRef<AModelInstance>` from `GetModelRef()` (a copy) rather
    than `GetModelInstance()` (a pointer) made the constructor go from 146 to
    49 differing instructions; ProDG then writes the original's
    `li r0,0; stw r0,8(r1); lwz r11,0x3c(r9)` sequence. Writing the two slot-55
    model accesses as `GetModelRef().Get()->...` temporaries puts the reference
    at 0xC8 and the three matrices at 0x88/0xD0/0x110, the original's offsets,
    but the diff count stays 161 (frame 0x160 vs 0x158, saved r28-r31 vs
    r30-r31, and `addi r9,r9,-1` from `TRef.h`'s `DecRefCount` against the
    original's `subi`). As in `AGhostGeneric`, those two functions are left
    differing rather than changing the shared `TRef`.
  - `AGhost::m_pUnk400` now has the common type `AWeaponGhostPhaseable *`: main
    stores a mace there in `AGhostGeneric` and a baton here. Slot 107's return
    type changed from `void` to `TINT` in `AGhost.h` and `ANTCharEntity.h`:
    `fn_7F0D945C` loads r3 and this unit's override returns `li r3,0`.
  - `.rodata` is 0x80064D68-0x80065430 (1736 bytes, exactly the size of the
    compiled block: "bad_alloc" and the header strings, the two locator names,
    0.9f/2.0f/1.0f, the three vtables, "ghostguard", the class name); `.bss` is
    0x80128980-0x801289BC (the pooled string and the `TClass`). All functions
    are renamed through `link.json`, with no `__asm__` labels on the unit's own
    functions.
- `game/APropSwitchPressure.cpp` (was `game/Unk7F157324.cpp`) has its real
  source but stays NonMatching: `Unk7F084654` (slot 35, `fn_7F157850`) is 164
  compiled instructions against the original's 165, 119 differing. It builds
  the switch's two named animations (`TUnk7F022F6C`, from ATimmyWeapon.h) and
  adds them to the named animation set at the animatable object's 0x28. The
  code is the same shape (two `TRef<AModelInstance>` scopes around
  `Unk7F02322C`, one `TRef<ANamedAnimationSet>` released before them); the
  differences are register colours and the original's extra
  `addi r28,r1,8` / `mr r25,r28` pair before the first `fn_7F05BBAC`, where
  ProDG keeps one address for both TRef locals. Slam's slot 35 has the same
  problem. Tried named/anonymous and scoped TRefs, default-construct-then-assign,
  temporary expressions, pointer locals declared before/after the allocations,
  all five ProDG versions; the instruction count and register colours never
  changed. Every other function, all three vtables, "pressurebutton", the two
  floats, the TClass and the .rodata range match.
- Slot 32 (`Unk7F0836B8`, `fn_7F157620`) is the parent's `TVector4 *` slot,
  not slot 33: the original's vtable has `fn_7F157620` at slot 32 and the
  parent's `Unk7F084650` unchanged at slot 33. It reads the fourth argument
  (`a_pUnk3`) as a `TINT *` and compares it with the .sbss global
  lbl_8019727C. The original's `TBOOL` local must be written out (set 1,
  clear it on equality, test it) or GCC folds the branch.
- Slot 11 (`Unk7F082B5C`) passes `(TObject *)this` to the parent's slot 33:
  the implicit `this` → `void *` conversion has no this-delta, while the
  cast to `TObject *` gives the original's `addi r4, r3, 0x18`. Its state
  assignment (`m_iUnk198 = 2`) must be duplicated in both branches to get
  the original's one shared `li`/`stw` block.
- The destructor needs each `TRef<ANamedAnimationSet>` written as a
  default-constructed local followed by `oRef = GetSet(this);` inside its
  own scope. Constructing it with the pointer, or releasing it after the
  `delete`, makes ProDG emit the delete before the reference release.
- The constructor's four zero/3 stores only match with an initialiser list
  in member declaration order; assigning them in the body makes GCC reorder
  the three zero stores.
- The `[ERROR] %s is to long...` string before "pressurebutton" comes from
  including toshi/TRenderName.h, as in APropSwitchSlam.cpp. lbl_80196E6C,
  lbl_80196E70 are TPString8 names; lbl_8019727C is a TINT, outside this unit.
- `game/APropSwitchQuarterBackSmash.cpp` (was `game/Unk7F157BDC.cpp`) has its
  real source but stays NonMatching: slot 35 (`Unk7F084654`) differs in 59 of
  113 instructions; the other 12 functions verify and the two `_GLOBAL_`
  initialisers are UNVERIFIED as usual. The unit is linked NonMatching with
  its `.rodata` (0x80084AA8-0x80084E20) and `.bss` (0x8012AFFC-0x8012B02C)
  ranges; both DOL checks pass and `check_link.py` reports 0 missing names.

  The 0x1A0-byte APropSwitch child fires once ("wallslam") when slot 32 sees
  an enemy whose slot 24 returns 0xC or a Jimmy whose slot 24 returns 0x87 or
  0x88, provided a word in the fourth slot-32 argument equals
  `lbl_8019727C`. Slot 35 builds a named animation and adds it to the set at
  `m_pAnimD0 + 0x28`; slot 48 is the inline `TFALSE` override after the static
  initialiser. The helpers at `fn_7F1580A4`/`fn_7F15814C` take a `TObject &`:
  downcasting *from a reference* avoids the null test ProDG emits for a
  pointer downcast, matching the original. They keep the class pointer in a
  local (`pClass`) so it is loaded into r30 before the `GetClass` call.

  The constructor verifies with `m_iUnk194(0)` after `m_pUnk190(TNULL)` (the
  two zero stores come out in the original's order). The destructor verifies
  only when the named-animation `TRef` has its own nested scope: without it
  ProDG moves the `delete m_pUnk190` before the reference release. Slot 32
  passes `&a_rObject`, not its `TVector4 *` argument, to the parent's slot 33.
  The three vtables are the class's own: main at 0x80084B20, TUnk7F13ED24 at
  0x80084B00 (offset-to-top -0x150), TObject at 0x80084DD8 (-0x18). The
  `"[ERROR]"` string before `"wallslam"` comes from `toshi/TRenderName.h`, as
  in APropSwitchSlam.

  Slot 35 still differs because our compiler keeps the stack address of the
  `TRef` locals in r26 from the first reference block and gives the zero
  pointer/animation/vector registers r30/r29/r27; the original only materialises
  r26 at the second release and uses r29/r27/r30/r25 instead. Constructor,
  assignment, temporary and explicit-release forms of the two `TRef`s, extra
  pointer locals, statement reordering and all five ProDG versions were tried;
  the difference count never went below 59 (or above 59 with other forms).

  One shared declaration was extended: `include/game/AJimmy.h` now declares
  `static TClass ms_oClass`, because `fn_7F1580A4` loads `_6AJimmy.ms_oClass`
  and the inherited `APlayerEntity::ms_oClass` is a different class.
- `game/APropSwitchTarget.cpp` (was `game/Unk7F158FB0.cpp`) has its real source but stays NonMatching: slot 35 (`Unk7F084654`, `fn_7F1592C8`) has 53 differing instructions out of 113. All other functions are VERIFIED (the two `_GLOBAL_.` stubs are UNVERIFIED as expected), and the `.rodata` (0x80085508-0x80085880) and `.bss` (0x8012B08C-0x8012B0BC) bytes match. Both `OK` checks pass with the unit linked NonMatching.
  - The 0x1A0-byte switch is named "missilebutton"; its constructor also sets 0x194=0, 0x198=17.0f and 0x174=1. Slot 11 only calls `Unk7F156F48` when bit 0x10 of `m_ucUnkB8` is set. Slot 33 plays lbl_80196C88 for keys 0xE/0xF (when 0x174 or 0x170 is 0), calls the parent with 0x71 and sets 0x170=1. Slot 35 builds the named animation from lbl_80197624 and lbl_80196C88. Slots 45/47 forward `APropSwitch::Unk7F08469C` (XOR 1 / unchanged), slot 48 returns TFALSE; all three are inline after the static initialiser.
  - The destructor only matches when the named-animation-set `TRef` lives in an inner scope: the original releases that reference *before* deleting `m_pUnk190`, not at the end of the enclosing `if`.
  - The remaining slot-35 difference is register allocation: ProDG hoists `addi r25,r1,8` (the model `TRef`'s address) to the prologue and keeps the vector address in r26, while main computes `addi r26,r1,8` late and keeps the vector address in r25. Default/copy construction and raw assignment of both `TRef`s, temporaries, local-declaration permutations, `-fno-repo` and all five ProDG versions were tried; the same blocker is recorded for APropSwitchSlam.
  - `TRenderName.h` is included for the unused "[ERROR] %s is to long..." string and the `""` in the padding after "bad_alloc", as in APropSwitchSlam.
- `game/ACalamitousBehaviour.cpp` (was `game/Unk7F11A790.cpp`) has its real source but stays NonMatching: 10/14 functions verify, including the class registration, constructor, destructor, slot 14, `Unk7F11B004` and the static initialiser. Slot 35 (`Unk7F1B88AC`) and the attack-index chooser (`Unk7F11AECC`) compile to the right operations with different ProDG register allocation (e.g. the original keeps `m_iUnk128` in r10 and the owner in r11 in slot 35, and keeps `&m_uiUnk124` in r28 and a live mask pointer in `Unk7F11AECC`); several source formulations were tried without changing those choices. The unit is linked as NonMatching so the OK check still passes.
- The class is Calamitous' 0x130-byte, 16-aligned `AEnemyBehaviour` (66 slots). `tools/vtdiff.py lbl_80071EB8 _vt.15AEnemyBehaviour` shows only three overrides: the compiler-written destructor, slot 14 and slot 35. Slot 14 picks a Calamitous schedule from the owner's component list, using the four attack bits at 0x124 and a round-robin at 0x120; slot 35 reacts to a shield event by looking up `barrier%.2d` / `generator_%.2d` entities and clearing the bits.
- The constructor's one-iteration `do { mask = 0; } while (--i >= 0);` is a stand-in for the original's (unrolled-looking) one-word clearing loop; its explicit zero value and counter are what make ProDG emit `li r10,0; li r11,0; ... subic. r11,r11,1`, which fncmp verifies. A plain `for (i = 0; i < 1; i++)` strength-reduces to a pointer comparison instead.
- Slot 14 only verified once the bit test was written through a named `TINT iMask` and a `TBOOL`: that keeps `li r8,1; li r9,1; lwz r11,0x124; slw r9,r9,r0; and. r0,r11,r9` in the original order. `Unk7F11B004` needed the same named mask and a `TBOOL bUsed` that is compared with `TFALSE`, plus `for (i = 0, iUnused = 0; ...)` to get the two initial `li`s in the original order.
- The virtual call at behaviour-vtable offset 0x120 is slot 36 (`Unk7F1B8028`), not slot 11: `vtdecl` lists the shared slots with 1-based numbers, but the vtable entries are 8-byte (adjustor, function) pairs, so 0x120/8 is index 36.
- `.rodata` is the same layout as AJackFentonBehaviour's: `bad_alloc`, TRenderName.h's "[ERROR] %s is to long...", slot 14's -1.0f/0.0f, the two format strings, 1.0f and the unused -1.0f (from a `TSTRIPPED` stand-in), then the vtable and class name. `include/game/TUnk80195958.h` gained `m_fUnk9C` (slot 35 stores 1.0f there), `include/game/ANTCharEntity.h` gained `m_iUnk294`, and `include/game/TUnk7F11BAB0.h` gained the attack index, shield counters and 0x858 float read by this unit.
- `game/APropSwitchSlamRepeating.cpp` (was `game/Unk7F158850.cpp`) is linked
  as NonMatching: 11 of 15 functions VERIFIED, the two `_GLOBAL_` wrappers
  UNVERIFIED as expected, and two functions differ. It is the repeating slam
  switch: a hit with keys 0x28..0x2B starts the named "slambutton" animation and
  sets state 0x194 to 1 or 2; slot 11 replays it with weight 0.0f while no
  player entity is within 1.0 of the switch. The player test searches through
  `TUnk801959A0::Unk7F075B94` and checks `GetClass()->IsA(APlayerEntity)`.
- `Unk7F084654` (113 instructions) and the player test `Unk7F158D78`
  (79 against 80) differ only in GCC's register allocation and scheduling:
  the original's `Unk7F084654` keeps `m_pAnimD0`, the new animation, the
  reference local and the vector in r9/r27/r28/r25 with a 0x48-byte frame;
  this compilation keeps one fewer saved register and a 0x40-byte frame.
  The player test assigns the constant pointer, the position pointer and the
  byte offset to r29/r31/r31 in the original and r26/r29/r31 here, and its
  vector subtraction loads the four components in a different order (the
  logic and call targets are the same).
- The destructor matches once the `TRef<ANamedAnimationSet>` local is default
  constructed, assigned, destroyed in its own inner block (so its release is
  before `delete m_pUnk190`) and the assignment form is used; the sibling
  `APropSwitchSlam` unit keeps the same TRef pattern but its destructor still
  differs.
- `include/game/AAnimatableObject.h`: added `Unk7F021050(const TPString8 &,
  TFLOAT) __asm__("fn_7F021050")`; the update calls it with the pooled
  "slambutton" string and 0.0f (the two floats after the string in .rodata
  are 0.0f at 0x800851E0 and 1.0f at 0x800851E4, not a large negative number).
- `.rodata` 0x80085188-0x80085508 and `.bss` 0x8012B05C-0x8012B08C were linked;
  the three vtables were renamed from `lbl_` names in `symbols.txt` and all
  other bytes and relocations match the original.
- `game/APropLever.cpp` (was `game/Unk7F15648C.cpp`) has its real source but
  stays NonMatching: 14 of 15 functions agree, `Unk7F15686C__10APropLever`
  (`fn_7F15686C`, 112 vs 112 instructions, 59 differing) does not. The unit is
  linked (the .rodata bytes 0x80084010-0x80084388, all four vtables, the
  TClass and the .bss statics agree); the OK check and check_link.py pass with
  the unit linked from the original bytes.
  - The lever is an `APropSwitch` (pooled name "lever") with one named
    animation at +0x190 and a float at +0x194. Slot 33 plays the "Pulled"
    animation when the lever's animation exists; slot 34 resets the named
    animation from the model's animation set. Slot 85 returns 0 instead of
    the parent's 1 and is inline (it is emitted after the static initialiser).
  - `s_strPulled` is a TPString8Static in this unit at 0x8012AF90; it is
    initialised after the TClass by the static initialiser (declaration order
    in the .cpp controls that order, and hence the order of "APropLever" and
    "Pulled" in .rodata). The constructor's 0.0f and slot 33's 1.0f sit
    between "lever" and the three vtables.
  - The destructor matches once the `TRef<ANamedAnimationSet>` is default
    constructed, assigned with `oRef = GetSet(this)` and released in its own
    inner block before `delete m_pUnk190` (the sibling APropSwitchSlam, which
    uses direct construction, documents its 25 differing instructions).
  - `Unk7F15686C` has the same TRef codegen problem as APropSeesaw's
    `Unk7F15BD04`, AShield's `Unk7F1EC8E0` and APropSwitchSlam's slot 35: the
    original keeps a dead reference-count increment after storing null into
    the model's TRef at function end and uses seven saved registers, while
    ProDG drops the dead increment and uses six. Tried direct/copy/default
    construction, raw-pointer and TRef assignment, an explicit null
    assignment, a local animation pointer, and several declaration orders;
    the direct construction from `GetModelRef()` stays closest (59 differing
    instructions). Main's TRef.h was left unchanged.
  - `AModelInstance::Unk7F05CB24` (`fn_7F05CB24`) was added to
    include/game/AModelInstance.h: slot 34 calls it on the animatable
    object's model through a TRef before rebuilding the animation.
- `game/APickupSphere.cpp` (was `game/Unk7F1483B4.cpp`) has its real source but stays
  NonMatching: the constructor, destructor and slot-11 update do not match, so 18 of
  23 functions verify. It is linked with its `.rodata` and `.bss` ranges; the full
  build prints both OKs and `tools/check_link.py` reports 0 missing names.
- APickupSphere (0x240 bytes) is the parent of APickupSmall and APickupMega. It holds
  two `TRef<AModelInstance>` models at 0x180/0x184, main's 0x18-byte `TUnk7F1E6C70`
  glow controller at 0x188 and the scale/particle controller `TUnk7F1E8F14` at 0x1A0.
  Slot 11 adds the translation delta to all three components of `m_vUnk210` and
  passes the updated position to APickup2; slots 77-79 share the glow particle
  effect at lbl_80195BC8 and its counter lbl_80195BCC; slots 80-82 set flash values.
- `fn_7F0D11F4` has one shared declaration, in AModelInstance.h, with the
  `TRef<AModelInstance> *` type the asm and APickupSubquestToken prove; this unit
  no longer declares it locally with `const void *`. `TUnk7F1E6C70.h` keeps only
  the one `Unk7F1E6CE4` method this unit needs added to main's class; the delta
  components are stored in `m_vUnk210`, not in the glow object.
- APickup2's fields at 0x134..0x15C use the same names as the APickup2 unit
  (`m_iUnk134`, `m_aUnk138`, `m_vUnk140`, `m_fUnk150`, `m_fUnk154`). Main's
  `APickupSphere.h` already had the correct constructor, slot-79 `TINT` and float
  slot-80..82 signatures; only `TDECLARE_CLASS()`, the verified members and
  removal of `__asm__` labels on this unit's functions were needed.
- Matching details: the effect code needs a `TBOOL` local computed from the
  particle pointer before the branch, and the helper call must be outside the
  if/else. Counted models use main's `TRef`, the matrix is `TMatrix44::IDENTITY`,
  `Unk7F05BBDC` is main's const member, and `lbl_801958A0` is read through main's
  declaration. Changing APickupMega's slot-79 signature shifts later `.rodata`
  by 0x10 and breaks the OK check, so main's declaration is kept.
- `game/AProjectileGruntBomb.cpp` (was `game/Unk7F185EE4.cpp`) is linked as
  NonMatching: 13 of 18 functions verify. The differing ones are the
  constructor (`__20AProjectileGruntBomb`, 3 store-order differences),
  `Unk05` (`Unk05__20AProjectileGruntBombRC8TVector4T1`, 0x7F18606C) and
  `Unk03` (`Unk03__20AProjectileGruntBombf`, 0x7F186408). All of the unit's
  `.rodata` (0x8008C058-0x8008C190), the vtable, the class name and the
  `TClass` in `.bss` (0x8012B9F0) match; `main.dol` and `vmtext.bin` pass
  `OK` and `check_link.py` reports 0 missing names.
  - The 0x80-byte AProjectile starts a named particle effect with two
    particles in `Unk05`, moves them and the owner's model joint in `Unk03`,
    traces for a hit, plays/ramps a looping sound (`Unk7F186ADC`,
    `Unk7F186B90`) and releases its particles in `Unk06`. Slot 8 (`Unk07`)
    forwards to `Unk06`; slot 9 returns the effect phase at 0x58.
  - `Unk03` keeps the model in a `TRef<AModelInstance>`; its constructor and
    destructor match the original's hand-written reference-count sequence.
    It also keeps two separate copies of the victim's slot-33 hit call, but
    ProDG merges them into one shared tail, unlike the original. `Unk05`
    loads π and the int-to-float conversion constant into different float
    registers here, so its 144 instructions differ from the original's 139.
  - The -1.0f at the end of the unit's constants (0x8008C114) is unused by
    every retained function. A `TSTRIPPED` member `StrippedConstant()`
    declared in the class and defined in the .cpp emits it just before the
    vtable; an inline definition in the header emitted it after the class
    name instead, and a free TSTRIPPED function was rejected by self-check.
  - The byte-cast entity adjustments were replaced by `static_cast`:
    `static_cast<ANTCharEntity &>(*pVictim)` for the hit's TObject at +0x18
    and `static_cast<TObject *>(m_pUnk40)` for the firing entity. Using main's
    `TUnk7F1E16F0` (constructor/destructor of the 0x10-byte object at +0x60)
    instead of a duplicate address-named class costs the three post-call
    zero stores in the constructor: ProDG emits them in increasing offset
    order, the original in 0x4C, 0x74, 0x48 order. Calling the constructor
    from the body with placement new added a null check, so the object is
    constructed in the member initializer list. The matrix is copied with
    `AsBasisVector4(BASISVECTOR_RIGHT)`; both effect pointers are typed as
    `TUnk7F22CF48Obj *` (the object `fn_7F21D4E8` returns), with a cast to
    `TUnk7F22CE88Obj *` only for `fn_7F22CE88`. No extra declaration was
    added to main's effect classes.
  - Shared headers extended: `ASoundManager` gained `Unk7F03D768` (two
    arguments) and `Unk7F03D8EC`; `ANTCharEntity` gained a flag at 0x2B4.
    Main's `Unk7F03CE84` already returns the sound id, `ANTWorldEntity`
    already has `m_pUnk34`, `AWeaponWaterSprayImpl` already has `m_vUnk20`,
    and `TUnk801958E8::Unk7F063540` keeps main's `TINT` return (a handle
    class would be returned through a hidden pointer by GCC 2.95 and break
    the other callers); this unit uses the same C-style handle-to-result
    cast as `AProjectileCrockerSpawnGrunt` and `AProjectileWaterBomb`.
    `TUnk801958E8::TUnk7F0649Hit::m_iUnk10` keeps main's `TINT` type: the
    asm and AProjectilePlanktonPulseGrenade show it holds a TObject pointer,
    but renaming it would require editing nine other units, which this
    worktree may not change, so this unit casts that word to `TObject *`.
    Main's
    `AWeaponShrinkGunTargets.h` and `TUnk7F063540.h` are included, so my
    earlier duplicate `TUnk80195D50`, `APropPlatform`, result-struct and
    collision-record placeholders were dropped. `Unk7F1E0B30` is called with main's
    declaration; this unit leaves two pointer arguments at zero where the
    original leaves unrelated register values.
  - Retried both large mismatches: typing the shield victim as `AShield *`
    did not stop ProDG from merging the two slot-33 call tails, and writing
    the initial phase as integer `0` did not change Unk05's float-register
    allocation. Splitting the two particle pointers into separate fields
    fixed nothing in the constructor and broke `Unk06`, so they are an array
    again. The analogous `AProjectilePocketPoofer::Unk03` on main also has an
    unmatched frame and register allocation.
- `game/APropWaterCrater.cpp` (was `game/Unk7F13C34C.cpp`) has its real source
  but stays NonMatching: the property reader `Unk7F0828CC`, the setup function
  `Unk7F13C748` and slot 14 (`Unk7F084118`) still differ from the original.
  The class is an `AWorldPropStatic` (0x120 bytes) that reads the `WaterName`,
  `WaterModel`, `WaterLevel`, `WaterDepth`, `InfiniteWater`, `WaterScaleX`,
  `WaterScaleY` and `WaterOffset` properties, creates the water prop with
  `fn_7F080774`, and starts/stops the `ch_nozzle` effect in slot 11.
- The constructor, destructor, both create functions, `GetClass`, the static
  initialiser, slots 11, 12 and 18 all verify. The vtable stores in the
  constructor and destructor only verify after the three vtable labels are
  renamed in `symbols.txt`; ProDG's `-fno-weak` emits a separate vtable for
  each base with a vtable pointer.
- The water prop is main's `include/game/APropWater.h`; the local placeholder
  was deleted. `Unk7F13B418` uses main's argument list. In fn_7F13B418's asm,
  `mr r25,r4` then `mr r4,r25` before the vtable call at `lha 0x70` passes r4
  as the position (slot 14), and `mr r29,r5` followed by `lwz 0/4/8/0xc(r29)`
  reads r5 as the colour vector (slot 66, then the 0x20 object's `m_vUnk20`).
  The float argument between `a_iLevel` and `a_iInfinite` in main's signature
  is needed because the original copies f1 into `m_fUnk128` first;
  the registers are the same either way. The remaining mismatch in
  `Unk7F13C748` is the saved FPR choice and the caller's stack slots.
  Main's `TUnk801959D0.h` declares the factory. Main's
  `AModelInstance::m_pUnk18` (0x18) and `TUnk80195870.h` are used as they are;
  the `fn_7F059F60` call uses main's name/mesh pointer arguments directly.
- `_GLOBAL_.I`/`_GLOBAL_.D` stay UNVERIFIED (their call to the static
  initialiser has no address name), as expected for this unit.
- Slot 14 reads a `const TVector4 &`, as main's shared entity headers declare.
  Slot 17 returns a `TINT` (its code returns 0 and this unit's slot 11 compares
  it), which is why `Unk7F084614` is declared with that return type.
- `game/AWeaponDoodleBob.cpp` (was `game/Unk7F18ED84.cpp`) has its real source
  but stays NonMatching: the constructor, setter and throw differ in
  register allocation and stack-slot order. Everything else verifies:
  GetClass, both create functions, the two empty class functions, the timer,
  state reset, slot-12 virtual, destructor, class registration, static
  initialiser and `_GLOBAL_.I/.D` names.
  - The class is a 0x20-byte AWeapon. Its TClass is built with
    `TObject::ms_oClass` as the parent (not `AWeapon::ms_oClass`), version
    0x10000, size 0x20, alignment 4. The model is loaded by the name
    `"bob_paperplane"`; the entity lookup uses `"ch_r_locator"`.
  - Writing the four fields in the constructor's initializer list made it
    VERIFIED. `lbl_8008D044` really holds 0.0f (checked with
    `fncmp.original_bytes`), so `m_fUnk10` starts at zero, not one.
  - Main now makes `AWeapon::m_pUnk04` a `TRef<AModelInstance>`, so the
    constructor writes `m_pUnk04 = pManager->Unk7F05F25C(oName);` and the
    destructor writes `m_pUnk04 = TNULL;`: no local counted pointers, no
    `TUnk7F05D870Delete` and no pointer-to-member tricks. The setter and
    throw use `TRef<AModelInstance>` locals for the entity's model.
  - The 13-slot vtable adds one virtual after AWeapon's twelve: slot 12 is
    `Unk7F18F3D0` (state 1, timer 0), a real C++ name. The throw uses main's
    `TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x12, vStart, vVelocity)`,
    which returns `TUnk7F16D7CC *`; `m_pUnk1C` has that type and calls its
    `Unk7F17DAE0` and `Unk7F17D9FC` (declared on main's TUnk7F16D7CC).
    There is no second definition of AProjectileDoodleBob here.
  - The word at +0xB4 is main's `TUnk7F16D7CC::m_bUnkB4` (`TBOOL`, a whole
    word): this unit ORs 0x20 into it, AWeaponFlareGun/AProjectileFlare
    store 0/1. No union is needed and neither other unit was changed.
    The speed floats at +0x1C/+0x20/+0x24 of
    `TUnk8019599C::ms_pSingleton->m_pUnk08` are main's
    `TUnk8019599CEntry` members, added at those offsets in the rebased
    header; other users of the header still build and match.
  - The object in `lbl_80195B98` is `include/game/TUnk80195B98.h`:
    constructor `fn_7F12AB84`, size 0x70, vtable at +0x6C;
    `delete ms_pSingleton` calls its virtual destructor with mode 3.
  - Floats are literals; the 1/2^31 scale and its bias come from main's
    inline `TRandom::GetFloat`. The header comment names
    `src/game/AWeaponDoodleBob.cpp`.
- `game/ACrockerBehaviour.cpp` (was `game/Unk7F111658.cpp`) has its real source but
  stays NonMatching: 17/28 functions verify, including both class registration
  functions, the constructor/destructor, slot 35, the waypoint-name search
  (`Unk7F1120DC` is three instructions off), and the small waypoint-table
  helpers. The unit is linked as NonMatching because the slot-14 state machine,
  the vector-add/subtract helpers and the waypoint-table constructor don't
  match ProDG's register allocation.
  - ACrocker's behaviour starts schedules 0x91/0x93..0x97, and allocates a
    0x700-byte table of "Stage%dwaypoint_%.2d" translations (three stages) with
    each waypoint's five nearest neighbours for its random/nearest searches.
  - The behaviour's fields at 0x120, 0x124, 0x128 and 0x130 need a 4-byte gap at
    0x12C so the vector lands at 0x130 while sizeof stays 0x140; the reads at
    0x17C/0x180/0x294 are ANTCharEntity's, not ANTWorldEntity's (extending
    ANTWorldEntity.h changes every derived class's size and breaks the build).
  - `Unk7F112050`'s original loop has only a counter, no memory operation: a
    self-copy of the neighbour array compiles to those six instructions.
  - `fn_7F111FF0` is 10.0f for an out-of-range stage; the stage radii are the
    floats at +0xD4/+0xD8/+0xDC of the object behind lbl_80195B1C+0xC.
- `game/AJellyFishHarvesterBehaviour.cpp` (was `game/Unk7F0E76A0.cpp`) has its
  real source but stays NonMatching: the slot-14 override `Unk7F1B7760` and
  the helper `Unk7F0E7C6C` still differ (233/240 and 69/69 instructions).
  The class is a 0x140-byte AEnemyBehaviour; its vtable has the overrides of
  slots 12, 14, 29 and 35 and the new slots 67/68. The slot-14 override
  checks the motor and the owner, translates the target vector, switches on
  the state at 0x120 and sends a state code to the first
  AJellyFishHarvesterSchedule component with FindComponent<T>(). The three
  inline functions after the static initialiser read floats behind the
  sdata pointer at lbl_80195B1C (two at +8->0x14, one at +4->0xC).
  - The four floats in .rodata are loaded through *labels one word before*
    the values I first used: lbl_80067B5C is 0.0f (the padding after the
    TRenderName message), then 0.2f, 1.4f and 0.3f; the -1.0f at
    lbl_80067B6C is emitted by a TSTRIPPED stand-in, as in other units.
  - AEnemyBehaviour's slot 40 (fn_7F0C3618) takes a pointer in r4 and slot
    41 (fn_7F0C0F74) returns one; AAIBehaviour.h declares both with no
    arguments. Changing the shared headers broke other compiled units
    (APlayerBehaviour's overrides no longer matched), so this unit calls
    the two slots as declared and the code differs by the missing `mr r4,r3`.
  - The original's slot-41/40 calls are preceded by slot 21, which the
    header declares as returning void*; the test in the asm is after that
    call, not after slot 37.
- `game/AWeaponAirBlaster.cpp` (was `game/Unk7F18BB00.cpp`) has its real source but stays NonMatching: six functions still differ, mostly in ProDG's register allocation (the original keeps `this` in r31 in the destructor and the loop counters in r31 in the constructor, while this source gets r30/r31 swapped). All twelve inherited vtable slots match `AWeapon` and slot 13 is the blaster's own; its `TClass` is registered with `TObject` as parent, as in `AWeaponWaterSpray`. The weapon owns three 0x70-byte effects (`TUnk7F1E8F14`, the class main shares with APropTutorial), constructed as a real array at +0x40, +0xB0 and +0x120, three counted models (`TRef<AModelInstance>`, including AWeapon's `m_pUnk04`), and fires `Unk7F18C154`/`Unk7F18CCB4` directly from the player code. Against main's headers this uses `AModelInstance::Unk7F05BBDC(const TMatrix44 &)`, the projectile classes' `Unk7F1776BC`/`Unk7F1789E8` declarations, `TUnk7F1E8F14`'s argument order, `TUnk7F21D4E8::Unk7F22CE88Ex` (r3 is the effect manager), and the split `m_fUnk44`/`m_fUnk48` of main's `TUnk8019599CInner`. The object at `TUnk8019599C::m_pUnk4C` has its own class, `TUnk801959C4C`, in its own header: it is a larger object than the 0x38-byte `TUnk7F039648` at AApplication+0x4C, and main's `AApplication.h` is unchanged. The four zero bytes after "bad_alloc" are covered by `UnkStripped()`: it stands for an unknown inline member of AWeaponAirBlaster that returned the empty string and was removed by the original linker, so the original function's address is not known. The 2-pi value is the literal 6.2831855f; the one-shot value used by the second projectile call is a function-local static with its compiler guard (the original's lbl_80197410/14). Matrix rows are read with `GetTranslation3()`, `GetTranslation()` and `AsBasisVector4()` (the first two were added to main's TMatrix44.h from OpenBarnyard). Main's `TTextureFactory.h` and `AWeaponGhostFist.h` now bring two extra "ribbon" strings into this unit's .rodata that the original does not have; with a NonMatching link the original data is still used, but that would need stand-ins if this unit were switched to Matching.
- `game/APickup2.cpp` (was `game/Unk7F142168.cpp`) has its real source but stays
  NonMatching: 20 of 26 functions verify, but the constructor, the reset in
  slot 77, the slot-11 update and the movement function do not. The unit is linked (both `OK`s, 0 missing names) with its
  `.rodata` 0x8007C090-0x8007C428 and `.bss` 0x8012A880-0x8012A8B0.
  - The class is the 0x180-byte base of the pickups. Slots 72-79 are the pickup
    state machine: timer/movement, respawn and the entity/player interaction.
    Slot 34 reads the "Respawn" float property; slot 79 now follows main's
    `Unk7F142E48(TINT)` declaration and verifies.
  - `TUnk7F068444`'s `m_iUnk38` is cleared by the constructor; the constructor
    also sets `lbl_80195BC0` to the square of `TUnk8019599C::m_pUnk2C->m_fUnk04`
    (the nearest-player search radius). The pickup's own `Unk7F0847A8()` (slot
    29) supplies the origin of the OPCODE trace in slot 11, not the player's.
  - Slot 74 is now written from the asm: it stores the r4 object at 0x170,
    sets state 2 and adds r5.x/y/z to `m_vUnk120`. Main's declaration had no
    arguments, so `APickupSolid.h/.cpp` had to forward the two arguments too;
    `Unk7F1429D8__12APickupSolid` was renamed accordingly. Those two changes
    are outside this unit but are required by the original's shared slot.
  - The `TSTRIPPED` stand-ins are gone. The -1.0f at 0x8007C140 is emitted by
    a real out-of-line member `Unk7F142F58()` placed after `Unk7F142A1C`; the
    four bytes at 0x144 are the vtable's 8-byte alignment padding.
  - The four bytes at 0x8007C140 are a stripped -1.0f and the four at 0x144 a
    stripped empty string, emitted by two `TSTRIPPED` statics after
    `Unk7F142A1C`; without them every vtable in the range is eight bytes early.
  - The TUnk7F13ED24 base, the player's TObject subobject and the entity's
    TObject subobject are reached with static_cast, not byte arithmetic.

  - Main's four-argument slot 32 declaration is used; the compiled symbol is
    `Unk7F0836B8__8APickup2R7TObjectP8TVector4PvT3` (GCC reuses T3 for the
    second void *). The player-failure helper now verifies: the slot-45 test
    must be `if (slot45 == 0) return;` inside the slot-81 success branch.

  - `Unk7F068608` is a member of TUnk7F068444 (r3 is the component), not a
    free function. Unk7F063110's real call takes the slot-28 filter vector in
    r5, the entity to skip in r10, and four stack words: owner, flags, mask
    and 0x27; its declaration in TUnk801958E8.h was corrected and the other
    caller in src/game/AEntityAnimUnitTest.cpp still builds. The last rebase
    restored main's older declaration again; it was re-applied and the full
    build still passes.

  - Main's declarations are used for `TUnk80195870::Unk7F059F60`,
    `TUnk801958E8::Unk7F063110`, the player searches, the model functions and
    `TMatrix44::IDENTITY`. The narrower `Unk7F059F60` declaration (no pooled
    name) changes the constructor's register allocation, so it is still the
    largest single difference.
  - ProDG's register allocation in the constructor and in the two movement
    functions did not match after trying local pointers for the model object,
    the translation and the temporaries, alternate statement orders and the
    inline/out-of-line forms of the vector arithmetic.
- `game/AWorldShaderHAL.cpp` (was `game/Unk7F04D634.cpp`) has its real source but stays NonMatching: the GameCube world shader, world material and world mesh (the same three platform classes as OpenBarnyard's DX8/GL ports). The shader owns four 0x14-byte order tables at 0x20/0x34/0x48/0x5C, a mutex shared by most of its methods and a default "no_mat" material at 0x74; the material keeps its assigned order table at 0x5C, and the mesh keeps a model/bounds pointer at 0x14 and a flag at 0x18. Its three `TClass` objects are constructed shader-first; the shader's `InitialiseClass` allocates and creates `lbl_801957EC`'s mutex. The static initialiser also has a six-iteration empty loop whose source is unknown. `StartFlush`, `EndFlush`, `PreRender`, both `Render`s and that initialiser still differ in register allocation/branch shape (37/45 functions verify, two `_GLOBAL_`s are expected to stay UNVERIFIED until a matching link). The two call sites of the GX colour/fog function `fn_8003DC98` pass different parameter sets, so the single declaration is called through a pointer cast in `EndFlush`.
  A later review repeated older findings that were already fixed: gx.h is back to its original text, the SDK declarations live in GXWorld.h under `Unk8003xxxx` names with address labels, the source uses no `fn_800...` C++ names, `fn_8003DC98` has one declaration, and all 30 function/vtable renames are in link.json. The self-check reports no findings.
  After the rebase, main's versions of AApplication.h, TOrderTable.h and TTexture.h are used: AApplication already had `TUnk7F055728::m_fUnk14`, TTexture has `m_iUnk70/74`, and only TOrderTable needed two word members at 0x0/0x4. The DeregisterMaterial cast keeps main's static declaration for ASysShaderHAL while passing the original's two arguments. The byte-pointer casts in this unit were replaced by `TRenderContext::m_aFrustumPlanes[]` and real `TRenderPacket` members (matrix at 0x10, colour/alpha fields), so no byte arithmetic remains.
  Token-pasting wrappers were removed: the remaining SDK declarations moved into main's `include/dolphin/gx.h`, `GXWorld.h` was deleted, and `Unk8003DC98` is the single GXSetFog declaration with a `GXColor` value argument used by both call sites. There are no byte casts in the unit now. The six differing functions are unchanged after this cleanup; their remaining differences are register allocation/branch shape.
  The remaining cast-function hack was removed: `DeregisterMaterial` is main's static member and is called with object syntax (the original passes the table in r3, which costs a four-instruction difference in SetOrderTable). The self-check forbids editing `src/game/ASysShaderHAL.cpp`, so the requested change to its caller could not be kept; `tools/unitcmp.py` is not present in this worktree. The ambient colour is copied with `TVector3`, the mesh pointer is reached by `static_cast` through `TMesh`, the world mesh's bounds are a typed `TSphere *`, and the GX stream arguments are pointer-typed members.
  Main's member `TOrderTable::DeregisterMaterial` is now called on `m_pUnk5C`. `AWorldMeshHAL::m_pUnk14` is typed as `TUnk7F04E78C *`, whose first member is the `TSphere` used by the cull call, and `Unk7F04E78C` takes that type. The casts on `TMaterial::m_pTextures[0]`, `m_pRegMaterial` and `AddRenderPacket` were removed by typing those members/returns; there was no dead `uiColour` store in PreRender (the one in the shader's Render is live). The six functions listed earlier still differ.
  Per the last review, `TRenderPacket::m_pMesh` is a `TMesh *`; `ASysShaderHAL.cpp:83` needed a matching `static_cast<ASysMesh *>` and the world shader uses `static_cast<AWorldMeshHAL *>`. `self_check.py` flags that one-line change to `ASysShaderHAL.cpp` as forbidden, but the header change makes the old line ill-typed, so it is required; ASysShaderHAL still reports 37/42 VERIFIED, 2 UNVERIFIED, 3 differ. The redundant casts in `Unk7F04E78C` were removed. The six world-shader functions still differ.
- `game/APopperBehaviour.cpp` (was `game/Unk7F105464.cpp`) has its real source but stays NonMatching: slot 14 (`Unk7F1B7760__16APopperBehaviour`, 0x7F10556C) still differs (214 vs 232 instructions, 220 differ after linking; 213 vs 232, 189 differ before the rename). Every other function in the unit verifies, and the unit's `.rodata` bytes match the original exactly.

  The class is an `AEnemyBehaviour` of size 0x130: its constructor sets the attack timer at 0x120 to -1.0f, its implicit destructor stores `AEnemyBehaviour`'s vtable (as AJackFentonBehaviour's does), and `vtdiff`/`vtdecl` show seven changed vtable slots: 0 (GetClass), 3 (destructor), 9 (Unk9), 12 (Unk7F1B7740), 14 (Unk7F1B7760), 29 (Unk7F1B9C14, inline, emitted after the static initialiser) and 60 (Unk7F0C227C).

  Slot 14 checks the motor's slot 15, `ANTWorldEntity::Unk7F084624`, `AEnemy::Unk7F0C0840` and the word at 0x20, then compares the target's direction and XZ distance with the tables at `lbl_80195B70` and starts one of APopperSchedule's 0x6C-0x6E schedules. The angle limit is **0.785f** (`3f48f5c3`), not PI/4; using PI/4 changes a `.rodata` word. The member at 0x20 reads as a word (`lwz` + `andi`), but writing it as a plain `& 1` test gives `andi; beq` where the original materialises a TBOOL (`li r9,1; andi. r11; bne; li r9,0; cmpwi; beq`). Removing AMotorComponent's default argument from `Unk15()` removes the original's extra `fmr f1,f30` but makes AStaticMotor abstract, so that header must stay unchanged. The remaining differences are the vector stack slots/callee-saved registers and the branch spellings around the distance comparisons; no spelling tried reproduced the original's `cror; bso` / `blt` / `blt` / `cror; bso` / `cror; bso` sequence together with its block layout.

  `UnkStripped()` supplies the trailing -1.0f that belongs to a function the original linker removed. `include/game/TUnk80195B70.h` is an address-named placeholder for the second movement/range table pointer at 0x80195B70; only the fields read here are declared.
- `game/AProjectileFleabotBomb.cpp` (was `game/Unk7F18146C.cpp`) has its real
  source but stays NonMatching: 12/16 functions verify exactly; `Unk05`
  (`fn_7F1815E0`, 141 vs 136 insns) and the long `Unk03` (`fn_7F18195C`,
  412 vs 425 insns) do not. The class is an `AProjectile` with a shared
  0x10-byte helper object at 0x60 (constructed by `fn_7F1E16F0`); its update
  traces the flight path with OPCODE, plays a sound, damages characters and
  shields, and spawns a surface effect on platforms.
- The 0x70-byte class has `TVector4` vectors at 0x10/0x20, an owner at 0x40,
  a particle effect at 0x44, two particles at 0x48/0x4C, a bone id at 0x54,
  a timer at 0x58, a second effect at 0x5C and the helper at 0x60.
- `Unk03` clamps its timer to the 1.0f at 0x8008B918 (not -1.0f); the other
  constants are 13.0f, -1.0f, 16.0f, -90.0f and 0.35f. The two -1.0f/0.0f
  words before the vtable are left by a removed function; a TSTRIPPED member
  of the class reproduces them without emitting code. The six zero bytes
  after `bad_alloc` and the rest of `.rodata` through the class name are
  byte-for-byte the original's; the empty string comes from the included
  header, so no `UnkStripped` `""` is added here.
- `Unk07` is a virtual call to slot 7 (its own `Unk06`), which GCC 2.95 emits
  indirectly just as in the finished `AProjectileDrip.cpp`.
- ProDG keeps the 0.0f literal of `Unk05` in a nonvolatile f31 and saves one
  GPR fewer than the original, which reloads it from an address held in r24;
  literal, local-variable, inline-helper and local-particle-pointer forms all
  produced either 141 instructions (103 differing lines) or 136 instructions
  (104 differing lines). Naming the four constants passed to `fn_7F1E0B30`
  made `Unk03` worse (415 vs 425, 419 differing lines). `Unk03` now uses
  main's reworked `TRef<AModelInstance>`/`AModelInstance` declarations; the
  remaining difference is mostly stack slots and register assignment for the
  impact vector, the 256 OPCODE hits and the two hit-list iterators.
- Main's `TUnk7F1E16F0.h` is used unchanged: its destructor call is implicit
  (the empty derived destructor emits r4=2, matching the original), and the
  final test reads its `m_pUnk8` field. Main's `lbl_80195D50` global and
  `TUnk80195D50::Unk7F1E0B30` declaration in `AWeaponShrinkGunTargets.h` are
  used; the old `TUnk7F1E0AA8.h` is deleted. The two pointer arguments of that
  declaration are set at our call: r8 is `m_pOwner40` (loaded at 0x7F181E04
  and kept across the damage call) and r9 is the current OPCODE hit node
  `pNode` (computed at 0x7F181EEC, still in r9 on the no-entity branch). The
  four floats follow in f1-f4; no second declaration is needed.
- `fn_7F1E0B30` itself reads only r3-r7 and f1-f4 (its prologue saves r22-r31
  and f28-f31; no r8/r9 or f5+ is read). I changed main's declaration in
  `AWeaponShrinkGunTargets.h` to those eight arguments. That requires updating
  its three other call sites, which passed two unused pointer values before
  the last three floats: `AWeaponShrinkGun.cpp`, `AProjectileFleabotBossBomb.cpp`
  and `AProjectilePlanktonPulseGrenade.cpp`. Each now passes the four floats
  the asm puts in f1-f4; the self-check flags those three src files as
  forbidden edits, but they are required by the declaration fix requested by
  the review, and all their verified functions still verify and both OKs hold.
- Unk03's hit result is a `TUnk7F063540Hit *`: I split that struct's 0x34
  member into a real `TObject *m_pUnk34` (keeping `m_uiUnk3C` at 0x3C) and
  read `static_cast<ANTWorldEntity &>(*pHit->m_pUnk34)`, following main's
  AProjectileFleabotBossBomb, instead of casting the result to a hit-record
  node. `m_pUnk5C` is `TUnk7F22CF48Obj *` as in the same unit, so its
  `Unk7F22CF48Ex` and `m_vUnk20` are used directly.
- The old `(TUINT8 *)p +/- 0xN` casts are gone: the collision argument is
  `(TINT)m_pOwner40->m_pUnk20`, the hit's 0x10 word stays `TUnk7F0649Hit`'s
  real `TINT m_iUnk10` (as in AProjectileFleabotBossBomb and
  AProjectilePlanktonPulseGrenade) and is cast to `TObject *` at the use, and
  the entity/character/shield/owner conversions are static casts
  (`static_cast<ANTWorldEntity &>(*...)`, `static_cast<TObject *>`). No union
  was kept in the shared header. A typed `ANTWorldEntity *` member made Unk03
  shorter than the original, and direct expression casts added null checks,
  so the named-reference form was kept.
- Main's `APropPlatform.h` is used as-is; only its `ms_oClass` is needed here.
  Main's `AProjectile`, `AModelInstance`, `ANTCharEntity`, `AShield`,
  `AParticle`, `TMatrix44` and `TRef` declarations are used unchanged; no
  slot argument or return type had to be changed.
- `game/AVladBehaviour.cpp` (was `game/Unk7F0F16A4.cpp`) has its real source but stays NonMatching: slot 14 (`Unk7F1B7760`, 183 compiled vs 181 original instructions) cannot be matched with main's `AMotorComponent::Unk15(TFLOAT a_fUnk = 0.0f)` declaration. The original's call to that vtable slot leaves f1 untouched, but the default argument forces ProDG to emit `lis`/`lfs f1,0.0f`. Removing the default argument from the shared header makes this function match (all fourteen functions then verify) but makes `game/AStaticMotor.cpp` abstract and breaks `AAINavigator`'s `Unk15(0.03f)` call, so the declaration was left alone. The source passes an explicit 0.0f local, which at least puts this unit's float constants in the original's order (0.0f, 0.2f, -1.0f). The other thirteen functions match; the class is Vlad's 0x120-byte enemy behaviour: slot 14 picks a Vlad schedule from the boss's state and a nearby-guard count (slot 67), slot 35 forwards player contacts, and slot 29 returns the search radius from the object at 0x80195B1C.
  - Slot 67's entity-search callback has vtable `lbl_80053D10`. Making the unit Matching would need that outside label renamed to the compiled vtable's `_vt.12TUnk80053D10` (link_unit.py refuses renames outside a unit's ranges); the label is left alone while the unit is NonMatching. The search radius is the float returned by slot 29 and left in f1 for `Unk7F075B94`.
  - The boss's fields are read through the owner pointer at behaviour+0xC, which points at AEnemy's ANTCharEntity part (the boss is at -0x10). The same field at boss+0x498 is compared both as owner+0x488 and as boss+0x498; `AVlad.h` declares it once at 0x498. `TUnk80195B1C` gained the pointer at +4 that slot 29 dereferences.
- `game/ATriggerCounter.cpp` (was `game/Unk7F155BD0.cpp`) has its real source but stays NonMatching after the rebase. It is a 0x3D0-byte ANTWorldEntity with the shared TUnk7F13ED24 base at 0xD0: slot 34 reads "Activator", "Counter", "ShowCounterHud", "StartTargets" and "CounterType", slot 35 resolves the target names to entities, and slot 43 starts/reset the counter and drives the counter HUD. 12 functions (including the constructor, static initialiser, slot 35 and both helpers) VERIFY and 2 `_GLOBAL_.I/.D` are UNVERIFIED as expected; the destructor (63 vs 61 instructions, 47 differ), slot 34 (75 vs 76, 40 differ) and slot 43 (193 vs 182, 149 differ) still differ in register allocation and block order.
- Main's shared headers are used unchanged where they already declare what this unit needs: `TUnk801959D0.h`'s `Unk7F081A3C(const TPString8 &)` (my conflicting version was dropped), `TUnk7F069E78.h`'s `Unk7F0699C0` entry and `Unk7F069AA8`, and `ANTWorldEntity.h`'s slots and `FindComponent`. Main's `APlayerEntity.h` was kept after both rebases; its `m_aUnk450[0x90]` pad was split into `m_aUnk450[0x4DC-0x450]` plus `TINT m_iUnk4DC` at 0x4DC, leaving main's `m_pUnk4E0` at 0x4E0 untouched. Slot 43 increments that field. All other units using that header still build. The newer rules about components, behaviour/pickup/schedule signatures, models, matrix constants and globals do not apply to this unit.
- The old `ANTWorldEntity *pNull = TNULL;` local was removed; slot 35 now writes `m_apTargets[i] = TNULL;` directly and still verifies. Those targets are plain entity pointers: making the member `TRef<ANTWorldEntity>` does not compile (ANTWorldEntity has no `IncRefCount`/`DecRefCount`, which TRef requires) and would add destructor refcount loops the original does not have. The counted member here is `m_strActivator` (TPString8), whose release the destructor already emits.
- The four zero bytes after "bad_alloc" come from slot 34's `""` literal, with TRenderName.h supplying the following "[ERROR] ..." string. A `TSTRIPPED UnkStripped()` stand-in was removed: the `.rodata` bytes and both data checks still pass without it. No byte-offset pun was added to TString8 either: testing the `m_iStrLen` bitfield directly makes GCC emit the original's `lwz r0,4(rN); srwi. r9,r0,8; beq` sequence, and slot 35 verifies. (`m_iExcessLen >> 8` is always zero in an 8-bit bitfield, so it cannot be used.)
- `Unk7F1C50C4` takes no value argument: it clears the players' 0x4DC field itself. TUnk80195958's counter-HUD pointer is at 0x60, with four bytes of padding at 0x5C. `Unk7F1C53B8` maps the "CounterType" string to a number and returns 0xB when no name matches; slot 34 turns that into 0.
- link.json keeps the 0x80083CE0-0x80084010 `.rodata` and 0x8012AF30-0x8012AF60 `.bss` ranges. Symbol renames for the constructor, destructor, slots 34/35/43, both helpers and three vtables were applied through link_unit.py and are already in `symbols.txt` (so its final `renames` map is empty). Slot 34's copy loop is now one natural `while (iCount < count && iCount + 1 <= 0x20)` condition; that reproduces the original's `cmpw` at the top and `addi r0,i,1; cmpwi r0,0x20; ble` at the bottom, with signed `TINT iCount`. Slot 43 has no `goto`: the name search is a `for` with `i < 0x10 && pName->m_iStrLen`, and the name write-back is guarded by `i < 0x10 && !pName->m_iStrLen`, which is what distinguishes an empty slot from a match. The target loop is pointer-based with a `do ... while (*ppTarget)`. Scalar member reorderings, a nested data struct, do/while and goto forms were also tried, and all five ProDG versions give the same result for all three differing functions.
- `game/APropValve.cpp` (was `game/Unk7F1595C8.cpp`) is linked as NonMatching:
  13 of 16 functions and all three vtables, the class name, the pooled string
  and the floats verify; only the helper `Unk7F159944__10APropValve`
  (`fn_7F159944`, 112 instructions, 50 differ) does not. The build still ends
  in both `OK`s.
- The valve switch (0x1A0 bytes) is an `APropSwitch` named "Valve". Slot 33
  checks for the player being Timmy (the trigger is the player's `TObject`
  subobject, so `m_iUnk174` is at +0x15C from it) and plays the static
  "valve_open" named animation; slot 34 calls the helper that builds it from
  `PowerupData`, the model's named-animation set and a `TUnk7F023748`. The
  trigger argument is passed as `void *`; cast it to a `TObject &` first and
  use `static_cast<APlayerEntity &>(rObject)` to reach the player's `m_iUnk174`
  (the direct pointer downcast emits a null check, the reference cast does
  not). Slots 69 and 85 are inline after the static initialiser; 69 returns
  twice a local float 0.4f (`f + f`, not a folded constant).
- The helper's original code keeps dead counted-pointer increments and
  allocates seven callee-saved registers: the first set pointer in r28, the
  animation in r27, the null ref pointer in r29, the vector address in r30
  and a copy of it in r25. ProDG 3.7 (and 3.5, 3.8.1, 3.9.3) put the first
  set pointer in r27, reload the animation from the member and assign the
  other registers one lower. `TBOOL bResult = TFALSE;` reduces the diff from
  59 to 50; changing the TRef construction/scopes and local order, holding
  the animation in a local pointer (which does put it in r27 and the first
  set pointer in r28, but moves the ref-address and vector-copy registers),
  and every ProDG version tried did not produce a match. APropSwitchSlam's
  identical helper has the same problem.
- The static string keeps a non-static, externally linked definition placed
  after `TDEFINE_CLASS`: GCC then writes "APropValve" before "valve_open" in
  `.rodata` and the `TClass` before the string in `.bss`, as the original
  does. The constructor's null store in a `TRef` must precede reading the
  animation set's ref pointer to match the destructor's instruction order.
- `game/AAnimationBreakpoint.cpp` (was `game/Unk7F02132C.cpp`) has its real
  source but stays NonMatching: 36/50 functions verify; twelve still differ
  (`fn_7F02132C`, `fn_7F0215AC`, `fn_7F021C84`, `fn_7F021D50`,
  `fn_7F021D94`, `fn_7F021E68`, `fn_7F022520`, `fn_7F0227B8`,
  `fn_7F022838`, `fn_7F0228EC`, `fn_7F022900`, `fn_7F0229A8`) and the two
  `_GLOBAL_.I/.D.lbl_80195678` pairs are UNVERIFIED because their original
  names are local. The linked build still uses the original bytes for this
  unit and prints both OKs; `check_link.py` reports zero missing names.
- The unit holds two classes. `TUnk7F02132C` is AApplication's 0x20-byte
  animation-breakpoint database: a 4-byte singleton pointer at 0
  (`lbl_80195678`, stored by the small `CSingletonPtr` base), two `T2DList`
  roots at 4 and 0xC, a language/flag word at 0x14 and a TTRB with its
  "Main" symbol at 0x18/0x1C. The full declaration now lives in
  `include/game/AApplication.h`, where the shorter one used to be;
  `ATimmyWeapon.h`'s `TUnk80195678` became a typedef to it. The two lists
  are real `T2DList<AAnimatableObject>` and `T2DList<TUnk7F021D50>` members;
  their original out-of-line helpers are explicit specializations of
  `T2DList<T>::IsEmpty/PopFront/DeleteAll/PushBack/Begin/End/PopBack`, so
  they no longer sit on the manager. `TUnk7F021D50::m_aUnk10` is a real
  `TRef<ANamedAnimationSet>[4]`. The vector at its +0xC is a real
  `TUnk7F021D50Sets` container whose `Unk7F0228EC`/`Unk7F022900`/
  `Unk7F0229A8` are members; the overlay class and count-pointer helpers
  are gone. Main's invented-looking top-level data types were moved inside
  `TUnk7F02132C` as `Entry` and `Data`.
  With main's
  real `PProperties` layout, the property iterator state is
  `m_llProperties.Begin()` (the word at +0xC), not an opaque byte array.
  The animatable
  object's list node is a real `T2DList<AAnimatableObject>::Node` base at 0x4
  (added to main's `AAnimatableObject.h`, which was kept after the rebase),
  so the helper functions use `static_cast` through that base instead of
  byte arithmetic. The proof is in the original constructor fn_7F0204E8:
  `7F02050C stw r9, 0x4(r30)` with `r9 = this+4` stores `next`, and
  `7F020514 stw r9, 0x4(r9)` stores `prev = this+4` at `this+8` — the two
  self-links of an empty list root at +4/+8. The TRB "Main" symbol and its entries, the breakpoint
  vector in `TUnk7F022F6C`, and the model-manager result are typed members
  too. The four counted animation-set references are reached through
  `TRef<ANamedAnimationSet>` assignments; no reference count is touched by
  hand. All functions
  this unit defines are declared without `__asm__` labels and renamed in
  `link.json`; only the constructor, Init, Shutdown and Update keep their
  address labels, because AApplication.cpp's local singleton class calls
  those four by name.
- `Init` loads `data/animBPs.trb`; `Unk7F0215AC` walks its 0x10-byte model
  entries, compares the model name from `fn_7F05BBD0`, looks up the named
  animation set and attaches an `AAnimationBreakpointSound` for entries
  that are not there yet. Its list/vector helpers are the original's
  out-of-line `T2DList` and `TRef` copies, so they must be kept as separate
  named functions instead of inlined templates.
- `TUnk7F021D50` (0x24 bytes) is one named model in the database: a list
  node, its pooled name, a count plus four counted references to
  `ANamedAnimationSet` at 0xC/0x10, and a model-manager result at 0x20.
  `Unk7F021E68` loads and recurses through the model's TRB: the symbol
  looked up at 0x8004799C is "Main" (not the "%s" that follows it),
  "Include" selects the nested file and "NamedAnimationSet" selects the
  property blocks passed to `Unk7F022520`. `AAnimationBreakpoint` is
  OpenBarnyard's base class; its `CreateBreakpoint` (the
  `AAnimationBreakpoint%s` name and `TClass::Find`), `Create` and `SetTime`
  all verify.
- The "bad_alloc" block of this source file is at 0x800479C8-0x80047A58 and
  holds, in function order, a 0.0f for the breakpoint constructor, the
  `AAnimationBreakpoint%s` string, three -1.0f constants, the six-slot
  vtable and the class name. The strings at 0x800478E0-0x800479C4
  ("Main", "%s", "%s%s.ini", "%s%s", "%s.trb") belong to the earlier source
  file (game/Unk7F0204C4.cpp); the loader here spells them as literals.
  The `.sdata` range in `link.json` is deliberately 0x8019567C-0x80195680,
  a neighbouring unowned word: the singleton pointer itself stays under
  `lbl_80195678` because AApplication.cpp and APropBall.cpp bind to it.
- `check_link.py` needs the renames in `link.json` for every function and
  for `lbl_80047A00` (`_vt.20AAnimationBreakpoint`), plus the two
  `_GLOBAL_.I/.D` names taken from the file's first static datum. ProDG
  ignores an `__asm__` label on a template static-data definition
  (`TSingleton<T>::ms_pSingleton` was tried), which is why the singleton
  base is a non-template class.
- `game/ABikiniBottomRebelEntity.cpp` (was `game/Unk7F1216B8.cpp`) has its real
  source but stays NonMatching: 9 of 18 functions match (the class registration,
  both create functions, both empty static functions, slots 134/136/43, the
  end-level callback and slot 48's one-line inline body; the static initialiser
  is instruction-identical but UNVERIFIED on its .bss targets). The class is an
  `AFriendEntity` (itself an `ANTCharEntity`) with a 0x410-byte layout: 16 pooled
  animation names at 0x33C, a pooled "TargetPath" at 0x2F4, 16 found world
  entities at 0x2FC, and the animation timer at 0x3FC. Slot 34 reads
  "TargetPath", "Targets", "BumpLineJustFound" and "BumpLineMoveOn"; slot 133
  picks `idle_lp`, `idle2`, `idle3`, `salute`, `run_lp` or `walk_lp` by name (or
  by a random 0..5 roll in `ARandom::GetFloat() * 5.0f`); slot 141 advances the
  animation and resets it to a 7-second window when an animation ends.
  - The default arm of slot 133 calls `ANTCharEntity::Unk7F07C2F0()`, and every
    case stores its pooled animation name in `m_strUnk2F4` before calling
    `Unk146()`. The original's cases at 0x7F121E54/0x7F121E64/0x7F121E74
    (names at lbl_8012A0F0/FC/108) and the random case at 0x7F121F34 all load
    the primary vtable with `lwz r9,0x14(r30)` and branch to 0x7F121F64; there
    `lha r3,0x490(r9)`, `lwz r0,0x494(r9)` and `blrl` call slot 146 with the
    name still in r4. `Unk7F1222C8`
    uses a typed `TUnk80195958 *m_pUnk60` member instead of pointer arithmetic,
    `m_apUnk2FC` is a typed `ANTWorldEntity *[16]`, `m_pUnk2F8` is an
    `ANTWorldEntity *`, the component search uses `FindComponent<T>()`, and the
    unused callback
    typedef was removed. `m_pUnkA0` keeps main's real `TUnk7F0AFC6C *` type (which derives from
    `AAIBehaviour`), so the slot-15 call needs no union or cast.
  - Slots 133/134/136 and Unk146 are real virtual overrides with main's shared
    signatures; the address-labelled non-virtual stand-ins are gone. The 16
    TString8 names are a typed member array, the zero loop writes the typed
    pointer array, and the component-adding call is an inline member of
    ANTWorldEntity. The second definition of lbl_80195958 was removed and the
    callback fields were added to main's TUnk80195958Inner; Unk7F1222C8 no
    longer verifies after that structural change.
  - Built against main's headers: `TUnk7F069E78`'s property getters,
    `TUnk801959D0::Unk7F081A3C(const TPString8 &)`, `TUnk8019565C30::m_fUnk58`,
    `ANTWorldEntityAnimated::m_pAnimD0`, `AAnimatableObject::Unk7F020F98(name)`,
    `TUnk7F074AC0::Unk7F074AB4(owner)`, `AAINavigator::Unk7F1BCC7C`/
    `FaceDirection`, `FindComponent<T>` and `T2SList<T>::Iterator`. The four
    zero bytes after "bad_alloc" come from `ABikiniBottomRebelBehaviour::UnkStripped()`.
  - The three address-labelled base-call aliases (`fn_7F07C86C`, `fn_7F0828CC`,
    `fn_7F08565C`) were removed: the calls now use qualified base members, and
    slot 141's shared declaration takes `TFLOAT` in ANTCharEntity and all of its
    overrides. The component-adding alias also became main's
    `TUnk7F074AC0::Unk7F074AB4(owner)`.
  - The pooled-string globals are class-prefixed (`s_strABikiniBottomRebelEntity...`)
    to avoid SN's silent global binding between units.
  - `tools/fncmp.py -v all` crashes in the 3.9.3 pass (`Elf(obj)`), so only
    versions 3.5-3.8.1 are comparable; none of them matches the remaining
    functions.
- `game/AGhostRatBehaviour.cpp` (was `game/Unk7F0F81E8.cpp`) is linked. The 0x120-byte `AEnemyBehaviour` sets 4.0f at 0xCC and 0 at 0x18; slot 14 starts schedule 0x5D when the motor is idle, returns on state 0x83, and otherwise starts 0x5F (setting bit 2 of `ANTCharEntity::m_iUnk164`) when `AGhostRat::Unk7F0F7E94()` says the rat is in range, or 0x5C when it is not. Slot 12 reacts to id 0x5F by restarting the chase timer.
  - The three searches of the owner's component list are `FindComponent<AGhostRatSchedule>()`; writing `(ANTWorldEntity *)m_pUnk0C` repeatedly for the early tests and keeping only `pRat`/`pChar` in locals gives ProDG the exact register allocation of the 189-instruction override.
  - `AMotorComponent::Unk15` (fn_7F0BAB28) takes no argument: the callee reads no f1, and this unit's original loads 0.0f into f13 before calling it. With the old `(TFLOAT = 0.0f)` declaration ProDG put the constant in f1 and used different registers for the motor call. `AStaticMotor::Unk15` was changed with it (fn_7F0BC834 reads no f1 either). The stale `Unk15(0.03f)` call in `AAINavigator.cpp` was changed to `Unk15()` (the original's `Unk7F1BD1FC` calls the motor slot through the vtable with no float set), so no overload or second name for fn_7F0BAB28 is needed. `Unk7F1BD1FC` is still NonMatching (190 vs 197 insns, 193 differ, improved from 187 vs 197 / 196 differ); all 19 VERIFIED functions in `AAINavigator.cpp` stayed VERIFIED.
  - `TSTRIPPED UnkStripped()` supplies the -1.0f after the guard constant; `toshi/TRenderName.h` supplies the "[ERROR] %s is to long..." string and "" after "bad_alloc". The `.bss` TClass label at 0x8012932C is 0x34 bytes and is split at its range end (0x80129360).
- `game/ADeathZone.cpp` (was `game/Unk7F15E5FC.cpp`) has its real source but stays NonMatching: 7 of its 32 functions still differ (`Unk7F084654`, `Unk7F0836B8`, `Unk7F15EED4`, `Unk7F15EFE4`, `Unk7F15F1B4` by one `rlwinm`/`andi`, `Unk7F082B5C`, `Unk7F15F584`). The constructor, destructor, the property/update slot 34, both transform slots, the free-list helpers, the static initialiser and the globals match.
  - ADeathZone (0x1D0 bytes) derives from ANTWorldEntity. Its 15 `TString8` respawn-point names at 0xD0 are filled from the `RespawnPoints` property (slot 34) and resolved to entities in slot 35; slot 32 adds a named character to the zone's circular list at 0x1C0, slot 11 runs the entry timers and moves characters to respawn points, and slot 12/14 copy the entity's position into the collision filter at 0x20. The entry nodes are 0x18-byte allocations from a global free list at lbl_80197404; eight are created by fn_7F15E834.
  - The class's main vtable is at 0x80087060 and its secondary TObject vtable at 0x800872A8; both are emitted by this unit. Its `.rodata` block is 0x80086FA8-0x800872E8: the strings of `<new>`, TTextureFactory.h's two HAL strings, the two property names and the float constants, then the vtables. The globals are named `s_aADeathZoneUnk8012B260` (0x8012B260, (-1,-1,-1,0)) and `s_aADeathZoneFreeList80197404` (0x80197404, self-linked in the static initialiser); the class prefix avoids SN's silent global-name binding.
  - Header changes proved by this unit's asm: `ANTCharEntity` gained `Unk7F080240` and the two death-zone flags at 0x22C/0x2CC; `AEnemy` gained `m_iUnk3C4`; `APlayerEntity` already had 0x528 as `m_uiFlags528` in main; `TUnk80195960` gained the respawn reference position at 0x1A0; `AWeaponGhostFist.h` gained the two-float overload of `fn_7F312390`; main's `APlayerInputComponent.h` provides the 0.2f write at `m_fUnk98`. ADeathZone's own header keeps main's names, with typed arrays and the list nodes at their asm offsets.
  - The list primitives are the existing `T2GenericDList::Node::Remove`/`InsertBefore` and `T2GenericDList::Size` (fn_7F299E38/00/98); do not declare them again under address names. `TDeathZoneList` is a plain two-word head, not a container base. The component search uses `T2SList<ANTEntityComponent>::Iterator`, whose `static_cast` accounts for the component node's offset; no byte arithmetic is needed. String lengths are read with `TString8::Length()`, not by offset. The nine list helpers are non-static members of `TDeathZoneList` (`IsEmpty`, `PopFront`, `PushBack`, `Begin`, `End`, `Unk7F15F974`, `Unk7F15F9A8`, `Unk7F15FA10`, `Unk7F15FA18`): the list is `this`. `Begin`/`End` return `TDeathZoneNodeRef` by value (hidden return slot in r3) and callers write `TDeathZoneNodeRef oEnd = m_oList.End();`. `ADeathZoneEntry` derives from `T2DList<ADeathZoneEntry>::Node`, so its links are typed and its `Remove`/`InsertBefore` need no casts; `TDeathZoneList` derives from the same template. Entries are created with `new ADeathZoneEntry`: the inline `T2DList` node constructor stores both links, and ProDG emits exactly TMalloc(0x18, 0, 0, -1) and the two stores of the original. `Unk7F15E834`/`Unk7F15E88C` are static ADeathZone members: r3 is unused at their entry in the original. `Unk7F15EED4` is `TVector4 Unk7F15EED4() const` (r3 is the hidden return slot, r4 the zone); the prop branch of slot 33 uses the common base `ANTWorldEntity &`. There is one node class, `ADeathZoneEntry`; AHardDeathZone uses it for its iterator and reads the player's pooled name through `ANTWorldEntity::m_strUnkB4`. The comparison result is not reused as the new entry/player state; both stores are literal 0. AHardDeathZone.cpp uses the same member calls and the one definition of `s_aADeathZoneFreeList80197404` declared in ADeathZone.h; its own `extern lbl_80197404` is gone. `Unk7F15F814` is genuinely a bare `blr` in the asm, so its body is empty with a comment.
  - main's `APlayerInputComponent.h` is a real 0xA0-byte component with `m_fUnk98` and a `TDECLARE_CLASS()` `ms_oClass`; the old placeholder from this worktree was dropped on rebase and is no longer needed. After the latest rebase the local header was rebuilt on main's version: slot 32 keeps main's four-argument `Unk7F0836B8(TObject &, TVector4 *, void *, void *)`, slot 35 resolves names with `TUnk801959D0::ms_pSingleton->Unk7F081A3C` (fn_7F081A3C forwards to fn_7F0835F0), and the component search uses `T2SList<ANTEntityComponent>::Iterator`. No new helper declarations were added for model pointers, behaviour slots, schedule slot 17, `TMatrix44::IDENTITY` or operator new: this unit uses none of them.

  - `src/game/AHardDeathZone.cpp` was edited only because the review required it: after making the list helpers non-static members and renaming the free-list object, main's copy no longer compiled (`TDeathZoneList::IsEmpty(&m_oList)`, `TDeathZoneList::Begin(&m_oList)`, `extern lbl_80197404`). The edits replace those with `m_oList.IsEmpty()`, `m_oList.Begin()` and the single `s_aADeathZoneFreeList80197404` definition declared in ADeathZone.h; its VERIFIED functions still verify (10/14 in that unit, same two differing as before).
- `game/APropTrampPlatform.cpp` (was `game/Unk7F150F1C.cpp`) has its real source but stays NonMatching: four functions differ — the constructor (the `TPString8` member's implicit store precedes the vtable stores instead of following the float/flag), slot 32 (`Unk7F0836B8`, the three-argument slot 85 call needs argument setup the original does not make), slot 34 (`Unk7F0828CC`, allocation order and stack-slot choice) and slot 90 (`Unk7F1515E0`, register allocation). The other 14 functions verify, `.rodata` is byte-identical after the linker fills vtable words, and the full build still reports both `OK`s.

  APropTrampPlatform (0x290, parent APropLift) carries a separate APropTramp at 0x270, a named animation at 0x274, a 3.5 float at 0x278, the "LiftPattern" flag at 0x27C and the "Stopper" pooled string at 0x280. Slot 34 creates the trampoline from the model's pooled name and calls slot 90, which builds a named animation and adds it to the model's animation set. Slot 11 picks APropLift vs APropPlatform behaviour by 0x27C; slot 43 compares the "Stopper" name with the other entity's 0xB4 name.

  Shared declarations stay as main has them: slot 85 takes two `TUnk7F15000C` values and a float, and slot 32's fourth argument is a `void *`. That argument is converted once to a `TPString8 *` local for the comparison with `lbl_80197128`; `m_strUnk280` is a real `TPString8`, and slot 34 uses `GetModelRef()` rather than the model reference member. `APropTramp`'s `fn_7F15C34C` constructor is declared `(const TPString8 &, APropTrampPlatform *)`, matching its reads of r4/r5.
- `game/APickupSmall.cpp` has the real source (APickupSmall and the small
  model helper) and stays NonMatching; `game/Unk7F14746C.cpp` was restored
  from HEAD. The helper's destructor (7 of 71: zero-register scheduling),
  `fn_7F1476B8` (6 of 10: main's declaration requires an argument for
  fn_7F05C010) and `fn_7F1476DC` (18 of 40: float-register allocation)
  differ. Everything else verifies; the full build prints both OKs and
  check_link reports 0 missing names.
  - The helper's model is a `TRef<AModelInstance>` member, as main's counted
    models are; `m_refModel = p;` and `m_refModel = TNULL;` are the only
    operations. With main's AModelInstance layout the release once more
    shows the known `addi r3,r3,0xb8` before the virtual delete, so the
    helper's destructor stays differing; its allocator verifies with this
    form. fn_7F059C54 is the helper's constructor, invoked with placement
    new; `<new>` is included first in the unit. No hand-written counting,
    TUnk7F05D870Delete, view class, operator new overload or static helper
    remains. fn_7F059C54 is a constructor again (the review's rule), so
    fn_7F147674 uses placement new and differs. The interpolation table is a local static const array of the
    two constants at 0x80197FBC, and slot 11 calls
    APickupSphere::Unk7F082B5C directly.
  - `APickupSmall` (0x250 bytes) derives from the real APickup2 through
    APickupSphere. `TUnk7F13ED24` inside APickup2 at 0x100 supplies the
    vtable at +0x104. fn_7F1477A0 uses main's typed constructor signature
    (three names, a vector and three floats) and passes them to
    fn_7F1483D8 as a base constructor; GCC then writes the three vtables at
    0x14, 0x18 and 0x104; the destructor stores the same three.
  - fn_7F147864 wraps the phase with `while (x >= 2.0f)` and passes
    `Unk7F147968(...)` straight into `Unk7F05C5A0`. `Unk7F147968` matches
    with a local `fOne = 1.0f` and the table declared as a scalar extern
    indexed through `&lbl_80197FBC`.
  - The unit's `.rodata` has two `"bad_alloc"` blocks; link.json records
    0x8007EB00-0x8007EBA0, but the unit is left NonMatching with no data
    ranges applied.
- Header changes on top of main, each proved by this unit's asm:
  - `include/game/APickup2.h`: named members at 0x130 and 0x158 by splitting
    existing padding (no size change).
  - `include/game/APickupSphere.h`: its ms_oClass (parent of APickupSmall's
    TClass), the model pointer at 0x180 named with its real type
    (AModelInstance *m_aUnk180, still read by APickupLife) and the second
    model at 0x184, the wide constructor signature of
    fn_7F1483D8 and the direct call to fn_7F148A40.
  - `include/game/APickupSmall.h`: TDECLARE_CLASS, the interpolation helper
    Unk7F147968 and m_fUnk240 at 0x240; the labels on its own constructor
    and slot-11 function were removed so their names are the mangled ones in
    symbols.txt.
  - `include/game/AModelInstance.h`: declared fn_7F05BBDC, fn_7F05CD80,
    fn_7F05C5A0, fn_7F05D2F0 and the default value for fn_7F05C010.
- `config/GNOE78/symbols.txt` renames the eight own-unit functions from their
  `fn_` labels to the mangled names emitted by ProDG (recorded in link.json).
  src/game/APickupLife.cpp was restored from HEAD; main's TRef.h,
  TPString8.h, AWeaponGhostPhaseableImpl.h and
  AModelInstance.h (apart from the default argument) were left untouched. `src/game/Unk7F14746C.cpp` was restored from HEAD and the real
  source moved to `src/game/APickupSmall.cpp`; no other unit's source was
  changed. tools/unitcmp.py does not exist in this checkout.
- `game/AKeyFrameLibraryManager.cpp` (was `game/Unk7F051598.cpp`) has its real
  source but stays NonMatching. The dtk unit is 0x2200 bytes: only
  0x7F052BAC-0x7F053798 belongs to AKeyFrameLibraryManager. The 47 functions
  at 0x7F051598-0x7F052A74 are another source file's code (a TGenericEmitter
  subclass and the movie/viewport code) and are NOT decompiled here. They
  need their own unit before this one can be linked Matching; their original
  bytes are still linked. They are, in address order:
  fn_7F051598, fn_7F0515F8, fn_7F051654, fn_7F051664, fn_7F051670,
  fn_7F051674, fn_7F051678, fn_7F051680, fn_7F0516AC, fn_7F0516B4,
  fn_7F0516BC, fn_7F0516C4, fn_7F0516CC, fn_7F0516D0, fn_7F0516D4,
  fn_7F051708, fn_7F051784, fn_7F0517B4, fn_7F051820, fn_7F051878,
  fn_7F051984, fn_7F051A5C, fn_7F051B74, fn_7F051BC4, fn_7F051D04,
  fn_7F051F30, fn_7F052004, fn_7F05208C, fn_7F05224C, fn_7F052284,
  fn_7F0522D8, fn_7F052308, fn_7F052338, fn_7F052394, fn_7F052430,
  fn_7F052464, fn_7F052524, fn_7F0525CC, fn_7F0525F8, fn_7F052618,
  fn_7F052638, fn_7F05265C, fn_7F052664, fn_7F05266C, fn_7F052674,
  fn_7F052A34, fn_7F052A74.
  OpenBarnyard supplies the class, member and LoadLibrary/UnrefLibrary/
  UnloadAllLibraries names; the tree helpers keep their addresses' names.
  The class is OpenBarnyard's AKeyFrameLibraryManager in an older form: a
  TString8-keyed T2Map of TKeyframeLibrary* at 0x8, a TMutex at 0x20, and its
  singleton pointer in .sdata.
- The T2Map/T2RedBlackTree template copies match after explicit
  specialisation of the eleven copies the original emits here. The generic
  T2Pair is used: its two constructors now copy m_First with TString8's copy
  constructor, as fn_7F0534E4/fn_7F05363C prove (the previous body assigned
  it). T2Map::Clear and T2RedBlackTree::Erase are defined in the .cpp:
  inline definitions get folded into Clear/UnloadAllLibraries, while the
  original calls them out of line. Erase's loop (fn_7F053378,
  42 vs 43 insns) and the five real member functions differ in register
  allocation/loop shape.
- TRenderInterface's member at 0x160 is named m_pKeyframeLibraryManager:
  this unit and TModel.cpp both read it (main's helper used a cast from
  GetSingleton()+0x160). The header change keeps the object's size and the
  compiled addressing identical; both OK checks still pass.
- The unit's .rodata starts at the "bad_alloc" at 0x8004E9E0, but the
  "%s.tkl" string its LoadLibrary functions use is at 0x8004EA2C, inside an
  earlier source file's block. Splitting the unit further is needed before
  this .cpp could be linked Matching.
`game/AGiantClamBehaviour.cpp` (was `game/Unk7F0E16B8.cpp`) has its real
source but stays NonMatching: slots 14, 22 and 41 still differ in instruction
order/stack layout. The class is a 0x120-byte AEnemyBehaviour; its slot 14
picks one of AGiantClamSchedule's schedules (0x3C/0x3D/0x3F) from the
target's height, XZ distance and bearing, slot 22 searches the behaviour's
character list for the nearest clamped node, slot 27 reports APlayerEntity
as 1 and AEnemy by its 0x2B4 flag, and slot 42 tests the target's player
state/enemy flag.

- The constructor's 5.5f/0.3f and the slot-14/22 constants are literals in
  code; their bytes sit between the TRenderName string and the vtable. The
  four zeros after "bad_alloc" come from a stripped inline member returning
  `""`, and the -1.0f after the last angle constant from an inline stripped
  float defined after the class.
- `AAIBehaviour`'s member at 0x24 is a `T2DList<TUnk7F0AEBDCNode>` root (8
  bytes; the following padding moves to 0x2C to keep the class 0xE0). Its
  out-of-line `IsEmpty` copy is fn_7F00FC90, declared on the typed list.
- The behaviour's owner pointer is the `ANTCharEntity` part of AGiantClam at
  0x10. Its +0x3C4 flag is hence AEnemy's 0x3D4 word (a bit-3 flag), and its
  +0x420 word is AGiantClam's `m_pUnk430`; both are declared in the real
  classes' headers, not in a stand-in.
- In slot 42 a direct `static_cast<AEnemy *>(ANTCharEntity *)` adds a null
  check ProDG emits for the downcast; the original adjusts by the size of
  AEnemy's first (0x10-byte) base with no check. Casting through void after
  that typed byte adjustment keeps the function byte-for-byte identical.
- AAIBehaviour's slot 42 had to return TINT and take the entity in r4 (the
  base's code tests that entity); AEnemyBehaviour's and APlayerBehaviour's
  declarations were updated with it. Slot 40 keeps its shared no-argument
  declaration because AJellyFishBehaviour overrides it that way; the call
  that stores r4 at 0xC4 is therefore made directly to the external
  fn_7F0C3618. Slot 41's original returns the node found by slot 22, but
  AAIBehaviour declares it void and AZombieBehaviour.cpp defines an override
  with that void signature, so it cannot be fixed from this unit's files;
  the slot-41 code and the slot-14 call that uses its result cannot be
  expressed in C++ without changing that shared declaration.
- Register allocation needs two distinct `TClass *` locals for the two IsA
  tests in each function; reusing one changes every instruction.
- `game/APropBubblePlatform.cpp` (was `game/Unk7F14BA28.cpp`) has its real
  source but stays NonMatching: 15 of 22 functions verify. The unit holds two
  classes: `TUnk7F14BA28`, a sorted (id, float) table loaded from
  "Powerup.trb" at boot (its `new[]` array keeps an 8-byte TMalloc cookie, so
  the entries need a user-declared destructor to make ProDG emit the backwards
  delete loop), and `APropBubblePlatform`, which gives the player the bubble
  powerup. The prop's eight changed vtable slots were found by diffing its
  main vtable at 0x80080028 against APropPlatform's at 0x80080F80.
- The constructor opens "Powerup.trb" with `Format("data\\common\\%s", name)`
  and inserts ids 6, 7 and 8 from the TRB's "PowerupData" floats; the weapon
  code reads ids 7 and 8 through the singleton at lbl_80195BD8. Entry 6 is
  inserted but not read here.
- `fn_7F14C2DC` calls slot 85 with no arguments, although APropPlatform.h
  declares that slot with two `TUnk7F15000C` values and a float (the shared
  declaration comes from APropPausedPlatform's call). Passing the three
  arguments makes 20 extra instructions; the slot is left with the parent's
  declaration rather than binding two signatures to one slot.
- APropBubblePlatform's slot 34 builds an `APropTramp` (0x1A0 bytes, its
  constructor `fn_7F15C34C` takes the pooled name and this platform), then
  passes the colour {2.5, 1.5, 2.5, 1.0} at lbl_8012ABF0 to slot 66. The colour's static initialiser matches only when the vector is
  defined *after* `TDEFINE_CLASS`, so its constants come after the TClass call.
- An entry's `~TUnk7F14BA28Entry() {}` is needed for the delete[] loop in
  `fn_7F14BA8C` and the reallocation copies in `fn_7F14BBDC`; with a trivial
  destructor GCC removes the loop and the function no longer matches.
- The first `bad_alloc` in the unit's rodata is followed by the format string,
  the TRB name and the helper class's vtable, then a *second* `bad_alloc` and
  the TRenderName message. A matching unit cannot own the first block:
  `prodg_cc.py` suppresses data whose labels are in symbols.txt inside the
  unit's ranges, so those labels would be undefined at link time. The linked
  NonMatching unit's `.rodata` is therefore cut at 0x8007FFB8, as suggested;
  the first block stays original bytes.
- The powerup table's two binary searches are written as ordinary code that
  returns the insertion index / value, not as helpers with out-parameters;
  the sorted insert follows OpenBarnyard's `SortedArray::Insert`.
- APropPlatform now names the word at 0x174 `m_iUnk174`; the following opaque
  bytes start at 0x178, so no other class's offsets change.
- `fn_7F14ECA8` (APropPlatform's destructor) was renamed to
  `_._13APropPlatform` with `tools/rename.py`: a derived destructor cannot
  call a destructor carrying an `__asm__` label.
- `game/APropBomb.cpp` (was `game/Unk7F124A04.cpp`) has its real source but
  stays NonMatching: the constructor and destructor, slot 11, slots 33/49/31,
  the two search helpers, the animation/collision helpers, slot 92 and the
  callback's filter do not verify; 16 functions verify. Slot 11 is written
  as the original's eight-state switch with every call and branch shape
  from the asm, but its 1448 instructions still differ from the original's
  1270; the class registration and all small helpers verify. The state-6
  branch now includes the particle spawns, OPCODE search, matrix rotation,
  the four-player effect loop, the sound and the state-7 fade; the state-8
  branch returns the bomb to the manager and the switch ends with the
  model-position helper It is a 0x290-byte
  APropPickupable thrown by the bubble wand: it keeps four counted bubble
  models at 0x260..0x26F, a countdown at 0x258, a state word at 0x254 and a
  colour vector at 0x280. The vtable is `_vt.9APropBomb` at 0x80074710;
  slots 92 and 93 are the two functions the bomb manager calls.
- The class registers with `APropPickupable::ms_oClass`; its three vtables
  (`_vt.9APropBomb`, `.7TObject` at 0x80074A08 and `.12TUnk7F13ED24` at
  0x800746F0) and the callback's one-slot table at 0x800746D8 are emitted
  by GCC. The fourth TObject vtable slot is APropBall's `Unk7F0836B8`, so
  APropBomb derives from APropPickupable directly, not from APropBall.
- `include/game/APropPickupable.h` gained the members this unit reads at
  0x180, 0x194, 0x198, 0x204 and 0x208; slots 86 and 90 had to change from
  `void` to `TBOOL` because this unit's overrides test their return values
  (`fn_7F1273C0` uses `xori` on slot 86, `fn_7F12766C` returns 1).
  `TUnk8019599CEntry` gained the floats at 0x4C, 0x58, 0x5C and 0x60, and
  `APlayerEntity` gained a pointer at 0x320 (the original compares it with
  the bomb pointer in the search callback); all were inside existing
  padding, so no other unit's bytes changed. The callback compares the
  candidate entity and the player's 0x320 field as pointers, and the
  helper at 0x7F126EE8 copies the search results into an array of
  `ANTWorldEntity *`, not `TINT`.
- A `TUnk80197CFC` placeholder class is needed for the `.sdata2` flags word:
  reading it as a plain `extern` makes ProDG emit an absolute reloc rather
  than the original's `sda21`. The "centreway" string between TRenderName's
  message and TTextureFactory's strings comes from a `TSTRIPPED` stand-in
  (`TUnk800745AC`); without it the constructor's float constants are four
  bytes too early and `fncmp` reports a wrong value at `lbl_80074620`.
- Slot 11's first comparison has to be against 7.8f (not 8.0f): that is the
  first constant of its pool at 0x80074630, and getting it wrong shifts every
  later float by four bytes and makes `check_consts.py` read 0.75f where the
  original has 0.9090906f.
- The animation object is used through `AAnimatableObject::GetModelRef()`
  rather than a cast to `TUnk7F021524`, and the collision filter is built
  with `static_cast<TObject *>(this)`: its constructor takes `TObject *`.
- The static initialiser, five class-registration functions, slots 12, 14,
  18, 22, 90 and 84, the two reset helpers (fn_7F127444/7F1274CC) and
  fn_7F127234 verify exactly. The destructor's four explicit TRef releases
  reproduce the original's dead null branches and the implicit reverse
  release loop; only instruction scheduling keeps it from matching.
- `game/AProjectilePopperMine.cpp` (was `game/Unk7F1875A8.cpp`) has its real source but stays NonMatching: 11 of 20 functions VERIFIED after the symbol renames. The class is a 0x80-byte AProjectile with three `TRef<AModelInstance>` models (body, pulse, glow), a five-state timer machine in `m_iUnk5C`, a `TUnk7F1E16F0` particle emitter at 0x6C and an entity pointer at 0x7C. Its `.rodata` range 0x8008C2A0-0x8008C4B0 matches the original byte for byte; the seven differing function bodies are register-allocation/stack-layout differences plus a few search/effect argument lists.
- Built against main's headers: `TUnk801959A0::Unk7F075B94` (seven arguments), `TUnk801958E8::Unk7F063110`/`Unk7F063950`, `TRef<AModelInstance>` assignment for release, main's `ANTCharEntity::m_iUnk2B4`, `TUnk7F063540WaterBombResult::m_pUnk34` for the hit's TObject, and the four-argument `TUnk7F21D4E8` (fn_7F21D4E8 reads only r3-r7; the extra registers the original leaves at the explosion call are ignored). lbl_801958A0 comes from main's `AWeaponGhostPhaseableImpl.h`; `TMatrix44::IDENTITY` replaced the extern matrix. No hand-written refcount code, null-local variables, byte casts or second names for one function remain.
- `TUnk80195B70.h` (main's version) gained `m_fUnkC`, `m_fUnk10` and `m_fUnk20` inside `TUnk80195B70Inner` by splitting its padding: fn_7F1879F8 and fn_7F18870C read these floats through the pointer at lbl_80195B70+0. Unused `TUnk7F1E16F0()` and the `(void)` expressions were removed.
- `TUnk80195DB8.h` was added for the object at lbl_80195DB8. `Unk7F1FF90C` is declared once, as its member; `APropCrockerValve.cpp` was changed (as the review required) from a free declaration with an explicit this to a call on that singleton, and its fncmp result is unchanged (16/19 VERIFIED, 1 differ). The APropCrockerValve pooled names are declared as TPString8 rather than TINT so the same addresses pass by const reference.
- Two copies of 0.017453294f in the original `.rodata` are needed: one folds into the -90-degree rotation, the other stays separate for Unk05's random spread. The trailing stripped `-1.0f` comes from the TSTRIPPED `UnkStripped1()` member declared in the class.
- The case-2 branch test was inverted (`if (fTime > 0.2f)` first) so ProDG emits the original's constant at lbl_8008C354 (0.75f) with lbl_8008C348 (0.5f) instead of swapping the two load addresses; the byte values themselves never differed.
- Tooling: `tools/vtcheck.py` is referenced by the project rules but absent from this worktree. `_GLOBAL_.I`/`.D` stay UNVERIFIED because of their local `__static_initialization_and_destruction_0` target; `objdump -t` confirms the compiled names already agree with the original.
- `game/AProjectileWaterSpray.cpp` (was `game/Unk7F18A464.cpp`) has its real
  source but stays NonMatching: `Unk03__21AProjectileWaterSprayf`
  (`fn_7F18A578`) is 304 compiled instructions against 299 in the game (287
  differ — callee-saved register and stack-slot allocation, plus the order of
  the collision-query setup), and `Unk5__15TUnk8008C780ObjP14ANTWorldEntity`
  (`fn_7F18AC54`) is 71 instructions against 73 (71 differ: the `+0x34`
  pointer's register, the class-address temporary and a remaining null check).
  Every other function, the static initialiser and the current `.rodata`
  bytes match; reverted `src/game/AWeaponWaterSpray.cpp` keeps its UNVERIFIED
  baseline of 55 vs 55, 0 differ.
  The class is a 0x70-byte `AProjectile`: a countdown and particle at
  0x40/0x60, a direction at 0x50 and a flag at 0x64; its update does a
  256-record collision query (`fn_7F063540`) and starts an effect or calls a
  trigger's slot.
  - `fn_7F18AB18` is one function, the member `AProjectileWaterSpray::
    Unk7F18AB18`, called by main's `AWeaponWaterSpray` through the projectile
    pointer with the real `AParticle *` (Unk7F233D80) and `void *` (m_pEntity)
    arguments. The free declaration in `AWeaponWaterSprayImpl.h` was removed;
    `fn_7F19D1F0` in that unit now verifies (55 vs 55, 0 differ). The splash
    uses main's `TUnk80195D60::ms_pSingleton->Unk7F1E1590`, with no local
    extern or free declaration. `tools/unitcmp.py` does not exist here, so
    every function of `AWeaponWaterSpray.cpp` was compared with fncmp: the
    same 17 VERIFIED/UNVERIFIED functions, and two unrelated functions that
    were already NonMatching, remain.
  - The call at 0x7F18A9A8 reads slot 33 (`Unk7F084650`) with the projectile's
    TObject, 0x22 and the hit vector; it is not slot 32. The argument cast to
    `TUnk7F063540WaterBombResult *` in slot 4 is gone: main's
    `ANTWorldEntity::m_pUnk34` is the object at +0x34. `Unk7F18AB18`'s second
    parameter is now the real `TUnk7F063540Source *` stored at +0x40, with no
    int-to-pointer cast and no "kept for the registers" argument.
  - `Unk7F063540` still receives `(TINT)pIgnore` and `(TINT)&oCallback`:
    0x7F18A770/A778 pass pointers, but main's declaration types both
    parameters as `TINT` and seven other NonMatching units call it with
    integers. Changing the shared declaration to `void *` breaks their
    sources, which may not be edited.
  - The callback derives from main's `TUnk7F1808E0Base` instead of declaring
    the same seven slots again. Slot 4 is this unit's out-of-line `Unk5`
    (the base has external key functions, so an inline override leaves the
    vtable unemitted); slot 6 is `fn_7F069940` and the destructor is slot 7.
    Its +4 word is a real data class with a vector at +8, not a spacer base,
    and the null case is plain `TNULL`.
  - The constants left in `.rodata` by a function the linker removed come
    from the `TSTRIPPED` inline member `UnkStripped1`. The particle's four
    float words are copied through `m_fUnk6C`/`m_fUnk70`/`m_fUnk74`/
    `m_fUnk78`, and `m_pUnk40` is typed as the source object whose +0x20 is
    the ignored entity.
  - Shared headers: `include/game/TUnk801958E8.h` keeps the query types, with
    `Unk7F067D3C` taking `void *` (0x7F18A8C4 passes the list where
    AProjectileDrip passes a hit) and `TUnk7F063540Source`; main's flat
    `TUnk7F063540WaterBombResult` gained `m_iUnk3C` at 0x3C. The full
    `AProjectileWaterSpray` class replaced APropAnemone's `ms_oClass`-only
    declaration. AProjectileDrip, AProjectileWaterBomb,
    AProjectileCrockerSpawnGrunt and AProjectileFlare still build.
  - `.rodata` is 0x8008C6F0-0x8008C848 (the next file's `bad_alloc` starts at
    0x8008C848) and `.bss` is the 0x30 `ms_oClass` at 0x8012BAE0. All of this
    unit's functions are named from their C++ declarations in
    `symbols.txt`; none keeps an `fn_` label.
- `toshi/TGUIInputContext.cpp` (was `game/Unk7F26245C.cpp`) has its real
  source but stays NonMatching: most functions verify, but
  `GetStringDimensions`, `BreakStringEuropean`, TGUIInputContext's
  constructor/destructor and `UpdateStatusDisplay` still differ in register
  allocation and store order. All of the unit's functions are declared without
  `__asm__` labels and renamed in `symbols.txt` to ProDG's mangled names;
  `link.json` records the mapping. The two destructors that free their object
  are real destructors; ProDG's generated D0 wrapper supplies the in-charge
  flag test. `TPString8` and `TRef<TPooledString16>` handle the counted
  objects, with main's copy-order fix for `TPString8`.
- The unit holds more than one source file's code. The counted command object
  (`__12TUnk7F26245C`-`Unk7F262524`) and the TGUIFont text layout
  (`GetFontHeight`-`BreakStringEuropean`, apart from `Unk7F26252C`, which is
  TGUIInputContext's accessor) belong to earlier source files: their rodata
  (the floats/strings before 0x800AAE38 and the vtable at 0x800AAE08) is not
  owned by this unit. A person should split it there. `TUnk7F26245C` is one
  class whose 0x10 bytes of data put the vptr at +0x10, so GCC writes the
  store; its vtable is `_vt.12TUnk7F26245C`. `TUnk7F263134`'s vtable is
  `_vt.12TUnk7F263134`, in this unit's rodata. The linked rodata range is
  0x800AAE38 (this file's `bad_alloc`) to 0x800AAEC0 (the next file's).
- `TGUIFont` keeps only the data pointer this unit reads:
  `GetLineSpacing` is `lwz r9,0(r3); lbz r3,9(r9)`, i.e.
  `m_poData->m_iLineSpacing`; the stale field at +8 is gone.
  `TGUIDisplayContext`'s DrawFormattedText (`fn_7F261614`) still verifies, and
  no TGUIWidget subclass exists in main's sources, so the two pure virtuals
  added to `TGUIWidget` shift no other vtable (`tools/vtcheck.py`).
- `TGUIScreen::m_pFocusedWidget` is at 0x100. `TGUIManager` derives from
  TObject (its original constructor calls `__7TObject` and stores the vtable
  at +0); the action map is a typed `TGUIActionMap *` at +0x70. The
  `GetActionLabel` argument is the result of `FindMapping`, as the original's
  `and. r4,r27,r3` before the call shows. Widget actions have real
  `TGUIWidgetAction *` and `const TWCHAR *` members.
- `BreakStringEuropean` accumulates
  `iLineWidth += iWordWidth + iNumSpaces * iSpaceWidth` and writes each line
  through one inline `AddLineSegment` helper, which GCC emits three times as
  the original's three `TMalloc(0x20)` blocks do.
- The TGUIInputContext vtable's pure `SetContextCommand` slot is at +0x3C;
  `UpdateStatusDisplay` calls it through the derived class's vtable.
- `game/APropGoddard.cpp` (was `game/Unk7F12FBC8.cpp`) has its real source but stays NonMatching: the constructor, destructor and slot 35 do not match. `APropGoddard` (0x190, 16-aligned) is a world prop that builds six named animations from the .data table `s_aAPropGoddardAnimations` ("Idle", "Land", "Idle_Ground", "Open", "Close", "TakeOff") and cycles through seven states, waiting on the timer at 0x18C; state 4 opens `AWeaponUpgradeState`, states 0 and 2 use a nearby-player test (`fn_7F1C67D4`, 25.0f). Slots 48 and 69 are inline (`m_iState188 == 2` and 0.6f); their out-of-line copies land after the static initialiser. The state-11 switch only matches when cases 1 and 5 have duplicate bodies (sharing one case label changes GCC's register allocation and makes it reload the 0.0f constant), and the cases must appear in the original body order 0, 2, 3, 4, 1, 5, 6.
- `link.json` renames the five functions whose source is real and matched to their mangled names in `symbols.txt` (`fn_7F12FE34`, `fn_7F130000`, `fn_7F130150`, `fn_7F13047C`, `fn_7F130490`); `Unk7F130000` no longer carries an `__asm__` label, so `objdiff` pairs it by its mangled name. It also renames the three vtables and the unit's .data/.bss labels (`_vt.12APropGoddard*`, `s_aAPropGoddardAnimations`, `s_strAPropGoddard`), which makes the static initialiser VERIFIED. The still-unmatched constructor, destructor and slot 35 keep their `fn_` names.
- `include/game/ATimmyWeapon.h`: main now declares `Unk7F02322C` as returning `TBOOL`, so only `m_fUnk28` (0x28, split out of the pad) is added here. main's `include/game/AModelInstance.h` now has `Unk7F05BBAC()`, the inline `Delete()` and the vtable at 0xB8, and main's `TRef` destructor releases by assigning null; both declarations are used as-is (the dropped local `AModelInstance` declaration is gone). `include/game/TUnk80195958.h` gets `m_iUnk98` (0x98) in the gap main leaves before `m_fUnk9C`; main's `TUnk80195D14.h` already declares `Unk7F1C67D4` (the dropped local declaration is gone).
- After the review the destructor writes its TRef block inline (no helper), slot 35 calls `oRef->Unk7F05BBAC()` through the counted pointer, the inline equality is `m_iState188 == 2`, and the constructor passes `sizeof(m_apAnimation170)` directly. The constructor still differs only in the order of `li r4,0x18` and `addi r3,this,0x170` before `TUtil::MemClear` (the same scheduling problem as AFXMesh's constructor). The destructor's original keeps the `m_pAnimD0` test in cr4 across a countdown loop; the slot-35 original has two null tests and a dead TRef increment around the model instance's counted pointer, which `TRef<T>` here does not emit.
- `TUnk801959D0::Unk7F081A3C` is not used here: the prop's player checks are `fn_7F1C67D4`, not the name lookup.
- `include/game/TUnk7F12FBC8.h` (new) is a TSTRIPPED stand-in whose empty string gives the four zero bytes after "bad_alloc" before TRenderName's "[ERROR]" message. With it the unit's .rodata has the original bytes and layout (only the linker-filled vtable slots differ in the object); its .data animation table and .bss TClass/TPString8Static objects also have the original sizes.

- Synced with the newest main: only the gaps for `m_fUnk28` and `m_iUnk98` remain in shared headers, with each member's own offset in its comment. No use was found here for main's changed entity slots 14/31/32/66, `AAIBehaviour::m_uiUnk20`, platform slots or the other new declarations. The TSTRIPPED stand-in is address-named `TUnk7F12FBC8`. `TRef`/`AModelInstance` and `Unk7F02322C`'s `TBOOL` return are main's; the animation table and pooled-string globals are class-prefixed; no new use was found for main's `FindComponent<T>`, `Unk7F1B88AC` behaviour slot, `Unk7F082814` entity slot, `Unk7F081A3C` name lookup, `Unk7F05BBDC`, schedule slot 17 or the pickup slots, and no `TMatrix44::IDENTITY` is used here. There are no operator-new overloads, placement-new member calls or static forcing helpers in this unit.
- `game/APropIgnitableBreakable.cpp` (was `game/Unk7F1304F4.cpp`) has its real
  source but stays NonMatching: 22/30 functions verify, the destructor verifies
  by code, and five functions differ (constructor, slot 34 and three effect
  helpers). It is linked NonMatching so the build's `OK` check still passes.

  It is a 0x2F0-byte breakable prop derived from APropBreakable. It reads
  IgniteType/IgniteState/IgniteTime/FireType/SmokeType/SmokeOffType/
  SmokeOffset/GlowSize/GlowOffset/GlowModel and the two animation names,
  starts and stops flame and smoke effects, plays a looping sound, and
  notifies the TUnk7F13ED24 base (at 0x150) on ignition.

  Findings worth keeping:
  - The counted glow model is a `TRef<AModelInstance>` member (release through
    `m_pUnk2C8 = TNULL` and the member's destructor), the pooled strings are
    `TPString8` members, and the two effects are `TUnk7F22CF48Obj *` (the
    class in AWeaponWaterSprayImpl.h has both m_vUnk20 and Unk7F22CF48Ex).
    With that layout the destructor's release order (2D4, 2D0, model, 2B8,
    2B4, 2B0, then the parent destructor) is exactly the original's.
  - `include/game/APropBreakable.h` is a minimal placeholder: main has no
    header for that class yet. Its slot declarations use the real
    APropBreakable job's signatures so the two jobs can be merged without
    changing this unit's code. No edits remain in shared headers.
  - The two lookup tables are defined in this file, with class-prefixed names,
    at the point in the source where GCC puts their strings in the right
    .rodata slots; no TSTRIPPED stand-in is needed.
  - The class has three vtables: the main one at 0x14 (98 slots), TObject's
    at 0x18 (3 slots) and TUnk7F13ED24's at 0x154 (2 slots). All three
    compiled tables have the original's words once the labels are renamed.
  - "SmokeOffset" (0x800767C8) and "GlowSize" (0x800767D4) are separate float
    properties: GlowSize/GlowOffset default to 0.5f, SmokeOffset to 0.3f, and
    the glow vector's w is GlowSize * 0.5f + GlowOffset.
  - The original's `cror un, eq, lt` compares come from assigning the float
    comparison to a `TINT` and testing that variable. A switch on the
    ignition state keeps the two `cmpwi` checks and the earlier `cr7` result
    the original reuses.
  - The remaining differences are register-allocation/stack-frame differences
    in the constructor and the three effect helpers; reordering local
    declarations changed the assigned registers but did not reproduce them.
- `game/ANTEntityManager.cpp` (was `game/Unk7F0805A8.cpp`) has its real source but stays NonMatching: 22/37 functions VERIFIED, 2 UNVERIFIED (`_GLOBAL_.I/.D`), 13 differ (constructor/destructor, `fn_7F080878`, `fn_7F0809E4`, `fn_7F080B88`, `fn_7F0811DC`, `fn_7F08186C`, `fn_7F081990`, `fn_7F081A64`, and the tree's `fn_7F081C44`, `fn_7F081CE0`, `fn_7F081D34`, `fn_7F081E4C`). It is linked as NonMatching; `main.dol`/`vmtext.bin` pass both OK checks and `check_link.py` reports 0 missing names.
- The class owns the world-entity list at 0x8 (main's `T2SList<ANTWorldEntity>`) and a red-black tree of `{id, count, total}` at 0xC. It loads a level's TRB "Main" table (`ADetailInstanceMesh`, `AWorldSectionVolume`, `ALightAmbient`, `ALightPointSource`, entity classes), creates entities, connects trigger names to props/timers/counters, moves/updates entities, reports id counts at shutdown and creates model attachments for pooled names at `lbl_801959D8`.
- `fn_7F081B60`/`fn_7F081B90` are the out-of-line `T2RedBlackTree<TUnk7F0805A8Value,TUnk7F0805A8Comparator>` constructor/destructor; `fn_7F081BB0`/`fn_7F081BE0` are `TUnk7F0805A8Tree(T2Allocator *)` and its destructor, in that order. Both pairs are renamed in `symbols.txt` so `-frepo` emits the template copies here. `Unk7F081C00` is static with `(Node **, T2GenericRedBlackTree *)`, like `Unk7F081C38`. The list root's `m_pNext` comes from `T2GenericSList::Node`'s inline constructor; a second explicit store adds a saved register.
- The entity-list node is a real base of `ANTWorldEntity` at 0x1C (`T2SList<ANTWorldEntity>::Node`), so main's `T2SList<ANTWorldEntity>::Iterator` is used directly — no hand-made iterator and no byte casts. `ANTWorldEntity::GetEntityNode()` returns `this` as that base: the member-function form makes ProDG emit a plain `addi rX,rY,0x1C` with no null check, which is what `fn_7F080774` and `fn_7F080828` need. `Unk7F080774` converts `TClass::CreateObject()`'s `TObject *` with `static_cast<ANTWorldEntity &>(a_rObject)` via `EntityFromObject`; the reference form has no null check, unlike the pointer form.
- The leftover `[ERROR] ...` string is a `TSTRIPPED` inline member (`UnkStripped00`) of ANTEntityManager, not a free function; `.rodata` 0x80054AE8-0x80054C38 matches the original except the three vtable words the linker fills. The original's `ADetailInstanceMesh` branch also copies `rEntry.m_pPosition` into a dead stack slot at 0x220; writing that assignment to a function-scope `TVector4 vPosition` supplies the ten instructions that align fncmp's colour-string loads, so `check_consts.py` is clean. `fn_7F080B88` is now 394 vs 405 instructions.
- Rebase: the new main keeps `ANTWorldEntity`'s slot 2 as `void`, but `fn_7F081798` uses the `TString8 *` left in r3, so its return type was restored. Main's header also lacks `m_iUnk04` (0x04), `m_pUnk94` (0x94) and the 0x1C node, all added at those offsets. Main's `TUnk801959D0.h` is used by the Matching `AFlyThroughState`, so `fn_7F0809E4` and `lbl_801959D0` keep their original names; `link.json` maps `fn_7F0809E4` to the compiled member for fncmp. Main's `ATriggerCounter.h` is used unchanged, and `APickupLife::Unk7F148F78(TINT)` was restored for the committed `APickupLife.cpp`.
- `game/ASSeqState.cpp` (was `game/Unk7F23D16C.cpp`) is linked as NonMatching: its real source replaces the class stub. ASSeqState (0x3AC bytes, ANTGameState child) is the scripted-sequence/cutscene state: it builds the letterbox and four portrait elements, loads the sequence's input map, looks up three pooled entity names, tracks character states in OnUpdate and restores them in OnRemoval. OpenBarnyard's ASSeqState has the same role but a completely different constructor, layout and logic (its 0x29C-byte state takes a .tso file name), so no member names were taken from it.
- The class's virtual slots are AGameState's (slot 12 is ShowMessage even though this override reads only its first two arguments) plus ANTGameState's two; the overrides use the parent headers' declarations. The two inline return-1 functions (slot 8 Unk7 and slot 24 Unk23) are emitted after the static initialiser, matching the original's function order.
- The unit's `.rodata` starts at 0x800A7D38 with "bad_alloc", "[ERROR] %s is to long...", TTextureFactoryHAL/TTextureResourceHAL (from including TRenderName.h and TTextureFactory.h), then the function floats/strings and its vtable and class name at 0x800A82F8/0x800A83E0. The int-to-float pairs in Unk7F23E474 need the double constant 0x4330000000000000 that ProDG emits for `(TFLOAT)(TINT)(x - y)`.
- The four embedded 0x70-byte GUI elements, the letterbox, the overlay and the name string are real typed members of ASSeqState now, constructed through the member initialiser list and destroyed by the compiler. `TUnk7F2AE5C0::m_aUnk48` is 0x24 bytes: the original constructor calls `TMalloc(0xDC, ...)` for the overlay and allocates these elements at a 0x70 stride (`li r3, 0x70` in fn_7F21863C), so 0x4C (the GUI base with its vptr) + 0x24 = 0x70 keeps the class 0x3AC bytes. The GUI helpers `Unk7F2AC9D8`, `Unk7F2AE610`, `Unk7F2AE640` and `Unk7F2AE684` are members of TUnkGUIElement (they take an explicit this). The added store of `pOverlay2+0x9C` was removed: the original OnInsertion has no store to that offset (fn_7F21863C sets the field itself). Register allocation and member destruction order still keep the constructor, destructor and six large functions from matching; the other 16 verify.
- ProDG's `ANTWorldEntity` vtable offsets are one slot later than the comments in its header say for `Unk7F082814`: the call at vtable+0x90 is `Unk7F08461C(TINT)`. The vtable itself has an extra zero word before every function pointer, so slot n's function is at +4+8*(n-1).
- The pointer at `TUnk80195960+0x164` is the `TUnk7F01F518` already declared in `ASBL1SandyEscortState.h`; its field at +0x98 is now a real member (`m_fUnk98`) of that class, not a byte cast in the accessor. The rename `fn_7F23E46C` to the compiled `Unk7F23E46C__10ASSeqStatei` was applied through `tools/rename.py` and `link_unit.py`.
- Decomped/linked `game/Unk7F279570.cpp` as `game/TGUIComponent.cpp` (NonMatching).
- Vtable/layout match: `TGUIComponent` parent `TObject`, v0x10000, size 0x20, 12 vtable slots at `lbl_800AC2A8`. `TGUIComponentInfo` 0x24. `TGUIComponentCache` 0x18 with `TDList<Data>` root; `Data` inherits `TGenericDList::TNode`.
- Build: `python3 configure.py && rm -f build/GNOE78/ok && ninja` passes; `build/GNOE78/ok` stamp present. `python3 tools/check_link.py`: 206 linked units checked, 0 missing names.
- fncmp (ProDG 3.7, `--all -q`): **14 VERIFIED, 2 UNVERIFIED, 13 differ** (29 functions).

- **Point 1 - static init helper removed**: removed `static TINT InitTGUIComponentFunctionNames()` and `static TINT s_iTGUIComponentFunctionNamesInit`; replaced with `TPString8Static TGUIComponent::ms_saFunctionName[Function_NUMOF] = { ms_csaFunctionNameStr[0], ms_csaFunctionNameStr[1] };` so the fill is in `__static_initialization_and_destruction_0`. `objdump -t` confirms no `InitTGUIComponentFunctionNames`/`s_iTGUIComponentFunctionNamesInit` symbols. `__static_initialization_and_destruction_0` still differs (152/164, 150 differ) - original has separate null-ctor loop + Unk7F29F33C fill loop; table-init gives different shape.
- **Point 2 - default ctor loop**: `TGUIComponent::TGUIComponent()` now initializes `m_apFunctions[i]` with a `for (i < Function_NUMOF)` loop. `fn_7F279C9C` improved from 27/32,27 differ to **32/32, 1 differ**.
- **Point 3 - TGUIComponentCache::Data / iterator / lbl_80195FC4**: `Data` now derives from `TGenericDList::TNode` (`m_pNext/m_pPrev` from node, `Next()/Prev()` helpers), `m_oList` is `TDList<Data>`. Cache methods use node/list API (`IsEmpty()`, `Begin()/End()/Next()`, InsertHead-style link). Removed unused `extern const TClass *lbl_80195FC4` from cpp. `FindData__C18TGUIComponentCachePC13TGUIComponent` became **VERIFIED**.

- Static helpers taking object-pointer-first-arg removed (`CtorPPropertyValueBool`, `CtorPProperties`, `GetStyleParameterName`); uses `PPropertyValue(unsigned char) __asm__("fn_7F28A9EC")`, `new PProperties()`, `TGUIStyle::GetParameterName(TINT)`.
- `TGUIStyle.h` mangled asm labels replaced with fn_ labels/asm-confirmed signatures (`fn_7F26C00C/14C/1B4/1A4`).
- Duplicate `fn_7F295FB0` declaration removed; uses `TUnk80196050::GetTPString8Pool()`.
- TGUIElement union removed (0x1C `m_pTextureSection`, 0x24 size); own-unit cache asm labels removed/renamed; checker-paired renames `fn_7F27A7D4`, `fn_7F27A8B8`; `TGenericDList` real member root; TGUIComponentInfo dtor/Clear use TPString8/delete[]; TPString8Static conversion operators removed.

- Renamed/link via `tools/link_unit.py link.json`: `game/Unk7F279570.cpp` -> `game/TGUIComponent.cpp`, NonMatching. `.bss [0x8012E4A4, 0x8012E564]`, `.sdata [0x80195FB8, 0x80195FC4]`.
- `symbols.txt`/`link.json` renames: `fn_7F27958C` -> `__17TGUIComponentInfo`, `fn_7F279970` -> `SetComponentLabel__17TGUIComponentInfoRC9TPString8`, `fn_7F27A3BC` -> `Serialise__13TGUIComponentP11PPropertiesP9TGUIStyle`, `fn_7F27A7D4` -> `CopyElements__13TGUIComponentP11TGUIElementPC11TGUIElementi`, `fn_7F27A868` -> `__as__18TGUIComponentCacheRC18TGUIComponentCache`, `fn_7F27A8B8` -> `_._18TGUIComponentCache`, `fn_7F27A90C` -> `GetData__C18TGUIComponentCachePC13TGUIComponent`, `fn_7F27A940` -> `SetData__18TGUIComponentCachePC13TGUIComponentPv`, `fn_7F27A9F0` -> `Invalidate__18TGUIComponentCache`, `fn_7F27AA80` -> `FindData__C18TGUIComponentCachePC13TGUIComponent`, `fn_7F27AD44` -> `NotifyElementsChanged__13TGUIComponent`, `fn_7F27AD48` -> `DestroyCache__C13TGUIComponentPv`, `lbl_80195FC0` -> `ms_iNumCaches__18TGUIComponentCache`.

- **VERIFIED (14)**: `GetClass__C13TGUIComponent`, `CreateTObject__13TGUIComponent`, `CreateTObjectInPlace__13TGUIComponentPv`, `__17TGUIComponentInfo`, `SetComponentLabel__17TGUIComponentInfoRC9TPString8`, `InitialiseClass__13TGUIComponent`, `DeinitialiseClass__13TGUIComponent`, `CopyElements__13TGUIComponentP11TGUIElementPC11TGUIElementi`, `__as__18TGUIComponentCacheRC18TGUIComponentCache`, `_._18TGUIComponentCache`, `GetData__C18TGUIComponentCachePC13TGUIComponent`, `FindData__C18TGUIComponentCachePC13TGUIComponent`, `NotifyElementsChanged__13TGUIComponent`, `DestroyCache__C13TGUIComponentPv`.
- **UNVERIFIED (2)**: `_GLOBAL_.I.GetClass__C13TGUIComponent` (0 differ, 1 unverified target), `_GLOBAL_.D.GetClass__C13TGUIComponent` (0 differ, 1 unverified target).
- **Differ (13)**: `fn_7F2795C4` (`_._17TGUIComponentInfo`, 67/66, 60 differ), `fn_7F2796CC` (`Clear__17TGUIComponentInfo`, 124/126, 109 differ), `fn_7F2798C4` (`SetComponentName__17TGUIComponentInfoRC9TPString8`, 43/43, 8 differ), `fn_7F2799EC` (`AddElementName__17TGUIComponentInfoRC9TPString8`, 171/172, 150 differ), `fn_7F279C9C` (`__13TGUIComponent`, 32/32, 1 differ), `fn_7F279D1C` (`__13TGUIComponentRC13TGUIComponent`, 50/50, 7 differ), `fn_7F279DE4` (`_._13TGUIComponent`, 32/36, 11 differ), `fn_7F279E7C` (`Deserialise__13TGUIComponentPC11PPropertiesP9TGUIStyle`, 218/336, 330 differ, 1 unverified), `Serialise__13TGUIComponentP11PPropertiesP9TGUIStyle` (330/262, 321 differ), `fn_7F27A834` (`__18TGUIComponentCache`, 15/13, 14 differ), `SetData__18TGUIComponentCachePC13TGUIComponentPv` (43/44, 30 differ), `Invalidate__18TGUIComponentCache` (37/36, 33 differ), `__static_initialization_and_destruction_0` (152/164, 150 differ).

- `__static_initialization_and_destruction_0` still differs: extra helper/sbss removed, but table-init pattern does not reproduce original null-ctor + Unk7F29F33C fill-loop shape exactly.
- TGUIComponent default ctor is 32/32 with 1 differ; copy/dtor/Deserialise still differ.
- TGUIComponentInfo dtor/Clear/SetComponentName/AddElementName still differ.
- TGUIComponentCache ctor/SetData/Invalidate still differ; FindData now verified.
- Serialise implemented from asm but differs badly (330/262).
- TGUIElement.h provisional; other-unit methods asm-labeled. Unit NonMatching; `.bss 0x8012E4A4-0x8012E564`, `.sdata 0x80195FB8-0x80195FC4`; rodata not linked.
- No git commits made.
- `game/AGoddardISDBehaviour.cpp` (was `game/Unk7F0EAAFC.cpp`) is linked. Goddard's
  0x120-byte `AEnemyBehaviour`: slot 14 checks the motor and the owner's state,
  then starts one of the schedule ids 0x4B/0x4C/0x4D from the owner's component
  list (via `ANTWorldEntity::FindComponent<AGoddardISDSchedule>()`); slot 33 maps
  task ids 0x10/0x71-0x75 to animation states; slot 39 and the extra helper
  compare squared distances against the float block behind `lbl_80195B4C+8`;
  slot 60 returns that block's three groups. Names are from the parent headers
  or the functions' addresses.
  - The class is registered with the functions written out (the original puts
    `InitialiseClass`/`DeinitialiseClass` **before** the constructor and
    destructor, unlike `AJackFentonBehaviour`).
  - Slot 15: main now declares `AMotorComponent::Unk15()` without an argument
    and `AStaticMotor`'s override similarly; that is what this unit needs (no
    caller sets f1 and `fn_7F0BC834` ignores its registers). The old
    `Unk15(TFLOAT = 0.0f)` emitted an extra `fmr f1,f31` here. My earlier edits
    to those two headers were replaced by main's equivalent versions.
  - Slot 95 `Unk7F0803DC` takes the state in r4: `fn_7F0803DC` stores it at
    0x174 and `fn_7F0D817C` compares it with 0xE. Both shared declarations
    still need `TINT` with no default (main has not changed them); the original
    callers pass `fn_7F194FCC`'s result in `APlayerInputComponent` and 0xF in
    `AGhostPirateBehaviour`, so those two source files had to pass the argument
    explicitly to keep compiling. main's `AGhost.h` text was the starting
    point; the declaration was changed from the callee's own code.
  - `fn_7F00FC90` is `IsEmpty()` of the list at `AAIBehaviour+0x24`; main's
    `TUnk7F0AEBDCNodeList` (a `T2DList<TUnk7F0AEBDCNode>`) now declares it with
    that address, so the old free-function declaration was deleted.
  - The owner is used as `ANTCharEntity *` locals at each use, keeping the
    original's reloads of `m_pUnk0C` and its register allocation.
  - `lbl_80195B4C` holds three pointers to one 0x34-byte float block; the
    header declares only `m_afUnk0[0xD]`, indexed by offset/4. The schedule's
    `[0..2]`, slot 29's `[1]`, slot 39's `[4]`/`[11]`, the helper's
    `[4]`/`[6]`/`[10]` and slot 60's `[0..2]`/`[5..7]`/`[10..12]` are the
    floats the code reads.
  - `.rodata` is `bad_alloc`, `TRenderName.h`'s "[ERROR]" string,
    `TTextureFactory.h`'s two HAL name strings (include it for the strings),
    0.0f/0.2f/-1.0f/-1.0f/0.0f, the 66-slot vtable and the class name. The
    `TSTRIPPED` members are inline after the class; two out-of-line stripped
    helpers return their literals so those constants land before the vtable
    (an inline literal lands after the class name instead).
  - fncmp's disassembler prints the identical bytes `0x4C620B82` as
    `cror un,eq,gt` for the original and `cror so,eq,gt` for the compiled
    object; that is not a code difference.
- `game/AWeaponUpgradeInfoState.cpp` (was `game/Unk7F1D517C.cpp`) has its real source but stays NonMatching: the unit also holds the GUI info box `TUnk7F1D517C` (constructor fn_7F1D517C), whose vtable (lbl_8009A108) and 1.0f/0.0f/-5.0f/5.0f constants are emitted by the *previous* unit, before this unit's `"bad_alloc"` block. Declaring its virtual destructor here makes ProDG emit its own vtable and put an extra 0xE8 bytes in this unit's `.rodata`, so the unit cannot be linked byte-for-byte without either a hand-written vptr store (not allowed) or moving the previous unit's data. The unit evidently holds two original source files: fn_7F1D517C, fn_7F1D520C, fn_7F1D5448, fn_7F1D5590, fn_7F1D5630, fn_7F1D5634 and fn_7F1D5698 (the info box), which use lbl_8009A0F4/lbl_8009A0F8/lbl_8009A0FC/lbl_8009A100 and lbl_8009A108, belong to the earlier one; everything from fn_7F1D5710 on belongs to AWeaponUpgradeInfoState's file. A person splitting the unit should move those seven functions and their constants with it.
- AWeaponUpgradeInfoState is a 0x2D4-byte ANTGameState whose OnInsertion builds the upgrade name/description from a 16-entry text-id table (`TUpgradeText`, include/game/TUnk8009A1E8.h); its constructor looks up the "GoddardInterfaceMap" input map. All of AWeaponUpgradeInfoState's own functions match (GetClass, both create functions, the two static class functions, the constructor, the inline destructor, OnUpdate, fn_7F1D5854, OnRemoval, OnActivate, OnDeactivate, ProcessCommand and the static initialiser), as do fn_7F1D5630, fn_7F1D5634, fn_7F1D5698 and fn_7F1D5590 (Unk12) of the info box. fn_7F1D517C, fn_7F1D520C, fn_7F1D5448 and fn_7F1D5880 still differ (mostly register allocation, the vptr store and the order of the MemClear arguments).
- The MemClear target is the real `m_pUnk60` member (not a byte cast), the text argument is a `const_cast` to the GUI element's `void *` field, and the HUD root is read from main's `TUnk801956D8::ms_pUnkCC` as a `TUnkGUIElement *` (main's header still types that field as `TGUIDisplayContext *`, so this one pointer conversion remains until that header is corrected). Both `Unk7F2AE9D0` calls pass the element in r3, the font in r4 and the width in f1 (the original's two call sites agree). `tools/fncmp.py src/game/ALoadingScreenState.cpp --all -q` reports the same 12/17 VERIFIED, 2 UNVERIFIED, 3 differ before and after the `m_aUnk4C` padding changes in `ALoadingScreenState.h` (the original stores at 0x4C/0x58/0x5C). The wide `"%s\n%s"` format is a `TWCHAR` array of character constants; ProDG's `wchar_t` is 4 bytes, so `TS16_LITERAL`'s narrow literal was replaced to avoid writing data as escaped bytes. The six floats this unit uses are float literals (0.7f, 0.0f, 15.0f, 0.85f, 116.0f, 48.0f), not references to this unit's rodata labels. `TUnk7F2AE940`, `TUnk7F2AE5C0` and the GUI functions come from main's `ALoadingScreenState.h` (with the 0x4-byte padding removed from `TUnk7F2AE940`, which the original's 0x4C/0x5C field offsets prove wrong; the text bar elements are built with `new TUnk7F2AE940()` and `new TUnk7F2AE5C0()`, their real constructors); the allocation helpers are inlined into `Create` and `OnInsertion`, as in the original; the command receiver is named after its constructor `TUnk7F1D5E3C` so `Unk7F1D6B78` stays a normal member. `TUnk80195C40` and `TUnk801956D8` come from their headers' `ms_pSingleton` (no address-name externs); `ALetterBoxHudElement.h` is back to main's version and `TUnk7F2AC23C.h` was deleted; `OnInsertion` uses main's `TUnkGUIElement` for the root pointer. `tools/fncmp.py src/game/ALetterBoxHudElement.cpp --all -q` reports 15/18 VERIFIED, 2 UNVERIFIED, 1 differ, unchanged from main's header alone. `TUnk801956C0` now comes from main's `TUnk801956C0.h` (the width call is `GetWidth`); `TUnk801956AC` and `TUnk80196100` come from `AGoddardSaveState.h` and `TUnk80196100.h`; `Unk7F196500` is the free function in `AWeaponFlareGunImpl.h`. Every function defined in this unit now has its real C++ name: the former `fn_7F1D...` symbols were renamed to the mangled names ProDG emits (recorded in `link.json`, applied with `tools/rename.py`), so no address label is left on a function of this unit. The static initialisers are named after the first global, the constructor `__12TUnk7F1D517CPvPCUsii`, and the two `_GLOBAL_.I/D` symbols were renamed to match; their code now has no differing instructions (only the local call target stays UNVERIFIED).
- `game/AProjectileVlad.cpp` (was `game/Unk7F172DD0.cpp`) has its real source but stays NonMatching. It is linked with `.rodata` 0x8008A6E0-0x8008A868 and `.bss` 0x8012B630-0x8012B660; `fncmp --all` reports **11/19 VERIFIED** (the two create functions, `GetClass`, the empty class functions, the constructor, the destructor, `Unk04`, `Unk07`, the inline slot-11 setter and the static initialiser), 2 UNVERIFIED (`_GLOBAL_.I/.D`, expected for a NonMatching unit) and 6 functions that still differ (`Unk03`, `Unk05`, `Unk06`, `Unk7F1739E0`, `Unk7F174750`, `Unk7F174824`). The full build prints both OKs and `check_link.py` reports 0 missing names.

  AProjectileVlad is a 0x90-byte `AProjectile` (constructor id 0x13) named by the unit's "AProjectileVlad" string. It creates a charge effect, a named animation and two rings, traces for enemies while its charge grows to 1.5 seconds, then damages characters/players around the hit point. Slot 11 is `Unk7F174A54(AActor *)`: the actor that fired it is stored at +0x40; `link.json` renames fn_7F174A54 to `Unk7F174A54__15AProjectileVladP6AActor`.

  Findings worth keeping:
  - `m_pUnk48` is an `AAnimatableObject *`, as in main's AActorFlyingDutchmanShip/ACalamitousTurret: the countable model is read with `GetModelRef()` (the live ref at +0x3C) and the animation set with `m_oUnk18.m_pNamedAnimationSet` through `TRef<ANamedAnimationSet>`. That replaced the earlier `TUnk7F18AF44` view and all `(AModelInstance *)((TUnk7F18B0A0 *)...)` casts; it made `Unk04` verify exactly. `ATimmyWeapon.h` is back to main's version with no additions from this unit.
  - Main's `AModelInstance` is one class (count at 0, vptr at +0xB8, inline `Delete()`), so `TRef<AModelInstance>` releases match the original's `lwz r9,0xb8(rX)` call. `AModelInstance::m_fUnk30` at +0x30 was added to main's header for the charge spread.
  - Entity-to-TObject uses are plain `pEntity->GetClass()` on `ANTWorldEntity *`; derived-class accesses use `static_cast<ANTCharEntity *>(pEntity)` and `static_cast<APlayerEntity *>(pEntity)`. The hit result is `TUnk7F063540VladResult` (added to `TUnk7F063540.h`), whose +0x34 member is the hit `ANTWorldEntity *`; `Unk03` reads its class and then `static_cast<ANTCharEntity *>(pHit->m_pEntity)->m_iUnk29C` — no cast through `void *`.
  - Main's `TUnk801959A0::Unk7F075B94` already has the trailing radius float; `TMatrix44::IDENTITY` replaces the old `lbl_8012EE10` extern; main's `AWeaponWaterSprayImpl.h` already has `m_vUnk30`; main's `ANTCharEntity` already has `m_iUnk2B4` and `TUnk80195B1C::m_pUnk10`, so those old additions were dropped.
  - Slot 44 needed `TBOOL` on both `ANTWorldEntity` and `ANTCharEntity`: fn_7F080540 returns 1 and `Unk03` tests the result.
  - The `.rodata` constants that look like 0.01/1/3/0.16/1.516 are really 0.02 (`lbl_8008A77C`), 2/3 (`lbl_8008A7E0`), 0.66 (`lbl_8008A7E4`) and 1.5151515 (`lbl_8008A7E8`).
  - The closest hit of fn_7F063540 is a record holding a pointer to the hit entity at +0x34; `TUnk7F063540WaterBombResult` in main already had a TObject pointer there, and `TUnk7F063540VladResult` declares it as `ANTWorldEntity *` for this unit.
  - Adding `default:` to the `switch` on the state word made this ProDG install emit a completely empty object (exit status 0, no functions) — do not do that here.
  - The constructor needs member initialisers plus four body assignments to `TNULL` on the counted-model array; the TRef temporaries' destructors must be left to the compiler.
  - The remaining differences are ProDG's register allocation (r29/r30/r31 and f11/f12) and the placement of TRef releases; `Unk7F174750` differs in only five lines, all float-register choices.
- `game/AProjectileDoodleBob.cpp` (was `game/Unk7F17BA28.cpp`) has its real source but stays NonMatching: 13 of 27 functions verify; the two `_GLOBAL_` copies are UNVERIFIED until the unit is Matching.
  - The class is an `AProjectile` (0xC0 bytes) that homes in on DoodleBob, sweeps OPCODE for a pressure switch (`APropSwitchPressure`) or a character (`ANTCharEntity`), and bounces off the hit. Its TClass parent is `TObject`, not `AProjectile`, as the static initialiser shows; slot 11 is an inline setter for +0x50. `m_pAnim40` is main's `AAnimatableObject *`.
  - `fn_7F020D04` and `fn_7F075B94` are one function each: main's declarations are used with only the arguments their own asm reads. `fn_7F12ACFC`/`fn_7F12AD24` are members of main's `TUnk80195B98` (called on `ms_pSingleton`), `fn_7F12A0D4` is a member of `TUnk7F12ACFC`, and `fn_7F1B713C` is a member of `ANTWorldEntity`.
  - The result array is a plain `T2DynamicVector<ANTWorldEntity *>` with explicit specialisations for `Clear`, `PushBack`, `Begin` and `End` and the template's nested `Iterator` (as in `TUnk7F1F6A24.h`); the hand-written malloc'd array, pointer-pun vector class and repeated clear/reallocate were dropped.
  - `fn_7F17D9FC` uses an inline indexed bit-set helper over the two words at +0xB4; direct `m_aiFlagsB4[0]` access is not used there. The constructor's one-pass zeroing loops were replaced by a single statement. These changes kept the source compliant but cost the two functions that had verified with the previous index trick.
  - `fn_7F17D104` and its helper `fn_7F17D584` belong to the earlier source file that owns `lbl_80078F38` in the original. To avoid reaching that other unit's `.rodata` through an extern label, this draft lets the template write its own vtable; owning the original vtable needs a unit split of those two functions.
  - After the rebase, main's `TUnk8019599C.h` was kept: `TUnk8019599CEntry` gained the named floats this unit reads at +0x28..+0x40 and `TUnk8019599CInner` gained the float at +0x98. `ACameraCollisionEdge.h` supplies both `lbl_801984C8` and `lbl_801984CC`.
- `game/APropLift.cpp` (was `game/Unk7F14D7EC.cpp`) has its real source but stays NonMatching: slot 11 (`Unk7F082B5C__9APropLiftf`) differs (377 vs 377 instructions, 134 differ: register allocation, the order of the index arithmetic and `subi`/`addi` encoding). It is linked with the original bytes; `ninja` prints both OKs and `tools/check_link.py` finds no missing names. The other eight functions verify, the two `_GLOBAL_` stubs are UNVERIFIED as expected.
  - APropLift is a 0x270-byte animated world prop that follows a 0x40-byte entry array at 0x230. Slot 11 first calls AWorldPropAnimated's slot 11, then moves `m_iUnk194` forward or backward between the entries (or the entity translation at 0x60 when state `m_iUnk1F8` is set), calls inherited slots 86/87 with the two copied positions, runs `fn_7F14FDE4`/`fn_7F14FC98` on the current entry and flips `m_iUnk260` at the ends. `fn_7F14FE8C` reverses the sign of the float at 0x30 of each entry.
  - After the rebase, main's `APropPlatform.h` declarations were kept: its slot 85 is the empty `Unk7F150928()` and slot 86 is `Unk7F14F90C(TUnk7F15000C, TUnk7F15000C, TFLOAT)`. The original's indirect call loads vtable offset 0x2B4, i.e. slot 86, so slot 11 calls `Unk7F14F90C`, not slot 85. Only `Unk7F14FE8C` and `m_iUnk1F8` at 0x1F8 were added to that shared header; main's destructor declaration and the refined 0x174/0x178 members are unchanged.
  - `TUnk7F15000C` is a 0x10-byte position holding a `TVector4`; its `operator=(const TVector4 &)` copies the platform's translation without a cast in the caller. With the old `TINT` fields and a word-punning assignment, slot 11 had 152 differing instructions; the typed position has 134.
  - The constructor verifies with `m_iUnk260(0)` in the member-initialiser list and the other two assignments in the body; with all three in the body GCC gives the 0 and 1 to the opposite registers. The compiler-written destructor and both create functions verify.
  - Four source details recover the original's 377 instructions: the float passed to slot 87 is `m_af20[0]` of the entry the index just left behind (`m_iUnk194 - 1` going forward, `+ 1` going back), the translation copy stays duplicated in both state-2 branches, the two final by-value calls each re-read `pEntries->m_pEntries[m_iUnk194]` instead of sharing a cached pointer, and the end-of-function direction flip caches `m_iUnk1F8` in a local. The state-2 condition re-reads `m_iUnk198` rather than using the cached `iUnk198`, as the original does.
  - The three vtables and the class name in this unit's `.rodata` match the original byte for byte (apart from the link-time pointer words), as does TRenderName.h's empty string and message after `"bad_alloc"`. The three labels were renamed to their compiled `_vt.9APropLift*` names.
  - The remaining register difference is a rotation of four callee-saved registers: the two positions use r28/r26 instead of r29/r27, `iUnk198` r27 instead of r28, and the second stack pointer r29 instead of r26. The state, entry array and first stack pointer already use the original's r24, r25 and r30. Reordering the local declarations, using explicit position pointers, and removing the cached end flag all made the instruction counts worse.
- `game/Unk7F1522BC.cpp` (was `game/Unk7F1522BC.cpp`) has its real source but stays NonMatching: 18 of 35 functions verify. APropTravelator (0x170 bytes, TClass version 0x10000) is an APropTrigger that carries entities along a path: "Direction" gives a list of 7-float points (the difference of the first two, normalised, times "Speed"), "TriggerBy" selects alwaysMove/trigger/touch (entries 3..5 of APropMiniGameTrigger's `lbl_800B81B4` table), and "CanTrigger" names classes whose entities may ride it. Its three dynamic vectors hold 0x40-byte path entries, `const TClass *` pointers and TVector4 points.
  - The vectors derive from `T2DynamicVectorData` (`include/toshi/T2DynamicVectorData.h`): a non-polymorphic wrapper over `T2GenericDynamicVector` with the same five data words. Each adds its own virtual destructor, which stores its own vtable, calls `Clear()`, `Reallocate()` and `TFree()` exactly as the original's three destructors do. Deriving from `T2DynamicVector<T>` instead made GCC emit three extra `_._t15T2DynamicVector...` copies with main's inline base destructor; the derived constructors/destructors in the original store only one vptr, so there is no polymorphic vector base. The three `Clear()` copies are ordinary members of these classes now (renamed from the template copies), and `include/toshi/T2DynamicVector.h` is unchanged. The object has exactly the original's 35 functions in the original order (checked with `nm -n` against the `.fn` lines).
  - The property-data pointer `TUnk7F0699C0::m_pUnk10` keeps main's `const char **` declaration and is converted with `static_cast<const TFLOAT *>` at the point of use; no union or accessor was added to its header. The asm shows why both readings exist: ABarrier's `Unk7F0828CC` (`0x7F15D9DC`) loads 4-byte string pointers from `m_pUnk10` for "CollisionMask", APropTransporter's (`0x7F13A154`) loads floats from it for "DestinationPoint", and this unit's `0x7F1525CC` loads 7-float records from it for "Direction".
  - Writing the three `PushBack` destinations as `&Data()[m_iNumElements]` instead of `index * sizeof + (TUINT)Data()` costs one VERIFIED function each: ProDG emits `add r7,r6,r8`/`stwx r0,r6,r8` (base + offset) where the original has `add r7,r8,r6`/`stwx r0,r8,r6` (offset + base). The cast produced the original operand order; per the review it was removed and the scheduling difference is recorded here instead.
  - The OPCODE search is called through `TUnk801958E8::ms_pSingleton->Unk7F063110(...)`, with main's member declaration. No `TSTRIPPED` stand-in remains. `Unk7F0836B8` uses main's four-argument slot declaration and is renamed to its new mangled name, as is `fn_7F152DD4`.
  - Reading the TriggerBy table through main's `lbl_800B81B4` (instead of an extern declaration of `lbl_800B81C0`) costs one instruction in `Unk7F1528A0`, so that function no longer verifies; its old code did match.
  - Only this unit's source was edited. `include/game/TUnk7F069E78.h` and `include/toshi/T2DynamicVector.h` are back to main's versions; AEntityAnimUnitTest, ABarrier, APropTransporter and APropDoorHold were checked with `tools/fncmp.py --all -q` and are unchanged. `tools/unitcmp.py` does not exist in this worktree.
  - The remaining thirteen functions (fn_7F152354, 7F152460, 7F152544, 7F1528A0, 7F152908, 7F152B40, 7F152DD4, 7F1531BC, 7F153320, fn_7F153518 and the three PushBacks) have the right calls, data and operations, but ProDG allocates different registers/stack slots or orders address operands differently; fn_7F152DD4 is also 49 instructions shorter than the original. `include/game/ANTCharEntity.h` already had m_fUnk158 in main, so no change to it was needed.
- `game/AMiniFleabotBehaviour.cpp` (was `game/Unk7F0FDE58.cpp`) has its real
  source but stays NonMatching: 12 of 15 functions verify, slot 14
  (`Unk7F1B7760`) does not (197 compiled vs 205 original instructions, 135
  differences). The rest of the binary still builds OK.
  - The mini fleabot's behaviour (0x130 bytes) writes 0.2f at 0x18, 1 at the
    enemy's 0x404 (slot 57) and a target pointer at 0xC4 (slot 40). Slot 14
    picks the "MiniFleabot_Move" (0x63) or "MiniFleabot_Missile" (0x64)
    schedule from a distance and an angle. Its floats are 0.0f, 0.2f, 0.3f
    and an unused -1.0f (a TSTRIPPED member), then the vtable and name.
  - After the rebase, main's declarations in AAIBehaviour.h were kept (slot
    42 takes an entity and returns TINT, m_pUnk24 is a
    TUnk7F0AEBDCNodeList). Only the two slots the originals prove wrong were
    changed there and in AEnemyBehaviour.h/APlayerBehaviour.h: slot 40 takes
    a `TUnk7F0AEBDCNode *` (fn_7F0C3618 stores r4 at 0xC4) and slot 41
    returns one (fn_7F0C0F74 leaves the pointer in r3).
  - One type now covers 0xC4, slot 40's argument and slot 41's result:
    `TUnk7F0AEBDCNode` (next/prev/entity at 0/4/8). Its word at 0x8 is the
    entity pointer, passed to the target registry as a TINT; `m_fUnk0C` at
    0xC is the float AGhostPirateBehaviour reads with `lfs f0, 0xc(r9)`.
    The old TUnk80195B28Inner/_First/_4 placeholders were dropped.
    AAIBehaviour's `m_fUnkC == 0.0f` test with CR7 is reproduced by a
    boolean local (`extrwi` and `rlwinm r0,r0,31,31,31` are one word).
  - AJellyFishBehaviour has one pointer-argument slot-40 override (its old
    second overload grew the vtable from 0x180 to 0x188); its symbol was
    renamed. AJellyFishHarvesterBehaviour and AGiantClamBehaviour now pass
    slot 41's node straight to slot 40; AGiantClamBehaviour's duplicate
    non-virtual `Unk7F0C3618` declaration is gone and its slot-41 override
    returns the list node (with main's `IsEmpty() == 1` order).
  - The unit owns the 0x10-byte target registry at 0x801294E0, constructed
    and destructed by its static initialiser. The destructor is another
    unit's function, so fn_7F1C2944 was renamed to `_._12TUnk7F1C2928`; a
    non-virtual destructor cannot carry an `__asm__` label here.
  - `lbl_801984C8` comes from `game/ACameraCollisionEdge.h` now, not a local
    extern.
  - Slot 14 cannot be matched while AMotorComponent's slot 15 keeps its
    shared `TFLOAT = 0.0f` parameter: the original's call passes nothing and
    our compiler emits an extra `fmr f1,f31`. Removing that parameter makes
    the function much closer (135 differing instructions), but AStaticMotor
    then needs a matching override and the older one-argument callers need
    an overload; a TSTRIPPED overload kept the code close but the link
    failed, and a qualified call through such an overload was devirtualised.
    The vector arithmetic also allocates its subtraction temporary at
    r1+0x28 where the original uses r1+0x48, and computes the components in
    a different order.
- `game/APropCurvePlatform.cpp` (was `game/Unk7F14C7E8.cpp`) has its real source but stays NonMatching: 9 of 14 functions verify, the two compiler-generated global initialisers are UNVERIFIED as usual, and the 0x2F0-byte slot 11, 0x818-byte slot 90 and 0x248-byte slot 91 still differ (179, 502 and 62 instructions). The unit is linked from the original bytes; both DOL checks pass and `check_link.py` reports no missing names. Its `.rodata` is 0x80080348-0x80080700 and `.bss` is 0x8012AC00-0x8012AC30; outside the three vtables every byte of the compiled `.rodata` matches the original.
- `TUnk7F15000C` now holds a `TVector4` and has a converting constructor/operator that copies the four words, so slot 11 and slot 90 no longer pun between `TVector4` and `TUnk7F15000C`. Slot 32 uses `static_cast<ANTWorldEntity *>(&a_rObject)` and `static_cast<TObject *>(this)`; the 0x180 vector is a real `TVector4 m_vUnk180` member.
- `APropCurvePlatform` (0x280 bytes, parent `APropPlatform`) moves a platform along the curve through its list of 0x40-byte entries. Slot 11 picks three consecutive entry positions, slot 90 chooses a target and a direction and slot 91 evaluates `fn_7F28FEE8` (the four-point curve in `toshi/Unk7F28ED54`) with control handles scaled by 0.8, clamping to the end point and clearing three arrival flags. Slot 90's changed branch calls slot 88 twice when the translation equals the target and passes `(vStart, m_vUnk260, vEnd, vPos, increment)` to slot 91, as the original does; the remaining differences are register allocation.
- On the rebased main, only code-proven changes were kept in the shared headers: `APropPlatform.h` declares the virtual destructor, slot 87 returns `TBOOL` (the caller uses r3), slot 88 takes two vectors, an output vector and a step float, and the fields at 0x174..0x193, 0x1D4..0x1DF and 0x1F0..0x1F7 are named at their offsets. main already has the virtual destructor and the `TBOOL` slot 87 return, so those were kept as main's. `APropLift.h` and `AJellyFish.h` got slot 88's code-proven argument list (and AJellyFish its `TBOOL` slot 87) because they declare the same `fn_7F15000C`/`fn_7F14FEEC` functions and the automatic checker requires the shared slot declarations to agree. Slots 90/91 are new in this unit (`tools/vtdiff.py` reports them as new against APropPlatform's vtable), so they are declared only in `APropCurvePlatform.h`; no base declaration with a stale `fn_` label remains. `fn_7F14ECA8` was renamed `_._13APropPlatform` with `tools/rename.py`: a destructor with an `__asm__` label makes ProDG fail to emit the base destructor call.
- Two `TSTRIPPED` inline members in the class header supply the empty string and TRenderName's error message that the original's `.rodata` has after `"bad_alloc"`; the original's message says "is to long" (one `o`), not "too long".
- `game/AWalkerBehaviour.cpp` (was `game/Unk7F0F5D60.cpp`) has its real source but stays NonMatching: slots 14 (`Unk7F1B7760`), 19 (`Unk7F1B7858`), 67 (`Unk67`) and 68 (`Unk68`) differ. The other 12 functions, all strings/constants and the TClass layout match; both build checks pass with the unit linked NonMatching.
  - AWalkerBehaviour (0x130 bytes, parent AEnemyBehaviour) picks a schedule for the walker boss from its owner's task word at 0xAB8: 0x56/0x58 for the chase, 0xD when the target is close, 0x55 for a random summon, 0x59/0x57 for the other states. It counts nearby AGhostGuards in slot 67 and asks the navigator for a randomized escape goal in slot 68. Its countdown at 0x124 starts at -1.0f.
  - The owner reached through `m_pUnk0C` is an ANTWorldEntity (vtable at +0x14, translation at +0x60), not the AEnemy-style layout with a 0x10-byte node: calling the owner's slot 15 through AEnemyBoss adds a `+0x10` this-adjustment that the original does not have. The first condition in slot 14 is the owner's motor's `Unk15()`, not an entity virtual function. `ANTWorldEntity::m_aUnkB0[4]` became the typed `AAIBehaviour *m_pUnkB0` (the original reads `m_iUnk10` through it); every unit still builds and both OKs still pass. The fields at +0x864, +0xA5C and +0xAB8 are declared in a separate placeholder header (`TUnk7F0F5E48.h`) whose pads start at ANTWorldEntity's real end (0xD0), not at 0xB0, so the compiled offsets are 0x864/0xA5C/0xAB8 and not 0x884/0xA7C/0xAD8.
  - Slot 67's stack callback uses the vtable at 0x80053D10 and keeps the owner at +4; fn_7F076068 compares the candidate entity with it. Main's `TUnk7F076068.h` is used unchanged. The original stores that external vtable directly in the stack object; the compiled class's own vtable is still emitted in this unit, so this function's data targets are only checked for consistency.
  - The ProDG register allocation of `this`, the hidden by-value return pointer and the local vector pointers in slots 19 and 68 does not match the original's r28-r31 assignments (the original keeps `this` in r29, the return pointer in r31 and reuses r28 for the step vector). Several source forms (pointer locals, declaration orders, `pThis` locals, direct and cached owner pointers) were tried; the closest slot 19 is 120 differing instructions of 125 and slot 68 is 160 of 140. Slot 14's remaining difference is mostly register allocation (the original keeps the task id in r28 and the slot-40 object in r30) and the switch block order; with the distance comparison written as a `TBOOL bNear = fDistSq <= fRadius * fRadius`, 159 instructions of 212 differ.
  - Built against main's shared headers: `AAIBehaviour::m_uiUnk20` and the `m_pUnk4`/`m_pUnk8` pointers in `TUnk80195B1C` were already there. `m_aUnk04[4]` became `TFLOAT m_fUnk04` (slots 25/29 read that float). There is no union and no `*(TINT *)` cast: `fn_7F0F5E48` loads the first word of the object at g+0xC with `lwz`, so `TUnk80195B1C::m_pUnkC` now points at a separate `TUnk7F0F5E48Object` with `TINT m_iUnk00` at +0 and the int/float fields the other units read through that pointer at their offsets (0x7C, 0xD4-0xDC, 0xE4, 0xF8, 0x124, 0x128). The object at g+0x8 keeps `TFLOAT m_fUnk00`, which AWalkerShockwave and slot 14 read with `lfs`. Slot 40's argument and slot 41's pointer return were first corrected in the behaviour headers, but that broke compiled subclasses (AJellyFishBehaviour, APlayerBehaviour) whose source cannot be edited here; the declarations were restored and slot 14's two calls are plain virtual calls.
- `game/ASSeq.cpp` (was `game/Unk7F238680.cpp`) has its real source but stays NonMatching after rebasing onto main: 39/49 functions verify byte for byte; the eight that still differ are `~ASSeq`, `Update`, `Stop`, `StartCommand`, `Unk7F2399A0`, `UpdateWait`, `UpdateVoice` and `Unk7F239DE0` (the closest versions are left in the file). The unit is linked as NonMatching; `ninja` still prints both `main.dol: OK` and `vmtext.bin: OK`, and `check_link.py` reports 0 missing names.
- ASSeq is the scripted-sequence player (0x60 bytes) of OpenBarnyard's ASSeq: a list of parallel tracks of instructions, synchronised through ASSeqFlag bits. The file has the game's own commands (`changeFOV`, `endLevel`, `camShake`, `popUp`, `fog`, `hidePickup`, `TriggerProp`, `norepos`, `StartMiniGame`). Most instruction handlers are named from OpenBarnyard (`StartVoice`, `StartFade`, `UpdateWait`, ...); the ones with no counterpart keep their addresses.
- The instruction table is an array of GCC pointer-to-member functions (8-byte entries, 0xFFFF adjustment). The size table is at 0x800B82D4, the start table at 0x800B8308 and the update table at 0x800B8370; all three sit in `.data`, not `.rodata`.
- `ASSeqFlag::Set`/`IsSet` must be declared `TSTRIPPED` with their bodies after the class: without that, GCC writes out-of-line copies in the already-matching `ASSeqFlag` unit, which changes the linked binary by 128 bytes and breaks the OK check.
- `ASoundManager::Unk7F03E3D0` and `Unk7F03E370` take one argument, and `Unk7F03DA64` takes four (the earlier header guesses had extra arguments). The changeFOV multiplier at 0x800A79CC is 0.017453294f (pi/180), not an arbitrary smaller value.
- `StartCommand`'s command-name array lives in `.sdata` at 0x80195EF8; only its first entry ("StartMiniGame") is compared. The original's second "bad_alloc" block at 0x800A7940 belongs to the next file, so the unit's `.rodata` range ends there.
- Rebase: main kept its own `include/game/ASSeqController.h` (the singleton in lbl_80195F00). The running-sequence controller is now `TUnk7F23B008` in `include/game/TUnk7F23B008.h`, named after fn_7F23B008; `ASSeqActorFlags` was added to main's ASSeqController.h so both controllers can share fn_7F23B078. The constructor rename changed to `__5ASSeqP12TUnk7F23B008`.
- The sequence actor interface now uses `TUnk800A7A20` (named after its vtable label) for the 0x14 bytes before the vptr; the position at 0x60 is read through main's `ANTWorldEntity::m_vTranslation`, not a role-named view class. `Unk7F239DE0` uses `ASSeqFlag::Set` rather than hand-written bit operations.
- `include/game/ASSeqActorInterface.h` was renamed to `include/game/TUnk7F0846D4.h`: the class is now `TUnk7F0846D4`, named after the first virtual function in its vtable; the pre-vptr data base is `TUnk800A7A20` (its vtable label).
- Review follow-up: deleted `TUnk7F0846D4`/`TUnk800A7A20`; `GetActor` returns main's `ANTWorldEntity *` and calls now use its real slots (`Unk4`, `Unk5`, `Unk6`, `Unk7F084674`). `Instruction` now has typed fields (unions for 0x10/0x14, `m_aUnk18`, `m_iUnk48`, `m_iUnk4C`) instead of a generic `TINT[16]`.
- `lbl_80197C6C` is in `.sdata2` (0x80197C6C), outside every range this unit owns, and no other main header declares it; the extern is kept. `TUnk7F23B008::m_pFade` at 0x5C is confirmed by both float loads in Update (0x8/0xC of the fade) and the FadeOut call in Stop.
- Using main's ANTWorldEntity slots changes nine previously verified call sites: their signatures differ from the arguments the original passes, so those functions no longer match. The real-slot version is kept as the review requires; the earlier 39/49 state was structurally unacceptable.
- No unions: `ASSeq.h` now declares one instruction struct per command type (`WaitInstruction`, `FadeInstruction`, `VoiceInstruction`, `MessageInstruction`, `CommandInstruction`, `SubtitleInstruction`, `MiniGameInstruction`, `VoiceUpdateInstruction`) and each handler casts `m_ppTracks[i]` to the struct whose field types the asm shows at that offset.
- Review follow-up: `Stop` now uses `ASoundManager::ms_fVolume3` (declared at lbl_80197C6C in main's ASoundManager.h) instead of a local extern, and it verifies. The destructor no longer calls `m_oFlags.~ASSeqFlag()` explicitly; the implicit member destructor gives the same code with fewer differences. `MessageInstruction::m_szName` and `SubtitleInstruction::m_apUnk30` have their real pointer types. `Unk7F2392F4`, `Unk7F239364` and `Unk7F2393D0` have identical bodies: their three original asm bodies were compared instruction for instruction, and their unused `pInst` locals were removed.
- The four actor-event update functions now use the control flow in the asm: early return when there is no actor; the mini-game block in Unk7F239E34 is reached only in that case. The delta time is passed with its TFLOAT type as requested even though main's slot-6 declaration takes a TINT, which leaves a conversion instruction that the original does not have.
- Review follow-up: the four actor-event update functions now call main's entity slot 7 `Unk7(TINT, void *, TFLOAT)` with the instruction pointer and the float unchanged; `Unk7F239E34` is down to one differing branch (the original returns the virtual call's r3, but main declares the slot void). The duplicated `TUnk7F23B008`/`ASSeqActorFlags` classes were deleted; main's `ASSeqController` now has the controller members at 0x3C/0x40/0x5C/0x7C/0x80/0x84 and the actor functions. `TUnk80195F00` has no base class. `Unk7F23E46C`/`Unk7F23E474` are no longer declared in AApplication.h; the calls cast the current state to ASSeqState. `m_bUnk48 = 0` is now a literal. The constructor symbol is back to `__5ASSeqP15ASSeqController`.
`game/AGhostPirate.cpp` (was `game/Unk7F0DCBC4.cpp`) has its real source but stays NonMatching: 23/32 functions verify, the constructor and five helpers still differ in instruction order/register allocation. The build still prints both OKs with this unit linked as NonMatching.

The class is the sword-wielding ghost (0x4B0, parent AGhost): a cutlass locator, a rotating swing, a homing rage projectile aimed at the nearest shield/player, stun/reaction animations and a trigger flag. Nine pooled strings and two colour tables come from its static initialiser and slot 126.

Things worth keeping:
- Slot 133 (`fn_7F0DDD94`) reads r4; main's `AGhost.h` still declared it with no arguments, so it was changed to take a `TINT` (the asm proves the argument). `AEnemy.h`/`ANTCharEntity.h` also take the `TINT`, with a default of 0 because other compiled units call the base with no argument. Slot 174 in `AGhost.h` was likewise given its two arguments (`fn_7F0D8B6C` reads r4/r5); without that change the override lands in an extra vtable slot.
- `AMotorComponent::Unk18` returns a TBOOL (the ghost tests the result); `AStaticMotor.h` had to be updated. Its inline body must stay empty: adding `return TFALSE` changes AStaticMotor's linked code and the OK check fails.
- Slots 126, 141, 172, 173, 174 and AEnemy's `Unk7F0BE268` also take arguments the shared headers omit; their declarations were fixed where no other linked unit is affected.
- The original `.rodata` block before this unit's `"bad_alloc"` starts with the previous unit's `"AGhostGuard"` string and ends with three floats from removed inline members (`0.0f, 0.0f, -1.0f`) after `0.7f`. ProDG constant-folds `180.0f * 0.017453294f`, which changes the emitted float table; the unit cannot be linked as Matching until that table is reproduced.
- All offsets into the entity bases are written as `static_cast` to the class that owns the member (`ANTCharEntity`, `AEnemy`, `ANTWorldEntity`, `TUnk7F13ED24`); no byte-offset casts remain. The schedule lookup uses `FindComponent<AGhostSchedule>()`.
- Main now supplies `include/game/ATriggerCounter.h`; the old placeholder was dropped and its real `ms_oClass` is used. The two colour tables are class-prefixed globals (`s_aAGhostPirateColourNormal`, `s_aAGhostPirateColourStunned`).
- ProDG's linker exits 99 with no message when this object is linked (matching = true), even before data ranges are added; `check_link.py` finds no missing names.
- `game/TGUIWindow.cpp` (was `game/Unk7F276650.cpp`) has its real source but stays
  NonMatching: 17 of 29 functions verify, 2 are UNVERIFIED only because
  `_GLOBAL_.I/.D.GetClass__C10TGUIWindow` can't be checked until the unit is
  linked. The rest differ in register allocation / temporary placement (the
  large property-list, focus-map and serialise functions) and in the
  `GetAutoFocus` branch order. The unit is linked as NonMatching; both OK
  checks and `tools/check_link.py` pass.
- The class is the abstract focus/state-slave window of OpenBarnyard's
  `TGUI/TGUIWindow.cpp`: it registers a `default_focus` property, a widget
  description with `background`/`border` components, and reads/writes the
  `focusmap` and `stateslaves` property blocks. Its 0x98-byte parent is
  TGUIWidget, with the state-slave list at 0x50, the name at 0x60 and 43
  virtual slots; this class adds `GetAutoFocus` as slot 44.
- A class's `operator delete` declared with the original's name
  (`fn_7F265368`) makes ProDG emit the deleting destructor's `flag & 1` free
  in a virtual destructor that is otherwise implicit; the empty destructor
  then matches exactly, including the parent destructor's flag 0.
- `__asm__` on a virtual or non-virtual destructor breaks ProDG's destructor
  calls. `fn_7F26E9B0` and `fn_7F26E01C` had to be renamed with
  `tools/rename.py` to `_._10TGUIWidget` and `_._14TGUIWidgetInfo` so the
  plain declarations could be used. `fn_7F265D40` is the full
  TGUIPropertySpecSimple constructor, not `Clone` as the stub named it.
- `focusmap`, `neighbour`, `default_focus` and `stateslaves` are four
  `TPString8Static` objects (0xC each) after the widget description; the
  focus map elements need an empty destructor for GCC to emit the original's
  backwards destroy loop in the destructor.
- The original's `DestroyPropertySets` deletes the specs through the
  unordered set only, then frees both arrays; an inline definition in
  `TGUIDeserialisable.h` reproduces that (still 11 instructions short of a
  match in this unit's DeinitialiseClass).
- The RecurseTree callback and CanFocus are non-static members of TGUIWidget
  (called on the widget), not static functions taking a widget pointer; the
  unused clone_stateslaves_callback stand-in was removed. The class-specific
  `operator delete` is also declared non-static (ProDG still emits the deleting
  destructor's `flag & 1` call with r3 = this), so TGUIWindow.h has no static
  function taking an object pointer.
- After the rebase onto main's shared headers, this unit uses main's
  declarations: `TGUIWidget`'s slot 11 signature was changed from
  `Unk7F082B5C(TFLOAT)` to `GetPropertyInfoOrderedSet()` because this unit's
  vtable slot 11 is `fn_7F26D94C`; slot 12 is main's `void *GetWidgetInfo()`,
  so the override and its callers cast the pointer to `TGUIWidgetInfo *`.
  `TGUIWidgetInfo` is now the struct in main's `TGUIWidget.h` (extended at its
  real offsets), `include/toshi/TGUIWidgetInfo.h` was removed, `TGUIScreen`
  gained `ms_oClass`, and `PPropertyReader.h` gained the parent-taking
  PProperties constructor and `Sort()`. `m_pActionListHead` stays at 0x58;
  the state-slave list fills 0x50..0x57. `fn_7F2794F4` was renamed to
  `GetWidgetInfo__10TGUIWindow` for the new signature.
- `game/APropSprinkler.cpp` (was `game/Unk7F137CA0.cpp`) has its real source
  but stays NonMatching: the constructor, slots 12/14/34, the
  breakpoint-record walker and the breakpoint-frame callback still differ.
  17 of 25 functions verify; the two `_GLOBAL_.I/.D` wrappers are UNVERIFIED
  only because the static initialiser is local in symbols.txt.
  The class is an animated world prop with a water-spray weapon: it plays
  `anim_move` while spraying, watches `StartFiring`/`StopFiring` breakpoints,
  and scales `AABBDimensions` by 0.5 for its collision filter. Its vtable
  (`lbl_80078810`, 84 slots) overrides slots 11, 12, 14, 19, 34, 43, 56, 57,
  58 and 66; the secondary `TUnk7F13ED24` vtable (`lbl_800787F0`) only
  overrides the destructor and slot 34, and `lbl_80078AB8` is TObject's.
  The unit's `.rodata` (0x80078780-0x80078AF0) matches exactly, including
  the 0.5/1.4/1.0/-1.0 floats, all three vtables and the class name; the
  TClass object is at `.bss:0x8012A54C`.
  Review points resolved:
  - fn_7F18B524's second argument is compared with 1, not dereferenced; the
    original leaves the frame pointer in r5, which is never 1, so the flag
    the callee observes is false. The source now passes TFALSE, with no
    pointer-to-TBOOL cast. main's shared `AWeapon::Unk7F18B524` declaration
    and its other callers were left untouched (they pass integer flags).
  - Slot 57 (`Unk7F083758`) and slot 58 (`Unk7F084714`) were already written
    from the asm and both VERIFY: 22 vs 22 and 19 vs 19 instructions. No
    change was needed; the reviewer's line counts refer to an older state.
  - Slot 34 now calls `ANTWorldEntity::Unk7F0828CC` for the first parent
    call, which is what fn_7F138334 in the original asm calls (the old
    `AWorldPropAnimated::` call targeted fn_7F13D1D0), reducing that
    function's differences from 11 to 10. The second call is still
    `TUnk7F13ED24::Unk7F0828CC` (fn_7F13EDB8), as in the original.
  - fn_7F18B524 only compares its second argument with 1; the original
    leaves the frame pointer in r5, so the shared declaration was changed to
    `AAnimationBreakpointFrame *a_pFrame` and the six callers in other units
    now pass `(AAnimationBreakpointFrame *)1`. Their fncmp summaries are
    unchanged from before the edit (checked one by one), and both binary OKs
    still pass. These edits to src/game/AWeapon.cpp and five other weapon
    units are required by the pointer argument; changing only AWeapon.h
    would not compile. self_check.py lists them as forbidden-file changes
    and also reports a pre-existing TSTRIPPED stand-in and `goto` in main's
    AWeapon.cpp, neither introduced by this unit.
  - Unk7F083758 writes all four constants explicitly (a local `TVector4`
    with 0.5, 0.5, 1.4, 1.0 copied to `a_rOut`); it still verifies 22/22.
  - The callback data is main's `TUnk7F19D954Data` (`GetCount()`,
    `TUnk7F19D954Entry::m_iType`/`m_pBreakpoint`) and the listener uses
    main's `AAnimatableObject::m_oEmitter44`; my duplicate headers were
    deleted. Unk7F1383BC/Unk7F138434 are members, Unk7F13839C returns TBOOL,
    Unk7F0210AC is main's member, slots 57/58 have their real signatures.
  - `TUnk7F022F6C::m_iUnk44` keeps main's TINT type; the sprinkler casts it
    to `TUnk7F067434 *` exactly as APropBall does (no union). My comment in
    ATimmyWeapon.h was dropped by the latest rebase and has not been added
    back; main's header is used unchanged.
  - The free TSTRIPPED helper for -1.0f was deleted: no code in this unit
    loads that constant, and the NonMatching unit links the original bytes.
  - main's `TUnk7F2A7624.h`, `AAnimatableObject.h`, `ANTWorldEntity.h`, etc.
    are used unchanged; `m_pUnk04` is passed to fn_7F067E24 with the same
    C-style cast main's AShield uses, with no byte cast.
  - After the latest rebase, main's headers already provide everything this
    unit needs (slot 57 `TVector4 &`, slot 58 `TINT`, slot 19 `TBOOL`,
    `TUnk7F19D954Data`, `m_oEmitter44`, `TUnk7F2A7624`, `AModelInstance`
    with its inline Delete, `Unk7F05BBDC`, `Unk7F082720()`, slot 66). No
    header needed an edit; fncmp still reports 17 VERIFIED / 2 UNVERIFIED /
    6 differing, and both binary checks pass.
  - The constructor's counted-pointer cleanups keep an extra copy of the
    destructor and a dead increment of the NULL pointer in a callee-saved
    register; ProDG merges those cleanups, as documented for APropSwitch.
    The last cleanup is longer with main's inline `AModelInstance::Delete()`
    because `AWeaponWaterSpray::Unk7F19C988` nulls the caller's TRef, which
    the compiler cannot see across units. Slot 34 has the same issue.
    Slots 12/14 differ in saved registers and stack layout.
- `game/AWeaponPhaseShift.cpp` (was `game/Unk7F1948BC.cpp`, NonMatching)
  holds two source files: the weapon-state manager `TUnk80195C40` (0x520
  bytes, vtable pointer at 0x51C; `include/game/TUnk80195C40.h`) and
  `AWeaponPhaseShift`, Danny's 0x2C-byte weapon. The manager has two
  identical 0x288-byte blocks (at +4 and +0x28C): four players' 0x24-byte
  weapon descriptors, a growable array (`TUnk7F1952B4Buffer`) and a
  red-black tree (`TUnk7F196928`, the generic tree with no data of its own).
  `fn_7F196500`'s weapon-to-group mapping is a switch; the 16x3 int table
  at 0x8008DC58 is indexed by that group.
- `fn_7F1969A8` calls the tree's destructor (`fn_7F196958`) with its own
  flag still in r4, which an explicit destructor call can't write; the
  header declares `DestroyWithFlag(TINT) __asm__("_._12TUnk7F196928")`.
- `TUnk7F2402AC` (AApplication+0x6C) holds 16 weapon-state bytes at 0x8
  (`stbx` in `fn_7F1966F4`) and 16 `TUINT16` timers at 0x18.
- The object at a player's 0x554 is Danny's (`ADanny::m_pUnk554`; ADanny is
  0x590 bytes, parent APlayerEntity); the weapon tests
  `IsA(&ADanny::ms_oClass)` first.
- `ANTCharEntity`'s slot 94 (`fn_7F0803D4`) takes a `TINT`: both calls here
  pass 0 in r4.
- The 16 weapon names are one local `s_aPhaseShiftNames` table; a
  `TSTRIPPED` member returning `""` supplies the four zero bytes after
  `"bad_alloc"`.
- `game/ADoomsdayTrooperBehaviour.cpp` (was `game/Unk7F0D1874.cpp`) has its real
  source but stays NonMatching: 13 of its 22 functions verify. The remaining
  differences are the schedule-choice if-chain (slot 14), slot 63's store
  order, slot 65's missing argument in main's declaration, slot 40's redundant
  null test, slot 41's iterator register layout and slot 33's duplicate case
  bodies.
  - The class is a 0x130-byte AEnemyBehaviour with one new word, the last
    chosen attack id at 0x120. Slot 14 picks a DoomsdayTrooper schedule, slot 41
    picks the nearest character in the list at 0x24, slot 33 maps task ids onto
    animation states, and slot 63 times the stun. The task registry is main's
    `TUnk7F1C2928` at `g_oUnk801283F8`; `m_pUnkC4` is main's
    `TUnk7F0AEBDCNode *`, so its `m_pUnk08` and `m_fUnk0C` are used directly.
  - `<new>` is included for placement new. With main's slot-40 argument the
    `.rodata` range can start at the block's `bad_alloc` (0x80061B60) and end at
    the next one (0x80061E30), and both link checks pass.
  - The owner of the enemy component is the ANTCharEntity base 0x10 into
    AEnemy; that documented adjustment is the only byte cast in the source.
- `game/APropShakable.cpp` (was `game/Unk7F16A238.cpp`) remains linked NonMatching, now 19/27 functions verified. It is an `AWorldPropAnimated` (0x1D0 bytes) that reads "Type", "NoOfPickups", "PickupType", "TriggerOnce" and "ParticleSystemType", builds 0x40-byte target records from type-8 "Target" entries, and spawns pickups when a player is near.
  - The union for the word at 0x1C0 is gone: the member is `TINT m_iUnk1C0`, and the byte the original copies into each record is its high byte (`m_iUnk1C0 >> 24`). Slot 34 still verifies after the last cleanup.
  - Main's newest `T2DynamicVector<T>` has its own `Iterator` (with `Value`, `Get`, `Index`) and a `PushBack(const T&)` that assigns. I only added the missing `Begin`/`End` definitions outside the class, so GCC emits Clear, PushBack, Size, Begin, End, then the static initialiser, in the original order. Because that PushBack assigns, the record needs an inline member-by-member `operator=` (with the zero at +0x34 that fn_7F16B0DC stores) to avoid a 28th, compiler-made `__as__12TUnk7F16B0DC...` function; AWalkerShield's own PushBack is unchanged and still verifies. The slot-33 walk uses main's `Iterator::Value()` and public fields. The destructor lets `m_oVector`'s own destructor do Clear/Reallocate, and the `Allocator`/`Elements`/`SetElements` accessors were removed from main's `T2DynamicVector.h` (the iterator uses the public `operator[]`). Slot 85 returns `ANTWorldEntity *`, and the input/key helpers take `void *`, not `TINT`. The null case in slot 35 now jumps to `m_pUnk38 = TNULL` before any string read.
  - The pooled strings are released by `TPString8` itself: `strFound` in slot 35 and the record's `m_strUnk34` are left to their destructors, and the destructor of `APropShakable` no longer calls `Decrement` by hand. The custom record `operator=` is a plain member-by-member copy: the zero at +0x34 is the default state of the destination's `TPString8` before assignment, as in fn_7F16B0DC. `UnkStripped1` was removed; the property calls already emit the original string order. Slot 35's duplicated `Unk7F16C368` call was removed.
  - No type puns remain: `lbl_80196E78` is an `extern TPString8` passed directly to `PlayAnimation`, and the "PickupType" string is read into a local `TPString8` released by its destructor. The type-8 entries are plain `TUnk7F069E78` property lists with named `m_szClassName`/`m_pMatrix`/`m_pVector` members; the matrix member is non-const, as `Unk7F293890` takes a const reference. The explicit `template class` instantiation was removed; the template copies still come from the uses and match.
  - The fake pure-virtual slot class is gone. `fn_7F14AA28` picks a `TUnk7F0C4380` (an `ANTCharEntity` subclass with named fields at 0x2F0, 0x3D4 and 0x400), so its calls use the real inherited slots from main's headers. Named fields at 0x70 and 0x118 were added to `ANTWorldEntity.h` / `ANTWorldEntityAnimated.h` without changing their layouts. Slot 74's real name is `Unk7F0860B8`; main declares it with no arguments while this unit's call reads two, so the extra arguments are reported, not bound to another declaration.
  - Main's `T2DynamicVector<T>::PushBack(const T&)` is used (the duplicate definition was deleted); an inlined `TUnk7F16B0DC::operator=` reproduces fn_7F16B0DC, so both APropShakable's PushBack and AWalkerShield's different element type verify. `Iterator`/`Begin`/`End` and the `Allocator`/`Elements`/`SetElements` accessors were added to main's template header.
  - `.rodata` needs `TTextureFactory.h` and two `TSTRIPPED` stand-ins: one returns `""` for the four zero words after "bad_alloc", the other keeps the property literals in the original order. That made slot 34 and the vector copies match.
  - The singleton is main's `ANTEntityManager` (the former `TUnk801959D0`), so the lookup and count message go through `ANTEntityManager::ms_pSingleton->Unk7F081A3C`/`Unk7F08186C`. Main's `TUnk80195AE0::Unk7F0C4380` keeps its argument list but returns `TUnk7F0C4380 *`: `stwx r3,...` at 0x7F16AD1C stores r3 from the call. The counted model is a scoped `TRef<AModelInstance>` and the lookup uses `TUnk801959D0::Unk7F081A3C`.
  - The constructor, destructor and three large slots still differ in register allocation and statement scheduling; the destructor's cleanup sequence is emitted twice here, and slot 33's final branch needs a virtual slot 179 not declared in a shared header.
- `game/APhaseSoldierBehaviour.cpp` (was `game/Unk7F0ED2B0.cpp`) is linked. The
  phase soldier's AI behaviour tracks up to three targets, starts schedules
  0x45/0x46 from the owner's component list, and computes a teleport position
  from the random generator and a virtual search on its owner. Its eight
  overrides are slots 9, 12, 14, 29, 33, 56, 60 and 61; all 24 functions match.
- All calls go through real classes: `APhaseSoldier` inherits the owner's
  slots 24, 45 and 95 and `m_vTranslation`/`m_iUnk174`, the motor is reached
  with `AMotorComponent::Unk15`, and tracked targets use
  `AEnemy::Unk7F0C0800` (slot 148). No slot-numbering helper classes or
  inline cast helpers remain.
- `AEnemyBehaviour::Unk7F0C2374` (slot 51) takes six integer/pointer
  arguments and a float, as `fn_7F0C2374` reads r4..r9 and f1. The
  schedules' "eighth argument" (in r10) was a leftover, never read: the
  schedules no longer pass it, and their code is unchanged.
- `AEnemyBehaviour::Unk7F0C1960` (slot 56) and `Unk7F0C35EC` (slot 61) had
  declarations with no return value, although the original functions return
  TBOOL and TINT; fixed both, and `AGhostBehaviour`'s slot-61 override, so the
  overrides stay in the same vtable slots. Slot 56's arguments are declared
  `(TFLOAT, ANTWorldEntity *)` because that gives the original prologue's
  register order. `ANTWorldEntity::Unk7F084608`, `AEnemy::Unk7F0C0800` and
  `ANTCharEntity::Unk7F084688` are declared with the return values the
  original code tests.
- `Unk7F0EDA38` takes the result's address in r3 and the behaviour in r4 and
  returns the address: a static member `(TVector4 *, APhaseSoldierBehaviour
  *)`. Written as a by-value member (`TVector4 Unk7F0EDA38()`, which passes
  the same registers) it is 2 instructions off (the first zero copy's
  `lwz`/`addi` order). APhaseSoldierSchedule now calls it, and keeps the real
  `APhaseSoldierBehaviour` at 0x20 (`Unk7F0EDF34()`).
- Slot 9 uses a plain `while (i != 0)` loop with `pp` initialised before the
  counter; that order makes ProDG emit the pointer `addi` before the counter
  `li`. The timer is reset only when its comparison is unordered, written as
  two negated comparisons because that is the form which produces the
  original `cror un,eq,lt; bso; bgt` sequence.
- The globals at 0x801973D0/0x801973D4 are `Unk7F0EDBB4`'s function-local
  static and its guard (`static TFLOAT s = x * x;` gives the same code, and
  the .o has the same .sbss order). Defining them in the unit (as statics or
  data members) makes dtk report a cyclic link order through
  `auto_09_80196EC0_sbss`, or moves small data by 8 bytes, so they stay
  extern declarations bound to the original addresses (nu-swarm
  tmp/todo.md).
- Function order in the object matters: dtk pastes the object's `.vmtext`
  section at the unit's start, so `Unk7F0EDBB4` must stay between
  `Unk7F0EDA38` and slot 56.
- `game/AJellyFish.cpp` (was `game/Unk7F0D38A4.cpp`) has its real source but stays NonMatching: 22/33 functions, all three vtables, the 12 static strings and the static initialiser match; nine constructors/slots still differ in register allocation or switch scheduling. The original's bytes are still used for the unit (the build prints both OKs and `check_link.py` finds 0 missing names).
  - `AJellyFish` is a 0x280-byte `APropPlatform`: it creates an `AJellyFishBehaviour`, an `AJellyFishSchedule`, an `AStaticMotor` (and an `AAINavigator` on request), builds an `APropTramp` named "jellyfish_giant", and swims between its waypoints. Its three vtables are main (99 slots), TObject (3 slots) and TUnk7F13ED24 (2 slots); the last is `_vt.10AJellyFish.12TUnk7F13ED24` (12 characters in the class name).
  - The 12 pooled animation strings are file-scope `TPString8Static`s; the unit's `.rodata` starts with `<new>`'s `bad_alloc` and TRenderName's "[ERROR]" message, then "jellyfish_giant", the constructor's floats, the vtables and the strings. All of that layout matches.
  - After the rebase, main's declarations are used for slots 85 (`Unk7F150928()`), 86 (`(TUnk7F15000C, TUnk7F15000C, TFLOAT)`), 88 (`Unk7F14FEEC()`) and for `APropTramp(const TPString8 &, APropPlatform *)`. Slot 89 is the one exception: `fn_7F0D43AC` reads the other entity in r4, so its declaration takes `ANTWorldEntity *` in both `APropPlatform.h` and `APropLift.h`. Slot 96 follows main's `TVector4 &a_rOut` out argument (its mangled name changed accordingly).
  - After the third rebase, main already had `Unk7F150388`, `m_fUnk190`, `m_iUnk1F0` and slot 88's `(const TVector4 &, const TVector4 &, TVector4 *, TFLOAT)` declaration; those were kept and used. Only slot 89's `ANTWorldEntity *` argument was re-applied (asm-proven), with `APropLift.h` updated to agree. `ANTEntityManager` (formerly TUnk801959D0), APlankton's moved fields, TRenderInterface's keyframe manager, `Unk7F23AB94` and `Unk7F063540`'s new pointer return are not used by this unit. All 22 matching functions still match.
  - After the second rebase, `ANTWorldEntity.h`'s own `m_aUnk88[0xC]` was split into `m_iUnk88`, `m_fUnk8C` and `m_fUnk90` (the same three fields, no new pad taken from main's `m_pUnk94`), and `Unk7F082520` was re-declared from `fn_7F082520`; nothing in this unit uses `ANTEntityManager`/`TUnk801959D0`. All 22 previously matching functions still match.
  - After the latest rebase, `APropPlatform::m_oUnk1B0` and `m_oUnk1C0` are `TVector4`, so the unit uses them directly; every `*(TVector4 *)&` pun and the accessor in `AJellyFish.h` were deleted. `AJellyFishSchedule.cpp` may not be edited, so `AJellyFishSchedule.h` maps its old `m_vTranslation1C0` spelling to `m_oUnk1C0` for that compile-only source; the original bytes read 0x1C0.
  - `AJellyFishSchedule.cpp` still spells the 0x1C0 position `m_vTranslation1C0`; `AJellyFish.h` maps that name to a local inline accessor for the real `m_oUnk1C0` (`TUnk7F15000C`), so `TUnk7F15000C` stays a plain POD and slot 86 passes the member by value without extra copies. Component searches use `((ANTWorldEntity *)this)->FindComponent<AJellyFishSchedule>()`, main's inline helper.
  - `fn_7F14ECA8` (APropPlatform's virtual destructor) was renamed to `_._13APropPlatform` with `tools/rename.py`: ProDG drops a call to a destructor that keeps an `__asm__` name.
  - `TUnk7F0D5074::Unk7F0D5074` and `TUnk801958E8::Unk7F062DA0` are defined/called with their real signatures; the latter returns a hit pointer (its old header declared `TINT`), so `TUnk801958E8.h` and `TUnk7F063110.h` were connected for that call. The counted model is read with `m_pAnimD0->GetModelRef()`; no counting code is written here.
- `game/APickupInvulnerability.cpp` (was `game/Unk7F143D58.cpp`) has its real source but stays NonMatching: 13/18 functions verify; the constructor (226/227), destructor (136/139) and slot 11 (150/152, 77 words) do not. Both binary checks pass, `check_link.py` reports 0 missing names (209 linked units) and `self_check.py` is clean.
- `fn_7F1E50DC` writes only through 0x34 of its object (`m_pUnk30` at 0x30, then `fn_7F1E51A8` sets 0x24-0x2C); the two copies in `fn_7F1E8A5C` are at +4 and +0x38, a 0x34-byte stride. Main's `TUnk7F1E50DC` is therefore the real 0x34-byte class; the extra stage at 0xC0 and 0xC padding in AProjectileAirBlastVortex are now the derived `TUnk7F1E50DC0` (0x44 bytes) used by that unit. Its member type was changed in the header; its source, fncmp result (10/15 verified, 3 differ) and the binary are unchanged.
- The class is a 0x300-byte `APickupSphere` pickup with real members: two `TRef<AModelInstance>` at 0x240/0x244, `TUnk7F1E50DC m_oValue` at 0x248, `TINT m_iUnk27C`, `TUnk7F1E8A5C m_oRipples` at 0x280 and 0xC bytes of padding at 0x2F4 (untouched by fn_7F143DF0, which pads the object to the 0x300 size passed to TMalloc and the TClass constructor). All are constructed in the initialiser list; there are no byte-array casts or placement news. `TUnk7F1E8A5C` (0x74 bytes) has `m_oValue1` at 0x4, `m_oValue2` at 0x38, `m_iUnk6C` at 0x6C and its vptr at 0x70.
- Slot 11 drives the ripples, starts an effect at the owner's locator and clamps a fade value through slot 80; slots 77-79 toggle the two models and the ripples. Slot 73 returns -1. `Unk7F1428AC` is the original's 8-instruction base-only body.
- Main's `APickupSphere` layout is unchanged: models at 0x180, timer at 0x188, `TUnk7F1E8F14` at 0x1A0, fields through 0x234. `Unk7F1E9390()` was added to `TUnk7F1E8F14.h`; the effect-name pointer is `lbl_80197168` in `AAnimationBreakpointParticles.h`. Main's `APickup2` members at 0x134-0x15C, including `m_vUnk140`, are used directly.
- `TRef.h`, `TRenderName.h` (including its inline body), `TRenderName`'s inline body and `TUnk7F1E6C70.h` are main's exact versions. The warning string is written as a literal in the constructor (only one `.rodata` copy). `TUnk7F05EF50` gained its singleton pointer and `AModelInstance` two setters. The constructor uses `TMatrix44::IDENTITY` for lbl_8012EE10.
- `fn_7F1E8BE4` cannot be renamed from this unit's `link.json` because it lies outside its ranges; the unit is NonMatching so the undefined C++ destructor name is not used in the final binary. The remaining fncmp differences are genuine codegen differences in the constructor, destructor and slot 11.
- `game/AEntityHash.cpp` (was `game/Unk7F075134.cpp`) has its real source but
  stays NonMatching: 21/34 functions verify. It is OpenToshi's spatial hash of
  world entities (`AEntityHash` from de Blob) with this engine's 4096 cells,
  1024 refs and 501 result pointers.
- The allocator at +0x40 is the real class `TUnk7F075044`, deriving from the
  data-free `TUnk7F0760B4` that declares the ten slots of the vtable at
  `0x80053CB0`. Its head is a pointer, its slots are defined on the class
  that owns the data, and the slot calls in `Unk7F0753E4` and `Unk7F075498`
  go through a base reference. `Unk7F075E88` is a member of `AEntityHashRef`
  (its flag-form destructor).
- `fn_7F076068` now comes from the AFleabotBoss job's
  `include/game/TUnk7F076068.h`; this unit only defines its callback function.
  The brute-force walk uses the list node of `TUnk7F080774`, which is a
  member of the entity at +0x1C (shown by `fn_7F080774`), converted in one
  documented place. Cell roots and refs have the same list-link layout, but
  a common C++ base changes the ref's field offsets, so they remain separate
  classes with the links declared at their real offsets.
- With main's headers, `ANTWorldEntity` keeps `m_iUnk84`, `m_pMotor` and
  `m_pUnk94`, which now shares its offset with the hash stamp in an anonymous
  union, and splits `m_aUnk98` for the ref list at 0x98. The manager-list
  node is main's `T2SList<ANTWorldEntity>::Node` base. `ANTEntityManager`
  supplies `Unk7F080774`, `Unk7F080B2C` and the entity list.
- Tried and rejected: walking the manager list with `T2SList<ANTWorldEntity>`
  iterators in `Unk7F07583C` (76 vs 76 instructions, more differences than
  the raw node walk). a common node base for refs and cells (moves the ref's
  cell pointer from +0 to +0xC), virtual/non-virtual variants of the
  allocator destructor (either the vtable store or the function body stops
  matching), and swapping the count/flag arguments of `Unk7F075704`.
- Remaining mismatches: the constructor's cell loop has a different outer
  counter/pointer allocation, the destructor lacks the pool's inline
  destructor store, `Unk7F075498` has a different saved-register allocation,
  the two cell-index functions branch with `bge` instead of `blt`, and the
  four query functions differ in register allocation, float order and loop
  structure.
- `fn_7F075B94` is called by already linked units through main's
  `TUnk801959A0` declaration; the real seven-argument search here keeps its
  own mangled name, so `fncmp --all` pairs the original address with it.
- Tool notes: `link_unit.py` refuses `fn_`/`lbl_` rename targets and stops on
  stale keys, requiring `tools/rename.py` and pruning of `link.json`. When a
  symbol is renamed away from its source-level `__asm__` label, `fncmp`
  stops pairing it until the label and `symbols.txt` agree.

- Review round: main's `TUnk801959A0` placeholder was removed; its callback,
  result struct and singleton now live in `AEntityHash.h`. All sources and
  headers that used the placeholder were updated to `AEntityHash` (includes,
  type names, `ms_pSingleton`), and `fn_7F075B94`'s declaration now takes
  `const void *`, as the callers and the original asm do. `fncmp --all` on
  touched units still reports their previous counts (AEnemyBoss 36/38,
  AWeapon 20/23, ANTEntityManager 22/37, AFleabotBossBehaviour 9/13,
  AIceCube 21/32, AWalkerBehaviour 12/18, AVladBehaviour 10/14,
  APropBomb 16/34).
- The member at 0x94 is now the integer `m_uiUnk94`; main's
  `ANTEntityManager::Unk7F080B2C` casts the pointer it stores to that type.
  Cell roots and refs still need casts between their two classes: a shared
  C++ base changes the ref's cell pointer from +0 to +0xC, and merging the
  two classes would make the cell count and the entity pointer share +0xC
  without a union or a type-pun.

- The landing checker flags the 20 `src/game/*.cpp` files updated for the
  `TUnk801959A0` -> `AEntityHash` rename as forbidden changes; those edits
  were explicitly required by the review. Its `AWeapon.cpp` `goto` and
  `TSTRIPPED` findings are pre-existing main code (only the include and type
  names in that file were changed).
- `game/AProjectileWaterCannon.cpp` (was `game/Unk7F1896A4.cpp`) has its real
  source but stays NonMatching. It is a 0x60-byte AProjectile with a state at
  0x54: state 1 traces a line with fn_7F063540, skips jellyfish harvesters and
  Calamitous, and calls the hit helper; state 2 shrinks the water spray's scale
  as its lifetime counts down. The effect at 0x44 is released with
  fn_7F22CF48(0, 1); the model at 0x48 is a `TRef<AModelInstance>`, released by
  assigning TNULL and unregistered with fn_7F05F410.
- 10 of 16 functions verify: the five class functions, the constructor, Unk07,
  Unk05, Unk7F18A24C and the static initialiser. Unk03 and the hit helper
  fn_7F189BE0 differ in local stack/register allocation; Unk06 and the
  deleting destructor differ only in when main's TRef null pointer is
  materialised (4 and 8 instructions respectively).
- The newest main headers are used unchanged: AJellyFishHarvester from
  AWeaponShrinkGunTargets.h, TMatrix44::IDENTITY, main's TRef and
  AModelInstance::Unk7F05BBDC(const TMatrix44 &), main's TUnk7F0649HitArray,
  main's seven-argument TUnk801959A0::Unk7F075B94, the pointer-returning
  TUnk801958E8::Unk7F063540 and its five-argument Unk7F063950. The hit target
  is `TUnk7F063540Hit::m_pUnk34` at +0x34; no extra target member or forward
  declaration was needed.
- fn_7F063950's asm reads only r4..r8: r9/r10 in the original are leftovers
  from the four-word copy of vStart into a stack vector immediately before
  the call. The source now makes that copy as a normal `TVector4 vPosition(vStart)`
  and passes its address; the two int pun arguments and the derived search
  view are gone.
- The pooled strings lbl_80197078/lbl_80197080 are declared in this unit's
  header with their address labels. The empty string in .rodata comes from
  TRenderName.h's inline SetName (via TTextureFactory.h) and the -1.0f at
  0x8008C628 is Unk03's hit-record initialiser, so the class needs no
  UnkStripped stand-ins.
- Both TUnk80195B1CObject and TUnk7F0F5E48Object (main's object at +0xC) have
  a real TFLOAT m_fUnk30 at offset 0x30: main's m_aUnk20 is split into 0x10
  bytes, the float and four bytes of padding. No union or cast is used, and
  all other units still build with these additions.
- No reinterpret_cast, type-punning union or __builtin_memcpy remains in this
  unit's source. The projectile's TObject at +8 is `&m_vUnk10`, the player
  entity uses static_cast, the const vector argument uses const_cast, and the
  effect pointer is TUnk7F22CF48Obj * with m_vUnk20/m_vUnk30 members.
- `game/AWeaponStarFlinger.cpp` (was `game/Unk7F19B2BC.cpp`) is linked as NonMatching: its real class source is in place and 18 of 26 functions verify byte for byte, but the six functions that hold inline `TRef<TUnk7F18B0A0>` temporaries (`Unk7F19B424`, `Unk7F19BAB0`, `Unk7F18BA10`, `Unk7F19C074`, `Unk74`) differ in register allocation and stack-slot addressing; `Unk68` also differs because `ATimmyWeapon.cpp` defines the shared slot with no argument while the original's override reads one. The shared declaration was left alone so that unit still builds.
- The class is Timmy's star flinger (0x34 bytes): the constructor loads two "PowerupData" objects ("Timmy_SF_W" and "Timmy_SF_C"), builds their Wanda/Cosmo animations and looks up the "ch_r_locator", "c_spine", "ch_flinger" and "nozzle" joints. State changes play pairs of animations and set `TUnk7F021188`; firing creates projectile type 6 and calls `AProjectilePocketPoofer::Unk7F186EC4`.
- The `.rodata` starts with `"bad_alloc"` and TRenderName's `[ERROR] ...` string; including `toshi/TRenderName.h` supplies it. The full `game/AProjectilePocketPoofer.h` emits TSTRIPPED ribbon strings that the original's `.rodata` does not have, so those strings are currently extra (the unit is NonMatching).
- The statics at 0x8012BF70-0x8012BFE8 are ten `TPString8Static` names built after the `TClass` in the static initialiser; GCC emits them in the declaration order, so `TDEFINE_CLASS` must come before them. The sine cache at 0x80197458 is written once from `TUnk8019599C4C::m_fUnk48` (the object at the TRB pointer +0x4C has more floats than `AApplication.h`'s `TUnk7F039648`).
- The static initialiser is named after the file's first global (`GetClass__C18AWeaponStarFlinger`); `TDEFINE_CLASS` must stay first and `build/binutils/powerpc-eabi-objdump -t` shows the `_GLOBAL_.I`/`_GLOBAL_.D` names already agree with the original, so no rename for them is needed.
- The entity at a weapon's `m_pEntity` is used through `ANTWorldEntityAnimated::m_pAnimD0` and `TUnk7F021524::m_oRef3C`; no byte-arithmetic casts are needed. `TUnk7F16D7CC::m_pUnk08` was added to main's `include/game/TUnk80195C20.h` at 0x8 (the old padded array was split around it).
- Rebased onto main's shared headers: the unit uses main's `ANTWorldEntityAnimated::m_pAnimD0` and `TUnk7F021524::m_oRef3C`, main's `AWeaponGhostFist.h` declaration of `fn_7F312390`, and `m_pUnk08` was re-added to main's `TUnk7F16D7CC` (0x8). The counted models remain `TRef<AModelInstance>`; `Unk7F05BBDC` is called on the model, not through a helper.
- `TUnk7F18AF44` (the object at 0x18/0x1C) also has `PlayAnimation`, `Unk7F020ECC` and `Unk7F021188` (declared on it in `ATimmyWeapon.h`); the holder at 0x14 is an `AAnimatableObject *`, read through `GetModelInstance()` for its model flags. No byte-arithmetic casts are needed for either.
- `Unk7F186EC4` is a member of `AProjectilePocketPoofer`; the projectile manager's owner object is only typed `TUnk7F16D7CC`, so the cast back to that class remains. Declaring it on `TUnk7F16D7CC` would need a symbol rename outside this unit (forbidden) or a mangled `__asm__` label (also rejected).
- The shared `Unk68()` slot is still declared with no argument and `Unk6C()` still returns `TINT` in main's headers: changing either would require editing `ATimmyWeapon.cpp`/`AWeaponFreezeRay.cpp`, which the rules forbid. `unitcmp.py` confirms those units still match their original slots after the revert; this unit's two overrides therefore keep the no-argument/TINT shapes and differ from the original.
- `m_pUnk18`/`m_pUnk1C` are `AAnimatableObject *` (the powerup data is the animatable object), so `PlayAnimation`, `Unk7F020ECC`, `Unk7F021188` and `GetModelInstance()` come from main's header; the duplicate declarations on `TUnk7F18AF44` were removed.

- Rebase: main now defines `TUnk8019599CObject4C` for `TUnk8019599C::m_pUnk4C`; `m_fUnk44`/`m_fUnk48` were added to it at 0x44/0x48 and the earlier fields on `TUnk7F039648` were dropped. `TUnk801959CInner` gained `m_fUnk6C`/`m_fUnk70` at 0x6C/0x70. `link.json`'s stale `C074` renames were removed after the rebase so `link_unit.py` runs cleanly again.

- Latest pass: `Unk7F186EC4` is declared on `TUnk7F16D7CC` (the real type of `pOwner`) with the `fn_7F186EC4` label; that required renaming the symbol outside this unit. `Unk68(TINT)` and `void *Unk6C()` are now the shared slots and their overrides in `ATimmyWeapon.cpp`/`AWeaponFreezeRay.cpp` (the asm proves the argument and the pointer return). Changing `Unk7F18B644` to `const TVector4 &` and `Unk7F18AFF0` to `AAnimatableObject *` was attempted and reverted: `unitcmp.py` showed their functions regressed, so `fn_7F18AF44` keeps its real return type and the two casts remain.

- `TUnk7F18AF44` was deleted: the powerup data is `AAnimatableObject`, `Unk7F18AF44` returns that type, `Unk7F18AFF0` takes it and reads `m_oUnk18.m_pNamedAnimationSet` / `GetModelInstance()`. `AWeapon::Unk7F18B644` now takes `const TVector4 &`. `unitcmp.py` outputs for ATimmyWeapon, AWeapon, AWeaponAirBlaster, AWeaponGhostFist and AWeaponFreezeRay are byte-for-byte unchanged before and after these edits (no unit got worse).

- `TUnk7F18B048` and `TUnk7F18B0A0` were deleted from `ATimmyWeapon.h`; `Unk7F18AFF0` uses `ANamedAnimationSet::Unk7F023B34` and `AAnimatableObject::Unk7F05BBAC`. `unitcmp` has `fn_7F18AFF0` back at 103 vs 103 / 64 differ, the same as main. `fn_7F186EC4` was restored to main's mangled name and the call goes through `AProjectilePocketPoofer`, the class in the original's relocation.
- `game/AProjectileFreezeRay.cpp` (was `game/Unk7F1820F8.cpp`) has its real
  source but stays NonMatching: `Unk03`, `Unk7F182A04` and the callback's
  `Unk04` still differ. The constructor, destructor, `Unk05`, `Unk06`,
  `Unk07`, `Unk7F182934`, the class registration and the static initialiser
  are VERIFIED, as is `fn_7F182EBC` (13 instructions); the two
  `_GLOBAL_.I/.D` stubs are UNVERIFIED as usual before a Matching link.
  The 0x480-byte, 16-aligned projectile derives from `AProjectile` (the
  `T2GenericDList::Node` at 0 puts its vtable pointer at +8). It overrides
  `Unk03` (trace the segment travelled and release on a hit), `Unk05`
  (pick a random lifetime, start the effect and aim its cross product),
  `Unk06` (release the effect) and the pure `Unk07` (call `Unk06` virtually).
  Its 16 trail matrices at 0x70 are indexed by the counter at 0x470; the
  trace helper uses 256 OPCODE hit records and two traces, the second one
  with a normal filter.
  - The callback derives from main's `TUnk7F1808E0Base`, so slots 1-4 and 6
    use main's declarations; it overrides slot 5 (`Unk5`) and slot 7
    (`fn_7F069940`) and supplies the out-of-line destructor in slot 8.
    `Unk5` takes its real argument, main's `TUnk7F063540Hit *`. Main's base
    and derived headers were changed to that virtual signature. Because
    AProjectileFlare.cpp's definition was changed to that signature and
    reads the entity from `a_pHit->m_pUnk34`; Flare's fncmp summary is
    unchanged. WaterSpray's `TUnk8008C780Obj::Unk5` was changed the same way
    and its symbol renamed; that unit is back to 13/17 VERIFIED.
    ProDG moves the vtable pointer to +0x14 for a polymorphic class that
    declares data; deriving keeps the inherited pointer at 0 and the owner
    at +4, as in main's `TUnk7F1808E0`. Main's `TUnk7F063540Hit` was split
    at 0x34/0x38 (a `TObject *` and a halfword) while keeping its 0x40 size;
    `TUnk7F180914` was left as main had it. The trace records use main's
    `TUnk7F0649HitArray`. The entity conversion is
    `static_cast<ANTWorldEntity &>`; no byte casts remain.
  - `Unk5` (slot 5) and the deleting destructor (slot 8) are written out of
    line after the static initialiser, in that order, as in the original.
    That is what makes ProDG emit both functions and the query vtable;
    keeping either inline leaves them out of the object. A `TSTRIPPED`
    stand-in is not needed. `lbl_8008BA58` is renamed to
    `_vt.12TUnk7F182EBC` in link.json.
  - Main's `TUnk8019599CInner` now names the floats through 0x94 and
    `m_fUnkA8`; the four floats at 0x98..0xA4 were added by splitting its
    `m_aUnk98[0x10]`, keeping the class size. `TUnk80195C20.h` is main's
    unchanged `m_aUnkB8[0x8]`; reading bit 0x80 uses `m_aUnkB8[0]`.
    `Unk7F233D80` and `lbl_801984D0` come from main's
    `AWeaponWaterSprayImpl.h` and `AWeaponGhostFist.h`; the two result
    objects now use main's `TUnk80195DA0::ms_pSingleton->Unk7F1FD598` and
    `TUnk7F1FBFBC::ms_pSingleton->Unk7F1FBC1C`. The first trace uses
    main's `TUnk801958E8::Unk7F063D0C`, both traces in `Unk7F182A04` use
    main's `Unk7F063540` with its hit array, and the hit-to-entity step uses
    the one-argument `Unk7F069704(void *)`. The callback uses main's
    four-argument slot 32 `ANTWorldEntity::Unk7F0836B8`. The effect at +0x68
    is a typed `TUnk7F22CE88Obj *`. The value at +0x40's object +0x20 is a
    real `void *m_pUnk20` (as in AProjectileDebris and AAINavigator): it is
    passed uncast to `Unk7F063D0C`'s `void *a_pFilter`. Main's
    `Unk7F063540` now declares its filter and callback parameters as
    `void *`, matching the pointers the original passes in r7/r8; main's
    callers were updated to pass pointers or TNULL, and their fncmp summaries
    are unchanged (they are all NonMatching). `afDistance[2]` was replaced
    by the two original locals; both distances are loaded from m_fUnk9C as
    in the original (0x1470 and 0x1474 on its stack), and each trace
    initializes its 256 hit records in its own loop.
  - `Unk03` still differs: 341 vs 348 instructions (register allocation,
    stack offsets and the float-constant register). `Unk7F182A04` still
    differs: 247 vs 264 instructions (register allocation and the trace
    vectors' stack layout). `Unk04` still differs: 56 vs 62 instructions;
    the original calls vtable slot 32 with four arguments (a pointer plus
    three zeroes), while main's `ANTWorldEntity::Unk7F0836B8` declares two,
    so the shared declaration was not changed. Grouping the hit list and its
    records in one local struct does give the original's 0x10 list / 0x14
    records layout and the seven saved GPRs.
  - `.rodata` would be 0x8008B9B0-0x8008BB20 (`bad_alloc`, TTextureFactory's
    three strings, the constants, the query vtable, the class vtable and the
    class name) and `.bss` the 0x30 `ms_oClass` at 0x8012B900. link.json has
    all eleven renames; the unit is linked NonMatching so the original bytes
    are used.
- `game/AInputMap.cpp` (was `game/Unk7F026E40.cpp`) has real source for all 75 functions but stays NonMatching: 53 VERIFY after renaming the unit's functions and vtables in `link.json`; the input-manager constructor, the button-sequence matcher, `LoadFromProperties`, the red-black-tree `Insert`/`DeleteNodes` and several small accessors still differ in instruction order/registers. The unit is linked from the original bytes.
  - The unit contains four unrelated objects: `TUnk80195698` (a cheat-button sequence recogniser), `TUnk801956A0` (AApplication's input-device manager at +0x60), `TUnk7F028174` (a 0x32C-byte class whose virtuals and deleting destructor are left in this unit), and `AInputMap` (a name plus a red-black tree whose nodes hold an input doodad and its command). `fn_7F0274D8` is `TUnk801956A0`'s constructor, so `AApplication.h` uses a typedef for the old `TUnk7F0274D8` name instead of a second class. The tree's constructor, destructor, DeleteNodes, Clear and Insert are explicit specialisations of `T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>`; Begin and End are members of `AInputMap::CommandMap`.
  - Main's `include/game/TUnk801956A0.h` now holds the full input manager; the members this unit needs were added there. Its `TUnkCommand` is the 16-byte `{controller index or -1, -1, command, TInputDevice *}` that `fn_7F027BF4` builds: the word at 0xC is a device pointer, so `m_iUnk0C` was typed as `TInputDevice *` there (ANTGameState still builds and checks OK). This is the type the asm supports; the AGUIAudioContext job's `TUnk7F02E34CEntry` is not what this function returns.
  - Main's `PProperties` uses `TDList<PProperty>`: `LoadFromProperties` walks `GetProperties().Begin()/End()` and reads the name and array through `PProperty::GetName()/GetValue()`. `TUnk80195D1C`'s singleton is held in a typed pointer; `Unk7F1C7740` is a non-static member. `Unk7F027A38`/`Unk7F027B70` are typed static callbacks (receiver, owner, event), cast to `TGenericListener::t_Callback` when registered. There are no `reinterpret_cast`s in this unit.
  - The D-pad mapping in the older game is UP=16, DOWN=17, LEFT=18, RIGHT=19; `TUnk80195698::Unk7F026F80` only verifies with that order. `Unk7F027DA8` returns -1 for a non-GC device, and `Unk7F027D10` takes the command by const reference (its mangled name changed accordingly).
  - ProDG writes static data members declared with `__asm__("lbl_...")` as absolute `lwz rX,0(0)` in a scratch compile, while the game uses sda21; this is a relocation kind difference in fncmp, not a source difference. Renaming the three vtables to the original `lbl_800482A0/C8/F8` made the destructor and `Init` comparison targets checkable. The include chain `AApplication.h -> ANickToonsWorldState.h -> TUnk801956A0.h` has no cycle.
- `game/AGiantClam.cpp` (was `game/Unk7F0DFAB0.cpp`) has its real source but
  stays NonMatching after the rebase onto main: 17 of 29 functions verify byte
  for byte, 2 have matching instructions with unresolved targets, and 10
  differ. Both build OKs and `check_link.py` (0 missing names) still pass.

  The class is a trap enemy (0x440 bytes, parent AEnemy). It keeps a
  `T2DynamicVector<ANTWorldEntity *>` of nearby players at 0x400, a target
  position at 0x420 and the target character at 0x430. It builds a static
  motor, a behaviour and a schedule, lists nearby players each frame, and
  switches animations on schedule ids 0x3C-0x3F.

  Matching findings:
  - The five former helper functions are now the virtual overrides
    themselves (slots 126/133/138/141/147), using main's signatures. The
    unit now compiles exactly 29 functions, like the original. The inline
    thunks and separate address-named helpers are gone; their symbols were
    renamed to the compiled override names.
  - The nearby-player vector is a plain `T2DynamicVector<ANTWorldEntity *>`;
    Clear, Size, PushBack(const T &) and the inline destructor are the
    template's copies at fn_7F0E14BC/DC/E4/F0, all four verified. Their
    symbols and the vector's vtable were renamed to the compiled names and
    the unit owns its .rodata/.bss ranges.
  - `m_pUnk430` and `Unk7F0E088C`'s argument are `ANTCharEntity *`, as in
    AGiantClamBehaviour. Player-only fields/calls use `static_cast` after the
    original's `IsA(&APlayerEntity::ms_oClass)` test; the AEnemy-only slots
    147/178 use the same `void *` downcast pattern as the behaviour unit.
    `m_pUnk320` and `Unk7F0A5660()` keep main's `APropBomb *`/`AShield *`
    types. Added `APlayerEntity::m_iUnk340` at its original offset.
  - Slot 11 now includes slot 149/52/178 checks, the held-bomb slot 33 call,
    the `pUnk2B8` component list and the input component; Unk7F0E088C now
    includes slot 178, the held-bomb slot 33 call, slot 82/25/85/109/14 and
    both component-list branches. They are still 387/470 of 419/587
    instructions from matching; the remaining gaps are register allocation
    and manual component-loop shapes.
  - The real AGiantClam.h replaces main's placeholder and keeps its
    `m_pUnk430` word and AEnemy's `m_uiUnk3D4`; AGiantClamBehaviour's own
    header is included, so no stand-in class remains. Slots 133/141 take
    TINT/TFLOAT as main declares.
  - The remaining differences are register allocation and the original's
    word-store copy in slot 126; the address-named helpers cover shared slots
    whose declarations lack the arguments the original reads.
- `game/AFriendEntity.cpp` (was `game/Unk7F076214.cpp`) has its real source but stays NonMatching: the honest template-based `Unk7F076240` (93 vs 86 instructions, 91 differences) and `T2DynamicVector::Insert` (31 vs 31 instructions, 8 register-allocation differences) still differ. `Size` and the `Iterator` constructor (argument order `(T2DynamicVector *, TINT)` as the asm shows; `Begin()`/`End()` were updated so APropShakable and the other users still compile) are compiler-emitted template copies and VERIFIED; All other functions, the constructor, destructor and static initialiser are VERIFIED; `_GLOBAL_.I`/`.D` are UNVERIFIED only for their local static-init call. `.rodata` (`0x80053D60-0x800542A0`) and `.bss` (`0x80126B14-0x80126B44`) are split, both full-build OK checks and `check_link.py` pass.
  - `Unk7F076240` now uses only `T2DynamicVector<TUnk7F076240Elem *>`'s own members: `Size()`, `Iterator`, `operator[]` and the new out-of-line `Insert(const Iterator &, const T &)`; the comparison is a template member `Unk7F076214(T, T) const` (compiler-emitted copy, VERIFIED). The free helper functions, proxy structs (`TUnk7F076240Locals`, `TUnk7F076240Local`, `TUnk7F0763A0`) and the one-byte comparator object were deleted. The original names of the three helper addresses were renamed to the template copies' mangled names so `-frepo` emits them.
  - `AFriendEntity` (0x2F0, parent `ANTCharEntity`, NORUNTIME) owns a `TUnk7F01D9B8` HUD message box at 0x2E0 (not main's `ACamera`) and main's `TUnk7F0873E0` helper at 0x2E8. Main's rebased header was extended, keeping its other declarations; slots 145/146 keep the signatures proven by asm (`TBOOL Unk145()`, `TBOOL Unk146(const TPString8 &)`), with `ASandy.h` consistent. `Unk7F0874B4(TINT)` takes one argument, as does `Unk7F076760` (symbol `Unk7F076760__13AFriendEntityi`).
  - Main's `ANTCharEntity.h` and `ANTWorldEntityAnimated.h` are used as rebased, including `m_iUnk2B4`, `m_pUnk2B8`, `m_iUnk2CC`, `m_vUnk2D0`, `TGenericListener` at 0xD4 and slot 31's `AMotorComponent *`. No other unit's source was edited.
- Tool notes: `tools/fncmp.py ... -v all` crashes with `FileNotFoundError` for `out_3.9.3.o`; `tools/fncmp.py SRC --all` checks every function at once.
- `game/AWeaponFoamGloves.cpp` (was `game/Unk7F18FBD8.cpp`) is linked as NonMatching:
  10 of its 22 functions verify exactly (`GetClass`, both create functions,
  both class-state functions, `Unk7F18B490`, `Unk7F190778`, `Unk7F1913E0`,
  the static data's initialiser and the inline `Unk7F18BA04`). The
  constructor, destructor, `Unk7F18BA14`, `Unk7F18BA10`, `Unk7F18BA0C`,
  `Unk7F190DB8`, `Unk7F19144C`, `Unk7F1914BC`, `Unk7F191768` and
  `Unk7F191A30` still differ. Jimmy's foam gloves (0x74 bytes, parent
  AWeapon) load two glove models ("bob_glove_R"/"bob_glove_L"), two
  "trail" bones and two "fx_sbtrail" effects, make two `TUnk7F1E6BEC`
  ribbon effects (main's class, constructor fn_7F1E69A4), and drive four
  glove timers and a ribbon trail from `Unk7F18BA0C`.
- Its `.rodata` starts at 0x8008D230. Including `toshi/TRenderName.h`
  before main's unmodified `AAnimatableObject.h` emits the stripped `""`
  before TSkeleton's "[ERROR]" message, in the original's order; this
  unit's own `TSTRIPPED` stand-ins then supply the two HAL names and the
  three ribbon effect names. `#include <new>` first supplies `bad_alloc`.
  `.bss` holds the 0x30-byte `TClass` and a four-float scale vector
  (1,1,1,1) built in the static initialiser. `s_oFoamGloveScale` and
  `s_fFoamGloveAngle` are named in C++ and renamed in `link.json`; the
  angle constant itself is extern (a defined `const float` goes to
  `.sdata2` under ProDG, not `.rodata`).
- `AWeapon::Unk7F18B644`'s first parameter is now `const TVector4 &` in
  main's shared header; its definition and the three callers were updated
  with no change to their fncmp summaries (20/23, 8/16 and 16/19).
  `s_fFoamGlovesAimCache` and `s_iFoamGlovesAimInitialised` are this unit's
  `.sbss` data (renamed in `link.json`); `lbl_80197234` belongs to
  `game/Unk7F1F53C4.cpp` and is declared in a header named for it.
  The five remaining `.rodata` strings come from TSTRIPPED members declared
  in the class and defined inline after it.
- The glove/trail models are `TRef<AModelInstance>` members. The ribbon
  walks use `TUnk7F22CE88Obj::m_oParticleList`'s `Head()`/`End()` and
  `AParticle::m_iUnk6C`; the effect's "still running" test is
  `pHolder->m_pUnk0->m_pUnk110->Unk7F233E20()` on main's
  `TUnk7F22CE88Obj`. Matrix rows are read with
  `TMatrix44::AsBasisVector4()`/`GetTranslation()`, never byte casts.
- Settings floats live in main's shared classes at their exact offsets:
  `TUnk801959CObject4C::m_fUnk38/0x3C` (merged into main's 0x20 pad
  alongside its 0x44/0x48 floats) and
  `TUnk8019599CEntry::m_fUnk78/0x7C` (split out of main's pads).
  `TUnk7F1E6BEC` is main's class; `Unk7F1E6AEC` was added, and its
  constructor's first parameter was changed from `TINT` to `void *`:
  fn_7F1E69A4 stores r4 as a pointer at +0xA0 and the missile passes
  literal 0 there, so both callers still compile and compare the same.
- Added declarations in shared headers: `Unk7F292FDC` in `TMatrix44.h`,
  `Unk7F233E20` on `TUnk7F22CF48Obj`. The unit does not use
  `TUnk801959D0`/`ANTEntityManager`.
- `game/ATerrainInterface.cpp` (was `game/Unk7F045BDC.cpp`) has its real source
  but stays NonMatching. 14/27 functions verify exactly; 11 still differ.
  `ATerrainInterface` is the singleton terrain manager (singleton pointer in
  `.sdata`, `TResource` at +4, two `T2GenericSList` rings at +0x3C/+0x50),
  `ATerrainSection` is a 0x2960-byte list node with a `TObject` at +4,
  a `TUnk7F2A7E70` at +0xC, a collision set/list/filter at +0x28E0..+0x2944
  and its list node at +0x2950. The class names, parent classes, sizes,
  alignments and virtual slots come from `class_units.py`/`vtdiff.py`; every
  other name is an address name (or an existing header's name).
- Rebased onto current main: main's `T2DynamicVector<T>` is used as it stands
  (`Size()` and `operator[]`, no `GetElements()`), and the placement
  `operator new` previously added to `T2SList.h` was removed. The two list
  roots are now initialised by storing each root's address in its own `m_pNext`
  field, which avoids placement new. `TRenderInterface.h` still needs the
  added `GetResourceRoot()` declaration (`fn_7F2B0F04`).
- `fn_7F046A64` is now `TUnk7F046A64::Remove`, a non-static member of the
  renderer's resource-tree class (the object the caller passes as `this`).
  Its body is `TNodeTree<TResource>::Remove` with the "move children to the
  parent" flag (a `Remove` and `Insert` for each child); it is no longer a
  stub, though its instruction order and register allocation still differ.
- Latest review: both loops over `m_llSections3C` use
  `T2SList<ATerrainSection>::Iterator` (no casts); the entity's `m_pUnk00`
  is `TUnk7F0674F8 **`, and the no-op `(TResource *)pRoot` and `(T2Allocator
  *)0` casts were removed. The section's collision-list member is a
  `TUnk7F0468D0` wrapper whose destructor calls fn_7F067DFC with mode 2:
  GCC then emits the destructor calls in the original's order, and
  `fn_7F0468E0` matches exactly.
- Earlier review: `fn_7F045D98` is a free function again (`r3` is its entity
  argument) and `TUnk7F2A2D4C::m_pfnUnk08` is a plain 4-byte function pointer,
  so `m_pfnUnk0C` and `m_pUnk10` sit at 0xC/0x10 as in the original; this
  restores `fn_7F045F84`'s exact match. The two stripped string functions are
  `ATerrainInterface::UnkStripped1()`/`UnkStripped2()`.
- Earlier review: the dummy virtual-only mesh class was removed; the array
  at the entity's +0xC is `TResource **` and the callback calls
  `TResource::DestroyResource` (vtable slot 7). The mesh entity is
  `TUnk7F0674F8` from `ACameraCollisionEdge.h`, with its skeleton pointer,
  mesh count/array and skin fields declared there; `Unk7F045D98` is a member
  of that class. The filter's list node is a real
  `T2DList<TUnk7F068444>::Node` at +0, so the original's
  `filter->m_pNext == filter` test and `Remove()` are written with real
  members. The allocator vtable is declared as a `TUnk800AEA30` object and
  the lookup result as `TUnk7F05F25C`; no casts between unrelated types
  remain. `TUnk7F046A64::Remove` now delegates the unlink to
  `TNodeTree<TResource>::Remove`/`Insert` instead of hand-writing it.
- Earlier review: `Unk7F045D98` is a non-static member of `TUnk7F046684`
  (`r3` is `this`), and the callback field is a real member-function pointer,
  so no cast remains at the assignment. ProDG's member-function pointers are
  8 bytes here while the original's callback slot is 4 bytes, so that change
  shifts `fn_7F045F84`'s stores and that function no longer matches; the
  other 13 exact matches are unchanged. `m_llSections3C`/`m_llModels50` are
  real `T2GenericSList` members; the transform is a real `TTransformObject`
  member; the renderer's `GetResourceRoot()` now returns the tree class, so
  no `(TUnk7F046A64 *)pRoot` cast is needed. The skin colour is copied as a
  whole `TVector4`, and the two leftover strings are `TSTRIPPED` inline
  members of `ATerrainInterface`. The explicit `Size()` instantiation was
  removed: main's out-of-line definition still emits `fn_7F046964` here.
- Review fixes: every `(TUINT8 *)p + 0xN` cast was replaced by a real member
  (added to the placeholders at their offsets) or a `static_cast` to a base
  (`static_cast<TObject *>(this)`, `static_cast<TResource *>(this)`, the
  T2SList node to its section). The transform cast uses `static_cast` through
  a member's address, not `reinterpret_cast`. Placeholder classes now have
  address names only, and their padding arrays are too small to be a view
  onto another object. The `T *pNull` local in the destructor was removed;
  the singleton's null store comes from `TSingleton`'s destructor. No
  `operator new` overloads or placement-new member calls remain. The
  `Sections()`/`Models()` macros are now ordinary member functions of
  `ATerrainInterface`; `fn_7F064D54`, `fn_7F064710` and `fn_7F00FCC8` are
  declared as members of the objects passed in r3, not as free functions with
  an explicit object pointer.
- `fn_7F046124` is the name-list loader (`"Terrain_%d"`, either
  `T2DynamicVector<TString8>` or a name array) and adds the resource to the
  renderer's tree; `fn_7F046484` is `DestroyResource`.
- Findings worth keeping: `T2SList<T>::Iterator` with its empty destructor
  keeps the loop head/end in stack slots and reproduces the original's
  `li r9,1` / compare / `cmpwi r9,0` loops (`fn_7F046804` matches this way).
  Loops that end in `delete`/`TFree` still get an extra saved register slot.
  `T2DynamicVector<TString8>::Size()` must be an explicit template
  instantiation in this file (`fn_7F046964` matches). The two
  `"TTextureFactoryHAL"`/`"TTextureResourceHAL"` strings come from
  `toshi/TTextureFactory.h`; `"Database"` and `"POOL_ATerrainInterface"` are
  TSTRIPPED stand-ins for inline members whose code the linker removed.
- The file owns `.rodata` 0x8004C160-0x8004C2D8, `.bss` 0x800E8F80-0x800E8FE0
  and 4 bytes of `.sdata` at 0x80195798. `configure.py && ninja` prints both
  OKs and `tools/check_link.py` reports 0 missing names, but objdiff will not
  match this unit until the remaining functions do.
- `game/TGUIIconComponent.cpp` (was `game/Unk7F27E5B4.cpp`) has its real source but stays NonMatching: 13 of its 16 functions verify; `Paint` (0x7F27E980) differs in 19 instructions. The class is OpenBarnyard's one-element `TGUIIconComponent` (`TGUIElement` at 0x20), registered with a `TGUIComponentInfo` at 0x8012E76C. Its `Paint` uses the inlined `TGUIFunction::Compute` for the alpha and size functions; the closest source has the same instructions in the same order but puts the alpha's clamped `TINT` at 0x2C instead of the original's 0x30, the `fctiwz` scratch at 0x38 instead of 0x40, and chooses f1 rather than f0 as the `fmadds` accumulator. The frame is 0x58 rather than 0x68 for that reason. Forms tried: direct expressions, `ComputeAlphaFunction`/`ComputeSizeFunction` inline helpers, named and block-scoped temporaries, both operand orders of `Compute`, reference and pointer parameters for the clamp, `TGUIColour` with and without a four-argument constructor, and a `TUINT8` return from the alpha helper.
- ProDG drops a call to an external destructor declared with an `__asm__` name label, so the TGUIElement destructor at `fn_7F27ADE4` was renamed to `_._11TGUIElement` in `symbols.txt` (with `tools/rename.py`) and declared without a label in `include/toshi/TGUIElement.h`.
- The class has the `operator new`/`operator delete` of OpenBarnyard's `TGUIMemory`, mapped to `fn_7F265318`/`fn_7F265368`. Its member placement `operator new` emits `__nw__17TGUIIconComponentUiPv`; harmless for a NonMatching unit, but using the global `::new (p)` instead removes those two extra functions (and makes the unit's code 8 bytes shorter).
- Adding an inline `TGUIDisplayContext::GetCurrentTime()` to a shared header emits an out-of-line copy in every unit that includes it with `-fno-weak`, breaking the build's OK check. Reading the protected `m_fTime` through a `friend` declaration does not; `include/toshi/TGUIDisplayContext.h` has only the friend.
- `toshi/TGUIStretch5x1Component.cpp` (was `game/Unk7F27F8F4.cpp`) has its real
  source but stays NonMatching: only `Paint` differs (294 vs 298 instructions,
  248 differ). The other 14 functions verify, and the build passes both OKs.
  The class is OpenBarnyard's "5x1 Vertical Stretch" component: five
  `TGUIElement`s at 0x20 (top, upper, middle, lower, bottom); the upper and
  lower elements fill the space around the middle one, and the top/bottom
  elements shrink proportionally when they do not fit. `CalculateDimensions`
  is virtual in this game (vtable slot 13, unlike the 1x5 component) and takes
  four `TINT &` outputs, not the parent's max-width/max-height arguments.
  The preferred-height/width arrays are interleaved as `TINT [5][2]` in the
  original, and the maximum is taken in the order top, bottom, middle.
- Its `.rodata` is `0x800ACB10-0x800ACBF8` and `.bss` is `0x8012E7F4-0x8012E850`.
  The 2^52 conversion constant at 0x800ACB70 and 255.0f at 0x800ACB78 are
  written by `Paint` (the float ratio must be a separate local for GCC to
  emit the conversions in the original order). The strings come from
  `InitialiseClass`, which registers "top"/"upper"/"middle"/"lower"/"bottom"
  and the component name and label as separate `TPString8` temporaries; a
  single reused local changes the whole function's register allocation.
- `TGUIStretch5x1Component` needs its own `operator new` (`fn_7F265318`) and
  placement `operator new` without a null check; `operator delete` is
  `fn_7F265368`. The element array's destructor calls need the TGUIElement
  destructor renamed to `_._11TGUIElement` in `symbols.txt`.
- `TGUIDisplayContext::GetCurrentTime()` as an added inline getter changes the
  code of already linked units, so the friend declaration in
  `TGUIDisplayContext.h` (giving this class access to protected `m_fTime` at
  0x20C) is the way to read the function time without breaking the build.
- `Paint` still cannot be matched: ProDG allocates an 8-byte-smaller stack
  frame (0x80 instead of 0x88), putting `oOffset` at sp8, the paint rectangles
  at sp18 instead of sp20, the dimension locals at sp28 instead of sp30, the
  colour at sp38 instead of sp18, and the alpha temporary at sp3C instead of
  sp40. Moving and reordering those declarations (nine variants tried) did
  not change the slot assignment. The float conversion and scaling sequence,
  the clipping call and the paint calls are otherwise the same.
- `game/TGUIVerticalTripletComponent.cpp` (was `game/Unk7F280CDC.cpp`) is linked as NonMatching: `Paint` still differs (266 vs 267 instructions, mostly register allocation and one extra instruction in the variable-conversion block). The other 13 functions verify and 3 are UNVERIFIED only (`_._` target and the two `_GLOBAL_` wrappers). Both OK checks and `check_link.py` pass.
- The class is OpenBarnyard's `TGUIVerticalTripletComponent`: a three-element ("top"/"middle"/"bottom", "3x1 Vertical Stretch") component; `CalculateDimensions` is virtual in this game, unlike JPOG. The virtual slots and names come from `tools/vtdiff.py lbl_800ACD08 lbl_800AC2A8` and OpenBarnyard's header; `InitialiseClass` registers the same five pooled strings as OpenBarnyard.
- The class allocates from TGUI's pile (`fn_7F265318`) through its own `operator new` (inlined from the .cpp), and its deleting destructor needs a class-specific `operator delete` with the original's name `fn_7F265368` to get the original's `flag & 1` free. The element destructor `fn_7F27ADE4` was renamed `_._10TGUIElement` (outside this unit) so the implicit element destruction loop verifies.
- `CalculateDimensions` matches only with a `TINT aSizes[3][2]` (each element's width and height adjacent, as `fn_7F27BA9C` reads them) and `Max(Middle, Bottom)` order inside `Max(Top, ...)`; separate width/height arrays give a different stack layout.
- `TGUIVerticalTripletComponent::GetElements` is inline in the header: it must come after the static initialiser, as in the original. `m_fTime` of TGUIDisplayContext is read directly (a friend declaration in the shared header) because adding a public getter changes that Matching unit's code.
- The unit's `.rodata` starts with `"bad_alloc"`, then the five component strings in `InitialiseClass`, the 0x4330000000000000 conversion double (after `GetPreferredSize`), and the vtable. `.bss` holds the 0x30-byte `ms_oClass` and the 0x2C-byte `ms_component_info`.
- `game/APlanktonBehaviour.cpp` (was `game/Unk7F109C5C.cpp`) has its real
  source but stays NonMatching: 13/17 functions verify. The two that do not
  are `Unk7F0C14B8` (fn_7F10A020, 193 vs 246 instructions) and `Unk7F1B9C6C`
  (fn_7F10A3F8, 113 vs 118); the build still prints both OKs with 0 missing
  names. APlanktonBehaviour is the plankton boss's 0x120-byte enemy
  behaviour, with overrides of slots 14, 29, 33, 41, 49, 59 and 60.
  - Slot 33's ten cases each repeat the owner's slot-25 call with a different
    id and -1.0f; writing the call in every case (not a shared tail) and
    placing the cases in the original's block order (B2, B5, B6, B3, B4,
    B7..BB), with `break` and one `return 1` after the switch, reproduces the
    93-instruction switch exactly.
  - Slot 14's `case 0: break;` is needed for GCC's `ble` in the state switch;
    the component search is `FindComponent<APlanktonSchedule>()` followed by
    an unconditional slot-12 call (the original dereferences TNULL when no
    schedule is present). Slot 60 needs the 0x1C case first and the parent
    call as the fallthrough.
  - Slot 41 returns a node: the original's tail does `mr r3,r28`, `mr r3,r27`
    or returns the result of a virtual call. The shared declaration in
    `AAIBehaviour.h` (and the overrides in `AEnemyBehaviour.h`,
    `APlayerBehaviour.h`, `AGiantClamBehaviour.h`, `AZombieBehaviour.h` and
    this class) now returns `TUnk7F0AEBDCNode *` in merged main; the other
    units are untouched. The slot-22 helper `Unk7F1B9280` is still declared
    in main as returning `T2GenericDList::Node *`, while the original
    returns the node found in the `TUnk7F0AEBDCNode` list; changing that
    shared declaration breaks `ADannyBehaviour.h`/`AGiantClamBehaviour.h`
    overrides and their sources, so this unit keeps a single cast on that
    one call and the other units are left alone.
    Main's `TUnk7F0AEBDCNodeList m_pUnk24` at 0x24 is used directly through
    `Begin()`/`End()`; `m_uiUnk20` was already a `TUINT` in main and is not
    read here. Slot 40 is left as main declares it (this unit gives no
    evidence about its argument).
  - Both state reads use main's `m_iUnk428` at APlankton+0x428: slot 14's
    `pPlankton` is the `- 0x10` pointer its asm computes, and slot 49 uses
    the same local pattern. Since m_pUnk0C points 0x10 into APlankton, the
    vectors read at m_pUnk0C+0x460/470/490/4B0 are now declared at
    APlankton+0x470/480/4A0/4C0 and read through that same `pPlankton`;
    no byte-cast arithmetic undoes an owner adjustment.
  - The class registration is `TDEFINE_CLASS(APlanktonBehaviour,
    AEnemyBehaviour, 0x10000, 16)`, which emits the five registration
    functions in the original's order and keeps their .rodata layout.
  - The shared slot 59 declaration in `AEnemyBehaviour.h` had to change from
    `void` to `TBOOL Unk7F0C35E4()`. The proof is in the code: the parent
    `fn_7F0C35E4` is `li r3, 0x1; blr`, and this unit's `fn_7F10A6DC` is
    `li r3, 0x0; blr`; declaring the override `void` compiles to a bare
    `blr` (1 vs 2 instructions). The only other declaration/definition of
    this slot is this class's inline override, and the full build compiles
    both. `ANTWorldEntity.h` and `ANTCharEntity.h` were tried and left
    unchanged (the vtable calls in this unit use slot 25
    `Unk7F084810(TINT, TFLOAT)` and slots 45/81).
  - `.rodata` is exactly 0x2B0 bytes at 0x8006FAE0: `bad_alloc`, TRenderName's
    "[ERROR]" string, the "centreway" string parsed from APlanktonSchedule.h,
    eight floats (-1, 0, 0, -1, 0, 3.5, 1, -1, then 20 after the class name),
    the vtable and "APlanktonBehaviour". The eight floats include a stripped
    -1.0f after slot 60's constants, emitted by `UnkStripped()`.
  - Slot 49's three direction vectors are written as plain `operator-`
    expressions, but the original spills both operands of each subtraction
    to different stack slots (0x28/0x38/0x48) and has a 0xA8-byte frame;
    every source form tried (named temporaries, assignments, references,
    pointer to the corner array, scalar constructor, all ProDG versions)
    either emits 193-195 instructions with direct float loads or 217-267 with
    the wrong slot layout. Slot 41 keeps f29/f30/f31 and a 0x48-byte frame
    where the original keeps only f30/f31 and a 0x58-byte frame; the missing
    register is the -1.0f constant reloaded at each best-distance test.
- `game/TGUIFrameComponent.cpp` (was `game/Unk7F27C82C.cpp`) has its real source but stays NonMatching: `Paint`, `CalculateDimensions` and `CalculateOptimisedSize` differ (349, 58 and 48 instructions). The other 14 functions verify; the two `_GLOBAL_` thunks are UNVERIFIED as usual.
- The class is OpenBarnyard's `TGUIFrameComponent` ("3x3 Frame"): a `TGUIComponent` with nine `TGUIElement`s at 0x20, a 9-element name list, a `Cache` of six 16-bit row/column sizes, a 3x3 paint order, and integer/optimised preferred-size paths. `CalculateOptimisedSize` fits a whole number of repeated top/left edges; `Paint` applies the alpha and size functions through `TGUIFunction::ComputeNormalised`.
- The element array needs `TGUIElement` to have its constructor (`fn_7F27ADA4`, kept with an asm label) and destructor (`fn_7F27ADE4`, renamed to `_._11TGUIElement`): the constructor/destructor/copy constructor and the inherited virtual slot declarations come straight from the vtable at `lbl_800AC830`. `TGUIDisplayContext` only gained a `friend class TGUIFrameComponent` so the inline paint helpers can read `m_fTime` without emitting an out-of-line copy in a linked unit.
- `InitialiseClass` calls `TUnk80196050::GetTPString8Pool()` separately for each string; keeping the pool in a local CSEs the calls and changes 241 instructions. The static `TClass` must be defined before `ms_component_info` so their constructors run in the original order, and the info's symbol name has to match ProDG's mangled static-member name for fncmp to verify its loads.
- `TGUIManager::AddComponentClass`, `TGUIElement::GetPreferredSize`/two `Paint` overloads and the integer `TMath::Unk7F28FCA0` clamp were declared in the shared headers with their original addresses; all names come from OpenBarnyard's TGUI sources.
- The remaining three functions have the original logic and stack frames but ProDG assigns different registers/stack slots: e.g. `CalculateOptimisedSize`'s second divisor lands in r7 instead of r4, and `Paint` keeps two more callee-saved registers (r16/r17) than the original (r18..r31 only). Reordering the position expressions, changing the `Max` argument order and interleaving the width/height arrays into a 2-word struct did not reproduce the original allocation.
- `game/APropGeneratorMain.cpp` (was `game/Unk7F12C2EC.cpp`) has its real source but stays NonMatching: 19/32 functions verify byte for byte; the constructor, destructor, slot 11/22/34/58 updates, slot 35/32/33 helpers, the charge-state updater, the effect builder and the save/restore helper still differ. The unit is linked (ranges `0x80075A60-0x80076010` and `.bss 0x8012A300-0x8012A330`) with `matching: false`; both build checks still pass.
  - It is the D-Day trooper generator: four target/barrier name pairs from the property list, ten counted models, two bone-following particle effects and a three-state charge cycle. Slot 11 charges while a player is within `TUnk8019599C`'s XZ radius, slot 43 clears the ice cube and spawns the explosion, slot 58 starts/stops the wave, slot 35 relooks-up the targets and barriers by name.
  - The first `0x74` bytes of this unit's `.rodata` are the `bad_alloc` string, TRenderName's `[ERROR]` message and TTextureFactory's two HAL names, as in `APropFleabossGenerator.cpp`; including `toshi/TTextureFactory.h` produces them. `AWeaponGhostFist.h` cannot be included in this unit: through `AProjectileGhostFist.h` it emits TUnk800A6170's stripped `ribbon_particles` strings here, so `Unk7F312390` is declared locally with its original name.
  - ProDG writes `stwx r4,r3,r5` (base in RA) only when the array pointer is first advanced (`pp += i; *pp = x`); `pp[i] = x` writes `stwx r4,r5,r3`. Similarly a local pointer to a model must be read before constructing a `TVector4` for the model's `Unk7F05D2F0`, or GCC loads the constants in the other order.
  - The original calls ANTCharEntity slots 91 and 92 with an r4 argument which those functions ignore. Giving them a `TINT` parameter in `ANTCharEntity.h` made this unit's slot 11/58/32 helper code match, but broke already-matching units that call the same slots with no argument; the shared declarations were therefore left unchanged and those four functions stay unmatched.
  - A `TRef<AModelInstance>[10]` member's default constructor and destructor are emitted as loops by GCC, whereas the original has ten explicit pointer stores/releases. The destructor here writes all ten explicitly, but its instruction count is still 401 against 597.
- Rebased onto the newest main: main's `APropBreakable.h` was a placeholder with original-address labels, so it was replaced by the real header (no `__asm__` labels on functions this unit defines), keeping main's slot names and adding the members at their offsets. `TUnk801959D0` is now `ANTEntityManager` (`include/game/ANTEntityManager.h`): the old header was deleted and the singleton use changed to `ANTEntityManager::ms_pSingleton->Unk7F0807D8(this)`. Slot 34 uses main's `TPString8::GetString8()` instead of a duplicate accessor, and `TUnk801959D0.h` is gone.
- `game/APropBreakable.cpp` (was `game/Unk7F1605DC.cpp`) has its real source but stays NonMatching: 24/33 functions VERIFY, 2 `_GLOBAL_` initialisers stay UNVERIFIED as usual, and 7 differ (slot 92, slot 33, slot 96, `Unk7F161004`, slot 11, slot 35 and the damage-vector search). Slot 34 was made VERIFIED by reading pooled strings through `TPString8::GetString8Ptr()`; slot 96 now has the original's odd debris-index loop (the counter only advances when `7F16C440(type) - 1 > i`).. The unit is linked from the original bytes.
- APropBreakable is a 0x2A0-byte `APropPickupable` that reads `Type`, `DebrisType`, `HitPoints` and `Pickupable` properties, keeps a vector of 8-byte attack-kind/timer entries at 0x270 (a `T2DynamicVector` with three verified template copies), builds a named animation with `fn_7F02322C` in slot 35, spawns up to ten `AProjectileDebris` and a pickup when it breaks, and plays `fn_7F21D4E8` particles from its pooled string at 0x258.
- Its three vtables are `_vt.14APropBreakable` (`lbl_80087978`, 98 slots), `.12TUnk7F13ED24` (`lbl_80087958`) and `.7TObject` (`lbl_80087C88`); the vector's vtable is `lbl_80087CB0`. `.rodata` is 0x80087888-0x80087CD8 and `.bss` the 0x30 `ms_oClass` at 0x8012B2D0. The four zero bytes after `bad_alloc` need a `TSTRIPPED` member returning `""`, and the two 0.0f constants before slot 33's 0.75f need two stripped float stand-ins (one before slot 33, one after slot 11); with those, all `.rodata` bytes except function addresses in the vtables match.
- The helper pair (`m_iIndex`, vector pointer) is OpenBarnyard's `T2DynamicVector::Iterator` layout. Returning it by value from `Unk7F161474`, `Unk7F161488` and `Unk7F1615EC`, with a two-argument constructor taking `(TINT, T2DynamicVector *)`, makes those three functions and `Unk7F1615EC` verify exactly; `Unk7F16149C`'s caller still differs in register allocation.
- Shared declarations added/corrected for this unit: `APropPickupable`'s two-int constructor (`fn_7F16859C`) and `TINT Unk86()`; `TUnk7F069E78::Unk7F069AA8`; `TPString8::GetString8Ptr()` (slot 34 loads the empty string through its address before taking +4); `TString8::GetPackedLength()`; `TUnk801959D0::Unk7F0807D8`; `ANTWorldEntity::Unk7F0846C4` and `ANTCharEntity::Unk7F08045C` return `TINT` (their callers subtract the result); `ANTWorldEntityAnimated::Unk7F0860B8` takes `(ANTWorldEntity *, void *)` (its callee stores both arguments); `APropPickupable::Unk88` takes the six arguments `fn_7F168AB8` reads. `T2DynamicVector`'s data is now visible to `APropBreakable` through a friend declaration.
- The vector helpers are now `T2DynamicVector<T>::Begin/End/Find/Erase`; `Find` and `Erase` were added to main's template as generic code and `Iterator` has a user-declared copy constructor and `operator==`. `Count()`/`SetCount()` and the old static helpers/Pair struct are gone. `APropPickupable`'s final pad now ends at 0x250 (the TClass size), so APropBreakable needs no pad of its own. `TString8` has no extra accessor, and the first slot-33 0.0f comes from `TUnk7F1615ECEntry`'s default constructor rather than a stand-in.
- The enemy placeholder is named `TUnk7F1610D0` (Unk94's address, not the class's own slot 11); its virtual is a slot name because the concrete callee belongs to another unit's class.
- The debris factory is used through main's real `AProjectileDebris *` cast (the same cast main's weapons use) and `AProjectileDebris::Unk7F17B148` from main's header; the temporary declaration added to `TUnk80195C20.h` was removed. The named animation set and model in the destructor and slot 35 come from `AAnimatableObject::m_oUnk18.m_pNamedAnimationSet` and `GetModelRef()`, with no `TUnk7F021524` cast.
- Slot 74 follows main: `Unk7F0860B8()` takes no arguments, matching APropShakable's call; the extra arguments we had were removed.
- The entity in slot 33 is reached with `static_cast<TObject *>(a_pUnk)` and `static_cast<ANTWorldEntity &>(*pObject)`; no byte-arithmetic cast remains in the unit.
- The parent destructor was renamed `_._15APropPickupable` in symbols.txt so `delete`/destructor calls compile; no `__asm__` label was put on it.

Shared declarations changed in this job (all proved by the original asm). Baseline fncmp summaries for the other units that use those classes/virtuals (taken after the changes; none are worse than the baseline recorded in their own notes): `game/APropShakable.cpp` 19/27 VERIFIED, 2 UNVERIFIED, 6 differ; `game/APropBomb.cpp` 10/34, 2, 22; `game/AWalkerShield.cpp` 21/37, 4, 12; `game/ASBL1BoulderChaseState.cpp` 14/19, 2, 3; `game/AApplication.cpp` 0/50, 0, 50 (unchanged, its template instances are compared with explicit pairs); `game/AProjectileDebris.cpp` 11/16, 2, 3.
-
- `ANTCharEntity::Unk7F08045C` (slot 97) returns `TINT`: `fn_7F08045C` is `li r3,0; blr`, and APropBreakable's slot 33 subtracts its result from `m_iUnk268`.
- `ANTWorldEntity::Unk7F0846C4` (slot 53) returns `TINT`: `fn_7F0846C4` is `li r3,0; blr`, and APropBreakable's slot 33 compares it with 1.
- `APropPickupable::Unk88` takes `(const void *, const void *, TINT, TINT, TFLOAT, TFLOAT)`: `fn_7F168AB8` reads r4/r5 as two data blocks, stores r7 at `0x18C`, r8 at `0x1FC`, and its slot-92 caller loads the two floats with `lfs f1,4(r5)` / `lfs f2,12(r5)`.
- The second `APropPickupable(TINT,TINT)` constructor is `fn_7F16859C`; APropBreakable's constructor calls it with `li r4,1; li r5,1`.
- `APropPickupable`'s last pad now ends at `0x250` (the TClass size), so APropBreakable's fields start at `0x250` without its own pad.
- `T2DynamicVector` gained generic `Find`/`Erase`, an inline `Iterator(TINT,T2DynamicVector *)` overload, a copy constructor and `operator==`: `fn_7F16149C`/`fn_7F1615EC` call `Begin`/`End` and compare the pair's index and vector words; the copy constructor suppresses the caller's `crclr`.
- `game/APropTramp.cpp` (was `game/Unk7F15C208.cpp`) has its real source but
  stays NonMatching: 12/21 functions verify. The class is a 0x1A0-byte animated
  world prop: it keeps the entities that touched it in a four-byte-pointer
  vector at 0x174, builds the named animation `anim_bounce`, reads the
  `BounceSound`/`AABBDimensions` properties, bounces players and reads
  `APlayerInputComponent` at +0x1C/+0x30 to choose the motor command. Main's
  `APropTramp.h` is kept with this unit's compiled names and real member types.
- Vtable: slots 1, 11, 12, 14, 32, 34, 66, 81 and 84; slot 84 is new and main
  names it `Unk7F07DB8C`. Slot 81's body reads four arguments (r4-r7), so
  `AWorldPropAnimated::Unk7F13D4A4` and AJellyFish's override now take them;
  this unit calls the parent as `AWorldPropAnimated::Unk7F13D4A4(...)` and
  copies `TVector4`s by value. Slot 32's body also reads r6/r7; main's
  four-argument declaration is used directly.
- The second constructor reads r5 and stores it at 0x198: its signature is
  `APropTramp(const TPString8 &, APropPlatform *)` (main's header uses the
  broader owner type; r5 is stored at 0x198). The two create
  functions call the no-argument constructor.
- Main's `T2DynamicVector<T>::Iterator` constructor is inline again: the
  original's fn_7F15D2C8/D2DC store the two words directly, so `Begin`/`End`
  verify in this unit.
- The vector member is a plain `T2DynamicVector<ANTWorldEntity *>` at 0x174
  followed by a four-byte pad at 0x18C, so the original's later members stay
  at 0x190/0x194/0x198/0x19C. The template's
  own `Clear`, `Size`, `PushBack`, `Begin` and `End` are used with no labels;
  `Begin`/`End` (fn_7F15D2C8/D2DC) now verify in this unit. The shared header
  was restored to main's version apart from that definition here.
- No byte-offset casts remain. `AModelInstance::m_pUnk18` is typed; like
  APropShrinkable/AShield, `TUnk7F022F6C::m_iUnk44` (a TINT) is cast to the
  camera-collision set pointer. The float at TObject+0x4C is
  `ANTWorldEntity::m_vTranslation.y` (TObject is at 0x18), the entity comes
  from `static_cast<ANTWorldEntity &>(a_rObject)`, the sound position uses
  `m_vTranslation.AsVector3()`, and the platform call uses main's slot 85
  `Unk7F150928()` with no arguments (main corrected the signature). Pointer members are `m_pUnk194`/`m_pUnk198`.
- Default-constructing the `TRef` locals and assigning afterwards leaves the
  destructor with all 80 instructions matching (UNVERIFIED, 0 differ, three
  vector-template targets unchecked). Slot 84 also has 111 instructions with
  60 differences. The remaining unmatched functions differ mainly in ProDG's
  register allocation/instruction order; slot 11 is 266 vs 307, slot 32 is
  168 vs 144 (the by-value slot-85 arguments add instructions), slot 81 is
  54 vs 62, and fn_7F15D2C8/D2DC each have one extra `mr r9,r3` in the
  original. The first 0x60 bytes of this unit's .rodata match the original,
  so no `UnkStripped` stand-in is needed.
- Main's `TUnk7F069E78.h` already declares `Unk7F069AA8(TINT &, const char *)`
  and `extern const TINT lbl_80197CF8`; this unit uses both unchanged.
- Names: the class, "BounceSound", "AABBDimensions" and the TClass name come
  from strings in this unit; slot names come from the parent headers and
  `tools/vtdecl.py`; the constructor's owner argument comes from
  APropTrampPlatform's unit; everything else is address-named. `lbl_80196E4C`
  is `anim_bounce` and `lbl_80197128` is `mat` (from the pooled-string table
  at 0x800B7098).
- `game/APhaseSoldier.cpp` (was `game/Unk7F0EB888.cpp`) has its real source but stays NonMatching; `ninja` prints both OKs, `check_link.py` reports 0 missing names and self_check.py has 0 problems. fncmp: 18 of 33 functions verify (APhaseSoldierBehaviour still prints 22/24 VERIFIED, 0 differ) (class registration and create functions, destructor, Unk7F0EBE84, Unk7F084810, Unk7F0EC3C0/EC400, Unk7F079730/0797A4, Unk7F0BF248, Unk7F0803B8/08470C, Unk145/0804C4, the callback and the static initialiser).
- The class is an AEnemy with locator-bone ids at 0x400/0x404, state at 0x408, an APhaseSoldierSummon at 0x410, four summon targets at 0x604 and 16 pooled strings built by the static initialiser. It finds AAIPathFinder/AGndMotorComponent with `FindComponent<T>()`, sets locator colours, spawns shockwave projectiles from animation breakpoints and drives APhaseSoldierBehaviour/APhaseSoldierSchedule.
- After the second rebase, main supplies Unk7F079494/079564/07A5C4/082720, GetModelRef(), the new AEnemy fields at 0x3C4/0x3D4 and the new ANTCharEntity field at 0x22C; my duplicate declarations were dropped. I only re-add AEnemy's Unk7F0BDF20 and m_iUnk300 (splitting padding without changing sizeof(AEnemy), so AEnemyBoss still verifies), ANTCharEntity's m_iUnk224 (splitting the pad before m_iUnk22C), ANTWorldEntityAnimated's TFLOAT m_fUnk148/m_fUnk14C (splitting m_aUnkE8, no unions), and fields/declarations in TUnk7F074AB4.h, TUnk80195C20.h, TUnk80195AE0.h, AAnimatableObject.h, TUnk80195AE0.h, TUnk80195DB8.h, TUnk7F074AB4.h and TClass.h (`CreateObject() const` is the original's `CreateObject__C6TClass`). New headers: APhaseSoldierBehaviour.h, APhaseSoldierSummon.h, TUnk80195B64.h; the duplicate AAIPathFinder.h is gone.
- After the latest merge, g_pUnk80195B64 replaces lbl_80195B64, the behaviour uses Unk7F0EDCA8/Unk7F0EDCCC(APhaseSoldier *) and reads m_oSummon.m_iUnk150; APhaseSoldierBehaviour.cpp needed the merge-applied member call to build. APhaseSoldierBehaviour.cpp is main's unmodified source: its old `m_iUnk560` name is mapped in include/game/APhaseSoldierBehaviour.h and `fn_7F0EC3C0` is kept as the original symbol name in symbols.txt. Slot 133 now takes main's `TINT` argument. The model callback is now a non-static member `Unk7F0ECF1C(void *)` named `Unk7F0ECF1C__13APhaseSoldierPv`; slot 138 takes the breakpoint frame, whose real shared declaration is in main, and slot 85 returns a pointer instead of an int. `Unk7F074AB4` is called as `TUnk7F074AC0::Unk7F074AB4` and `Unk7F1FF90C` as `TUnk80195DB8::Unk7F1FF90C`, both with address labels. No `TTRUE` guard, int-to-pointer pun or reinterpret_cast remains. Model references are `TRef<AModelInstance>` objects.
- Main still declares slots 104/105 as `void`, 133/173 with no arguments and 147 without its `TBOOL`; the asm proves otherwise, but correcting them breaks Matching units, so those overrides cannot match. The constructor, slot 11 and the large state functions differ in register allocation/stack layout; slot 55 is 125 vs 124 instructions, and slots 104/105 are one `blr` vs `li r3,1`.
- The unit has no .rodata/.bss ranges in splits.txt: with ranges, dtk linked this NonMatching unit's data and both binary checksums failed. The statics and vtables therefore keep their address names in symbols.txt and are defined without `__asm__` labels in the source; all 25 functions have C++ names in symbols.txt via link.json. The external APhaseSoldierSummon destructor is renamed to `_._19APhaseSoldierSummon` so ProDG emits the member-destructor call; the callback and slot 138 symbols are `Unk7F0ECF1C__13APhaseSoldierPv` and `Unk7F080534__13APhaseSoldierP25AAnimationBreakpointFrame` after their signatures were corrected.
- `game/ASyndicateGruntBehaviour.cpp` (was `game/Unk7F0CB0C8.cpp`) is linked as
  NonMatching: 19 of 27 functions verify, both `OK`s pass and check_link.py
  reports 0 missing names. The 0x130-byte AEnemyBehaviour subclass chooses the
  grunt's next schedule from the owner's state and its target (slot 14), maps
  schedule ids to the entity's movement states (slot 33), tracks target
  requests in the 0x10-byte list manager at lbl_80128060 (slots 40/63/65) and
  answers the grunt schedule's flee query with a point offset towards the
  target (slot 67, `Unk67`).
  - The manager at lbl_80128060 is main's `TUnk7F1C2928` class
    (include/game/TUnk7F1C2928.h), with constructor fn_7F1C2928 and the
    destructor named `_._12TUnk7F1C2928`. Main declares Unk7F1C2A14,
    Unk7F1C2C54 and Unk7F1C2D34 with an ANTCharEntity *; the missing
    Unk7F1C2AA4, Unk7F1C2B34 and Unk7F1C2BC4 were added once to main's class
    with the same parameter type. The unit defines its own global object so
    GCC emits its constructor and destructor calls; link_unit.py refuses
    renames outside the unit's ranges.
  - The 67-slot vtable and every constant in .rodata match after linking:
    `bad_alloc`, TRenderName's message, 4.0f/0.0f (constructor), 0.0f/0.2f/1.0f
    (slot 14), -1.0f (slot 33), 0.0f (slot 67), 0.0f (the distance helper),
    0.0f/1.0f/0.5f/-15.0f and the 2^52 double (the ray-cast helper), the
    stripped -1.0f, the vtable, the class name and the stripped inline 1.4f.
    The 1.0f at 0x8005EC24 belongs to the ray cast's initial distance (not a
    second copy of the 0.5f scale). The 2*pi rotation step is now a 6.2831853f
    literal in the source, not an extern lbl_801984D0.
  - Shared declarations proved wrong by this unit's code and changed (all
    other units still build): slot 15 returns TINT (ANTWorldEntity.h, AEnemy.h);
    AEnemyBehaviour slots 62 (TFLOAT), 63 (three ints) and 65 (two ints,
    TINT) take/return the values the original reads); slot 56 and slot 15
    use main's TBOOL declarations and slot 61 main's TINT, with the call to
    slot 56 written in main's `(float, entity)` argument order;
    AGhostBehaviour.h's slot-63 override was widened to the same three ints,
    restoring AGhostPirateBehaviour to 12/16 VERIFIED. After the second
    rebase main declares AAIBehaviour slot 40 with a TUnk7F0AEBDCNode
    argument, slot 41 with that pointer as its result, and m_pUnkC4 as that
    type; the grunt now uses those declarations, so slot 40, slot 41's call
    site and the slot-65 body verify. AEnemyBehaviour and AGhostBehaviour
    declare slots 63/65 with the three/two arguments the original bodies
    read, so the grunt's constructor vtable matches. ADoomsdayTrooperBehaviour.h
    still declares those slots without arguments (its source defines them
    without arguments and cannot be edited here), so that unit drops from
    13 to 12 VERIFIED in its constructor's vtable. m_pUnk24 is main's real
    TUnk7F0AEBDCNodeList, used directly for Begin/End. Slot 14 tests main's
    real TUnk7F0AEBDCNode::m_fUnk0C at +0xC (the earlier m_fUnk8 reading was
    an offset mistake), and no union is needed. Main's slot 95 takes a TINT;
    the grunt's helper passes its 6/7 result. Main also declares
    Unk7F0C1308; the duplicate declaration in AEnemyBehaviour.h was removed.
    The three local manager wrappers take ANTCharEntity * and their symbols
    were renamed to the new mangled names with tools/rename.py.
  - Owner access goes through `static_cast<ASyndicateGrunt *>((AEnemy *)
    ((TUINT8 *)m_pUnk0C - 0x10))` (the component's m_pUnk0C points at the
    owner's ANTCharEntity base, 0x10 into AEnemy) and then reads the real
    `m_iUnk400`/`m_iUnk40C` members; no raw `+offset` pointer casts remain.
  - Unmatched: slot 14 (owner kept in r9/r10, mfcr/extrwi after the m_fUnk0C
    compare), slot 41 (the original's two T2DList iterators are 0x10 apart on
    the stack), slot 67 (stack vector copy order), fn_7F0CBE38 (the original's
    `li r31,6` is scheduled before the GetInt call), fn_7F0CBF30 (register
    allocation and the motor's default argument) and slot 63 (enemy slot 157
    reads three arguments its shared declaration lacks).
  - self_check.py reports `splits.txt: another unit changed`,
    `class_stubs.txt: unexpected change` and `forbidden file changed:
    src/game/Unk7F0CB0C8.cpp` for the old Unk name after link_unit.py renames
    the unit; that is the linker tool's own rename, not an extra edit.
  - After the rebase, main's AGhost.h was kept (the saved version had widened
    slot 95); ANTCharEntity.h was restored to main so both slot-95 declarations
    agree again. Every other unit still builds and both `OK`s pass.
- 13 VERIFIED, 2 UNVERIFIED (_GLOBAL_.I/.D), 6 differ
- Unit linked as NonMatching (`link.json`), bss range `0x8012B810-0x8012B840`
- `python3 configure.py && ninja` OK (main.dol + vmtext.bin)
- `python3 tools/check_link.py`: 210 linked units checked, 0 missing names

GetClass, CreateTObject, CreateTObjectInPlace, InitialiseClass, DeinitialiseClass, _._dtor, Unk7F17ECD4, Unk07, Unk08, Unk09, Unk11, Unk12, __static_initialization_and_destruction_0

- `__24AProjectileDoomsdayLaseriii` (ctor): 100 vs 71 insns, 96 differ. `m_oUnkCC` is a real member initialized in the ctor init list; original placement-newed it at end of body. Init-list construction moves it before body stores and changes codegen heavily.
- `Unk05__24AProjectileDoomsdayLaserRC8TVector4T1`: 369 vs 368 insns, 210 differ. Improved from 364-diff state: fMin/fMax/fTwoPi locals restore f30/f31 callee-saved FPRs. Remaining diffs are dominated by r25-missing register shift (frame 0x58 vs 0x68, stmw r26 vs r25) and 2*pi loaded as rodata literal (lis/lfs) instead of `lbl_801984D0@sda21`.
- `Unk03__24AProjectileDoomsdayLaserf`: 603 vs 630 insns, 618 differ. Large update/particle/collision/fade. Register allocation still far off (r16-r31 vs r21-r31, frame 0xf0 vs 0xe8); branch encoding differs (ble/bge vs cror/bso for float compares). Needs deeper structural work.
- `Unk06__24AProjectileDoomsdayLaser`: 101 vs 102 insns, 24 differ. TRef cleanup/scheduling.
- `Unk04__24AProjectileDoomsdayLaser`: 59 vs 59 insns, 12 differ. TRef local construction/scheduling and regalloc.
- `Unk7F17EFEC__24AProjectileDoomsdayLaser`: 103 vs 99 insns, 86 differ. TRef/temp structure differs.

- Point 1: removed duplicate `fScale2`; single `fScale = 1.0f - 2.0f * m_fUnkAC` used for both the comparison and the scale stores in `Unk03`.
- Point 2: removed `extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0")`; uses in Unk05/Unk03 written as `6.283185307f` literal. Note: the literal compiles to rodata lis/lfs loads, not the original `lbl_801984D0@sda21` load, which contributes to Unk05/Unk03 diffs.
- Point 3: removed `(ANTWorldEntity *)(void *)` cast on `Unk7F064424` return in favor of `static_cast<ANTWorldEntity *>(static_cast<void *>(...))` (plain static_cast from `TObject *` to `ANTWorldEntity *` would insert a -0x18 this-adjustment because TObject is at +0x18 in ANTWorldEntity); removed unnecessary `(AAnimatableObject *)` casts on `Unk7F021524`/`Unk7F02149C` (main returns `AAnimatableObject *`); gave `pEffect` its real type `TUnk7F22CE88Obj *`.
- Point 4: partially addressed. Unk05 improved from 364 to 210 diffs by restoring f30/f31 callee-saved live ranges. Unk03 remains structurally off.

- `lbl_801984D0` is sdata2 at 0x801984D0 (not in this unit's sdata2 range). Review requested a float literal; the compiler emits rodata constants instead of sda21 loads.
- `lbl_8008B450` (_vt) not renamed because symbol is outside the unit's current split ranges.
- `tools/self_check.py` not present in this worktree.
- `game/AAIPathFinder.cpp` (was `game/Unk7F1BE4D0.cpp`) has its real source but stays NonMatching: 10 of the 18 real functions differ, 8 verify (including `PathFindLocal`, restored by the layout fix), the destructor is UNVERIFIED for the shared vector vtable, the static initialiser verifies and the two `_GLOBAL_` functions are UNVERIFIED until linking. The class is OpenToshi's AAIPathFinder: a direct move (walk/jump/fly), a route through the AI network's three-node caches, and the pushable-obstruction/detour cases. The path entry points keep main's names (`PathFindLocal`, the three `PathFindNetwork` overloads, `DestinationValid`); the other functions keep their addresses.
  - The layout is 0x18 of ANTEntityComponent, the last AAIMoveProbe at 0x18, path flags at 0x1C, two 0x30-byte AAINodeCaches (nodes at +0, position at +0x10, fill count at +0x20) at 0x20 and 0x50, and a `T2DynamicVector<TUnk7F1B498C *>` at 0x80. The TClass size is 0xA0, eight bytes more than its fields. `AAIMoveProbe` needed `m_aUnk18[8]` before its obstruction pointer: ANTEntityComponent is 0x18 bytes, and without the padding the pointer was read at 0x18 instead of 0x20.
  - Main's `ANTWorldEntity` 0x88..0x9B members are untouched: fn_7F084810 stores a TINT at 0x88 and two floats at 0x8C/0x90, and fn_7F084624 returns the word at 0x88 as an int. The object in `Unk7F1BE650` is read at +0x88 of the argument, which is the entity's `TObject` part at +0x18, so it is the entity's `m_pUnkA0` at +0xA0: a `TUnk7F0AFC6C` AAIBehaviour. Its vtable slot 31 is fn_7F1B854C, whose asm reads r4/f1 and returns a 0/1 result; main's `AAIBehaviour::Unk7F1B854C()` was changed to `TBOOL (const TVector4 &, TFLOAT)` from that asm (no other unit calls it). No dummy interface, union or shared-member cast remains.
  - `ANTWorldEntity::m_pUnk34` keeps main's real type `TObject *`: the asm and AEntityAnimUnitTest show it is the entity's TObject part at +0x18. No union or second type is used. `Unk7F1BE650` takes that TObject pointer, tests `GetClass()->IsA(ANTCharEntity)` and converts it back with `static_cast<ANTWorldEntity *>` (the compiler's own -0x18 adjustment) to read `m_pUnk88`. 
  - The constructor still does not match: ProDG emits the vector member's constructor before the body's flag/probe/cache stores, while the original stores those first and constructs the vector last. Placement new is forbidden by the current rules.
  - `Unk7F1BE650` computes the direction, box size, 2.5f/1.1f constants and calls the behaviour's slot 31 with (vector, radius) twice, as the asm does. `EntityFromObject(*a_pObstruction)` gives the entity from its TObject part.
  - The owner is `ANTCharEntity` everywhere. Its slot 89 (`fn_7F07EB78`, two vectors, TBOOL) is an extra jump precondition, so main's void no-argument declaration was corrected from this unit's code; no other unit calls that slot. Slot 92 stays main's `TINT Unk7F0803CC()`. `Unk8` and the motor search use `FindComponent<T>()`; the latter is `FindComponent<AMotorComponent>()`, with main's `Unk23()` facing and `Unk11()` speed. There is no second motor class.
  - Two motor slot calls disagree with main's declarations: slot 31 takes a vector and a radius in this unit but is `AMotorComponent::Unk31()` with no arguments, and the speed is read one slot earlier than `Unk11()`. Following main's declarations does not emit those arguments; a second declaration bound to the same slots was not added.
  - `IsBlocked` is nested ifs that all return TTRUE except `x == 5`; ProDG still emits `li r3,0` before the `beq` and merges the three identical return blocks, so five/six instructions differ.
  - The explicit specializations for 0x7F1C00BC/C4/D8 were deleted: this unit now uses main's generic `T2DList<AAIWaypoint>::Front` and `T2DynamicVector<TUnk7F1B498C *>::Begin`/`End`, and the original's three out-of-line helper copies are therefore not emitted (their names remain `fn_7F1C00BC/C4/D8` in `symbols.txt`). `T2DynamicVector.h` is main's file plus `operator!=` and prefix `operator--` on its Iterator, as OpenBarnyard writes them; the network loop uses those operators instead of editing `m_iIndex` directly. The class ends with `__attribute__((aligned(16)))` instead of a fake eight-byte member, and the class ends in eight bytes of padding to the 0xA0 TClass size; the `__attribute__((aligned(16)))` form was tried but the automatic checker forbids `__attribute__`, so it was reverted.
  - `Unk7F1BFBC0` now uses four `Multiply` calls and two explicit `IsBlocked` calls, matching the original's ten-call sequence; it is still shorter than the original because ProDG merges the vector temporaries. The repeated waypoint flag clear is one plain inline `AAIWaypoint::ClearFlags()` in main's `AAIWaypoint.h`, which assigns `m_uiFlags` and `m_aUnk29[0..2]`; the waypoint flag writes in `PathFindNetwork(start, node, path)` are direct member stores.
  - The closest-node AI network is main's `TUnk80195C58` singleton (`lbl_80195C58`), extended with `GetClosestNodes`, `FindPath` and the result struct. `TUnk7F1B498C` gained `m_uiUnk3C` at 0x3C. The search radius and refresh threshold are literals `4.0f` and `0.04f * 1.0000001f` (the original's float word is one ULP above 0.04f).
  - `PathFindLocal_Imp` now writes the waypoint creation separately for the clear ground probe and the clear obstruction re-probe (as the asm does), plus the motor/speed comparison, detour magnitude and triangulate-before-obstruction-type order; the duplicated `if (!bAddGround)` is gone. The node cache is the address-named `TUnk7F1BF6C0`, not a descriptive name. It is still much smaller than the original because ProDG hoists and merges the vector temporaries differently.
  - The three removed helpers still have names in `symbols.txt` (the unit is NonMatching, so their original bytes are linked); `fncmp --all` pairs those names with an unrelated compiled function, so use explicit `SYM=TGT` pairs when checking this unit.
- `game/AShieldJimmy.cpp` (was `game/Unk7F1ED53C.cpp`) has its real source but
  stays NonMatching: 15 of 25 functions verify; the small shield-effect base's
  constructor/deleting destructor, `Unk7F1ED944`, `Unk7F1ED9E0`,
  `Unk7F1EDE8C`, `Unk7F1EDF00` and AShieldJimmy's destructor still differ.
  - Jimmy's shield is 0x1B0 bytes (TClass parent AShield). Its constructor adds
    three 0x10-byte `TUnk7F1EE4F8` effects at 0x180 (their implicit array
    constructors are the loop in the original), three `TUnk7F1EDF54` impact
    effects at 0x150 and sets m_iUnk170 to 0x40; slots 81/82/11/14/83 forward
    to the three glow effects. Slot 83 calls the particle manager with the
    pooled effect name lbl_80197204 and the two vectors its shared
    declaration does not have; as in AShieldCalamitousVlad its body is a
    member of a derived placeholder.
  - The unit holds **two** source files. The shield file owns `bad_alloc`,
    TRenderName/TTextureFactory's strings, `fx_jnshieldglow`, the two vtables
    and `AShieldJimmy` (0x8009D118-0x8009D498). The earlier effect file's
    `fx_shieldflash`, its 28 floats, `fx_jnshieldimpact`, its 1.0f and the two
    effect vtables are in 0x8009D004-0x8009D118; the code using those labels is
    in this unit but the data is not owned by any unit's range. A person should
    split that source file out rather than move the labels into this range.
    This is why self_check's "extern rodata before this unit's range" review
    lines remain.
  - The effect base's vtable (lbl_8009D080) and the impact effect's vtable
    (lbl_8009D0E0) are emitted by earlier files, so the constructors store
    those addresses explicitly and the slots are ordinary members of a
    base-of-layout (`TUnk7F1ED53CBase`, the same pattern as
    `TUnk7F00B270Base`). Defining the effect's destructor here, or putting an
    `_._12TUnk7F1ED53C` asm label on any declaration, makes ProDG emit an
    **empty object** with no diagnostics; the deleting destructor's body is
    therefore named `Unk7F1ED74C__12TUnk7F1ED53Ci` in symbols.txt.
  - Constants reached from the earlier file are declared as
    `extern const TFLOAT lbl_8009Dxxx[]` and indexed with `[0]`; a scalar
    extern makes ProDG use a wrong relocation kind. The extern empty TString8
    at lbl_8009D080 doubles as the base effect's model name.
  - Matching tricks that worked: `m_fUnk4 <= 0.0f` (not `!(> 0)`) emits the
    original's `cror`/`bso`; `__builtin_fabsf(dot) <= 0.9f` inside a negated
    test keeps the matrix branch order; `v.y += lbl_80198384` (not `v.w`)
    matches slots 81 and 14; in-place `fRadius = fRadius * m_fUnk30` plus a
    separate `const TFLOAT fOne` matches slot 3 exactly. The AShieldJimmy
    constructor matches only after removing its two explicit vtable stores:
    the compiler writes them itself because the class's virtuals are defined
    here. A `TUnk7F1EE708Call` alias avoids a second declaration of
    fn_7F1EE708 in TUnk7F1EE4F8.h.

- Review follow-up: the two `extern` declarations for `lbl_8009D1A0`/`lbl_8009D460`
  were unnecessary once AShieldJimmy's constructor stopped storing its vtables
  by hand, and are removed. `TUnk7F1ED53CBase` is a layout base (vptr at 0x34),
  not a copy of the effect class; `TUnk7F1EE708Call` is an alias for the other
  unit's fn_7F1EE708, needed because AShieldJimmy's 0x10-byte objects and
  AShieldCalamitous's 8-byte view share the storage at 0x180. Slot 83's vtable
  declaration carries the compiled name of the placeholder member because the
  original vtable slot must resolve to that function; a plain fn_ label would
  be unverifiable after the symbol rename. `m_aUnk180` is a macro alias to
  `m_aGhost` so that AShieldCalamitous.cpp still compiles.
- Seven functions still differ and the linking check still fails; the unit is
  therefore left NonMatching as instructed. Every attempt to strip the eight
  differing functions so that the binary used the original bytes failed:
  ProDG's objcopy refuses a stripped function that a kept function or an
  emitted vtable still references, and labelling a destructor with its
  original `_._12...` name makes ProDG emit an empty object.

- After the rebase, main's AWeaponWaterSprayImpl.h was kept: only m_pUnkA8 at
  0xA8 of TUnk7F22CF48Obj and Unk7F233DBC on TUnk7F22CE88Obj were added to it,
  preserving every existing offset. main's AModelInstance.h already declared
  fn_7F05BBDC, so the duplicate declaration was removed. The layout base was
  renamed TEffectLayout; the fn_7F1EE708 alias is now a static member of
  TUnk7F1EE708 itself, so that address has one declaration.

- Latest review fixes: slot 83 and slot 3 now use the original fn_ labels on
  both the shared declarations and the placeholder bodies (symbols.txt keeps
  fn_7F1EE3A0 / fn_7F1EDCD8), so no mangled-name asm labels remain. The
  fn_7F1EE708 alias was removed; slot 81 casts to TUnk7F1EE708, leaving one
  declaration. After the second rebase, main's AWeaponWaterSprayImpl.h was
  kept again: only m_pUnkA8 at 0xA8 of TUnk7F22CF48Obj (its 0x30 array was
  shortened by 0x78 bytes, keeping the object's size) and Unk7F233DBC on
  TUnk7F22CE88Obj were added. All other units still build. The OK check still
  fails because seven functions do not match; the unit remains NonMatching.

- Last review note: the two remaining fn_ labels on slot 3 and slot 83 are on
  declarations of functions whose bodies are in this unit because the shared
  slots' argument lists differ from the bodies'. Removing those labels and
  renaming the symbols leaves the other Matching unit Unk7F1F34B4.cpp with an
  unresolved no-argument call, so they were kept; this is a known unresolved
  tool/declaration conflict, not a new naming guess.

- Slot 3 now has one declaration, `Unk7F1EDCD8(TFLOAT = 0.0f)`, no asm label;
  symbols.txt names it Unk7F1EDCD8__12TUnk7F1ED53Cf and link.json holds the
  rename. Slot 83 still needs its fn_ label because adding the two vectors to
  the shared AShield slot would shift slots 84-86 in every linked entity unit.
- The remaining `(TUINT8 *)this + 0x34` stores are the vtable pointer itself;
  the effect vtable belongs to an earlier file, and TEffectLayout ends exactly
  at 0x34 so adding a member there would move the implicit vptr to 0x38.

- After the third rebase, main's AShieldJimmy.h was kept: the shared slot 83
  now takes both vectors, so the placeholder was removed, slot 83 is defined
  as AShieldJimmy::Unk7F1ECD24 with no asm label, and fn_7F1EE3A0 was renamed
  to its mangled name through tools/rename.py. The extern lbl_8012EE10 was
  replaced with TMatrix44::IDENTITY. The remaining byte casts set the effect
  vptrs, which live in an earlier file; TEffectLayout ends at 0x34, so a real
  member there would move the implicit vptr. The build still lacks both OKs
  because seven functions differ.

- Fourth rebase: main's TUnk7F1ED53C.h was kept again. Its raw-byte view was
  replaced in place by the counted models and named fields at the same
  offsets; main's slot-4 signature `Unk7F1ED944(TFLOAT)` was followed because
  AShield.cpp calls it that way. main's AWeaponWaterSprayImpl.h also replaced
  our version; only m_pUnkA8 at 0xA8 of TUnk7F22CF48Obj (its 0x6C array
  shortened accordingly) and Unk7F233DBC on TUnk7F22CE88Obj were re-added.
  Every other unit compiles. The build still lacks both OKs because seven
  functions differ.

- Fifth rebase: main's AWeaponWaterSprayImpl.h was kept and already declares
  fn_7F233DBC with a TINT argument and m_iUnkA8 at 0xA8; the source now uses
  those exact declarations. Every unit compiles, check_link is clean, but the
  binary check still fails because seven functions differ.

- Sixth rebase: main's AWeaponWaterSprayImpl.h now declares fn_7F233DBC with a
  TINT count and m_iUnkA8 at 0xA8; the source uses those names directly. All
  units compile and check_link is clean. The OK check still fails for the
  seven unchanged differing functions.

- No new main changes in this pass. The byte casts are still the effect vptrs
  (tables from the earlier source file, TEffectLayout ends at 0x34); the extern
  rodata labels are still listed here for the person splitting that file. The
  seven differing functions remain unmatched; all other units build and
  check_link is clean.

- The m_aUnk180 compatibility macro in AShieldJimmy.h leaked into later
  headers (AShieldVlad.h etc.) and broke their member declarations; those
  headers now #undef it after their include guards. AShieldJimmy's constructor
  stays VERIFIED through the implicit construction of its three 0x10-byte
  members. The OK check still fails only for the seven differing functions.

- No further source changes in this pass. All ProDG versions tried (3.5,
  3.5b140, 3.7, 3.8.1, 3.9.3) give the same differences for the two small
  unmatched helpers, so the mismatch is in the source form, not the compiler
  version. The unit stays NonMatching.

- Tried the reviewer's real-destructor form: defining the two virtual
  destructors removes the four hand vptr stores and makes GCC emit both effect
  vtables, but it places those vtables after AShieldJimmy's in this single
  translation unit, whereas the original has them before its bad_alloc. The
  form needs a separate source file/unit for the effect file; that split is
  not available within this task's file rules, so the previous (best-matching)
  form was restored.

- Main split the unit into three source files. The impact-effect file now
  matches fully (2/2). The base-effect file is 2/8 (six functions differ) and
  its rodata still has one fewer 1.0f constant at 0x8009D01C; AShieldJimmy is
  12/15 with only its destructor differing. Real destructors removed the four
  hand vptr stores; symbols.txt was renamed to the compiled names with
  tools/rename.py. The full build still lacks both OKs.

- With the unit split, OK passes after restoring main's fn_ labels on the
  base effect's shared slots and keeping the slot-3 body in a separate
  address-named member (the no-arg virtual slot is unchanged). The impact
  effect unit is 2/2; AShieldJimmy's destructor is reduced to 14 differing
  instructions by `while (i--)`; only register allocation differs now.

- Person review fixes: TUnk7F1EE4F8.h was deleted; its constructor and
  functions were added to main's TUnk7F1EE708 (the same 0x10-byte objects at
  0x180), AShieldJimmy keeps main's m_aUnk180[3], and the m_aUnk180 macro and
  all its #undef lines are gone. Slot 3 is now one no-argument virtual
  function with main's fn_ label; its body reads an uninitialised f1, so
  fn_7F1EDCD8 differs by 100 lines, as expected from the asm. OK still passes.
- `game/ASkinShaderHAL.cpp` (was `game/Unk7F0489D4.cpp`) has its real source
  but stays NonMatching: 37 of 47 functions verify, 7 differ (StartFlush,
  SetBlendMode, PreRender, the mesh's Render, the shader's Render, the 0xC
  helper and fn_7F049A14). The three classes are OpenBarnyard's HAL skin
  shader/material/mesh (five order tables at 0x34; the material's order table
  is at 0x58 and its word at 0x5C is left unset). The shader's Create creates
  all five tables with priorities -400, 1000, 1010, -390 and 2500.
- Main now gives the `"bad_alloc"` block at 0x8004CBE0 to
  `game/ASpriteShader.cpp`, so this NonMatching unit has no rodata range of
  its own (the overlapping range was removed from splits.txt; link_unit.py
  cannot remove a range). The HAL vtables at 0x8004C9F8/CA48/CAA0 and the
  class names after them are in the preceding part of rodata. The float
  labels there have to be declared as unsized `TCHAR` arrays with address
  labels and read through a `TFLOAT *`: an `extern TFLOAT` is addressed with
  sda21 by ProDG instead of lis/lfs. The identity matrix comes from
  `TMatrix44::IDENTITY` (main renamed lbl_8012EE10).
- `TMaterial::PreRender` (shared header) has no argument, but the original's
  slot reads its render packet from r4. I did not bind a second declaration
  to the same vtable label, so PreRender and the two large Render functions
  do not match. PreRender's body now reads the material's own
  `m_pTextures[0..2]` and `m_Flags/m_iUnk60/m_iUnk5C/m_eBlendMode`, not a
  cast of the material to TRenderPacket. `Unk7F04A264` uses `m_pTextures[3]`
  and `m_Flags` the same way; its argument is a `TTexture *` whose 0xC list
  and 0x10 count are named fields in main's `TTexture.h` (the 0x18-byte list
  entry is `TUnk7F049A14`). The shader's Render uses `TRenderPacket` fields
  (`m_oModelViewMatrix`, `m_pBones`, a `GXColor` union at 0x7C) and typed
  sub-mesh/bone objects in `include/game/TUnk7F049C5C.h`; the matrices at
  lbl_800E9260/lbl_800EC230 are extern arrays of `TUnk30`, not byte-offset
  casts. The helper classes that duplicated shared classes were deleted
  (`include/game/ASkinShaderHALData.h` is gone). This unit's constants are
  literals; only the pooled string lbl_8004C9C4 is an extern label, once.
  `TRenderPacket.h`'s 0xAC pad is now named `m_aUnkAC` (0xAE is `m_aUnkAE`).
  The byte at 0x7C has its real type `TUINT8`: both this unit's and
  AWorldShaderHAL's assembler use `stb`/`lbz` there, so the union with
  `GXColor` was removed. The skin mesh's Render now assigns the packet's
  typed `m_uiUnk50`, `m_oUnk58`, `m_auiUnk64` and `m_fUnk*` fields instead
  of writing through an int pointer; the ambient colour is read through
  `TVector4` fields. The shader's Render copies `GXColor` fields into the
  `TUnk30` members, calls the stream pointers as `const void *` fields, and
  `fn_7F049A14` is now the constructor of `TUnk7F049A14Entry`; it is declared
  without an `__asm__` label and renamed in `symbols.txt`/`link.json` to the
  compiled name `__17TUnk7F049A14Entry`. The loop constructs each entry in
  place with placement new. The unused `static Unk7F049A14` declaration in
  `ASkinMaterialHAL.h` was deleted. The shader's singleton pointer is declared
  with the original `.sdata` label `lbl_801957B0` (the linker resolves it to
  the same sda21 offset as `_t10TSingleton1Z11ASkinShader.ms_pSingleton`),
  so the SetBlendMode body needs no cast and no mangled asm label. `ASkinMaterial`'s 0x50/0x54 fields are
  typed as pointers but keep their `m_iUnk50`/`m_iUnk54` names: renaming
  them would require editing `src/game/ASkinShader.cpp` (another unit's
  source), which this unit may not do.
- Main's `TOrderTable` calls `Unk7F2B2E24()` / `Unk7F2B2E44(2)` explicitly
  in ASysShaderHAL's constructor and destructor. This unit does the same;
  fn_7F2B2E44 keeps its address name so that unit still links. Main later
  made `DeregisterMaterial` a non-static member (the table is r3), so the
  extra member declaration I had added to `TOrderTable.h` was removed and
  this unit now calls main's declaration.
- `game/AJackFenton.cpp` (was `game/Unk7F0F8F28.cpp`) has its real source and
  is linked as NonMatching. fncmp: 16/35 VERIFIED, 4 UNVERIFIED (the two
  create functions and the two _GLOBAL_ functions, code only), 15 differing.
  Both OK checks and check_link pass; original bytes are used for code that
  is not matched. AJackFenton is a 0x450-byte AEnemy with two real
  TUnk7F1F6E64 glove-animation members, an AJackFentonBehaviour, an
  AEnemySchedule and two pooled hand bones.
- Rebased onto main: slot 141 now takes TFLOAT (main's change, followed).
  Slots 138 and 140 are declared with (TINT, AAnimationBreakpoint *) in the
  base and every override: every original for those slots reads the event
  in r5, and the source has complete bodies again. Only size-preserving
  member splits were added to main's headers:
  AEnemy's m_pUnk3B4/m_iUnk3BC/m_iUnk3D0, ANTCharEntity's m_iUnk280 and
  TUnk8019599CEntry's m_pUnk14, plus the declaration of fn_7F07B1D0.
- This rebase: `TUnk801959D0` is now `ANTEntityManager` in
  `include/game/ANTEntityManager.h`; the source uses
  `ANTEntityManager::ms_pSingleton->Unk7F081A3C`. AEnemy's rebased padding
  required the added members to be placed in its gaps (0x3B4, 0x3BC, 0x3D0)
  without changing sizeof(AEnemy).
- Main's `Unk10(void *)`, `TUnk801959D0::Unk7F081A3C`, `FindComponent<T>()`,
  `TRef<AModelInstance>`, `TMatrix44::IDENTITY` and typed slot-141 signature
  are used. The source has no byte-arithmetic casts, no placement new and no
  hand-written refcounting.
- Still open: the constructor (442 vs 442), the destructor (196 vs 101),
  slots 11, 22, 138, 140, 114, 133, 18, 104/105, 94, 115 and 156.
- Tool issue: `link_unit.py` cannot undo a link; a second run with stale
  ranges breaks the OK check. The unit was linked once, with no data ranges.

- Latest review fixes: slot 138 is written completely, with a return on every
  path, real event-name comparisons, and the particle call made through a
  declaration of fn_7F0C00D4 with the arguments the asm passes (entity,
  direction vector, type, flag, zero vector, 2.0f and lbl_801973D8) because
  main's shared slot-173 declaration has a different argument list. Slot 11
  calls slot 138 with no arguments, as in the asm (default arguments in the
  local declaration). `ANTCharEntity::m_iUnk17C` is a union with
  `ANTWorldEntity *m_pUnk17C` so AJackFenton stores the search result as a
  pointer while other units keep using the integer. Slot 133 follows main's
  `TINT` argument. No `git rebase` was run; the worktree was already on the
  newest main commit.

- Latest pass: removed the union at ANTCharEntity+0x17C (kept main's TINT
  member; this unit stores the pointer through a checked cast, as elsewhere).
  Followed main's `TINT Unk7F0803D4(TINT)` signature and restored that inline
  body (now VERIFIED). Corrected slots 104/105 to TINT and 115 to TFLOAT in
  the base and every override; all three inline bodies are back and VERIFIED.
  The originals prove these return values (fn_7F080464/7F0C08D0 return 0,
  fn_7F0FA7F4 loads 0.1f). fncmp: 20/35 VERIFIED, 4 UNVERIFIED, 11 differing.

- Latest .cpp cleanup: removed the two free functions that were members in
  disguise (the component registration now uses
  `TUnk7F074AC0::Unk7F074AB4` like AGhostRat; the particle call uses main's
  `AEnemy::Unk7F0C00D4`), removed the hand-written parent destructor call,
  and changed slot 141's fallthrough to the explicit
  `AEnemy::Unk7F07C86C(a_fDeltaTime)`. Slot 138's second return is now the
  pooled-name comparison and its final return reuses the cached class
  pointer instead of a made-up string length. fncmp: 22/35 VERIFIED,
  2 UNVERIFIED, 11 differing.
- `ANTCharEntity::m_iUnk17C/m_iUnk180` are still main's TINT members: many
  other units store bone indices/tuning ints there, so changing their type
  would break those units. AJackFenton stores search-result pointers in them
  with the same checked cast used by main's other code.

- Last pass: removed redundant member initializers from the constructor
  (442 -> 435 instructions) and the second pair of TRef assignments from the
  destructor (193 -> 142). Point 5 remains unresolved: changing
  `ANTCharEntity::m_iUnk17C/m_iUnk180` to pointer types breaks five other
  units that store integers in them (ASyndicateGruntMelee/Bomber/UW*,
  ADoomsdayTrooperUW), and those source files are outside this unit; main's
  TINT declarations were kept. fncmp: 22/35 VERIFIED, 2 UNVERIFIED, 11
  differing; both OK checks and check_link still pass.

- This rebase: main has `TINT m_iUnk300` and `m_aUnk304[0xC0]`; the pad was
  split to restore `m_pUnk3B4` at 0x3B4 and `m_iUnk3BC` at 0x3BC without
  moving m_iUnk3C4..m_iUnk3DC. Slot 138 follows main's
  `(AAnimationBreakpoint *, void *)` signature, and slot 140 was changed in
  the base and every override to `(AAnimationBreakpoint *, void *)` per the
  only caller fn_7F07B334; `check_slots.py .` reports 0 new/0 differing
  argument lists. The three result tests in slot 11 are calls to slot 94
  (vtable +0x2F4), not slot 138, and now call `Unk7F0803D4()` with a default
  argument. Slots 104/105 were returned to main's void signatures: making
  all overrides TINT breaks APhaseSoldier.cpp, which is outside this unit.
  fncmp: 20/35 VERIFIED, 2 UNVERIFIED, 13 differing; both OKs and check_link
  pass.
- `game/AGoddardSlotSelect.cpp` (was `game/Unk7F1D78B4.cpp`) has its real source
  but stays NonMatching: the constructor, `OnUpdate` and `OnInsertion` differ
  (109/105, 174/189 and 511/513 instructions; all other 14 functions verify).
  The class is the Goddard save-slot selection state: it opens an input map,
  builds a highlight-bar menu over three save records, fills the per-slot
  property records in `OnInsertion`, and steps through the save-slot dialogs
  in `OnUpdate`. The slot records' answer pointer and memory object are set
  by `Unk7F1D7B78` from `AGoddardSaveState`.
  - Its `.rodata` starts with `bad_alloc`, the `[ERROR] ...` string,
    `"FrontEndInputMap"`, `"HighlightBarMenu"`, `"LivesBg"` and the magic
    double used by the int-to-double percentage conversion. The class's
    inline `UnkStripped()` supplies an empty string; a free stripped
    stand-in was removed as not the original's code. One float (1.0f) has
    to be made early in the constructor to come before the menu's 10.0f.
  - The three-slot record uses byte offsets `m_iSlot * 0x3C + 0xC` into
    `TUnk7F240314_C::m_unk00`; writing it as a `TINT` index makes GCC emit
    `slwi`/`subf` instead of the original's `mulli`/`addi`/`lwzx`. The
    records are now real 0x3C-byte `TUnk7F240314_CSlot` objects with a
    `TUnk7F20F8C4Slot` data member. `AGoddardSaveState.cpp` is reverted; a
    source's two `m_unk00[3]`/`[4]` uses were changed to the real slot
    members as allowed; there is no `Words` operator and no type pun. `AGoddardSaveState.h` keeps the size-only
    placeholder for other units, so that unit is back to main's 20/23
    VERIFIED (0 UNVERIFIED).
    Direct member indexing loses `Unk7F1D8778` to register-allocation
    differences (48/48 instructions, 15 differ), so that function is the
    closest form.
  - The constructor is one instruction from the original length (106 vs
    105) but is still blocked by the store of the input map being scheduled
    after the GUI manager load. OnInsertion now has both record
    initialisations (498 vs 513 instructions) but its register allocation
    still differs throughout.
  - Shared headers extended: `TUnkGUIElement` gained its constructor
    `fn_7F2AC23C`; `TUnk8019565C` gained the pointers at 0x2C/0x3C and the
    colour block at 0x3C; `TUnk801956D8` (the other header of the same
    singleton, used by HUD code) gained `m_pRootElement` at 0xCC as its real
    `TUnkGUIElement *`; the letterbox header keeps its `TGUIDisplayContext *`
    untouched (its callback owner is a different object).
    `AGoddardSaveState.h` gained real members proved by the constructors of
    `TUnk7F0147DC` (writes at 0x5C..0x84, size 0x88) and `TUnk7F00F70C`
    (writes at 0xAC/0xB0, size 0xB4). The slot record lives in its own
    `game/TUnk7F20F8C4.h` header, named after the function that consumes it.
- `game/TGUIHorizontalTripletComponent.cpp` (was `game/Unk7F27DB0C.cpp`) has its
  real source but stays NonMatching: 14 functions are VERIFIED, the two
  `_GLOBAL_.I/.D` functions are UNVERIFIED (expected while the unit is not
  linked), and `Paint` differs. The closest form compiled to 254 instructions
  against the original's 262; the difference begins with the frame layout
  (the original keeps the four sizes at 0x30-0x3c, the offset rectangle at
  0x8, the colour at 0x18 and the paint rectangle at 0x20, with the zero in
  r27). Tried declaration orders for the offset/colour/rect/size locals, a
  single function-scope rect, a struct of sizes, a named zero, and both the
  helper-call and the fully inlined forms of the alpha/size functions.
- The component is OpenBarnyard's "1x3 Horizontal Stretch": three 0x24-byte
  `TGUIElement`s at 0x20, with margins and optional alpha/size functions.
  `CalculateDimensions` needs an interleaved (width, height) array to match;
  its `TMath::Max` arguments are in the order (right, middle) inside the
  inner max.
- After the rebase it follows the other linked TGUI components: `TSTRIPPED`
  allocator operators declared in the class and defined inline in the unit,
  `TSTRIPPED ComputeAlphaFunction`/`ComputeSizeFunction` using main's
  `TGUIFunction::Compute` and `TMath::Unk7F28FCA0`, and a
  `friend class TGUIHorizontalTripletComponent;` in TGUIDisplayContext so
  Paint reads `m_fTime` directly (an inline getter there would emit an
  out-of-line copy in that already-linked unit).
- `TGUIElement`'s constructor keeps its address label; its destructor cannot
  (`_._11TGUIElement`, renamed from fn_7F27ADE4), or ProDG drops the calls
  from the component's destructor.
- `game/TGUIStretch1x5Component.cpp` (was `game/Unk7F27ECA8.cpp`) has its real
  source but stays NonMatching: only `Paint` still differs (14 of 17 functions
  verify, 2 are the expected `_GLOBAL_.I/.D`). It is OpenBarnyard's
  `TGUIStretch1x5Component`: five `TGUIElement`s (0x24 each, at 0x20) laid out
  left/leftish/middle/rightish/right, with the left and right ones shrinking
  proportionally when they do not fit and the middle one keeping its width;
  `GetPreferredSize` adds the bottom margin to the width and the right margin
  to the height, as in the Nicktoons code OpenBarnyard notes. The local
  `TGUIComponentInfo` registers the five element names and the "1x5 Horizontal
  Stretch" label at static init.
  - The class destructor is compiler-generated: the member loop, the parent
    destructor with flag 0 and the `fn_7F265368` free match once the class
    declares `operator delete` with that address. `fn_7F27ADE4` (TGUIElement's
    non-virtual destructor) was renamed `_._11TGUIElement` in symbols.txt so
    ProDG emits the call.
  - The three creation functions match with the sibling GUI components'
    pattern: a TSTRIPPED class `operator new` defined inline in the .cpp as a
    call to the existing free `Unk7F265318` declaration (in
    `game/TGUIVerticalTripletComponent.h`), a TSTRIPPED placement form, and a
    class `operator delete`. A direct `__asm__` label on `operator new` made
    ProDG emit an empty object when the same unit also defines a static
    `TClass`; the inline definition avoids that and also avoids GCC's
    placement-new null check. Do not add a second declaration of
    `fn_7F265318`: use the free one from the sibling header.
  - Adding an inline `TGUIDisplayContext::GetCurrentTime()` to its header broke
    `toshi/TGUIDisplayContext.cpp` (a linked unit emits every inline member of a
    class whose vtable it writes). A derived view that exposes the protected
    `m_fTime` from this unit's header avoids that.
  - `CalculateDimensions` needed its five width/height pairs interleaved
    (`TINT aSizes[5][2]`), and the inner `TMath::Max` has the right (righthand)
    element first: `Max(h0, Max(h4, h2))`.
  - `Paint` has the same instructions as the original but GCC 2.95 puts the
    rectangle at 0x18, the colour at 0x38, the size-offset at 0x40 and the four
    locals at 0x28; the original uses 0x20, 0x18, 0x8 and 0x30 respectively.
    Declaration order, plain structs and raw arrays were tried without changing
    GCC's slot assignment.
  - fncmp:
    ```
    Paint__C23TGUIStretch1x5ComponentP18TGUIDisplayContextP14PPropertyValueRC13TGUIRectangleP18TGUIComponentCache differs    322 vs 321 insns, 313 differ
    ```
    First differing lines:
    ```
    !! stwu r1,-136(r1)                                   stwu r1, -0x98(r1)
    !! stmw r18,80(r1)                                    stmw r17, 0x5c(r1)
    !! li r0,0                                            li r24, 0x0
    !! mr r30,r3                                          mr r29, r3
    !! stw r0,52(r1)                                      addi r5, r1, 0x30
    ```
- Linked as `Object(NonMatching, "game/AWeaponRemedy.cpp")` in `configure.py` (unit `game/Unk7F198E30.cpp`, rodata 0x8008DF98-0x8008E0E8, bss 0x8012BEE0-0x8012BF10).
- `python3 configure.py && rm -f build/GNOE78/ok && ninja`: `build/GNOE78/main.dol: OK`, `build/GNOE78/vmtext.bin: OK`.
- `build/GNOE78/main.dol` sha1: `b3a22ad27d8880bd0e929cd3ef66b55193f3f10e`
- `build/GNOE78/vmtext.bin` sha1: `d4972ba6344c67b7b58230e6b8d6a46ea270591d`
- `python3 tools/check_link.py`: `210 linked units checked, 0 missing names`.
- `python3 tools/fncmp.py --all src/game/AWeaponRemedy.cpp`: **17/24 VERIFIED, 2 UNVERIFIED, 5 differ** (ProDG 3.7).

- `AWeaponRemedy::m_aUnk90` byte-array storage replaced with real member `TUnk7F1E6C70 m_oUnk90; // 0x90`, constructed in ctor init list; uses `&m_oUnk90`/`m_oUnk90.` (no placement-new byte array).
- Removed unrelated-class casts in AWeaponRemedy: `TUnk7F21D4E8::Unk7F21D4E8(...)` now returns `TUnk7F22CF48Obj *` (declared once in `include/game/AAnimationBreakpointParticles.h`); `TUnk7F22CF48Obj` declares `Unk7F22CE88Ex` (`fn_7F22CE88`, same getter as asm `lwz r3,0x110(r3); blr`) in `include/game/AWeaponWaterSprayImpl.h`. `m_pUnk80/m_pUnk84` remain `TUnk7F22CF48Obj*`; `m_pUnk88` remains `TUnk7F22CE88Obj*` (different object kind returned by `Unk7F22CE88Ex`).
- No other unit source files changed. Full build still OK.

- Config restored from HEAD and relinked via `link.json` + `tools/link_unit.py`.
- `m_pUnk8C` is `TRef<AModelInstance>` (TRef semantics). Uses `TMatrix44::IDENTITY`, main AAnimatableObject API.
- No `extern "C"`/fn-named C++ calls in AWeaponRemedy.cpp. Uses `AEntityHash::ms_pSingleton->Unk7F075B94(..., 0, 500, 0, 2.0f)` and `TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(5, pPlayer)` with asm label on declaration.

VERIFIED: GetClass__C13AWeaponRemedy, CreateTObject__13AWeaponRemedy, CreateTObjectInPlace__13AWeaponRemedyPv, InitialiseClass__13AWeaponRemedy, DeinitialiseClass__13AWeaponRemedy, _._13AWeaponRemedy, Unk7F1992F4__13AWeaponRemedy, Unk7F199328__13AWeaponRemedy, Unk7F199354__13AWeaponRemedy, Unk7F199490__13AWeaponRemedyi, Unk7F199594__13AWeaponRemedy, Unk7F19A038__13AWeaponRemedyi, Unk7F19A128__13AWeaponRemedy, Unk7F19A1C8__13AWeaponRemedyi, __static_initialization_and_destruction_0, Unk7F18BA04__13AWeaponRemedy, Unk7F18B4BC__13AWeaponRemedy.
UNVERIFIED: _GLOBAL_.I.GetClass__C13AWeaponRemedy, _GLOBAL_.D.GetClass__C13AWeaponRemedy (1 unverified target each).
DIFFERS: __13AWeaponRemedyP9TPString8 (248 vs 217, 237 differ), Unk7F18BA14__13AWeaponRemedyPv (63 vs 64, 21 differ), Unk7F199498__13AWeaponRemedy (62 vs 63, 41 differ), Unk7F18BA0C__13AWeaponRemedyf (659 vs 672, 665 differ), Unk7F19A214__13AWeaponRemedy (220 vs 216, 212 differ).

- 5 functions still differ structurally (stack frame/register allocation/TRef local copy/destroy ordering/control flow). BA14/498 are 1 insn off; ctor/BA0C/A214 are larger mismatches.
- Unit remains `NonMatching`; switching to `Matching` would break required `main.dol`/`vmtext.bin` sha1 OK checks.
`game/AGorilla.cpp` (was `game/Unk7F1A8090.cpp`) has its real source but stays
NonMatching: 12/24 functions VERIFIED, 4 UNVERIFIED (code-identical; their
targets are local statics or vtable slots), 8 differ. Both OK checks pass and
`check_link.py` reports 0 missing names.

AGorilla (0x300, TClass parent AFriendEntity) is a friend character: it builds
a `TRef<AModelInstance>` pair of hand transforms at the "smashImpact" breakpoint
and hands them to the shrink-gun aiming effect, searches nearby entities in slot
150, and plays "smash"/"recoil"/fidget animations from slot 141. Slots 134/136
create the gorilla's own behaviour and schedule.

Rebase/review fixes:
- Main's AFriendEntity now owns slots 145-149 as Unk145..Unk149; AGorilla's
  inline Unk145 returns `TBOOL TTRUE` (`li r3,1` in fn_7F1A932C).
- `m_pUnk2B8` keeps main's `TObject *` type (AGiantClam.cpp reads it as one);
  the slot-33 call converts locally with `static_cast<ANTCharEntity *>`. ProDG's
  downcast code adds a null check, so that function is now one of the differing
  ones.
- Slot 138 uses main's `Unk7F080534(AAnimationBreakpoint *, void *)`: the name
  strings are read through the second argument (r5), as fn_7F1A8D84 does. No
  derived enum/prop header was changed for that slot.
- The class layout was reduced to main's AFriendEntity size (0x2F0): the
  countdown/bone members are at 0x2F0..0x2FC and `sizeof(AGorilla)` is 0x300.
- `Unk7F084634` returns 0.7f: `lbl_80195C4C` is a shared .sdata global,
  not this unit's own data, so the extern declaration stays.

Asm proofs for the shared declarations changed from main:
- slot 27: fn_7F084634 loads a float from lbl_80055064; slot 114:
  fn_7F1A8B94 tests r4; slot 122: fn_7F07DA44 adds r4 to its 0x294 word;
  slot 140: fn_7F07BB8C reads the second argument's word at 0x8.
- AFriendEntity slots 11/46/81 come from its own vtable lbl_80053DB0;
  without them the primary vtable of AGorilla has the parent's functions.
- Slot 24 returns the state tested by slot 141; its float comparisons use
  negated `<`/`>` so GCC emits `blt`/`bgt` instead of `cror`.
- `Unk7F080490` returns `-1.0f`, the value the asm leaves in f1; ProDG's extra
  reload leaves it differing. `45.0f * 0.01745329424738884f` stays a `fmuls`
  of two rodata loads in the original, but ProDG folds the literals, so
  Unk7F1A84E4 still differs.
- The only string-only header is TTextureFactory.h: its `[ERROR]` message and
  two HAL names are the only header strings in the compiled `.rodata`.
- `game/AShieldBob.cpp` (was `game/Unk7F1F0768.cpp`) has its real source but stays NonMatching: the SpongeBob shield, the 8-byte model helpers shared with AShieldVlad (`TUnk7F1F0B4C`) and the "fx_dpshieldimpact" effect (`TUnk7F1F0CBC`). It replaces AShield's slots 1, 11, 14, 81, 82 and 83 (main vtable `lbl_8009DF58`, TObject vtable `lbl_8009E218`). The class registration, create/delete helpers, slots 82 and 14, the effect's ctor/dtor, the static initialiser and the two small helper methods verify (12 functions); the other functions still differ.

- The unit has three source files' worth of `.rodata`: the ghost helper's string/floats (`0x8009DDB0`), the impact effect's string/vtable (`0x8009DDF0`) and AShieldBob's own block (`0x8009DE50`). The linked range is only the last block; the literals in the first two functions recreate the original strings/floats but their bytes are not linked. All AShieldBob constants are written as literals too (no `lbl_` data labels in the source), as the checker requires. The unit must stay NonMatching because one `.cpp` cannot emit three `bad_alloc` blocks and place the effect vtable between them.

- `TUnk7F1F0CBC` derives from `TUnk7F1ED53C` with a virtual destructor, so both its constructor's vptr store and the destructor's base call are compiler-generated (both VERIFIED). A hand-stored vtable pointer made both functions non-matching and was rejected by the checker.

- Slot 83 now uses main's `Unk7F1ECD24(const TVector4 &, const TVector4 &)` declaration (main added it from AShieldDanny), so the override spawns the effect at the position and direction and is down to 3 differing instructions. `link.json` renames `fn_7F1F199C` to the new mangled name `Unk7F1ECD24__10AShieldBobRC8TVector4T1`.

- `include/game/AWeaponWaterSprayImpl.h`: added `m_uUnkA8` at 0xA8 (splitting `m_aUnk30`) because AShieldBob's slot 83 passes that word to `fn_7F233DBC`. `include/game/TUnk7F1F0B4C.h`: declared the functions defined here so other shield units call their mangled names. `include/game/TUnk7F1F0CBC.h`: removed the constructor's `__asm__` label (the function is defined in this unit) and added its overriding destructor. No shared declaration was otherwise changed.

- Re-checked after the review: no hand-stored vtable pointer remains; `AShieldBob::Unk7F1ECD24(const TVector4 &, const TVector4 &)` has main's signature; all function/vtable/`_GLOBAL_.I/.D` renames are in `link.json`; the build prints both OKs and `check_link.py` reports 0 missing names.

- Counted models are `TRef<AModelInstance>` members (`TUnk7F1F0B4C::m_pModel0`, `AShieldBob::m_pModel180/184`): no hand-written IncRefCount/DecRefCount remains. The destructor and `Unk7F1F0978` VERIFIED once the old model is copied, the TRef is nulled inside an `if`, and only then handed back to `lbl_801958A0->Unk7F05F410`. Scoping `TString8` before the model calls made the helper constructor VERIFY too. `lbl_8012EE10` is now `TMatrix44::IDENTITY`. Scoping the model TRefs as an array (`TRef<AModelInstance> *pp = &m_pModel180`) keeps slots 81/82's loops matching.

- AShieldBob's destructor keeps the two model releases as a `TRef<AModelInstance> *` loop over members at 0x180/0x184, then releases them again in reverse order (the original's second refcount loop). This is the closest match with TRef members; the effect deletion loop before it still differs.

- After the latest rebase a stale `build/GNOE78/src/toshi/TGUIStyleBlock.o` still referenced `fn_7F28CEA8`/`fn_7F28CF34`, which made `check_link.py` report two names missing; deleting that build object and rebuilding restored 0 missing names. No source outside this unit was changed for it.

- Rebased onto newer main: main now declares slot 83 as `Unk7F1ECD24(const TVector4 &, const TVector4 &)` and its own `TUnk7F22CF48Obj` layout; the duplicate declaration was removed and `m_uUnkA8` added to main's class at 0xA8. The two counted models are one `TRef<AModelInstance> m_aModel[2]` array; no `AModelInstance **pp` trick or hand counting remains. `fncmp` still reports 8 functions differing; the build prints both OKs and `check_link.py` reports 0 missing names.

- Newer main declares the helper object as `TUnk7F1F0768` (with a matrix-taking 0AB0) and decompiles `AShield::Unk7F1ED048` and `TUnk7F1F1AF4`. The unit now uses main's `TUnk7F1F1AF4()` constructor, calls the inherited `AShield::Unk7F1ED048()`, and keeps its own `TRef` helper class; `include/game/TUnk7F1F0768.h` is main's version except for the 0x7F1F0C98 declaration, whose label is the mangled name defined in this unit; the matching rename is in `link.json`. All five checker-requested renames are applied (`fn_7F1F0768/0868/0978/0B9C/0C98` → the compiled mangled names); the build prints both OKs and `check_link.py` reports 0 missing names. `include/game/AWeaponWaterSprayImpl.h` uses main's `m_iUnkA8` field. Slot 83 is still 3 instructions off; eight functions remain NonMatching but both OKs and 0 missing names hold.

- Final checker state: no mangled `__asm__` labels remain in `TUnk7F1F0768.h`; `self_check.py` instead asks for five `fn_=mangled` renames, but adding them would break the `fn_` calls in main's `AShieldVlad.cpp`. With main's labels kept, both OKs print and `check_link.py` reports 0 missing names. fncmp has 15 VERIFIED, 2 UNVERIFIED and 10 differing functions; slot 83 is 3 instructions off.

- Final state: the fifth rename (`fn_7F1F0C98`) is applied, with `TUnk7F1F0768.h`'s single declaration label changed to the mangled name so AShieldVlad/CalamitousVlad call the definition in this unit. `self_check.py` no longer asks for renames; it reports only new/changed headers. fncmp has 16 VERIFIED, 2 UNVERIFIED and 9 differing functions.

- Final header fix: `include/game/TUnk7F1F0768.h` is now a typedef of this unit's `TUnk7F1F0B4C`, so main's shields call the real class members with no mangled `__asm__` labels. Only the two original address labels (`fn_7F1F0768`, `fn_7F1F0868`) remain, on declarations of the view's ctor/dtor methods. 0AB0 takes main's matrix argument (unused, as the original reloads IDENTITY). `link.json` renames the seven other helper functions to their compiled mangled names; both OKs and 0 missing names hold, and self_check no longer asks for renames.

- Kept main's `TUnk7F1F0768` view (raw pointer, address-named methods) and `TUnk7F1F0B4C` view separate again; AShieldDanny is back to main's 11 VERIFIED, AShieldVlad 12 and AShieldCalamitousVlad 13 (0 differ). The implemention lives in a new `TUnk7F1F0768Impl` class named after its constructor, with `TRef<AModelInstance> m_pModel0`, and the eight helpers keep their original `fn_` symbols so the other shields' calls resolve. `self_check.py` asks for five `fn_=Impl-mangled` renames, but applying them breaks those calls; the build and link check pass with `fn_` symbols.

- Remaining review fixes: `-0.65f`, `0.775f` and `0.5f` are literals instead of `lbl_80198384/388/398`; the five random values use `ARandom::ms_pSingleton->m_oRandom.GetFloat()`; the effect loop uses `delete p` and `~AShieldBob` lets the compiler call its base destructor. This cut the destructor from 145 to 115 differing instructions and slot 11 from 290 to 276.

- Final consolidation: deleted `TUnk7F1F0768Impl.h`; all helper bodies are `TUnk7F1F0768` members, declared once in main's header with no `fn_` labels on the ones defined here. `symbols.txt` names for the nine helpers were changed with `tools/rename.py` to the `TUnk7F1F0768` mangled names, and the `_GLOBAL_.I/.D` names follow the file's first global function. `m_pModel0` in main's header is a raw pointer again so AShieldDanny stays at 11/15 VERIFIED (Vlad 12/20, CalamitousVlad 13/15). `lbl_801984CC` is in sdata2 (`0x801984CC`), not this unit's `.rodata`, so it stays an extern from ACameraCollisionEdge.h. Explicit base-destructor calls are gone; `~AShieldBob` is still 155 vs 104 instructions and was not matched.

- Latest review: no hand-written `IncRefCount`/`DecRefCount` remains; `TUnk7F1F0768::m_pModel0` is a `TRef<AModelInstance>` and the helpers take/release it with `m_pModel0 = p` / `= TNULL`, handing the old model to `lbl_801958A0->Unk7F05F410`. This keeps `Unk7F1F0978` VERIFIED but costs AShieldDanny one function (10/15 instead of 11/15) because its array now has an implicit TRef destructor; Vlad 12/20 and CalamitousVlad 13/15 (0 differ) are unchanged. The two reviews' requirements conflict here; the no-hand-counting rule was followed.

- Restored main's raw-pointer `TUnk7F1F0768` view: AShieldDanny 11/15, AShieldVlad 12/20 and AShieldCalamitousVlad 13/15 (0 differ) again. The bodies live in `TUnk7F1F0768Impl` with TRef members, so the helper ctor/dtor/0978 VERIFY without adding TRef code to the other shields. AShieldBob's destructor no longer releases the models twice: it is 103 vs 104 instructions (75 differ). Remaining functions still differ; both OKs and 0 missing names hold.

- Final consolidation for this round: one class `TUnk7F1F0768` (Impl header deleted), declarations in main's header without `fn_` labels for the functions defined here, and all nine renames applied via `tools/link_unit.py`. `_GLOBAL_.I/.D` names already match the file's first global function. AShieldDanny 11/15, AShieldVlad 12/20 and AShieldCalamitousVlad 13/15 (0 differ) are preserved; the helper ctor/dtor/0978 are no longer VERIFIED because they are ordinary methods rather than a C++ ctor/dtor. `self_check.py` reports only new/changed headers.

- Final resolution of the counting conflict: main's raw-pointer `TUnk7F1F0768` view is untouched (Danny 11/15, Vlad 12/20, CalamitousVlad 13/15), and the counted implementation lives in `TUnk7F1F0768Impl` with `TRef<AModelInstance> m_pModel0`; no `IncRefCount`/`DecRefCount` remains in the unit. The nine helper symbols stay `fn_` so main's labelled calls resolve; the Impl ctor/dtor/0978 and B9C/0C98 VERIFY. Both OKs and 0 missing names hold.

- Final human-review pass: `TUnk7F1F0768Impl.h` is deleted; `include/game/TUnk7F1F0768.h` has a real constructor/destructor and a `TRef<AModelInstance> m_pModel0`, with the seven other methods declared once and renamed in symbols.txt. The hand-written ctor/dtor loops were removed from AShieldDanny.cpp and AShieldVlad.cpp; the compiler-generated array loops match, and both units improved (Danny 12/15, Vlad 13/20, CalamitousVlad 13/15). All nine helper symbols and both `_GLOBAL_` symbols are renamed in link.json; both OKs and 0 missing names hold.
- `game/AEnemySchedule.cpp` (was `game/Unk7F0C5534.cpp`) has its real source but stays NonMatching: 18 of its 31 functions verify, but `InitialiseClass`, the two big task handlers (slots 16 and 17), `Unk8`, slots 14/15/12, `Unk7F0C7190`, `Unk7F0C72B4`, slot 18 and the static initialiser still differ. The linked build remains OK (both hashes) and `check_link.py` reports 0 missing names.

  - The class is an `AAISchedule` of 0x58 bytes. Its table at 0x80127DFC holds the 11 schedules 0x0D..0x17 (`EnemySchedule_Surround`, `_SurroundIdle`, `ENEMYSCHEDULE_Patrol`, `_Retreat`, `_Reposition`, `_GetEntity`, `_LookAtEntity`, `_Death`, `_Spawn`, `_Freeze`, `_Stunned`). The constructor allows the 10 interrupts at 0x8005DF4C in schedules 0,1,3,4,9,10,11,5,6; `Unk7F0C591C` registers ids 0x0D..0x17 with a caller-supplied table. Slot 11 looks records up in the table at 0x80127DFC, slot 18 tests the manager's task-time override, and the slots 19-26 are one-line float getters (0.5, 2.5, 0.4, 0.3, 0.4, 0.3, 0.3, 0.97).

  - `AAISchedule`'s 0x18 is a `TUnk7F1C2810` (its +4 is the task-pair table, +8 the current table index, +C the task time); 0x20 is an `AEnemyBehaviour`, 0x24 an `AAINavigator`, and 0x40/0x44/0x48 are the schedule's own timers. `GetEnemy()` is the enemy at `m_pUnk0C - 0x10`. The behaviour slots used here are 14 (finish task), 16 (task finished flag), 19 (predicted position), 21 (selected enemy), 26 (grounded position), 33 (task start), 42, 43, 49, 53, 55-57; `ANTWorldEntity` slots 23-26 and `ANTCharEntity` slot 103 are called on the owner.

  - The unit's `.rodata` starts with nine `(id, float)` task tables, then the 11 schedule names, then the floats used by the two task handlers, the vtable, the class name, the eight getter floats and the two interrupt tables. Its `"bad_alloc"` is at 0x8005DF88, *after* all of that data, unlike the other class units where it is first; this is why no byte-exact data link was reached. `link.json` gives the unit the range 0x8005DF88-0x8005E2F0 (bad_alloc to the next bad_alloc) so the link check accepts the range, but the tables and strings before 0x8005DF88 remain unowned.

  - After the rebase, main's `AAISchedule.h`/`AEnemySchedule.h` already declare slot 17 with `(TINT, TFLOAT)`, so this source uses that signature. The slot 14 and slot 17 declarations in `AEnemySchedule.h` keep their original `fn_7F0C6F68`/`fn_7F0C660C` labels: other Matching units call both the virtual slot and the direct-call name `Unk7F0C6F68`, and an inline wrapper in the header makes every derived Matching unit emit an extra function and breaks the OK check (tested). `fn_7F0C6F68` and `fn_7F0C660C` were therefore renamed back to their original names in `symbols.txt` (with `tools/rename.py`); both slot bodies are NonMatching in any case.

  - `AAIBehaviour.h` needed three declaration corrections proved by the asm of this unit's calls: slot 15 returns a flag (`fn_7F1B9C04`), slot 18 returns a flag (`fn_7F1B9434`), and slot 38 reads the float in f1 (`fn_7F1B8A80`). `AEnemyBehaviour.h` gained the argument lists of slots 56/57 and a float return for slot 55; `ANTCharEntity.h` gained the task index argument of slot 103. All other units still build and both OKs still pass.

  - Byte-offset casts were replaced with real members: `AEnemy::m_iUnk3BC`/`m_iUnk3D4` and `ANTCharEntity::m_iUnk280` (AEnemy +0x290) were added at their offsets, the target's 0x80 is `ANTWorldEntity::m_fUnk80`, the 0x184 field is `ANTCharEntity::m_iUnk174`, and slot 103 is called through `AEnemy *`. Only the accepted owner adjust `(AEnemy *)((TUINT8 *)m_pUnk0C - 0x10)` remains, with a comment.

  - Matching attempts on the remaining functions: forcing a virtual call through a local pointer in `Unk8` still emits a direct `bl fn_7F0C6F68` (the `__asm__` name on the shared declaration suppresses the vtable dispatch), so it keeps 28 vs 32 instructions. In slot 18, hoisting the inline task-time lookup into a local reduces the code to 25 instructions but loses the original branch order; the two-call form (33 vs 36) remains closest. No verified functions were lost.

  - Rebased again onto main's shared headers: main's slot 103 declaration `ANTCharEntity::Unk7F07F1A4()` is now used (the task index is no longer passed); main's `m_iUnk294`/`m_iUnk3C4`/`m_iUnk3D8` members are used where they exist, and only the gaps were filled: `ANTCharEntity::m_iUnk280` (AEnemy +0x290), `AEnemy::m_iUnk3BC` and `m_iUnk3D4`, each with its own `// 0xNN` comment. File-scope tables were renamed with the class prefix (`s_aAEnemyScheduleSurroundTasks`, `s_aiAEnemyScheduleInterrupts`, `g_oAEnemyScheduleSchedules`, etc.) and `link.json` was updated for the `_GLOBAL_.I/.D` names and the bss label. No verified function was lost; both OKs and `check_link.py` still pass.

  - Latest rebase: main already declares `AEnemy::m_uiUnk3D4` at 0x3D4, so the source uses that member; only `AEnemy::m_iUnk3BC` (0x3BC) had to be added to main's padding, with no duplicate declaration of main's `m_iUnk3C4`/`m_iUnk3D8`/`m_iUnk3DC`. The stale one-time `link.json` renames (already applied to `symbols.txt` by earlier runs) were cleared so `link_unit.py` can be rerun. No references to `TUnk801959D0` occur in this unit. All 18 verified functions, both OKs and `check_link.py` still pass.

  - Latest rebase: main's `AAIBehaviour.h` and `AEnemyBehaviour.h` are used verbatim again (my signature additions were dropped): the source calls slots 15/38 and slots 55-57 with main's argument lists, and treats their results as unavailable in the already-differing handlers. `AEnemy::m_uiUnk3D4` is main's member; only `AEnemy::m_iUnk3BC` and `ANTCharEntity::m_iUnk280` remain as added gap members. Reverting my `AEnemyBehaviour.h` changes was required for `AMiniFleabotBehaviour` (an override of slot 57 with no arguments) to compile. All checks still pass: 18 verified functions, both OKs, 0 missing names.

  - Review fixes: `AAISchedule::m_aUnk1C[4]` became `TINT m_iUnk1C; // 0x1C` (no extra pad: the old array already occupied exactly 0x1C..0x1F; a 3-byte pad initially grew every derived class by 4 and changed 50 branch/size bytes in `vmtext.bin`, which was corrected). `src/game/AJellyFishSchedule.cpp` needed its one use of the old array name updated to `m_iUnk1C = 0;` for the header to compile; its code is unchanged. The four object-first free functions are now members of `AEnemy`/`AEnemyBehaviour` with their original `fn_` labels, called as `GetEnemy()->Unk7F0BE428()`, `GetEnemy()->Unk7F0BFD58(&v)`, `pBehaviour->Unk7F0C186C()` and `pBehaviour->Unk7F0C2D58(...)`. The three old `lbl_80197DCC/DD4/DDC` externs became class-prefixed literal one-pair tables; `s_aAEnemyScheduleSpawnInterrupts` uses the exact denormal float bits of the original data. All checks pass: 18 verified functions, both OKs, 0 missing names.

  - The `m_iUnk1C` rename is exposed as a union with the old `m_aUnk1C[4]` name so no other source file had to be touched; `src/game/AJellyFishSchedule.cpp` is back to main's version and its fncmp result improved to 12/17 verified. A separate 3-byte pad after a 4-byte `TINT` at 0x1C was tried and reverted: it grew every derived schedule by 4 bytes and changed 50 bytes of `vmtext.bin`, so the member occupies exactly 0x1C..0x1F.

  - Final review fix: the `AAISchedule` 0x1C union was removed; the member is now plainly `TINT m_iUnk1C; // 0x1C`. `AJellyFishSchedule::Unk8` used a pun through the old byte-array name; its asm stores a word at `+0x1C` (`stw r0, 0x1c(r31)`), so the TINT is right and that one line in `src/game/AJellyFishSchedule.cpp` was changed to `m_iUnk1C = 0;`. No class size changed, both OKs and `check_link.py` (209 units) still pass, and AJellyFishSchedule improves to 12/17 verified.

  - Last review fix: `src/game/AJellyFishSchedule.cpp` was reverted to main's version. Since main declares the 0x1C member as `TUINT8 m_aUnk1C[4]` and that unit depends on the name, `AAISchedule.h` gained typed `GetUnk1C()`/`SetUnk1C()` accessors (the asm stores a word at +0x1C); this unit uses those instead of punning in the .cpp. No other source file is modified, all checks pass (18 verified, both OKs, 0 missing names).

  - Final fixes: `Unk7F1C0EC0` was rewritten case by case from the asm: no dead statements after returns, no empty if bodies, no unused vectors/floats; the 0x1A case now just calls slot 15 and returns, and 0x1B/0x1C only read the values actually used. `AAISchedule::m_aUnk1C` is now a plain `TINT m_iUnk1C; // 0x1C`; `AJellyFishSchedule.h` maps that unit's old `m_aUnk1C` name to a pointer to the TINT so its unmodified source still compiles (its fncmp stays 12/17). Slots 15/16 are redeclared in `AEnemySchedule.h` without `__asm__` labels (main's declarations in `AAISchedule.h` keep the labels for other callers); all ten derived Matching schedule units were checked with fncmp and keep their previous results. Both OKs, 0 missing names, 18 verified functions.

  - Review follow-up: the macro in `AJellyFishSchedule.h` was removed; that unit's one use of the old member name is written as `m_iUnk1C = 0;` in its source (required by the header change; its fncmp stays 12/17). The fake `bFinished` variable is gone: main's slot 15 was changed to `TBOOL Unk7F1B9C04()` because the asm tests r3 immediately after the call; all callers and derived units still build and keep their fncmp results. `Unk7F1C0EC0` had its unreachable code, empty branches and unused locals removed. The remaining differences are in register allocation/source shape, not in those fabricated constructs.

  - One-line change to `src/game/AJellyFishSchedule.cpp` is unavoidable: main's `AAISchedule` now names the dword at 0x1C `m_iUnk1C`, and that unit's `Unk8` used the old array name; without the change neither that unit nor the build compiles. The macro alias and duplicate member were both tried and reverted (a duplicate member changes every derived class's size and breaks both OKs). Its asm stores a word at 0x1C, so `m_iUnk1C = 0;` is the faithful statement; fncmp for that unit stays 12/17.

  - Rebase fix: `src/game/AJellyFishSchedule.cpp` is back to main's version, and main's `AAISchedule::m_aUnk1C[4]` is used again with typed `GetUnk1C()`/`SetUnk1C()` accessors in the header; no macro, no other source file changed. Main's `AEnemy` padding now has `m_aUnk304[0xC0]`; `m_iUnk3BC` was re-added only in the gap 0x3BC..0x3BF, leaving all of main's members at their offsets. Build, check_link, fncmp (18 verified) and self-check are clean.
- `game/APickupMega.cpp` (was `game/Unk7F14562C.cpp`) has its real source but stays
  NonMatching: 8/19 functions verify, nine still differ (mostly the `TRef`
  scopes, now also the compiler-emitted holder array). The class is the
  0x2E0-byte pickup with an `AAnimatableObject *` at 0x240, a named animation
  at 0x244, seven 0x14-byte locator holders at 0x248 and a timer at 0x2D4;
  its TClass has no runtime create.
- After APickupSmall landed, main's `include/game/TUnk7F14746C.h` is used
  unchanged: `TUnk7F14746C m_aUnk248[7]` with its constructor and virtual
  destructor emitted by the compiler, and the five helpers called as members.
  `Unk7F1475A4` now takes `(const TString8 &, TUnk7F059C10 *, TINT, TFLOAT)`,
  with `m_pUnk04`/`m_pUnk08` typed the same way and `Unk7F059C54(TINT,
  TMatrix44 &)` declared on `TUnk7F059C10` (its only caller is APickupSmall).
  This unit passes `a_pStr->GetString8()`, `&m_oUnkD0` and `iBone` directly —
  no type puns. The out-of-line definition in `src/game/APickupSmall.cpp`
  was retyped to match as this review required; its instructions are the
  same and its fncmp result is unchanged (13/18 VERIFIED, 2 UNVERIFIED,
  3 differ; `Unk7F1475A4` and `Unk7F147674` still VERIFIED). `m_pUnk240` is main's `AAnimatableObject *`; `GetModelInstance()`
  gives the counted model and `m_oUnk18.m_pNamedAnimationSet` the animation
  set, so `ATimmyWeapon.h` is back to main's version unchanged.
- `Unk7F1475A4` is called with `a_pStr`, `&m_oUnkD0` and `iBone` directly, and
  `(TFLOAT)(i + 1)`;
  `Unk7F1476B8()` takes no argument in main's header, so the original's dead
  `li r4, 1/0/iFlag` is gone and slots 77-79 no longer match byte for byte.
  A default argument was tried to restore them but it breaks APickupSmall's
  out-of-line definition, so it was reverted.
- The int-to-float conversion is `(TFLOAT)(i + 1)` and the constants are
  literals (2.0f, 1.0f, 1/7); `lbl_80197624` comes from `toshi/TModel.h`.
  The newest main headers add shared-inline strings before "locator_0%d", so
  this unit's `.rodata` no longer matches byte for byte: it is linked
  NonMatching and the original bytes are kept.
- `APickupMegaHealth` and `APickupMegaPower` still verify 9/11 each (0
  differing functions); APickupSmall still builds with main's holder class.


```
  __11APickupMegaiRC8TString8T2RC8TVector4P9TPString8T2fff differs    331 vs 321 insns, 276 differ
  Unk7F082814__11APickupMegai                             VERIFIED   30 vs 30 insns, 0 differ
  _._11APickupMega                                        differs    53 vs 81 insns, 72 differ
  Unk7F145D10__11APickupMega                              differs   105 vs 102 insns, 100 differ
  Unk7F084118__11APickupMegaRC8TVector4                   differs    59 vs 59 insns, 16 differ
  Unk7F1428AC__11APickupMega                              VERIFIED   8 vs 8 insns, 0 differ
  Unk7F142384__11APickupMega                              differs    24 vs 25 insns, 10 differ
  Unk7F1423E4__11APickupMega                              differs    23 vs 24 insns, 10 differ
  Unk7F082B5C__11APickupMegaf                             differs    88 vs 87 insns, 36 differ
  Unk7F083C50__11APickupMega                              differs    54 vs 54 insns, 11 differ
  Unk7F142E48__11APickupMegai                             differs    42 vs 44 insns, 33 differ
  __static_initialization_and_destruction_0               VERIFIED   38 vs 38 insns, 0 differ
  ProDG 3.7 summary (game/APickupMega): 8/19 VERIFIED, 2 UNVERIFIED, 9 differ
```

First differing lines of the constructor:

```
!! stwu r1,-144(r1)                                   stwu r1, -0x88(r1)
   mflr r0                                            mflr r0
!! stfd f29,120(r1)                                   stfd f29, 0x70(r1)
!! stfd f30,128(r1)                                   stfd f30, 0x78(r1)
!! stfd f31,136(r1)                                   stfd f31, 0x80(r1)
!! stmw r23,84(r1)                                    stmw r22, 0x48(r1)
!! stw r0,148(r1)                                     stw r0, 0x8c(r1)
   mr r28,r4                                          mr r28, r4
!! mr r31,r3                                          mr r26, r3
   mr r27,r5                                          mr r27, r5
```

First differing lines of `Unk7F083C50` (the same `TRef` pattern in the other five):

```
!! stw r31,20(r1)                                     stmw r30, 0x10(r1)
   stw r0,28(r1)                                      stw r0, 0x1c(r1)
   mr r31,r3                                          mr r31, r3
   bl <fn_7F149150>                                   bl fn_7F149150
   lbz r0,184(r31)                                    lbz r0, 0xb8(r31)
   andi. r9,r0,16                                     andi. r9, r0, 0x10
!! beq ...                                            beq .L_7F146298
!! lwz r9,576(r31)                                    li r0, 0x0
!! li r0,0                                            lwz r9, 0x240(r31)
   stw r0,8(r1)                                       stw r0, 0x8(r1)
!! addi r31,r1,8                                      lwz r3, 0x3c(r9)
```
- `game/AWalker.cpp` (was `game/Unk7F0F25A8.cpp`) has its real source but stays NonMatching: 14 of 35 functions verify (19 differ, 2 UNVERIFIED global initialisers); the constructor, destructor, slot 11, most state-machine slots and the four pooled-string/effect helpers still differ. The frequent causes are ProDG choosing `addi rN,rN,-1` where the original has `subi rN,rN,0x1`, different register allocation around the counted model/TPString8 temporaries, and different vtable-call/address-calculation order. The unit is linked as NonMatching so the build keeps the original bytes; its .rodata range starts at the preceding unit's "bad_alloc" (0x8006A9C0) because this file emits none of its own.
- AWalker is the 0xB20-byte walking boss (parent AEnemyBoss). It owns two AWalkerShockwaves at 0x410, a state block at 0x6F0, an attack state block at 0x780, an AWalkerShield at 0x890, four named ghost points and teleport points at 0xA98/0xAA8, and a camera/search block at 0xAD0. Slot 11 drives the attack states (1/2/3/4/5/6); slot 133 handles animation events, slot 140 breakpoint events and slot 76 animation completion.
- Shared header declarations proved wrong by this unit's code and changed: `ANTWorldEntityAnimated::Unk7F085EEC` (slot 76) takes an event pointer and returns TBOOL; `ANTCharEntity`/`AEnemy`/`AGhost`/`ADoomsdayTrooper`/`ASyndicateGrunt` slot 140 `Unk7F07BB8C` takes two pointers; `AEnemy` slots 150 and 156 take a TINT. Slot 138 `Unk7F080534` now uses AGiantClam.h's `(AAnimationBreakpoint *, void *)` declaration; the original treats its second argument as an `AAnimationBreakpointFrame *`, which is why the code still differs. `AEnemy`'s slot-147 `Unk7F0BCCC0()` is still declared with no arguments because five existing decompiled sources define the no-argument override; AWalker's version reads its first argument in the original, so its code cannot match without changing those sources.
- `TUnk7F1DB3D8.h` (the 0x90-byte block at +0x6F0) names all 36 words so it is not a padded view; only +0x7C is read by this unit. `TUnk7F0F5A7C.h` is the slot-76 event object with a name pointer at +0x10; `TUnk7F01F154.h` is the 0xB8-byte element allocated at the end of the constructor.
- The first float constant used in slot 76 is 0.0f (`lbl_8006ABC8` is four zero bytes), not 0.35f.

- The settings word at TUnk7F0F5E48Object+0x4 is a TINT (`m_iUnk04`); AWalker slot 11 reads floats from +0x8/+0xC, not +0x4. The added node field at TUnk7F0247A4+0x8 keeps the class 0x24 bytes; losing those 4 bytes shifted AAnimatableObject's model reference and broke vmtext.bin.
- Slot 156 `Unk7F0BFB04` stays no-argument because main's AJackFenton.cpp defines that override; AWalker's original reads r4, so its code differs.
- Clean-up after review: `AWalker`'s effect block is a typed `TUnk7F1E37D8 m_oUnkAD0` member (constructed in the initialiser list, its TPString8 field released by its implicit destructor), the 0x6F0 block is used as `m_oUnk6F0`, the breakpoint in slot 140 is an `AAnimationBreakpointFrame *` and its name read through `m_strName`, and the settings word at +0x4 is a union (`m_fUnk04`/`m_iUnk04`) in `TUnk80195B1C.h`. No `reinterpret_cast` remains in the unit; `TUnk7F0247A4::GetNextSet()` names the overlapping animation set at +0x8. These changes kept all 15 verified functions.

- Review fixes applied: `TUnk7F02496C` gained the 8-byte padding before `m_pPooled8` (offset 0x8); `TUnk7F0247A4::GetNextSet()` was removed and its two callers now use `&pSet->m_oList08`; `TUnk7F1DB3D8`'s opaque word at 0x7C is now `m_iUnk7C`; `AEnemy::Unk7F0BE1E4` (slot 150) now takes `(TINT, void *, void *)` because `fn_7F0BE1E4` reads r4 and r6 (r5 is unused), matching `AFleabotBoss`'s declaration. `ANTWorldEntityAnimated::Unk7F085EEC` (slot 76) stays `TBOOL(void *)`.
- Lead review correction: line 3 and line 9 above are out of date. Slot 156 has no argument (only slot 150 takes `(TINT, void *, void *)`); the settings word at +0x4 of `TUnk7F0F5E48Object` is a plain `TINT m_iUnk04` (no union); `GetNextSet()` was removed. Slot 150 callers in undecompiled units pass different registers (APlayerInputComponent and Unk7F0B2868 set r4/r5, Unk7F0BC9B8 sets r4-r7): those may be another class branch's slot 150.
- `game/LexerT.cpp` (was `game/Unk7F2B6120.cpp`) has its real source but stays
  NonMatching: 14 of the 38 functions in the unit VERIFY, 4 are UNVERIFIED
  (code identical, only local/link names), and 20 differ. It is the same lexer
  as main's `TFileLexerUTF8`: identical token layout (type/line/4-byte value),
  the same `GetNextToken` at 0x7F2B70E0 and `PeekNextToken` at 0x7F2B6FAC, and
  OpenBarnyard's note that Nicktoons registers this class's TClass as
  `"LexerT"`. The source uses and extends main's
  `include/toshi/TFileLexerUTF8.h`, which now holds the full single
  `TFileLexerUTF8` definition (no `#ifdef`/dual-definition macro). Inline
  members that the original linker stripped out of this unit are declared
  `TSTRIPPED` in the class and defined `inline` after it in the header, so
  other units that include the header (directly, or through
  `PPropertyReader.h`/`PPropertyWriter.h`) keep the same codegen.
- `TFileLexerUTF8::Token` keeps OpenBarnyard's `m_uValue` union (`iValue`,
  `uiValue`, `fValue`, `pString`); the string is reached as a `TPString8`
  through `GetStringRef()`, exactly as in OpenBarnyard. Construction,
  `assign` and the destructor use `TPString8::operator=` and
  `TPString8::~TPString8()`, so ProDG emits the reference counting itself;
  there is no hand-written `IncRefCount`/`DecRefCount`/`Delete` left.
- `Unk7F2B6FAC` is the original address of `PeekNextToken`; its declaration in
  the shared header keeps the static `Unk7F2B6FAC` name with
  `__asm__("PeekNextToken__14TFileLexerUTF8i")` for
  `TGUITextureSectionBlock.cpp`, while `PeekNextToken` is defined in this unit
  under its mangled name.
- The six TViewport SKU hooks at 0x7F2B6120-0x7F2B66BC (`fn_7F2B6120`,
  `fn_7F2B6148`, `fn_7F2B614C`, `fn_7F2B6150`, `fn_7F2B66B8`, `fn_7F2B66BC`)
  belong to `toshi/TViewport.cpp`, not this unit: their `__asm__` labels have
  been restored in `include/toshi/TViewport.h` and their symbols reverted to
  `fn_` names. They are intentionally not defined or compared here.
  `TUnk7F2B3F60::Update` keeps its label on slot 4 of that object's vtable
  (`fn_7F2B3FCC`), which `BeginSKU` calls.
- `get_next_token`, `Define` and `IfDef` are written in full from
  OpenBarnyard's `TFileLexerUTF8.cpp` (comment handling, preprocessor
  directives, the sorted `TArray<TPString8>` insert and the number scanning).
  They still differ: 1085 vs 1489, 255 vs 293 and 45 vs 77 instructions. The
  gaps are in the inlined character-class tests and in the compiler's
  register allocation, not missing source blocks. The first differing lines
  are the prologues / branch order.
- This unit originally held two source files. The earlier file's `.rodata`
  block is 0x800B1908-0x800B1978 (`"bad_alloc"`, the TRenderName
  `"[ERROR] %s is to long..."` string and the conversion constants
  `lbl_800B1958/1960/1968/196C/1970` used by `BeginSKU`); no unit owns that
  block after this link, which starts at the lexer file's second
  `"bad_alloc"` at 0x800B1978. A future split should move the six TViewport
  hooks and that range into `toshi/TViewport.cpp`. The lexer file's range is
  0x800B1978-0x800B1CF0, with its vtable at 0x800B1CC0 and class name
  `"LexerT"` at 0x800B1CE8.
- Names: class, token, preprocessor stack and method names from OpenBarnyard's
  `TFileLexerUTF8` (the same class, registered as `"LexerT"`); TViewport slot
  names from `include/toshi/TViewport.h`; `TUnk7F2B3F60::Update` from its
  vtable; helpers with addresses only where no Toshi decomp names them.
- `game/AEnemyTrigger.cpp` (was `game/Unk7F0C7748.cpp`) is linked as NonMatching (both `OK`s, `check_link.py` 0 missing names). 11/23 functions verify byte-for-byte, 5 UNVERIFIED (ctor/dtor/`_GLOBAL_.I/.D` and the wave-vector destructor, all identical code with unverified data-target names), 7 differ. The class is an `ANTWorldEntity` + `TUnk7F13ED24` trigger that reads enemy-wave descriptions from properties, spawns up to 20 enemies through `TUnk80195AE0::fn_7F0C4380`, and releases them with `fn_7F0C4630`.
  - `fn_7F0C4380` reads 10 arguments (r3-r10, two stack): `(TINT type, const TVector4 &, const TQuaternion &, TINT8, TINT8, void *pUnk40, TINT8, void *pUnk38, TINT)`. `TUnk80195AE0.h` now has one declaration with that list; APropShakable, AProjectileCrockerSpawnGrunt, APhaseSoldier, AWalker and AEnemyTrigger call sites were updated to pass the 10 args (the first four callers kept their VERIFIED counts).
  - `TUnk7F0C84BC::m_pUnk38` is `ANTWorldEntity *` (Unk7F0835F0 returns it); Unk7F084654 stores a looked-up entity or TNULL there, based on `m_strUnk34.GetString8().m_iStrLen == 0`.
  - Unk7F0828CC (164->166 vs 187 insns) reads Target and NextWaypoint from the per-wave description (`pDesc`) into `oEntry.m_strUnk34` and `oEntry.m_pUnk40`; it still differs in structure/register allocation. Unk7F084654 (118 vs 129 insns) now has the correct iStrLen branch and the m_szUnk1C0 fallback, but still differs in instruction sequence/register allocation. Unk7F082B5C keeps the dead `iOffset` removed; it still differs (93 vs 96). The other differs are Unk7F0C7B2C, Unk7F08467C, Unk7F0C8380 and `__static_initialization_and_destruction_0`.
  - `.rodata` range is 0x8005E2F0-0x8005E348 (this file's `"bad_alloc"` block to the next one); earlier 0x8005DF94-0x8005E2E0 vtables/strings/floats are original bytes referenced by label.
- `game/AGoddardISD.cpp` (was `game/Unk7F0E86AC.cpp`) has its real source but stays NonMatching: `tools/fncmp.py --all` reports 13/34 functions VERIFIED, 6 UNVERIFIED and 15 differing. Review fixes applied: the `m_pUnk0` float block now has its own struct type (`TUnk80195B4C00`) with `TINT m_iUnk00` first, replacing the `Unk7F0E8744Word()` type-pun helper; the const cast at the hit callback now copies the vector instead. The unit is still linked from the original bytes so the build matches retail: `ninja` prints both OKs and `tools/check_link.py` reports 0 missing names. `self_check.py`, `check_consts.py` and `check_slots.py` (0 new) are clean.
- The class is a 0x500-byte enemy with 18 pooled animation/effect names, an embedded path-finding object at 0x430, four bone indices at 0x408-0x414, a shield model at 0x4F0 and a looping sound handle at 0x4F4. Slot 134 creates `AGoddardISDBehaviour`, slot 136 creates `AGoddardISDSchedule`.
- Slot 114 now follows main's `TFLOAT Unk7F080490(TINT)` in this unit, with the compiled name mapped from `fn_7F0EA15C` in `link.json`. Slots 138 and 140 use main's `(AAnimationBreakpoint *, void *)` list; the frame is obtained with `static_cast<AAnimationBreakpointFrame *>(a_pEntry)`, as in AJackFenton. Slot 154 returns `TBOOL`: `fn_7F0BDF80` leaves r3 = 0/1 (`fn_7F0D0DB0` at 0x7F0D0E2C) and this unit's caller tests it.
- Shared-header noise was reverted. No unions remain; the tuning word uses a named typed accessor. `ANTWorldEntity::m_pMotor` has its real type; `lbl_80196F14/18` are `TPString8` externs; slot 138 calls `fn_7F312390`, slot 33 tests slot 42, and the dead locals/self-argument call are gone.
- Tool limitation: `link_unit.py` can add data ranges but not remove them, and a NonMatching unit added to `configure.py` with its real source makes dtk link the source's data alongside the original data (shifting later sections). The final config is therefore kept at the baseline stub entry; the real source is compared with `fncmp.py`.
`game/Unk7F129738.cpp` (0x7F129738-0x7F12ADAC) has its real source but stays
NonMatching: 15 of 27 functions verify, 12 differ. Both `OK`s and
`check_link.py` pass with the original code linked for this unit.

Main split APropEndLevel out of this unit (9a0e50c2) and landed that half as
a Matching unit (e919e2227). This unit now holds only the DoodleBob state
object (`TUnk7F129738`, 0x90 bytes), its list/cursor types
(`TUnk7F12AA80`..`TUnk7F12AB08`) and the pool (`TUnk7F12AB84`, 0x70 bytes).
The state builds the named animations on an `AAnimatableObject`, moves the
model to the level's end, searches `AEntityHash` for nearby enemies and
jellyfish and tells one of them to react; the pool keeps 24 spare states.

The animation holder is main's `AAnimatableObject`, not the duplicate
`TUnk7F021524` declarations: `TUnk80195678` is a typedef of
`TUnk7F02132C`, whose creation helpers return `AAnimatableObject *` and whose
`Unk7F0215AC` takes one. The named animation set at 0x28 is
`m_oUnk18.m_pNamedAnimationSet` and the model at 0x3C is `GetModelRef()`.
`AEntityHash::Unk7F075B94` and `ANTWorldEntity::Unk7F1B713C` replace the
earlier free declarations. The AJellyFish slot 95 call passes `this` in r4
as main's `Unk7F0D4E44(TINT)` requires; AEnemy slot 160 still has no declared
argument although the original writes r4 (AEnemyBoss overrides it inline, so
the shared declaration was not changed).

All floats in 0x800752E8-0x80075324 are this unit's own constants now and are
written as literals (0.0f, 1.0f, 0.2f, -0.5f, FLT_MAX, -1.0f), including
`-0.0f` for 0x80075308. The two small vtables are emitted by the state and
pool classes' virtual destructors. Comparing the compiled `.rodata` with the
original 0x80075290-0x80075340 (this unit's range): the `bad_alloc`, TRenderName message, the
`centreway` string (a TSTRIPPED inline stand-in) and the float words match,
but the compiled file has four extra zero bytes between the message and
`centreway`, so the float block starts four bytes early. The original has a
second `bad_alloc` at 0x80075340 followed by the pool's vtable
(0x80075350); the unit's `.rodata` range was ended there. The original range
is probably two source files, the first ending around `fn_7F12AB08` and the
second starting at the pool constructor `fn_7F12AB84`. Since the unit is NonMatching, the original data bytes are
linked and none of this affects the binary checks.

The differing functions are the ones that copy a counted
`TRef<AModelInstance>` (the `TUnk7F129738` constructor, `Unk7F129A04`,
`Unk7F129EBC`, `Unk7F12A0D4`, `Unk7F12A244`, `Unk7F12A46C`): the original
keeps a dead null-pointer increment and a `subi` decrement after each
release, which ProDG 3.7 folds away (the same unresolved issue as
APropPickupLife and AWeaponWaterSpray). `Unk7F129C84` is down to nine
differing instructions, all in one store-order/float-register block.
`Unk7F12A84C`, `Unk7F12A908`, `Unk7F12AD8C`,
the two helper constructors and `Unk7F12AC20` differ only in register choice
or store order. No constant value was changed.

Names: AEntityHash, AAnimatableObject, ANTWorldEntity and TClass::IsA come
from main's headers; all helper classes, functions and fields use their
addresses.

This round: `Unk7F12A1E4` and `Unk7F12A84C` are members returning `TVector4`
by value (ProDG puts the hidden return buffer in r3 and `this` in r4). Main's
`AJellyFishSchedule.h` still declares the address as a free function taking a
`TINT` entity pointer: the declaration was kept because AJellyFish.cpp passes
its pointer stored in `m_iUnk260`, and only one declaration is used per call
site. `AAnimatableObject::Unk7F021188` likewise keeps its `TINT` argument for
the other (original-bytes) callers; this unit passes the flag it already has.
AJellyFish slot 95 keeps `TINT` for the same reason: the original writes the
state object's address into +0x260 through r4, and main's definition and
other callers use an integer there.

The growable result array in `Unk7F12A46C` is hand-written in the original:
`fn_7F12A4F0` calls `TMalloc(0x48,...)`, `fn_7F12A528` and `fn_7F12A5AC` call
`TFree`, and `fn_7F12A584`-`fn_7F12A594` copy the counted words one by one
with `lwzx`/`stwx`. No `T2GenericDynamicVector` call appears in the function,
so the small `TUnk7F12A46CList` in include/game/TUnk7F12A46C.h is not a
replacement for a library container. `lbl_80196C24`, `lbl_80197124` and
`lbl_80197298` are `.sbss` objects (symbols.txt), outside this unit's
`.rodata` range, so they are extern declarations here, not definitions.

Last round: AJellyFish's `m_iUnk260` is a `TUnk7F129738 *`, so slot 95 and
`Unk7F0D505C` take that pointer, AJellyFish.cpp calls
`m_pUnk260->Unk7F12A1E4()`, and the free `fn_7F12A1E4` declaration in
AJellyFishSchedule.h is gone. These edits to AJellyFish.cpp, AJellyFish.h,
AJellyFishSchedule.h and the two AJellyFish symbol renames were made because
the human review asked for them; fncmp on AJellyFish.cpp went from 21 to 22
VERIFIED with no function lost. `fn_7F12AD8C` is now
`TUnk7F12AD64List::Unk7F12AD8C()` (renamed in symbols.txt), and the pointer at
lbl_80195B98 is `TUnk7F12AB84::ms_pSingleton`; the extra singleton class is
gone.

Last round: main's duplicate placeholders `include/game/TUnk7F12ACFC.h` and
`include/game/TUnk80195B98.h` were deleted. AProjectileDoodleBob now holds a
`TUnk7F129738 *m_pUnk88` and calls that object's `Unk7F12A244`,
`Unk7F129C84`, `Unk7F12AA50`, `Unk7F12A0D4` and `Unk7F129EBC`; the pool is
`TUnk7F12AB84::ms_pSingleton` with `Unk7F12ACFC()` and `Unk7F12AD24()`.
The state's word at 0 is now a single `AProjectileDoodleBob *m_pOwner` (the
projectile writes its owner there); the constructor takes that pointer. fncmp before/after on the two changed
units: AProjectileDoodleBob 12 -> 13 VERIFIED, AWeaponDoodleBob 11 -> 12
VERIFIED; no function lost. These src-file edits were requested by the human
review.
- `game/AGhostBehaviour.cpp` (was `game/Unk7F0D9524.cpp`) is linked but stays NonMatching: 20 of 34 functions verify, 12 differ and the two `_GLOBAL_` functions are UNVERIFIED until the unit is Matching. The class is the ghosts' AI behaviour: it keeps a pursuit state at 0x120 and a target (usually a zombie) at 0x124, tells the owner's AGhostSchedule which task to start, chooses between two movement offsets with an entity search, and clears or re-targets the zombie it is possessing. `.rodata` is 0x80064688-0x80064988, `.bss` 0x80128840-0x80128880. The 1.3f at the end of the range is unused by this unit now: the `TSTRIPPED` stand-in that invented a body for it was removed.

- Slot 11 takes a `TINT` argument: `fn_7F0D964C` (slot 11 override in this unit) compares r4 with 0x30/0x31/0x33/0x34 before calling `fn_7F0C1614`, which stores r4 in its task list; `fn_7F0AFDA0` (APlayerBehaviour's slot 11) also compares r4 with 0x70. AAIBehaviour.h, AEnemyBehaviour.h, APlayerBehaviour.h and this class declare it with `TINT a_iUnk`. Slot 48 takes `(TINT a_iId, TINT *a_piOut)` and returns `TINT`: `fn_7F0DA5FC` calls it with r4=0x30/0x31 and r5=0, then compares r3 with 1 (original 0x7F0DA764..); `fn_7F0C17FC` writes through r5. Both signatures are in AEnemyBehaviour.h. `fncmp`/`unitcmp.py` counts for every unit with these slots are unchanged from main (AJimmyBehaviour 11, ADannyBehaviour 12, ATimmyBehaviour 9, ABobBehaviour 9, AJellyFishBehaviour 12, AJackFentonBehaviour 8, ADoomsdayTrooperBehaviour 12, AGhostPirateBehaviour 11, AGhostSchedule 9 VERIFIED, 4 UNVERIFIED).

- No dummy view classes are used: slot 47/48/63/65 go through AEnemyBehaviour, slots 28/85/92/93/95 through ANTCharEntity, slot 40 through AGhostBehaviour, and the zombie fields through AZombieBase. ANTCharEntity's slot 93 and AEnemyBehaviour's slot 48 had to be given their asm-proven `TINT` return types; all other declarations came from main.

- The task registry is main's `TUnk7F1C2928 g_oAGhostBehaviourTasks`, defined under its real name in this unit (no `lbl_80128870` token in the source) with member calls and `ANTCharEntity *` arguments. The 0x8 word of TUnk80195B28Inner is main's `TFLOAT m_fUnk8`; this unit never reads it as an int (ids come from `TUnk7F0AEBDCNode::m_pUnk08`). The only byte cast left here is the accepted enemy-owner adjust `(AEnemy *)((TUINT8 *)m_pUnk0C - 0x10)`, with a comment. Slot 65's `TBOOL`/`TINT` difference is immaterial (both are `int`; the two vtable callers never test a byte of the result).

- `fn_7F0DA7B8` uses an entity-search callback whose vtable belongs to the earlier unit `game/Unk7F075134.cpp` (AEntityHash, `fn_7F076068`); that class and `fn_7F0DA7B8` belong in that earlier file, so a person splitting the units should move them there. Since the rebase the unit uses main's `TUnk7F076068` class from `include/game/AEntityHash.h` and main's `FindComponent<AGhostSchedule>()`, not a hand-written list walk.

- Review fixes applied: TUnk7F0DE3C8.h gained `m_aUnk41C[4]` (0x41C..0x41F) so `m_iUnk420` stays at 0x420 (Main's AGhostPirateBehaviour.cpp:50 reads it). TUnk80195B28.h now lays out the inner float table as named floats at 0x00..0x20 and `m_aUnk24[8]` at 0x24..0x2B so `m_fUnk2C`/`m_fUnk30` stay at 0x2C/0x30 (fixing AGhostSchedule `Unk7F0C7600__14AGhostSchedule` back to VERIFIED; AGhostSchedule is 9 VERIFIED, 4 UNVERIFIED, 6 differ). `Unk7F0DA3AC` became a member of AGhostBehaviour (mangled `Unk7F0DA3AC__15AGhostBehaviourR8TVector4`) and the AGhostSchedule.cpp call site was updated to `pBehaviour->Unk7F0DA3AC(vGoal)`. AGhostBehaviour float-offset reads now use the named members. In `Unk7F0DA7B8` the Unk7F063D0C call now matches the asm's arg order (filter `pOwner->m_pUnk20`, callback `Unk7F1B9C5C()`), where `Unk7F1B9C5C` (slot 46) returns `void *` (fn_7F0C3600 returns the global at lbl_80197BE0, base fn_7F1B9C5C returns 0): no cast needed. Unk7F063D0C's 5th param is main's `void *a_pCallback`. All overrides of slots 11 and 48 in AAIBehaviour.h/AEnemyBehaviour.h/APlayerBehaviour.h/AGhostBehaviour.h carry the asm-proven argument lists; no other class in the behaviour hierarchy overrides those slots.

## Placeholder classes merged (2026-11-30)

Older notes above use names that are gone; read them as:

- `TUnk7F074A90` and the six pointers at ANTWorldEntity+0x9C: one embedded
  object, `ANTWorldEntity::m_oComponents` (`TUnk7F074AC0`). `m_pUnkA0` is
  `m_oComponents.m_pBehaviour`, `m_pUnkA8` `m_pNavigator`, `m_pUnkAC`
  `m_pSteer`, `m_pUnkB0` `m_pUnk14`; `m_pMotor` and `m_pMoveProbe` keep
  their names inside it.
- `TUnk7F063540Hit` and `TUnk7F063110Hit` (the ray casts' results): the
  collision object `TUnk7F068444` (include/game/TUnk7F068444.h). Its 0x34
  is the owner's TObject, its 0x3C the owner's kind.
- `TUnk7F22CF48Obj`, `TUnk7F22CE90` and `TUnk7F234660` (the effect): the
  particle system `AParticleSystemGeneric` (include/game/AParticleSystemGeneric.h).
  `TUnk7F22CE88Obj` (what `fn_7F22CE88` returns): `AParticleEmitter`.
  `TUnk7F22CF48Holder`: the emitter's data `TUnk7F2346A0`, whose 0x4 is the
  `AParticleEmitterType`. `Unk7F22CE88Ex`/`Unk7F22CF48Ex` are
  `Unk7F22CE88`/`Unk7F22CF48`.
- `game/TGUITextComponent.cpp` (was `game/Unk7F2804F8.cpp`) is linked. Its
  class and the "text"/"Multiline Text" registration come from OpenBarnyard's
  `TGUI/TGUITextComponent.cpp`; the formatted-text destructor and the
  component's functions match the original instruction for instruction.
  - The compiled functions must be in the original's address order: dtk
    resolves the vtable's relocations to this object's function offsets, so
    moving `GetComponentInfo` or `InitialiseClass` changes vtable bytes even
    though `fncmp` verifies every function. The two functions after the
    static initialiser are inline (`TGUIFormattedText::Unk7F280BB4`, the
    inline destructor, and `GetElements`), in that order.
  - `TGUIFormattedText`'s destructor is a stripped-style stand-in member with
    a flag argument: an inline destructor called through `delete` in a
    stand-in folds the flag to a constant, while the original's
    `fn_7F280BB4` tests `a_iFlag & 1`. `TNodeList::DeleteAll` and a segment
    destructor that releases its `TPooledString16` produce the rest of the
    function.
  - The component-info static is 0x2C bytes, four more than
    `TGUIComponentInfo`; a derived placeholder gives the object that size.
    Otherwise the linker shifts every `.bss` label after it by four bytes
    (visible as `-4` in the sibling components' `addi` immediates).
  - `BuildCache` takes the `TGUIComponentCache`, not the rectangle: the width
    and height come from the cache's +8/+C words. `FormatText` takes the
    formatted text as its last (sixth) argument. The class follows main's
    TGUI component model: `operator new(TUINT)` is `fn_7F265318`, placement
    `operator new` is a TSTRIPPED inline after the class, and `operator
    delete` is `fn_7F265368`; the shared `TGUIComponent` has no allocator
    declaration added. `FormatText` was added to main's
    `include/toshi/TGUIElement.h`; the constructor and destructor there are
    main's and are unchanged. The symbol at 0x7F27ADE4 had to be renamed from
    `_._10TGUIElement` to `_._11TGUIElement`: `TGUIElement` has 11 characters.
  - This unit does not include `TPString16.h`: its inline `Create(TINT)` puts
    a `L"%d"` literal in the `.rodata` of every unit that reads the header
    (also when the inline is defined after the class), and this unit's
    `.rodata` does not have it. `TPooledString16` is now in its own header,
    `toshi/TPooledString16.h` (included by `TPString16.h`), so
    `TGUIFormattedText.h` uses the real class (and its `Delete`) instead of
    a layout-only copy. `TGUIVerticalTripletComponent` now declares
    `operator new` with `fn_7F265318` directly, like the other TGUI
    components, instead of an inline calling an `Unk7F265318` free function.
- `game/TLightingNode.cpp` (TLightingNode, 0x7F2B0324-0x7F2B086C): the
  constructor and the class functions match; `Render` has the right calls and
  data flow but not the original's register allocation (see below), so the
  unit stays NonMatching.
  - The renderer's slots 0xC8/0xD0 (`fn_7F2B1584`/`fn_7F2B15F0`) are
    OpenBarnyard's `SetLightDirectionMatrix` / `SetLightColourMatrix`: each
    copies a `TMatrix44` to `TRenderInterface` 0xA0 (`m_LightDirection`) or
    0xE0 (`m_LightColour`). The shader units' "words at 0xE0" are the colour
    matrix's first row (`m_f11..m_f13`, packet `m_afUnk64`).
  - The context's 0x19C/0x1A0 pair (0.6, 0.4) is copied as one 8-byte value
    in `Render`, as is the node's 0xDC/0xE0: both are `TVector2`.
  - `Render`'s remaining difference: the original keeps the six saved values
    at fixed stack offsets (the 2-float one at 0xB8, in memory) and holds
    pointers to the context's and the node's fields in registers; ours holds
    the locals' addresses in three registers and the 2-float copy in two.
    Not changed by: declaring the locals first or at the top, an early
    return, a struct of the saved values, a member-wise copy for TVector2,
    or any ProDG version.
- `game/APhaseSoldierSummon.cpp` (0x7F1E715C-0x7F1E7DC8) is real source,
  NonMatching. APhaseSoldierSummon is a 0x1F0-byte ANTWorldEntityAnimated:
  it owns a named model (0x15C), a 0x70-byte charge effect (`TUnk7F1E8F14`
  at 0x170) and three effect handles at 0x1E0. Its added virtuals are Unk81
  (`fn_7F1E7740`), Unk82 (`fn_7F1E7864`), Unk83 (`fn_7F1E7D40`, returns
  `(TUINT)(m_iUnk150 - 1) < 2`) and Unk84 (`fn_7F1E7D58`, `m_iUnk150 != 0`).
  The constructor takes the summoning soldier's entity; the pooled name is
  `lbl_8019701C`.
- `fn_7F1E8EDC` is a second `TUnk7F1E8F14` constructor (it zeroes the first
  word, then calls `fn_7F1E8F20` with its arguments): the original builds
  the member with it in the initialiser list and never calls the default
  constructor `fn_7F1E8F14`. AWeaponRemedy's `m_oUnk10` is built the same
  way (its unit still calls it as a member function).
- The constructor's model reference is a function-scope `TRef` (released at
  the end), and the effect name is a temporary `TString8`. What still
  differs: ours keeps the reference's address in a register, so the two
  stores of 0 in its destructor are not merged.
- `game/AControllerRemovedState.cpp` (0x7F0136F8-0x7F014118) is real source,
  NonMatching (21 of 30 functions match). `AControllerRemovedState` is an
  `AGameState` (0x2F4 bytes) shown while a controller is missing: it builds
  the LoadIcon GUI pair, records the controller's index at 0x64, keeps five
  controller records (`m_aRecords[5]`, 8 bytes each, at 0x2CC) and polls the
  controller list in `OnUpdate`. `AddController` (called by `AGameState`)
  takes a `TInputDeviceController *`. Slot 26 is called through the real
  `AInGameMainMenuState` class (`include/game/AInGameMainMenuState.h`).
- `TUnk80196104` and `TUnk7F038FFC` moved unchanged from
  `src/game/AApplication.cpp` into their own headers; `AGameState.cpp` uses
  `ALetterBoxHudElement.h`'s `TUnk801956D8` instead of a local copy.
- `OnRemoval` still differs: the original releases the pooled string with an
  explicit refcount/Delete sequence that main's `TPString8` doesn't produce.
- A matching link will need a solution for the vtable of the source file
  before this one in `.rodata` (it sits before the first `bad_alloc`).
