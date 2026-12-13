# Unit notes: `game/AWeaponAirBlaster.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7745-L7745 -->
- `game/AWeaponAirBlaster.cpp` (was `game/Unk7F18BB00.cpp`) has its real source but stays NonMatching: six functions still differ, mostly in ProDG's register allocation (the original keeps `this` in r31 in the destructor and the loop counters in r31 in the constructor, while this source gets r30/r31 swapped). All twelve inherited vtable slots match `AWeapon` and slot 13 is the blaster's own; its `TClass` is registered with `TObject` as parent, as in `AWeaponWaterSpray`. The weapon owns three 0x70-byte effects (`TUnk7F1E8F14`, the class main shares with APropTutorial), constructed as a real array at +0x40, +0xB0 and +0x120, three counted models (`TRef<AModelInstance>`, including AWeapon's `m_pUnk04`), and fires `Unk7F18C154`/`Unk7F18CCB4` directly from the player code. Against main's headers this uses `AModelInstance::Unk7F05BBDC(const TMatrix44 &)`, the projectile classes' `Unk7F1776BC`/`Unk7F1789E8` declarations, `TUnk7F1E8F14`'s argument order, `TUnk7F21D4E8::Unk7F22CE88Ex` (r3 is the effect manager), and the split `m_fUnk44`/`m_fUnk48` of main's `TUnk8019599CInner`. The object at `TUnk8019599C::m_pUnk4C` has its own class, `TUnk801959C4C`, in its own header: it is a larger object than the 0x38-byte `TUnk7F039648` at AApplication+0x4C, and main's `AApplication.h` is unchanged. The four zero bytes after "bad_alloc" are covered by `UnkStripped()`: it stands for an unknown inline member of AWeaponAirBlaster that returned the empty string and was removed by the original linker, so the original function's address is not known. The 2-pi value is the literal 6.2831855f; the one-shot value used by the second projectile call is a function-local static with its compiler guard (the original's lbl_80197410/14). Matrix rows are read with `GetTranslation3()`, `GetTranslation()` and `AsBasisVector4()` (the first two were added to main's TMatrix44.h from OpenBarnyard). Main's `TTextureFactory.h` and `AWeaponGhostFist.h` now bring two extra "ribbon" strings into this unit's .rodata that the original does not have; with a NonMatching link the original data is still used, but that would need stand-ins if this unit were switched to Matching.

## Model release: test the reference first

<!-- archive: L15818-L15824 -->
- Applied across all model-releasing code (kept only where nothing got
  worse): `~AProjectileAirBlastVortex`, `~AWeaponAirBlaster`,
  `~APropCalamitousBarrier`, `~AProjectilePopperMine` and the `Unk06`
  deactivation of AProjectileCrockerSpawnGrunt, AProjectileCrockerToyBlast
  and AProjectileWaterCannon now match; `~APropShieldGenerator`,
  `~AWeaponFoamGloves` and AProjectilePopperMine's `Unk06` moved closer.

## v = a * b sweep (closer only)

<!-- archive: L21699-L21705 -->
- `tools/trysub.py` rewrote `v.Multiply(a, b);` as `v = a * b;` (the
  operator builds a temporary and copies it) in 33 units and kept 21 places
  in 13 units; most of them fix the instruction count (ASkinShaderHAL::Render
  51 -> 5 short, AModelInstance fn_7F05C418 16 -> 0, AProjectileAirBlast
  Unk03 24 -> 8, AWeaponAirBlaster Unk7F18C500 22 -> 5, TUnk7F2204E4 Unk14
  25 -> 4). The `Add`/`Substract` forms (one and two arguments) kept nothing.

