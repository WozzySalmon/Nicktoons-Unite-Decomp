# Unit notes: `game/APropCalamitousBarrier.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6250-L6250 -->
- `game/APropCalamitousBarrier.cpp` (was `game/Unk7F1277E8.cpp`) has its real source but stays NonMatching: nine functions still differ (the constructor, destructor, slot 34/11 bodies, the model-transform loop and the bomb-search loop). The source is kept with the names and layout checked from the original; the build links the original bytes.

<!-- archive: L6251-L6251 -->
- The unit holds two objects: a 0x2C-byte bomb manager (`TUnk7F1277E8`, allocated by AWeaponBubbleWand, singleton at lbl_80195B90) with two three-element entity arrays, and `APropCalamitousBarrier`, a prop whose three fading models are driven by four `TUnk7F1F6E64` animated values and properties `FadeCycleTime`, `AlphaRangeMin`, `AlphaRangeMax` and `UVScroll*`.

<!-- archive: L6252-L6252 -->
- The manager's constructor and destructor only match when the singleton pointer is written by an inline base constructor/destructor: GCC otherwise stores the vtable before the singleton, while the original stores the singleton first. Its virtual destructor gets ProDG's implicit `if (mode & 1) TFree(this)` epilogue, so no explicit free is needed in the source.

<!-- archive: L6253-L6253 -->
- The original calls the default `TUnk7F1F6E64()` constructor at 0x188 and 0x1A8 after its scalar initialisers, and zeroes the three model references between them. Writing those scalars in a constructor initializer list puts them before the member constructors; writing them in the body does not. The implicit destructor of the reference array produces the second (reverse) release loop in the original destructor.

## APropCalamitousBarrier / APropIgnitableBreakable constructors

<!-- archive: L15438-L15439 -->
- APropCalamitousBarrier's constructor resets its three model TRefs in the
  body (`m_aModels19C[i] = TNULL` in a loop of 3).

<!-- archive: L15440-L15444 -->
- APropIgnitableBreakable's constructor: all of its own scalars are member
  initialisers; the body sets the base fields (m_fUnk254/250 from the size
  vector's y/x, ObjectWeight 0, m_iUnk204 1, m_vUnk170). lbl_80196F90 and
  lbl_80197230 are TPString8 globals (the copy constructor's compare).

## Model release: test the reference first

<!-- archive: L15818-L15824 -->
- Applied across all model-releasing code (kept only where nothing got
  worse): `~AProjectileAirBlastVortex`, `~AWeaponAirBlaster`,
  `~APropCalamitousBarrier`, `~AProjectilePopperMine` and the `Unk06`
  deactivation of AProjectileCrockerSpawnGrunt, AProjectileCrockerToyBlast
  and AProjectileWaterCannon now match; `~APropShieldGenerator`,
  `~AWeaponFoamGloves` and AProjectilePopperMine's `Unk06` moved closer.

## ASyndicateGruntBehaviour and APropShieldGenerator (2026-12-06)

<!-- archive: L16456-L16456 -->
- `APropCalamitousBarrier::Unk7F084654` matches with temporaries: `m_pAnimD0->GetModelRef()->Unk7F05BBDC(Unk7F083F24())` and the same call for each of the three models.

