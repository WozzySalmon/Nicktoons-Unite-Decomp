# Unit notes: `game/AProjectileCrockerSpawnGrunt.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5079-L5090 -->
- `game/AProjectileCrockerSpawnGrunt.cpp` (was `game/Unk7F17031C.cpp`) has its
  real source but stays NonMatching. All class-registration functions, the
  constructor, `Unk04`, `Unk07`, `Unk7F170C28` and the static initialiser
  verify; `Unk03` (193 vs 214 instructions, 154 differ) and `Unk06` (70 vs 70,
  13 differ) do not. The unit is linked with its `.rodata`
  (0x8008A298-0x8008A3D8) and `.bss` (0x8012B5A0-0x8012B5D0). The projectile
  is an AProjectile (vptr at 8) with a 0x40-byte trajectory helper at 0x50
  (TUnk7F1ACC00, whose unit is still the original's code) and two
  `TRef<AModelInstance>` references at 0x90/0x94 ("fx_crockerspawngrenade"
  and "...grenadeglow" from the model-manager singleton at lbl_801958A0).
  Its update advances the trajectory, runs a 0x100-entry collision query and
  calls the damage helper, then always calls the virtual release.

<!-- archive: L5091-L5094 -->
- The two model references are real counted members (`TRef<AModelInstance>
  m_pUnk90/m_pUnk94`), assigned from the manager lookup and released with
  `m_pUnk90 = TNULL;`. No reference count is written by hand. The
  destructor and `Unk05` match with this TRef; `Unk06` still differs.

<!-- archive: L5095-L5100 -->
- All six of this unit's own functions are declared without `__asm__` labels
  and renamed in symbols.txt to their mangled names (constructor, destructor,
  Unk03-Unk07 and Unk7F170C28). Only the out-of-unit trajectory destructor
  keeps an `__asm__`-free declaration plus a separate `tools/rename.py`:
  `fn_7F1ACD68` -> `_._12TUnk7F1ACC00`, because `link_unit.py` refuses renames
  outside the unit's ranges.

<!-- archive: L5101-L5106 -->
- Main's `include/game/TUnk801958E8.h` declares `Unk7F063540` with a TINT
  result; the call here needs the result as a pointer. No declaration was
  changed: the integer is cast at the call site, which emits the same `mr. r3,r3`
  and use of r3. `AProjectile`'s constructor argument is a TINT on main, so
  this unit passes `0x1B` as an int. Main's `AModelInstance.h` lacked only
  `Unk7F05BBDC(const TMatrix44 &)`, which was added there.

<!-- archive: L5107-L5111 -->
- `Unk03` initialises a 0x100-element, 0x14-byte local array that no call ever
  reads. A local `TUnk7F1708AC aUnk[0x100]` with an inline constructor
  reproduces the loop (and the 0x1488-byte stack frame), but the compiled code
  keeps the table 4 bytes lower than the original and drops some of the dead
  copies of the target/negated direction vectors, so it still differs.

## Model release: test the reference first

<!-- archive: L15818-L15824 -->
- Applied across all model-releasing code (kept only where nothing got
  worse): `~AProjectileAirBlastVortex`, `~AWeaponAirBlaster`,
  `~APropCalamitousBarrier`, `~AProjectilePopperMine` and the `Unk06`
  deactivation of AProjectileCrockerSpawnGrunt, AProjectileCrockerToyBlast
  and AProjectileWaterCannon now match; `~APropShieldGenerator`,
  `~AWeaponFoamGloves` and AProjectilePopperMine's `Unk06` moved closer.

## AProjectileCrockerSpawnGrunt (partial)

<!-- archive: L16400-L16400 -->
- `Unk03` was rewritten from the original (36 instructions still differ, out of 214). The trace's hit list is a `TUnk7F063540Hits` (count at 0x40, then the 0x100 records), so `TUnk7F1708AC.h` is gone. On a hit that is not an `ANTWorldEntity`, the spawn call gets `vPredict` (as the first branch does). A miss moves the models and the projectile to `vPredict` and returns without calling `Unk06`; both other paths call `Unk06`. The hit point (`m_vUnk10 + dir * dist`) and the negated direction are computed and never used.

<!-- archive: L16401-L16402 -->
- What's left: the original places the miss block after the shared `Unk06` call (the hit path falls into `Unk06`, the miss path falls into the epilogue). `Unk06()` written in both other paths gets that layout, but the first path's cross-jump then starts one instruction late (the vtable load is scheduled into the hit block). 36 differ is the best layout so far: one `Unk06()` after the `if`, with `return` in the miss branch.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20644-L20648 -->
- `game/APropWaterCrater.cpp`, `game/AProjectileCrockerSpawnGrunt.cpp`:
  the `-1.0f` just before the vtables is a removed function (a `TSTRIPPED`
  static stand-in at the end of each file); `.rodata` now matches.

Not fixed:

<!-- archive: L20676-L20682 -->
- `game/AProjectileCrockerSpawnGrunt.cpp` `Unk03` (215 vs 214): the
  original calls `Unk06()` in both the "too far" branch and the hit branch
  (no call after the `if`, no `return` in the miss branch) and the
  compiler merges the two calls. That source gives the original's block
  layout, but here the scheduler moves the vtable load above the unused
  normal vector's stores, so the merge leaves one load behind and every
  later instruction shifts; the old source is kept.

