# Unit notes: `game/AWeaponFreezeRay.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6459-L6465 -->
- `game/AWeaponFreezeRay.cpp` (was `game/Unk7F191D90.cpp`) has its real source but
  stays NonMatching: the TClass, static name, `bad_alloc` block and 10 of the 20
  functions match; the remaining 8 functions differ in register allocation and
  TRef instantiation. The class is a Timmy weapon: it holds two counted models
  (`fx_snowflake`, `fx_glowwhite`), caches the "nozzle" joint of the first in a
  PowerupData object, starts/stops a snow effect from `fn_7F21D4E8`, and aims
  projectiles with the entity motor's damage float.

<!-- archive: L6466-L6471 -->
- The original writes its model references through `TRef` assignments whose
  decrement is emitted in a callee-saved register across calls (`subi` rather
  than `addi r9,r9,-1`), which keeps the null-increment branch alive. Writing
  the same TRef assignment in the source produces the branch in `r0`, which
  ProDG folds away; this accounts for most of the remaining differences in the
  constructor, destructor, Unk64, Unk7F18B490, Unk70 and Unk7F18BA10.

<!-- archive: L6472-L6473 -->
- The entity's damage part at 0x9C is read through `ANTWorldEntity::m_pMotor`
  (the same object `AWeaponGhostFist` queries) instead of a byte cast.

<!-- archive: L6474-L6477 -->
- `AModelInstance.h` gained four model helpers and `TUnk80195C20.h` two
  projectile-fill helpers. `TUnk7F22CF48Obj` already has
  the velocity vector at 0x20; only the six freeze-ray tuning floats at
  0x78..0x90 needed splitting out of `TUnk8019599CInner::m_aUnk78`.

## Model release: test the reference first

<!-- archive: L15810-L15817 -->
- The original releases a model held in a `TRef<AModelInstance>` as
  `if (ref) { AModelInstance *p = ref.Get(); ref = TNULL; mgr->Unk7F05F410(p); }`.
  Drafts wrote it without the test, or with the test on `Get()`'s result;
  both give different code. With the test first, these destructors match:
  AProjectileWaterCannon, APropPortal, ASyndicateGruntW,
  AProjectileGhostWail, APropPrismMain, AWeaponFreezeRay,
  APickupInvulnerability, and AProjectileGhostRageVortex (which also reads
  the manager inside its loop instead of once before it).

## ASyndicateGruntBehaviour and APropShieldGenerator (2026-12-06)

<!-- archive: L16448-L16448 -->
- `game/AWeaponFreezeRay.cpp`: `Unk74` matches with `TVector4 vPosition = oMatrix.GetTranslation(); return vPosition;`. `Unk7F18B490` matches: the first model's `Unk7F05C010` gets the on/off flag (the old source passed 0), the model reference is a temporary (`m_pUnk18->GetModelRef()->Unk7F05C25C(...)`, released straight after the call), and the effect starts at `oMatrix.GetTranslation()`. `Unk70` is 51 off with the temporary reference; the original copies the translation row through a pointer and stores the same registers into the effect.

<!-- archive: L16449-L16449 -->
- `AWeaponFreezeRay::Unk7F19285C` matches: the first model's scale is `TVector4(m_fUnk8C, m_fUnk90, m_fUnk8C, 1.0f) * a_fValue` (the old source multiplied by `m_fUnk90`), and the gun model's scale is set through the temporary `m_pUnk18->GetModelRef()`. `Unk7F18BA10` is 14 off (was 120): `vPosition = oMatrix.GetTranslation()`, the charged branch copies the matrix's forward row back into `vDirection` and builds `vFireDirection` and `vExtra` as initialised locals, and the plain branch is `TVector4 vDirection = a_rVec * (...)`. Left: the original stores the forward row into `vDirection` with r1-relative stores, ours through the variable's address register.

