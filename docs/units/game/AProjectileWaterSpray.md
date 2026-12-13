# Unit notes: `game/AProjectileWaterSpray.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8299-L8353 -->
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
  - `fn_7F18AB18` is one function, the member
    `AProjectileWaterSpray:: Unk7F18AB18`, called by main's `AWeaponWaterSpray`
    through the projectile pointer with the real `AParticle *` (Unk7F233D80) and
    `void *` (m_pEntity) arguments. The free declaration in
    `AWeaponWaterSprayImpl.h` was removed; `fn_7F19D1F0` in that unit now
    verifies (55 vs 55, 0 differ). The splash uses main's
    `TUnk80195D60::ms_pSingleton->Unk7F1E1590`, with no local extern or free
    declaration.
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

## AProjectileWaterSpray: hit callback matches, update follows the original

<!-- archive: L16304-L16304 -->
- The search callback (`TUnk8008C780Obj`) holds the spray projectile (`m_pUnk04`, now `AProjectile *`, set by a constructor in the update): the old code never set it. A trigger or water hit gets the hit entity's slot 32 (`Unk7F0836B8`) with the projectile's `TObject` part (null-tested pointer conversion) and three nulls; the old code called slot 31 with a vector. Verified.

<!-- archive: L16305-L16306 -->
- `Unk03` follows the original (297 vs 299, register choice and the 4-float copy loop's pointer): the spray's y velocity (0x24, not w at 0x2C) grows by 3.92 per second; the particle's direction is the normalised velocity with w 1 plus `m_vUnk50`; a surface hit with |normal·down| >= 0.75 spawns the 0.5 effect at the hit point, otherwise the splash effect plays facing back along the spray; a hit entity gets slot 33 with id 0x22.

