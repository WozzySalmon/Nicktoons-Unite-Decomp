# Unit notes: `game/AWeaponShrinkGun.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5416-L5423 -->
- `game/AWeaponShrinkGun.cpp` (was `game/Unk7F19A674.cpp`) has its real source but stays NonMatching: the constructor, destructor, update, target-selection and average-position functions still differ in register allocation/scheduling (the constructor has three fewer instructions). `GetClass`, both create functions, both class-state functions, the static initialiser, `Unk7F19B168` and the inline `Unk7F18BA04` are VERIFIED; the two `_GLOBAL_.I/.D` functions are UNVERIFIED only for their local call target.
  - The gun is 0x300 bytes: `AWeapon` (0x10), a typed array of five `TUnk7F1DDAA8` effects at 0x10, a nozzle-bone index at 0x2E0, the target index and five `ANTWorldEntity *` targets. Eight of the twelve vtable slots are the parent's unchanged. The model pointer at 0x4 is managed by a `TRef<AModelInstance>` view of the base's member: its assignment gives the original's compare/clear/increment order and its destructor decrements and calls `Delete(3)` through the vtable at +0xB8. No hand-written reference counting, `pNull` local or byte-cast loop remains.
  - `m_pEntity` is an `ANTCharEntity` reached by `static_cast`; `m_vTranslation` (ANTWorldEntity) is at 0x60 and the aiming target pointer is at 0x16C. `ANTCharEntity.h` has `Unk7F099414` and `m_pUnk16C` at 0x16C by splitting `m_aUnk164`. `TUnk8019599CEntry` gained `m_fUnk90` and `m_fUnkA0` by splitting its padding; the original's aiming code reads those from the object at `TUnk8019599C::m_pUnk08`. All later offsets are unchanged and the other units using these headers still build.
  - The targeted objects are `ANTWorldEntity`s, with the first vptr at +0x14 and `TObject` at +0x18 (`GetClass`); the `void *` passed to slot 33 is `&static_cast<TObject &>(*pEntity)`. The vtable at 0x80054DD8 proves two of main's declarations need return types: +0xE4 returns `this + 0x70` (`TVector4 *Unk7F084640()`) and +0x14C returns 0 (`TBOOL Unk7F08466C()`); the overrides in `ANTCharEntity.h` and `APropShrinkable.h` were updated to match. Slot 33 keeps `Unk7F084650(void *, TINT, TVector4 *)`.
  - `AModelInstance::Unk7F05C1C0` returns a bone index, passed to `Unk7F05C25C(TINT, TMatrix44 &)`; the aiming position is the matrix column at +0x30, copied as a `TVector4`. The aiming code calls `AEntityHash::Unk7F075B94` with a callback view of the position, finds the closest target with `TVector4::DistanceXZ`, and uses the float comparisons `if (!(d >= best))` and `if (!(magnitude <= 0.0f))`. `TUnk80195D50` still has no header and keeps an address-named placeholder; no role-suffixed or dummy-interface classes remain.
  - The `0x7f0a7ccc` word at 0x8008E1A4 is a float constant of a function the original linker removed. The earlier free TSTRIPPED stand-in put it after the vtable, so it was removed; emitting it at the right offset would need the real inline member, not a stand-in. This is the other reason the unit cannot be linked as Matching yet. The four constants in this unit's own `.rodata` are literals.
  - `AWeapon::Unk7F18B490` keeps main's one-argument declaration. The unit's own functions have no asm labels; `symbols.txt` maps the original `fn_` names and `_GLOBAL_.I/.D.GetClass...` to their mangled names.
  - A renamed constructor that still has an `__asm__` label makes the linker fail with exit 99 even though `tools/check_link.py` reports no missing names.

## AWeaponShrinkGun destructor (fn_7F19A8D4) — matched

<!-- archive: L15826-L15828 -->
- The five aiming effects at 0x10 are the real `TUnk7F1DDAA8Aim` class
  (include/game/TUnk7F1D9410.h); `TUnk7F1DDAA8` is now a typedef for it, so GCC
  emits the array destruction loop calling `_._15TUnk7F1DDAA8Aim` by itself.

<!-- archive: L15829-L15830 -->
- The model at 0x4 is released with no null test: `Get()`, set to `TNULL`, then
  `lbl_801958A0->Unk7F05F410(pModel)` even when the pointer was null.

<!-- archive: L15831-L15832 -->
- `lbl_8019711C` is a `TPString8` ("laser_flash"), passed by reference.

## AWeaponShrinkGun constructor, Unk7F19AF24 (and APropDoorElectric::Unk7F141C54) — matched

<!-- archive: L15854-L15856 -->
- Hand-written count-down pointer loops (`for (n = 5; n != 0; n--) { p->...; p++; }`)
  were wrong in all three: the originals are plain `for (i = 0; i < N; i++)` loops
  over the array, which GCC turns into the count-down form itself.

<!-- archive: L15857-L15859 -->
- The shrink gun's model and bone names are temporaries passed straight to the call
  (`Unk7F05F25C(TString8("jimmy_shrinker", 0))`): the original reads the manager
  pointer before it builds the string.

<!-- archive: L15860-L15861 -->
- Unk7F19AF24 ends with `Unk7F18B524(TTRUE, TTRUE)` (vtable offset 0x60), not
  `Unk7F18B490(1)` (0x58): the old source called the wrong virtual.

<!-- archive: L15862-L15864 -->
- Unk7F19AFD8 is 1 instruction off: the original keeps `&oAverage` in r28 for the
  `Divide` call; every spelling tried recomputes it with `addi r3, r1, 8`.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16147-L16152 -->
- `game/AWeaponShrinkGun.cpp` Unk7F18BA10 (fire) matches: it ends with slot
  12, `Unk7F18B524(a_bUnk, TTRUE)`, not slot 11 (Unk7F18B490). The muzzle
  position is `oMatrix.GetTranslation()` (copied through a pointer), and
  the hit's source is `pEntity ? &rObject : TNULL` with
  `TObject &rObject = *pEntity;` bound early (the original adds 0x18 right
  after loading the entity).

## AWeaponShrinkGun

<!-- archive: L16542-L16546 -->
- `Unk7F19AFD8` matches with `oAverage /= iCount;` (OpenBarnyard's inline
  `TVector4::operator/=(TFLOAT)`, now in `include/toshi/TVector4.h`): the call
  through the inline operator reuses the register already holding `&oAverage`
  (`mr r3, r28`); a direct `oAverage.Divide(...)` recomputes it (`addi r3, r1, 8`).

