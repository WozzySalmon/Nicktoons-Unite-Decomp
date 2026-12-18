# Unit notes: `game/AProjectileAirBlast.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6098-L6098 -->
- `game/AProjectileAirBlast.cpp` (was `game/Unk7F1771B4.cpp`) is linked NonMatching. The unit builds Jimmy's air-blast cone: `AProjectileAirBlast` (0x60, alignment 16, parent `AProjectile`) owns an `AAnimatableObject` and a named animation, sets up a bone-attached cone on launch, counts down while following the owner's matrix and traces the cone through the OPCODE world. Ten functions, the class registration and the static initialiser verify.

<!-- archive: L6099-L6099 -->
- The three remaining differences are `Unk7F1776BC` (launch), `Unk03` (update) and `Unk7F1781D8` (animation setup). Their call sequences and data are correct; ProDG reloads `m_pUnk40` before `fn_7F024674` where the original reuses r3, keeps different registers for the local vector and TRef temporary, and emits a different last vector expression. Source forms tried: direct/copy construction of the model TRef, default-plus-assignment, raw-pointer and by-value accessors, local pointers to the model and animation, a named vector difference, reordered timer arithmetic, and ProDG 3.5/3.8.1/3.9.3.

<!-- archive: L6100-L6100 -->
- The constructor and destructor verify with `TRef`'s `~TRef() { *this = TNULL; }`: the model copies are `TRef<AModelInstance>(m_pUnk40->GetModelRef())`, and the constructor needs `AModelInstance *pModel = oModel` before the `TString8("clocator")` temporary so the model pointer is loaded before the string is built. The animation-set temporary in the destructor uses default construction plus assignment.

<!-- archive: L6101-L6101 -->
- Shared header changes: `AAnimatableObject.h` declares `Unk7F0210AC` and `Unk7F024674`; `AModelInstance.h` declares `Unk7F05BFBC`; `TUnk8019599C.h` splits `m_aUnk38[0x1C]` into `m_fUnk38` (the air-blast cone's direction scale) and `m_aUnk3C[0x18]`. No existing declaration was changed except that split.

<!-- archive: L6102-L6102 -->
- `Unk7F1776BC`'s first argument is `ANTWorldEntity *` (the weapon's owner); the hit's TObject at `+0x34` is converted with `&static_cast<ANTWorldEntity &>(*pObject)`, so there is no byte-pointer arithmetic in this unit.

<!-- archive: L6103-L6103 -->
- No name comes from a guess: the class name is the unit's `AProjectileAirBlast` string; `Unk03`, `Unk06`, `Unk07` and the parent come from `AProjectile.h`; the two other methods are address names. `TUnk80195678`, `TUnk7F022F6C`, `TUnk7F023748` and `TUnk7F18B048` come from `include/game/ATimmyWeapon.h`; `TUnk8019599C`, `TUnk801958E8`, `TUnk7F21D4E8`, `AModelInstance` and `ANTWorldEntity` from their existing headers. All remaining callees and globals keep original address labels.

## v = a * b sweep (closer only)

<!-- archive: L21699-L21705 -->
- `tools/trysub.py` rewrote `v.Multiply(a, b);` as `v = a * b;` (the
  operator builds a temporary and copies it) in 33 units and kept 21 places
  in 13 units; most of them fix the instruction count (ASkinShaderHAL::Render
  51 -> 5 short, AModelInstance fn_7F05C418 16 -> 0, AProjectileAirBlast
  Unk03 24 -> 8, AWeaponAirBlaster Unk7F18C500 22 -> 5, TUnk7F2204E4 Unk14
  25 -> 4). The `Add`/`Substract` forms (one and two arguments) kept nothing.


## Status after the Unk03 and launch rewrites

- `Unk03` matches (rewritten from the original's code). The launch
  `Unk7F1776BC` is 27 instructions off, all in its last block: a local
  that is computed and dropped (the cone bone's offset from the launch
  point, y and z swapped). The original copies the translation's x and
  subtracts it after y and z; here x goes first (the copy's x store comes
  first in the source and the scheduler keeps it there). Tried: copy then
  `-=`, `Substract`, `GetTranslation(out)`, assignment, `Set` with the
  swap, a pointer to the local: 27 or worse. The permuter can't parse the
  `SetUnk20(TVector4(...))` functional cast.
