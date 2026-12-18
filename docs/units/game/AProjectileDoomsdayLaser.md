# Unit notes: `game/AProjectileDoomsdayLaser.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9458-L9481 -->
- `game/AProjectileDoomsdayLaser.cpp` has its real source but stays
  NonMatching (`.bss` `0x8012B810-0x8012B840`): 13 functions VERIFIED, 2
  UNVERIFIED (`_GLOBAL_.I/.D`), 6 differ (the constructor, `Unk03`, `Unk04`,
  `Unk05`, `Unk06` and `Unk7F17EFEC`).
  - `m_oUnkCC` is a real member initialised in the constructor's initialiser
    list; the original placement-news it at the end of the body, and
    initialiser-list construction moves it before the body stores and changes
    the code heavily.
  - In `Unk05`, `fMin`/`fMax`/`fTwoPi` locals restore the callee-saved f30/f31
    live ranges. A literal 2*pi (`6.283185307f`) compiles to rodata `lis`/`lfs`
    loads, not the original's `lbl_801984D0@sda21` load (`lbl_801984D0` is in
    `.sdata2`, outside this unit's range); that adds to the `Unk05`/`Unk03`
    differences.
  - `Unk03` (update, particles, collision, fade) differs in register
    allocation (r16-r31 against r21-r31, frame 0xF0 against 0xE8) and in the
    float-compare branches (`ble`/`bge` against `cror`/`bso`). `Unk04`,
    `Unk06` and `Unk7F17EFEC` differ in `TRef` local construction, cleanup and
    scheduling.
  - The return of `Unk7F064424` is converted with
    `static_cast<ANTWorldEntity *>(static_cast<void *>(...))`: a plain
    `static_cast` from `TObject *` would add a -0x18 this-adjustment, because
    `TObject` is at +0x18 in `ANTWorldEntity`. `pEffect` has its real type
    (`AParticleEmitter *`).
  - `lbl_8008B450` (a vtable) is not renamed: it is outside the unit's ranges.

## Constructors, slot arguments and vtable-slot names (2026-12-05)

<!-- archive: L15337-L15337 -->
- `AProjectileDoomsdayLaser`'s constructor verifies once every field is a member initialiser: the original calls `m_oUnkCC`'s constructor (the last member) after all the other stores, which only happens when those stores are initialisers, not body assignments.

## ASyndicateGruntBehaviour and APropShieldGenerator (2026-12-06)

<!-- archive: L16460-L16460 -->
- `AProjectileDoomsdayLaser`: `Unk04`, `Unk06` and `Unk7F17EFEC` verify once each model access is a temporary (`m_pUnk44->GetModelRef()->X()`, `m_pUnk44->m_oUnk18.GetNamedAnimationSet()->Y()`) instead of a named `TRef` local. In `Unk06` the `delete m_pUnk48; m_pUnk48 = TNULL;` sits inside the `if (m_pUnk48)` block.

<!-- archive: L16461-L16461 -->
- `AProjectileDoomsdayLaser::Unk05` is 1 instruction off. The 2π values come from the shared `.sdata2` constant `lbl_801984D0` (a `TFLOAT fTwoPi = lbl_801984D0;` local loads it before the inline random call, as the original does), `m_fUnk50 = 0.0f` comes after `m_fUnk54`'s assignment, the up-axis test is `!(|dot| >= 0.9f)` with `VEC_NEGY` first, and `VEC_NEGY` is held in a `const TVector4 &rUp` used twice (that also gives the original's frame size). No `pCC` local: `m_oUnkCC.Unk7F1E1740()` at the end. Left: the original rebuilds `&vDir` (`addi r3, r1, 0x18`) for the dot product, while ours reuses the saved register; four natural rewrites didn't change it, and the permuter's C parser can't read this function.

<!-- archive: L16462-L16462 -->
- `AProjectileDoomsdayLaser::Unk03` has the original's structure (630 vs 630 instructions) but not its registers. Found: the `m_fUnk58` tests are `!(x <= 0)` and `!(x >= 0)`; 2π is `lbl_801984D0`; the particle position is one chained expression `T + R * (s * k) + U * (c * k) + F * a` (the stack layout of its temporaries matches exactly); the look-ahead point is `TVector4 vPos = m_vUnk10 + vDir * 1.0f;` in its own block, and the hit position is a new `vPos` in the hit block; the hit call is written twice (`if (m_iUnkC0 == 0) pHit = f(iType); else pHit = f(-1);`); the target is `TObject &rObject = *pHit->m_pUnk34;` then a reference cast (no null check); state 2 computes `1 - 2t` as two values (`fAlpha` for `Unk7F05C5A0`, `fScale` for the scale `Set`). Left: our loop keeps `&fSin`, `&fCos` and `&vPos` in saved registers (3 extra), and the original reserves 8 unused bytes of locals at 0x88 and does not merge the two `1 - 2t` values. Both point to some variable whose address is taken and later put back in a register; not found yet.

## AProjectileFreezeRay trace helper and query callback

<!-- archive: L20139-L20142 -->
- `game/AProjectileDoomsdayLaser.cpp`: Unk05 matches with
  `TVector4::DotProduct3(vDir, rUp)` for the up-vector test (the inline
  wrapper makes GCC form `&vDir` again for the call instead of reusing the
  saved register). Unk03 is still far off.

## game/AProjectileDoomsdayLaser (.rodata counted)

<!-- archive: L21231-L21235 -->
- `<new>` first (it was missing), `TRenderName.h` and `TTextureFactory.h`,
  original order, `Unk11`/`Unk12` inline (after the static initialiser),
  trailing -1.0f stand-in. `Unk7F17ECD4` declares `const TFLOAT fRadius =
  0.2f` first so 0.2f is pooled before 0.5f (same code).


## `Unk03`, the last differing function

- The particle trail sets each position with the by-value
  `AParticle::SetPosition` (458 to 312, same size). With
  `TINT i = iCount; while (i--)` the `SinCos` output addresses stay in the
  loop as in the original (207). In the `for (i = iCount; i != 0; i--)` and
  `do {} while (--i)` forms, which give the original's count shape (no entry
  test, `subic.`; `bne` at the bottom), GCSE's PRE inserts `&fSin`/`&fCos`
  in the preheader and they take two saved registers (r19/r20), shifting
  every register. The original also copies the translation pointer for the
  loop (`mr r28,r29`; the count in r29). With the `while` form, passing the
  sum straight to `SetPosition` gives the loop body exactly but 626
  instructions (the count's code differs).
