# Unit notes: `game/AProjectileAirBlastGrenade.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6214-L6249 -->
- `game/AProjectileAirBlastGrenade.cpp` (was `game/Unk7F17845C.cpp`) has its real
  source but stays NonMatching: the destructor (141 vs 142 insns) and the two
  collision/update helpers `Unk7F178AD0` (440 vs 464) and `Unk7F179210`
  (267 vs 282) still differ in instruction order and register allocation. The
  other 13 functions and the static initialiser compare VERIFIED.
  - The class is a 0xD0-byte `AProjectile`: two counted models named
    `jimmy_wpnsphere`/`jimmy_weaponglow`, a pooled-name effect at 0x60, and
    a flying stage (`Unk03` -> fn_7F178AD0) and a falling stage
    (`Unk03` -> fn_7F179210). The latter asks fn_7F075B94 for nearby entities
    and calls slot 33 on players, enemies, shields, interactable props and ice
    cubes. The projectile at 0xC0 is an `AProjectileAirBlastVortex`: its
    slot 11 takes the matrix and fn_7F17A1E0 returns its model matrix.
  - The rename of fn_7F17A1E0 to `Unk7F17A1E0__FP25AProjectileAirBlastVortex`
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
  - `AEntityHash::Unk7F075B94` (then `TUnk801959A0`) reads a seventh
    argument in this unit's call (fn_7F1793B4); it is `a_iUnk2` in
    `AEntityHash.h` now, and the call passes 0 for it.
  - `TUnk7F16D7CCVTable` was removed (the projectile at 0xC0 is an
    `AProjectileAirBlastVortex`, so its slot 11 and fn_7F17A1E0 are used
    directly). The object's `_GLOBAL_.I/.D` names are already
    `GetClass__C26AProjectileAirBlastGrenade`, matching the original's, so no
    static-initialiser renames were needed.

## AProjectileFreezeRay trace helper and query callback

<!-- archive: L20103-L20107 -->
- AProjectileAirBlastGrenade: both updates rewritten from the asm (`Unk7F178AD0` 464/464 with 2 instructions in swapped order, `Unk7F179210` 282/282 with the player/enemy class registers r20/r21 swapped).
  - `m_pUnk48` is the thrower, an `ANTWorldEntity *` (not `TUnk7F16D7CC *`): the code reads its collision object at 0x20 and its translation's y at 0x64, and passes it to the targets' slot 33 as a `TObject *` (+0x18, null-checked); the old draft passed `this`. The setter is now `Unk7F1789E8(ANTWorldEntity *, TINT, TFLOAT)` (symbol renamed); ACalamitous and AWeaponAirBlaster pass their entity without the old casts (their fncmp results are unchanged).
  - The vortex helper `Unk7F17A1E0` takes its output vector (`(AProjectileAirBlastVortex *, TVector4 &)`, symbol renamed): the original passes the vortex in r3 and the vector in r4, which `fn_7F05BF24` fills in.
  - The 0x50 "position" copies are the direction matrix's translation row (`oDirection.SetTranslation(...)`); the matrix is declared before the direction vector. The trace uses the same forms as AProjectileFreezeRayCharged (`pHits`, `Begin`/`End`, the iterator's `operator->`/`operator==`, `DotProduct3`); the old draft tested the thrower's 0x3C instead of the hit's and had the second entity check inverted (`(A && B) || !A`).
  - `Unk7F179210`: the scale test is against 0.0 (`!(fScale <= 0.0f)`), the size is computed as `fSize = m_fUnk4C / cfg; fSize = (m_fUnkCC - 1) * (1 - fSize) + 1`, and the hash loop uses `continue` for the height test and the inline `TObject::IsA` (with `GetClass()->IsA` ProDG does not lift the five class addresses' `lis` out of the loop).

## Routine .rodata fixes (batch)

<!-- archive: L21145-L21150 -->
- ADeathZone, AGhostRat, AProjectileAirBlastGrenade,
  AProjectileCrockerSeekerMissile, TLightingNode, TUnk7F017890,
  TUnk7F20CD9C, Unk7F1DB0E0, Unk7F1F4810, toshi/TSceneObject: `.rodata`
  bytes now match after the routine fixes (`TRenderName.h`/`TTextureFactory.h`
  after `<new>`, original function order, trailing -1.0f stand-in where
  needed). TSceneObject's order still differs around fn_7F2B1C00..1D08.

