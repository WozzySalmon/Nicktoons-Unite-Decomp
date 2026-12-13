# Unit notes: `game/AWeaponFoamGloves.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9085-L9095 -->
- `game/AWeaponFoamGloves.cpp` (was `game/Unk7F18FBD8.cpp`) is linked as NonMatching:
  10 of its 22 functions verify exactly (`GetClass`, both create functions,
  both class-state functions, `Unk7F18B490`, `Unk7F190778`, `Unk7F1913E0`,
  the static data's initialiser and the inline `Unk7F18BA04`). The
  constructor, destructor, `Unk7F18BA14`, `Unk7F18BA10`, `Unk7F18BA0C`,
  `Unk7F190DB8`, `Unk7F19144C`, `Unk7F1914BC`, `Unk7F191768` and
  `Unk7F191A30` still differ. Jimmy's foam gloves (0x74 bytes, parent
  AWeapon) load two glove models ("bob_glove_R"/"bob_glove_L"), two
  "trail" bones and two "fx_sbtrail" effects, make two `TUnk7F1E6BEC`
  ribbon effects (main's class, constructor fn_7F1E69A4), and drive four
  glove timers and a ribbon trail from `Unk7F18BA0C`.

<!-- archive: L9096-L9105 -->
- Its `.rodata` starts at 0x8008D230. Including `toshi/TRenderName.h`
  before main's unmodified `AAnimatableObject.h` emits the stripped `""`
  before TSkeleton's "[ERROR]" message, in the original's order; this
  unit's own `TSTRIPPED` stand-ins then supply the two HAL names and the
  three ribbon effect names. `#include <new>` first supplies `bad_alloc`.
  `.bss` holds the 0x30-byte `TClass` and a four-float scale vector
  (1,1,1,1) built in the static initialiser. `s_oFoamGloveScale` and
  `s_fFoamGloveAngle` are named in C++ and renamed in `symbols.txt`; the
  angle constant itself is extern (a defined `const float` goes to
  `.sdata2` under ProDG, not `.rodata`).

## Model release: test the reference first

<!-- archive: L15818-L15824 -->
- Applied across all model-releasing code (kept only where nothing got
  worse): `~AProjectileAirBlastVortex`, `~AWeaponAirBlaster`,
  `~APropCalamitousBarrier`, `~AProjectilePopperMine` and the `Unk06`
  deactivation of AProjectileCrockerSpawnGrunt, AProjectileCrockerToyBlast
  and AProjectileWaterCannon now match; `~APropShieldGenerator`,
  `~AWeaponFoamGloves` and AProjectilePopperMine's `Unk06` moved closer.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16153-L16158 -->
- `game/AWeaponFoamGloves.cpp` (12/22 VERIFIED):
  - Unk7F18BA10 (fire): the cached aim limit comes from tuning 0x3C (the
    range passed to fn_7F18B644 is 0x38), times the literal `0.017453294f`
    (in the unit's .rodata, reached with `lis`, so not an extern small-data
    float); the 0x24/0x25 kind is a local computed before the range load.
  - Unk7F19144C reads `m_apUnk58[i]` again at each use.

## AWeaponFoamGloves: fire function follows the original (178 vs 178, 55 differ)

<!-- archive: L16272-L16272 -->
- `Unk7F191768` picks the projectile type from the weapon's upgrade level (`TUnk80195C40::Unk7F196290(Unk7F196500(id), id) == 2`, with `id` from slot 4 `Unk7F18BA04`; the old code tested slot 12's result). Each glove fires from its bone's translation (the old code used the matrix's first row) with y set to the holder's height (the old code set w). One matrix serves both bones. The particle loop walks `m_pUnk48`'s list through a list pointer (`End()` read once) and sets each particle's matrix pointer to `m_pUnk70 + 0x40 * i`.

<!-- archive: L16273-L16273 -->
- Left: the second vector is addressed from r1 in the original and through a register here; argument set-up order at both `Unk7F1E6AEC` calls; the loop's offset step comes after the iterator step in the original.

<!-- archive: L16274-L16274 -->
- `Unk7F1914BC` verifies: a glove's timer only runs while it is above 0 (`!(t <= 0.0f)`; the old code ran it every frame). The scale is `(0.33 - t) * 10` up to 0.1 into the effect, `t * 6.6666665` from 0.18 on and 1 between (the old code had the first two the other way round). The right glove's mirrored matrix takes the bone matrix's rows as `(const TVector4 *)&oBone`; `&oBone.AsBasisVector4(...)` is computed before the identity copy instead of after it.

<!-- archive: L16275-L16276 -->
- `Unk7F191A30` (the left glove's mirrored matrix) now reflects the bone's rows across the plane of the holder's right vector, and the position relative to the holder's own translation (`Unk7F083F24`'s row 3, subtracted and added back); the old code used the output matrix's third row for both. 151 vs 146: the original walks the rows with pointers and keeps each row's sum in one temporary that it copies twice; the forms tried (pointer loops, a block-local row, direct assignment) all come out longer.

