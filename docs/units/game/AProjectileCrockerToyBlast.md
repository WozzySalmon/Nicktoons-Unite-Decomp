# Unit notes: `game/AProjectileCrockerToyBlast.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7078-L7085 -->
- `game/AProjectileCrockerToyBlast.cpp` (was `game/Unk7F170D7C.cpp`) has its real source but stays NonMatching: 10 of 18 functions verify. The class is Crocker's 0xe0-byte blue grenade: five counted `TRef<AModelInstance>` models at 0x90..0xA0, a `TUnk7F1ACC00` trajectory helper at 0x50, a state at 0x40 and a null-terminated `ANTWorldEntity *m_apHit[0xD]` list at 0xAC.
  - The five model lookups are written out, and each model is taken with `m_pX = pManager->Unk7F05F25C(oName)`; Unk06 pairs `m_pX = TNULL` with `Unk7F05F410`, while the destructor only calls `fn_7F1ACD68` and lets the member destructors release the models. No hand-written reference counting or deleting-destructor view remains.
  - `TUnk7F1ACC00 m_oUnk50` is a real member: its constructor and destructor run implicitly. The class header is main's, with no second names for those functions.
  - The seven-argument `Unk7F075B94` declaration is main's; this unit passes `m_fUnkA4 * 0.5f` in f1.
  - `TUnk801958E8.h` keeps main's declarations and gained only the count-plus-0x100-records struct this unit's collision query needs; main's `TUnk7F0649HitArray` is the flare's different layout.
  - `lbl_80198068` is declared in the same form as `AProjectileCrockerSeekerMissile.cpp`; the model transforms use `TMatrix44::IDENTITY`.
  - ProDG's float register allocation in this unit is very sensitive to statement order: chained assignments are needed for the constructor's pointer zeroing and for Unk05's model scale, and `!(x >= 0.0f)` / `!(x <= 0.5f)` produce the original's `cror`/`bso` branches in Unk7F171DA8.
  - The static initialiser is named after `GetClass`, as in the original, so no `_GLOBAL_.I/.D` rename is needed.

## Model release: test the reference first

<!-- archive: L15818-L15824 -->
- Applied across all model-releasing code (kept only where nothing got
  worse): `~AProjectileAirBlastVortex`, `~AWeaponAirBlaster`,
  `~APropCalamitousBarrier`, `~AProjectilePopperMine` and the `Unk06`
  deactivation of AProjectileCrockerSpawnGrunt, AProjectileCrockerToyBlast
  and AProjectileWaterCannon now match; `~APropShieldGenerator`,
  `~AWeaponFoamGloves` and AProjectilePopperMine's `Unk06` moved closer.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16167-L16174 -->
- `game/AProjectileCrockerToyBlast.cpp` Unk7F171E5C (blast hit) matches:
  - The motor test is slot 15 (Unk15), not 16, and both class tests are the
    inline `IsA` (class addresses loaded once, outside the loop); the entity
    is read from the results again after its test.
  - The hit list appends after the last entry: the slot counter advances
    before the end test (ours had overwritten the last entry). The search
    walks a pointer with a count-down `do { } while (--j != 0)` (12 entries,
    `mtctr`/`bdnz`), indexing the end test with the slot counter.

## Small fixes from the one-instruction-longer list

<!-- archive: L18022-L18029 -->
- `AProjectileCrockerToyBlast::Unk05`: the glow model's scale is uniform
  (`m_vUnk20.Set(m_fUnkA4, m_fUnkA4, m_fUnkA4, 1.0f)`, 0.01, not y/z/w =
  1.0), and only `m_apHit[0]` is cleared at the end (the original has no
  store to 0xB0). 313 vs 313, 9-11 differ (was 314 vs 313, 24): the
  original stores both floats before loading `m_pUnkA0` (ours loads it
  first); writing 0.75 before 0.01 gives that order but swaps the two
  constants in `.rodata`.

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21596-L21596 -->
  - game/AProjectileCrockerToyBlast `Unk03`: the helper is first ticked with `a_fDeltaTime` (not 0.0f), the impact point moves by `y += -0.02f` (not -0.01f) and the blast size is `m_fUnkA4 * 0.55f` (not 0.05f). A `case 0: break;` in the state switch gives the original's compare tree (`beq 1; ble default; cmpwi 2`). With a -1.0f stand-in before the vtable the pool matches (+152); 285 vs 285 instructions, 49 differ: the flight test is an inline `m_oUnk50.IsFinished()` (its `this` copy is the original's `mr r25, r30`), the second ray cast reuses the hit count (no reset), a ground hit scales `VEC_POSY` by the returned ground distance and a miss scales the direction by the first distance (the branches were swapped before), and `oPosition = m_vUnk10 + *pDirection * fScale` after `TVector4 oPosition = TVector4::VEC_ZERO;` gives the original's three temporaries. Left: the direction pointer gets r3 (then `mr r4, r3`) where the original has r4, and `&oPosition` is one saved register set before the `Multiply` call where the original sets `r10` after it and copies it (`mr r30, r10`).

