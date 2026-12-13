# Unit notes: `toshi/TGUIInputContext.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L34-L82 -->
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
    by value (its callers, e.g. in `toshi/TGUIInputContext.cpp`, pass an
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

<!-- archive: L8354-L8362 -->
- `toshi/TGUIInputContext.cpp` (was `game/Unk7F26245C.cpp`) has its real source
  but stays NonMatching: most functions verify, but `GetStringDimensions`,
  `BreakStringEuropean`, TGUIInputContext's constructor/destructor and
  `UpdateStatusDisplay` still differ in register allocation and store order. All
  of the unit's functions are declared without `__asm__` labels and renamed in
  `symbols.txt` to ProDG's mangled names. The two destructors that free their
  object are real destructors; ProDG's generated D0 wrapper supplies the
  in-charge flag test. `TPString8` and `TRef<TPooledString16>` handle the
  counted objects, with main's copy-order fix for `TPString8`.

<!-- archive: L8363-L8375 -->
- The unit holds more than one source file's code. The counted command object
  (`__12TUnk7F26245C`-`Unk7F262524`) and the TGUIFont text layout
  (`GetFontHeight`-`BreakStringEuropean`, apart from `Unk7F26252C`, which is
  TGUIInputContext's accessor) belong to earlier source files: their rodata
  (the floats/strings before 0x800AAE38 and the vtable at 0x800AAE08) is not
  owned by this unit, so the unit should be split there. Done: they are now
  `toshi/TGUIFont.cpp` (0x7F26245C-0x7F262DB4, `.rodata` 0x800AADE8-0x800AAE38:
  "bad_alloc", the stripped "%c", "U+%04x", "%x" format strings (a `TSTRIPPED`
  stand-in) and the vtable), and TGUIInputContext starts at 0x7F262DB4. `TUnk7F26245C` is one
  class whose 0x10 bytes of data put the vptr at +0x10, so GCC writes the
  store; its vtable is `_vt.12TUnk7F26245C`. `TUnk7F263134`'s vtable is
  `_vt.12TUnk7F263134`, in this unit's rodata. The linked rodata range is
  0x800AAE38 (this file's `bad_alloc`) to 0x800AAEC0 (the next file's).

