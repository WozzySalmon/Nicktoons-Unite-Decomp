# Unit notes: `game/AProjectilePopperMine.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8292-L8292 -->
- `game/AProjectilePopperMine.cpp` (was `game/Unk7F1875A8.cpp`) has its real source but stays NonMatching: 11 of 20 functions VERIFIED after the symbol renames. The class is a 0x80-byte AProjectile with three `TRef<AModelInstance>` models (body, pulse, glow), a five-state timer machine in `m_iUnk5C`, a `TUnk7F1E16F0` particle emitter at 0x6C and an entity pointer at 0x7C. Its `.rodata` range 0x8008C2A0-0x8008C4B0 matches the original byte for byte; the seven differing function bodies are register-allocation/stack-layout differences plus a few search/effect argument lists.

<!-- archive: L8293-L8293 -->
- Built against main's headers: `AEntityHash::Unk7F075B94` (seven arguments), `TUnk801958E8::Unk7F063110`/`Unk7F063950`, `TRef<AModelInstance>` assignment for release, main's `ANTCharEntity::m_iUnk2B4`, `TUnk7F063540WaterBombResult::m_pUnk34` for the hit's TObject, and the four-argument `TUnk7F21D4E8` (fn_7F21D4E8 reads only r3-r7; the extra registers the original leaves at the explosion call are ignored). lbl_801958A0 comes from main's `AWeaponGhostPhaseableImpl.h`; `TMatrix44::IDENTITY` replaced the extern matrix. No hand-written refcount code, null-local variables, byte casts or second names for one function remain.

