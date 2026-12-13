# Unit notes: `toshi/TMatrix44.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6186-L6189 -->
- `TMatrix44::Multiply` writes into a local matrix, which the original copies
  to a second local before using its forward and translation rows; writing the
  vector result into separate locals instead of those rows adds a whole stack
  frame's worth of code (98 vs 95 instructions in Unk7F14A35C).

<!-- archive: L6190-L6192 -->
- ProDG picks different store orders for the same TVector4 literal depending
  on the surrounding expression: the two constructors differ from the original
  only in the order of two `stfs`/`lwz` pairs (8 and 12 instructions).

<!-- archive: L6193-L6195 -->
- The two matching destructors of the helpers use an explicit pointer-induction
  release loop; the compiler still keeps one extra CR save and emits 4 more
  instructions than the original.

<!-- archive: L6196-L6196 -->
- Every function this unit defines (including the two inline members and the local `_GLOBAL_.I/.D` names) is renamed in `symbols.txt` to its compiled mangled name.

<!-- archive: L11732-L11758 -->
- `toshi/TMatrix44.cpp` (was `game/Unk7F292AE8.cpp`, 0x7F292AE8-0x7F293CE8)
  is OpenToshi's (de Blob) TMatrix44; NonMatching, 25 of 29 functions match.
  The file owns its `.rodata` (0x800ADF30-0x800ADFB0, bytes match) and `.bss`
  (IDENTITY and a zero matrix, 0x8012EE10-0x8012EE90).
  - The code differs from OpenToshi in places: InvertOrthogonal transposes
    and then rotates the negated translation (RotateVector), and RotateX/Y/Z
    exist twice with the same code (the game calls the second set,
    `Unk7F293218/2B8/358`; TTransformObject the first).
  - `Unk7F292E54` (left-handed basis test) matched only through
    OpenBarnyard's inline `TVector3::DotProduct` on a local cross product.
  - Seven stripped functions left constants (see TMatrix44.h); Invert,
    IsOrthonormal and IsOrthogonal are OpenToshi's, the others are made-up
    stand-ins that give the same bytes.
  - Still different: Multiply (fn_7F292D00) keeps `&right.m_f12/13/14` in
    registers and indexes them by `i * 16`; neither `Get(i, j)` as a flat
    or 2D array nor `(&m_f12)[i * 4]` gives that (Add and the scalar
    multiply need the flat form). LookAtDirection (fn_7F2933F8) holds the
    cross product's address in r29 (the original uses 0x18(r1)).
    MatToQuat (fn_7F293890) has its z branch once, in the middle, reached
    from both the y test and the x test; written with `!(a <= b)` tests it is
    89 instructions off. SetFromQuaternion is 2 instructions off (one product
    scheduled later); orders of statements and locals tried.
  - Callers fixed on the way: ASkinShaderHAL's 8-argument `fn_7F2935F4` call
    is RotateVector of the packet's floats at 0x70, and its `fn_7F292D94`
    calls are member calls (this = weight * bone); TVertexFactoryResource's
    8-argument `fn_7F292C28` is Transpose into the viewport's projection
    matrix at 0x3D0 (now a TMatrix44).

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20814-L20818 -->
- `toshi/TMatrix44.cpp` `fn_7F293890` (141 vs 144): the original's z-case
  block is shared by two branches and reloads m11, m33 and m22 from
  memory; if/else trees with the case written twice don't do that, and the
  permuter found nothing better in 300 s.

