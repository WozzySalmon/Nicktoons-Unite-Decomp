# Unit notes: `toshi/TSkeleton.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L482-L518 -->
- `toshi/TSkeleton.cpp` (0x7F2A1A50-0x7F2A3C18, split from
  `game/Unk7F2A178C.cpp` after `toshi/Unk7F2A178C.cpp`, the 16-bit
  case-insensitive compares and `_itoa`, and `toshi/Unk7F2A1950.cpp`, the
  OS heap setup and GCInit) is OpenBarnyard's TKeyframeLibrary, TSkeleton
  and TAnimation code. 38 of 41 functions match; the file's own fncmp list
  shows which don't. Found there:
  - `UpdateState` (`fn_7F2A2D4C`) matches: OpenBarnyard's, without the
    force flag and the duration division (the sequence time goes to
    `GetKeyPair` as it is), with Slerp called directly, the translation
    scale set from the library first, and the four list ends kept as
    iterator locals (the stack order is rotation, position, the bone
    matrix, the iterators, the decompressed keys). Greater-than tests are
    `!(a <= b)` (the `cror` form). `TSkeletonBone`'s parent index is at
    0xAE (the name is 29 bytes; 0xB0 is unknown). The registers matched
    only with the C-style declarations at the top of the function
    (`pSeq`, `pSeqBone`, both key pointers, `pAnim`, `fLerpProgress` and
    the four key-library pointers, each one variable for both loops), the
    debug flag as `if (...) = TTRUE; else = TFALSE;` (not a `||`
    assignment), an iterator pointer local `pAnim = it`, `GetKey`/
    `GetBone` inlines, and `fWeightRatio / (fWeightTotalRatio +
    fWeightRatio)`.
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
  - `AddAnimationFull` (`fn_7F2A2660`) matches with de Blob's `TUINT32`
    flags parameter cut to a `TUINT16` local before the OR (a promoted
    `TUINT16` parameter gives no `clrlwi`, and a cast inside the
    expression folds into the `ori`), the then-arm weight read back from
    `m_fDestWeight` (keeps the loaded f0), the blend-in test as
    `if (speed > 0.0f) {...} else {...}`, and `m_fDestWeight` stored
    before `m_fBlendOutSpeed`.
  - A static member of a class with constructors that the original has in
    `.data` (`ms_vTranslationScale`) is defined as a plain struct with the
    member's asm name, or the static initialiser builds it.
  - The `_GLOBAL_.I` name comes from the file's first initialised global
    definition, data too: that struct is defined after `fn_7F2A1A50`.
  - A name test that keeps its 0/1 value (then `== TTRUE`) is an inline
    member `len == n ? Compare(...) == 0 : TFALSE` (`&&` gives other code),
    and the length comes from `String8Length` before the stored length is read.
  - `GetKeyPair` (`fn_7F2A35A4`, 95%, 92 vs 91): OpenBarnyard's search
    with the compares written time first (`a_fTime > key`), the forward and
    backward searches each ending in its own `return (t - from) / (to -
    from)` (cross-jumped like the original), the backward one before the
    "right on the key" case. The keys are `m_aKeys[i].m_fTime` with
    `TSkeletonSequenceBone::Key` byte-aligned (`packed`): that gives the
    original's `add r9, r3, r9; lfs f0, 0x4(r9)` and the two separate
    `subi rX, r11, 1` for the last key. Left: the time is copied to f13
    (`fmr f13, f1`) because local-alloc gives the "from" time f1 (it is
    tied to the division's output); the original keeps the time in f1 and
    the from time in f0. The permuter found nothing but a zero variable
    (no change to the `fmr`).

## Named animation units (swarm nw)

<!-- archive: L12771-L12778 -->
- **`ANamedAnimation.cpp` (0x7F022F6C-0x7F0238EC, was `Unk7F022F6C.cpp`, linked, all 17 functions verify)**: `TUnk7F022F6C` is OpenBarnyard's `ANamedAnimation` (the retail game has no transition set): `"ExportedName"` at 0, `"Name"` at 4 (the old header had them the other way round; `ANamedAnimationSet` keys its map by the name at 4), the sequence number (a `TINT16`), the overlay flag from the sequence (0xC), `"Static"` (0x10), `"Loop"` (0x14), blend-out, blend-in, weight and speed (0x18-0x24), the duration (0x28), the allocator (0x2C), the breakpoints sorted by time (0x30) and a flag (0x44). `fn_7F02338C` is `Create` (reads the properties, reserves exactly the number of `"Breakpoint"` blocks, attaches each), `fn_7F02322C` fills it from a name with a `TUnk7F023748` (blend-in 0.3, blend-out 0.3, weight 1, speed 1, loop 0; the game keeps a default one in `lbl_800E8B40`, made by this unit's static initialiser), `fn_7F02312C` resets it to the name `"null"`, `fn_7F0235F4` is `AttachBreakpoint` (sorted insert through `T2SortedVector::FindInsertionPoint`, growing by 2 first when full).
  - The breakpoint list is `T2SortedVector<AAnimationBreakpoint *, T2DataVector<AAnimationBreakpoint *>, TUnk7F022F6CSort>`. `T2DataVector` (`include/toshi/T2DataVector.h`) is the dynamic vector without the virtual destructor (the object has no vtable pointer after the data: the word at 0x44 is a flag, set to 0 by the constructor). Its member functions are defined outside the class, so they are the out-of-line template instances at the end of the unit (`Clear`, `Reserve`, `Grow`, `Capacity`, `Iterator`, `InsertBefore`); `Size` is the instance in `AApplication`'s range (`fn_7F006204`, offered by `OfferTemplateInstances`). `T2SortedVector` got a default and a three-argument constructor (additive).
  - **`GetSequenceID` through an inline wrapper returning `TINT16`** gives `extsh r3,r3; mr r11,r3; sth r3,8(r31); cmpwi r11,-1` (the original's shape in both `fn_7F02322C` and `fn_7F02338C`); a `TINT16` local or `(TINT16)` cast gives `extsh r3,r3; sth; cmpwi r3,-1` without the copy. `static inline TINT16 GetSequenceId(TSkeleton *, const TCHAR *)` and `m_iUnk8 = GetSequenceId(...); if (m_iUnk8 == -1)` match.
  - In `Create` the three default stores (`m_fUnk1C = 0.3f; m_fUnk18 = 0.3f; m_fUnk20 = 1.0f;` after the overlay and duration stores) fix which of `f12`/`f13` holds the 0.3 (the original loads 0.3 first).
  - The destructor deletes the breakpoints by index (`Size()` once, `At(i)` with the offset added to the base), then `Clear()`; the vector's own destructor does a second `Clear` and the `Reallocate(0, 4)`.
  - The `.rodata` after the constants of `__12TUnk7F023748` is the text of a breakpoint listing function the linker removed (`ListBreakpoints`, `TSTRIPPED`, "\tanim=[%s] snd=[%d] time=[%.2f]\n"); it must not include `AAnimationBreakpointSound.h` (its `UnkStripped` adds an empty string to `.rodata`).
  - Header moves: the class, `TUnk7F023748` (now with a real constructor, `__12TUnk7F023748`; the callers' `oVec.Initialise()` lines are gone) and `TUnk7F05BBAC` are in `include/game/TUnk7F022F6C.h` (included by `ATimmyWeapon.h`). `m_oBreakpoints.m_iCount/m_ppBreakpoints` became `m_iNumElements`/`m_poElements` in `AAnimationBreakpoint.cpp`.

