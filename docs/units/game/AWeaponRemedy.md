# Unit notes: `game/AWeaponRemedy.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9735-L9763 -->
- `game/AWeaponRemedy.cpp` (was `game/Unk7F198E30.cpp`) has its real source but
  stays NonMatching (`.rodata` 0x8008DF98-0x8008E0E8, `.bss`
  0x8012BEE0-0x8012BF10): 17 of 24 functions verify, 2 are UNVERIFIED (the
  `_GLOBAL_` pair) and 5 differ (the constructor, `Unk7F18BA14`,
  `Unk7F199498`, `Unk7F18BA0C` and `Unk7F19A214`: stack frame, register
  allocation, `TRef` local copy and destroy order, control flow).
  `Unk7F18BA14` and `Unk7F199498` are one instruction off.
  - `m_oUnk90` is a real member (`TUnk7F1E6C70 m_oUnk90; // 0x90`) built in the
    constructor's initialiser list, not a placement-new byte array. `m_pUnk8C`
    is a `TRef<AModelInstance>`. The code uses `TMatrix44::IDENTITY`.
  - `TUnk7F21D4E8::Unk7F21D4E8(...)` returns `AParticleSystemGeneric *`
    (declared once in `include/game/AAnimationBreakpointParticles.h`) and
    `AParticleSystemGeneric::Unk7F22CE88` (`fn_7F22CE88`, the getter
    `lwz r3,0x110(r3); blr`) returns the emitter. `m_pUnk80`/`m_pUnk84` are
    `AParticleSystemGeneric *`; `m_pUnk88` is an `AParticleEmitter *`.
  - The unit calls `AEntityHash::ms_pSingleton->Unk7F075B94(..., 0, 500, 0, 2.0f)`
    and `TUnk7F1F9CB0::ms_pSingleton->Unk7F1F9D14(5, pPlayer)`, each with an asm
    label on the declaration.
  - `Unk7F18BA0C` (the box's update) was rewritten from the asm and is at
    97%: the spawn position is the matrix's translation row (`oMat.GetTranslation()`,
    at 0x38 inside the matrix at 0x8), the switch has an empty `case 0` (its
    `ble` to the end), the damage loop uses `IsA` and calls virtual slot 122
    (`Unk7F07DA44`, not negated), the random values are
    `TRandom::GetFloatMinMax`/`GetFloat`, the emitter direction is the matrix's
    up row negated, and the last timer is `if (!(cc <= 0)) { cc -= dt; if
    (!(cc > 0)) spawn; if (cc > 0) break; }`. Still off: the original's frame
    is 0x40 bytes larger (0x60-0x9F unused, the velocity at 0xA0, the hit
    count at 0xB0), which moves every later stack offset; one unused
    `TMatrix44` in the random block only gets part of it.

## AWeaponRemedy constructor / TUnk7F1E8F14 parameter order

<!-- archive: L15369-L15374 -->
- TUnk7F1E8F14's three-argument constructor is `(TFLOAT range, const TVector4
  &colour, TFLOAT spin)`: the float's singleton read is scheduled before the
  vector temporary in both callers (int and float parameters use separate
  register sequences, so only the caller's order shows it). With it
  APhaseSoldierSummon's constructor verifies. Unk7F1E8F20 is `(TFLOAT range,
  TFLOAT spin, const TVector4 &colour)`: AWeaponAirBlaster's constructor and
  Unk7F1F8870's `fn_7F1F9978` set the floats before the vector pointer.

<!-- archive: L15375-L15381 -->
- AWeaponRemedy's constructor: every scalar member is a member initialiser
  (the TRef at 0x8C as well; assigning it in the body adds a release), the name
  comes from `a_pString->GetString()`, and the model goes straight into the
  TRef (`pModel = m_pUnkA8->GetModelInstance()`, no null test). 10
  instructions are left: the scale vector at the end is stored y, z, x and
  copied from r1 offsets in the original; no spelling tried changes that.

## ASyndicateGruntBehaviour and APropShieldGenerator (2026-12-06)

<!-- archive: L16453-L16454 -->
- `game/AWeaponRemedy.cpp` (20 of 24 verify, was 17): `Unk7F199498` and `Unk7F18BA14` match with the model reference and the bone name as temporaries in one statement (`m_iUnkBC = ...->GetModelRef()->Unk7F05C1C0(TString8("ch_r_locator", 0));`). `Unk7F19A214` matches: the animation set is taken as a plain pointer from the temporary `m_pUnkA8->m_oUnk18.GetNamedAnimationSet()`, and before each `Unk7F02322C` the shared `TUnk7F023748`'s `m_iUnk10` is set to 0 (the old source never set it). The constructor is 10 off (store order of the `m_fUnk118/11C` scale temporary, which reuses the earlier colour temporary's slot).
  - `Unk7F18BA0C` (the update, 101 off, was 163): the velocity is scaled with `vVelocity *= ...` (the inline `operator*=`), and 2π goes through a `TFLOAT fTwoPi = lbl_801984D0;` local. The original frame is 0x40 bytes bigger: 64 bytes between case 1's `vStart` (0x48) and `vVelocity` (0xA0) that no instruction touches. An unused `TMatrix44` declared next to `vStart` gives the original's frame and takes it to 46 off (left: the original reads `vDir` for the `m_vUnk90` copy straight from `r1`, ours through `&vDir` in a register). Not written (FRAMEGAP).

