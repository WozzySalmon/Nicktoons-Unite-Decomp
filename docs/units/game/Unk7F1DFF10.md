# Unit notes: `game/Unk7F1DFF10.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Unk7F1DFF10 (linked NonMatching; 4 of 6 functions verify)

<!-- archive: L12699-L12699 -->
The shot `TUnk7F1DFF10` (include/game/TUnk7F1DFF10.h, 0xA0 bytes; the missile helper `TUnk7F1E6BEC` holds it as a member, see the unit above). Constructor (init list `m_pParticle(0), m_fUnk0C(0.0f), m_iUnk18(0), m_iMask1C(mask), m_oUnk20(name, params->m_fUnk04 as an int, params->m_fUnk00)`, then 0x84, 0x88, 0x90, 0x8C, 0x94: `m_fUnk8C` before `m_fUnk94`), destructor, and the static `s_fShotMaxTilt` (50 degrees in radians, `.sbss` 0x801974DC) with its initialiser verify.

<!-- archive: L12700-L12701 -->
- `Unk7F1E0024` (starts the shot: puts the particle at the position and finds the floor with one ray cast like `TUnk7F1DF694::Unk7F1DF8B0`, tilting the particle to the hit normal, then lays the effect's matrix) is written but 8 instructions short and uses fewer saved float registers than the original (it keeps two). `Unk7F1E03A8` (the per-frame update, 0x6A0 bytes) is not written; `.rodata` therefore is short of the original's 0xD0 bytes and the unit stays NonMatching.

## Unk7F1E0AA8 split in four (shockwaves, water splashes, the splash manager, the drip helper)

<!-- archive: L12826-L12827 -->
- `TUnk7F1DFF10::Unk7F1E03A8` takes the frame time in f1, so its callers now pass it: `TUnk7F1E6BEC::Unk7F1E6BA4(TFLOAT)` and `AProjectileVladFastAttackMissile::Unk7F174EEC(TFLOAT)` (both renamed in symbols.txt), and AWeaponFoamGloves passes its own.

## Unk7F1DFF10 (the shot): fn_7F1E03A8 written

<!-- archive: L17459-L17470 -->
- fn_7F1E03A8 (the shot's update: grows and fades the dust ring and hits
  entities near its edge) is written: 155 of 424 instructions differ.
  Found: the height window is `(!(d >= 0) && d > -1) || (!(d <= 0) &&
  !(d >= 1))` (the original reuses one cr7 compare with two crors); the
  shield's hit point is `rCentre + vDir * fRadius` with
  `const TVector4 &rCentre = m_pParticle->m_vUnk10` (the particle is read
  before the Multiply call); the minimum ring speed is `TMath::Max(m_fUnk14,
  fMinSpeed)` with a local 2.0f. Left: `this` is r29 in the original (r31
  here) and the class addresses get other registers; the colour fade
  converts all four bytes (alpha first) before multiplying, ours converts
  and multiplies each byte in turn.


## fn_7F1E03A8: 13 of 424 differ (5 of 6 functions verify)

- `Unk7F1E0024` and the unit's `.rodata` pool now match; fn_7F1E03A8 is
  the last function. Found since: the colour fade unpacks the bytes as ints,
  scales the alpha in place first (`fAlpha = fAlpha * (1.0f / 255.0f) *
  (TFLOAT)iA`, one variable assigned twice), then red, green and blue; the
  query's centre carries the radius (`vCentre.w = fRadius`).
- Left (scheduling and allocation only):
  - `fmr f1,f31` comes before `li r8,500` in the original. The first
    scheduler pass ties them; the original's order fits an f1 source that
    dies there (a separate argument copy), but an inline wrapper's
    parameter copy, `vCentre.w` as the argument and the statement orders
    all fold back to `fRadius`.
  - The six hoisted class addresses get r18-r23 in another order. Global
    allocation sorts them by `3 / live length`: ours have 500-510
    (IceCube gets priority 60, r23); the original's order needs the loop
    about 9 instructions longer at the first scheduling pass (IceCube at
    518, all of them 57 but ANTCharEntity 56), with the same final code.
    `GetClass()->IsA` keeps a class address in the loop (worse).