<!-- archive: L8294-L8294 -->
- `TUnk80195B70.h` (main's version) gained `m_fUnkC`, `m_fUnk10` and `m_fUnk20` inside `TUnk80195B70Inner` by splitting its padding: fn_7F1879F8 and fn_7F18870C read these floats through the pointer at lbl_80195B70+0. Unused `TUnk7F1E16F0()` and the `(void)` expressions were removed.

<!-- archive: L8295-L8295 -->
- `TUnk80195DB8.h` was added for the object at lbl_80195DB8. `Unk7F1FF90C` is declared once, as its member; `APropCrockerValve.cpp` was changed from a free declaration with an explicit this to a call on that singleton, and its fncmp result is unchanged (16/19 VERIFIED, 1 differ). The APropCrockerValve pooled names are declared as TPString8 rather than TINT so the same addresses pass by const reference.

<!-- archive: L8296-L8296 -->
- Two copies of 0.017453294f in the original `.rodata` are needed: one folds into the -90-degree rotation, the other stays separate for Unk05's random spread. The trailing stripped `-1.0f` comes from the TSTRIPPED `UnkStripped1()` member declared in the class.

<!-- archive: L8297-L8297 -->
- The case-2 branch test was inverted (`if (fTime > 0.2f)` first) so ProDG emits the original's constant at lbl_8008C354 (0.75f) with lbl_8008C348 (0.5f) instead of swapping the two load addresses; the byte values themselves never differed.

<!-- archive: L8298-L8298 -->
- `_GLOBAL_.I`/`.D` stay UNVERIFIED because of their local `__static_initialization_and_destruction_0` target; `objdump -t` confirms the compiled names already agree with the original.

## Model release: test the reference first

<!-- archive: L15818-L15824 -->
- Applied across all model-releasing code (kept only where nothing got
  worse): `~AProjectileAirBlastVortex`, `~AWeaponAirBlaster`,
  `~APropCalamitousBarrier`, `~AProjectilePopperMine` and the `Unk06`
  deactivation of AProjectileCrockerSpawnGrunt, AProjectileCrockerToyBlast
  and AProjectileWaterCannon now match; `~APropShieldGenerator`,
  `~AWeaponFoamGloves` and AProjectilePopperMine's `Unk06` moved closer.

## AProjectilePopperMine: blast is 8 off (was 132)

<!-- archive: L16210-L16210 -->
- `Unk7F1888E0` reads the owner's flag (`m_iUnk2B4`) without a null test, passes `&m_vUnk10` itself to `AEntityHash::Unk7F075B94`, indexes the results by `i`, and uses the inline `TObject::IsA`. A character is skipped when slot 45 (`Unk7F084688`) or slot 85 (`Unk7F0803B8`, vtable 0x2A8) returns non-zero; the old code tested slot 52. A shield is hit with a fresh copy of `m_vUnk10`; the owner is re-read for each hit.

<!-- archive: L16211-L16212 -->
- `Unk7F1888E0` matches: the shield branch copies `m_vUnk10` through a const reference (`const TVector4 &rPosition = m_vUnk10; TVector4 vPosition(rPosition);`), which gives the original's x, y, z, w load order and registers; a default-constructed copy, field constructor, `AShield` cast and a local entity pointer were all worse or equal.

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18880-L18887 -->
- AProjectilePopperMine `Unk7F188B00` verified (`TVector4 vVelocity =
  VEC_NEGY * 8.0f; m_vUnk20 = vVelocity;`). `Unk7F18870C` rewritten from
  the original (117 vs 117, 55 differ): each hit entity is re-read from
  the result array; it triggers when the owner's `m_iUnk2B4` is 0 and the
  target (slot 52 and `m_iUnk2B4 != 0`) or is a player, or when the owner's
  is set and the target passes slot 52 with `m_iUnk2B4 == 0`, and slot 45
  is 0. The draft's flag logic was different. Left: the original hoists the
  two class-address high halves and `pChar + 0x18` into saved registers.

## AProjectileFreezeRay trace helper and query callback

<!-- archive: L20115-L20120 -->
- `game/AProjectilePopperMine.cpp`, rewrite pass: `Unk05` and `Unk06` verify; `Unk7F18870C` is down to 17 register differences (from 55), `Unk7F1888E0` 8, `Unk03` not yet rewritten.
  - `Unk05` assigns each model `TRef` from `lbl_801958A0->Unk7F05F25C(TString8("..."))` and then calls through the member with no null test. The three spawn angles are `GetFloatMinMax(DegToRad(5.0f), DegToRad(30.0f))`, where `DegToRad` is a file-static inline: the original multiplies 5 and 30 by 0.0174533 at run time for every call, which only an inline parameter gives (a literal product is folded).
  - `Unk06`'s explosion call takes its two model names as `TString8` temporaries, the colour as a `TVector4` temporary and 1 (not 0) as the integer after it; the explosion singleton is read into a local first (`r28`, loaded before the strings are built).
  - `Unk7F18870C` uses the inline `IsA` (class addresses hoisted out of the loop) and tests the player class through `TObject &rObject = *pChar;` (the original keeps `pChar + 0x18` in a register); `this`/`rObject` and the result array/offset registers are still swapped.
  - `Unk03` rewritten from the asm (69.8% to 99.2%, 662 vs 661 instructions): an empty `case 0`, the speed added in both arms of an `if` (`m_vUnk20.y += dt * ...`; the original loads `y` in each arm), the body matrix built in an `if (m_pUnk4C)` block (`SetTranslation(m_vUnk10)`, `Unk7F2933F8(vDirection, VEC_NEGY)`, `Unk7F293218(DegToRad(-90.0f))`), an unused 256-entry hit list that is still cleared, then `Unk7F063110` with a hit normal, the box (0.2, 0.2, 0.2, 1) and an int out. A shield that is not a popper shield detonates (`Unk7F1888E0`); otherwise `Unk7F063950` either lands the mine (identity matrix turned to the surface normal, forward and up rows swapped with up negated when the normal is not within 0.9 of +Z, translation at the hit 0.09 lower, state 2) or bounces it (`m_vUnk20 -= normal * 2 * dot`, halved, `y = 3`, `m_vUnk10 += m_vUnk20 * dt * 3`). Both dot products go through `TVector4::DotProduct3`, which keeps `&VEC_POSZ` in one register and re-forms `&vNormal` as the original does. Case 2 grows the body to full size over 0.1 s, shrinks it to 1.0 by 0.2 s and then arms (state 3); case 3 pulses the ring every second and blinks the glow faster in the last 3 seconds before `Unk7F188B00`; case 4 lifts the mine for 0.3 s.
  - Left in `Unk03`: the swapped forward/up rows copy the saved forward row through a base register (`addi r6, r1, 0x14C0`, the one extra instruction) where the original reads it straight from the frame; no form of the copy tried (copy constructor, default plus `=`, by-value helpers, `Negate3(v)`) removed it. Case 2's two zero stores come out as 0x60 then 0x64 (the original stores 0x64 first) in either source order.

## game/AProjectilePopperMine: Unk03 matches (+2644)

<!-- archive: L21735-L21743 -->
- Four natural forms together: `p->IsA(&AShieldPopper::ms_oClass)` (the
  TObject inline keeps the class address in r30 across the GetClass call),
  the matrix row swap as `vForward.Negate3(vForward); oMatrix.SetBasisVector4(
  BASISVECTOR_UP, vForward);` (as APropBomb), every model scale through
  `AModelInstance::SetUnk20(f)` instead of `m_vUnk20.Set(f, f, f, 1.0f)`, and
  `m_fUnk60 = 0.0f;` before `m_fUnk64 = 0.0f;`. Each one alone left the
  function hundreds of instructions off (a one-instruction size difference
  moves every branch target), which is why the sweeps rejected them singly.

