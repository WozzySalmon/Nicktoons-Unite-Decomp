# Unit notes: `toshi/TQuaternion.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L222-L251 -->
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

## game/ANTWorldEntity.cpp (was Unk7F081F8C, Matching: all 99 functions)

<!-- archive: L13622-L13622 -->
- `TQuaternion` gained OpenToshi's user-declared copy constructor (`{ *this = a; }`): the constructor's store order needs it.

<!-- archive: L13623-L13623 -->
- Slot changes found here: slot 7 of `ANTEntityComponent` takes a `TBOOL` (APlayerInputComponent's override renamed to `Unk7__21APlayerInputComponenti`), slot 21 is `TBOOL Unk7F083358(const TVector4 *a_pPlanes, TINT a_iCount)` (a plane test), slots 70 and 71 return a `TVector4` and take no arguments.

<!-- archive: L13624-L13624 -->
- Matching ideas: `Unk7F082520` needs each branch's own `Rotate` call and `double` `TMath::Abs`; `Unk5`'s `switch` lists its cases in the order 0, 10, 1, 2 (block order); `Unk7F083758` is `TVector4 v = *Unk7F084640() * 2.0f`; `Unk7F083804` uses early returns (two tail-merged `return 1` blocks).

<!-- archive: L13625-L13626 -->
- `.bss` ends at 0x80126C78: the 8 bytes after `ms_oNameMap` are never referenced, and an 8-byte placeholder static would go to `.sbss`, so they stay in dtk's automatic gap unit.

