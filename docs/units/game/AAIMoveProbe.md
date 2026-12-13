# Unit notes: `game/AAIMoveProbe.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/AAIMoveProbe.cpp (was Unk7F1B9EFC, NonMatching: 24 of 27 match)

<!-- archive: L13563-L13569 -->
- AAIMoveProbe (ANavigatingComponent + a collision-callback base at 0x18,
  0x50 bytes), OpenToshi's class of the same name: CheckGroundMove,
  CheckJumpMove, CheckFlyMove and IsStandablePosition test a move for the
  AI; what blocks it is kept in `AAIObstruction m_oObstruction` (0x20:
  object, normal at 0x30, two distances, the collision group). AAISteer and
  AAIPathFinder now read `m_oObstruction.m_pObject` / `.m_vNormal` (they
  were `m_pUnk20` / `m_vObstructionNormal`).

<!-- archive: L13570-L13573 -->
- The class's static collision cache (`InitialiseClass` makes a
  TUnk7F0628F4; `DeinitialiseClass` empties and deletes it). fn_7F062968 is
  that class's destructor (it tests the in-charge bit before TFree) and was
  renamed `_._12TUnk7F0628F4`.

<!-- archive: L13574-L13581 -->
- Collision callbacks: three local classes (step, jump and ground filters)
  with only inline virtuals. Their vtables come out in the reverse order of
  the class declarations (Step, Jump, Ground declared gives Ground, Jump,
  Step at 0x80097A88/AD0/B18); their inline members come out in definition
  order. TUnk7F1808E0Base's slot 1 is `Unk1(const TVector4 &, const TVector4
  *)` (OpenToshi's PreFilterSweptAABBPoly) and slot 6 `Unk6(const TPString8
  &)` (HitGroup); game/Unk7F069724.cpp follows. ANTCharEntity slot 90
  (fn_7F07EBF0) takes an ANTWorldEntity and now matches.

<!-- archive: L13582-L13588 -->
- The callback base's vtable (0x80097BC0) has the base's slots and an
  offset of 0 in entry 0, so it is a class of its own
  (`TUnk80097BC0`), not AAIMoveProbe's second vtable (that would hold
  -0x18). ProDG shares the base's vtable when a derived class overrides
  nothing, so `TUnk80097BC0` redeclares slot 5 as an inline function with
  the base's `__asm__` name: a class with only inline virtuals gets a local
  vtable in each unit.

<!-- archive: L13589-L13594 -->
- `.rodata` 0x800979B0-0x80097C50 needs `toshi/TTextureFactory.h` then
  `toshi/TSkeleton.h` ("", "[ERROR] %s is to long", the HAL names). The
  axes table at 0x80097C20 is 16-aligned (the original's TVector4).
  Unused constants: {0.5, 0.0} at 0x80097A40 with the jump filter's vtable
  (`AAIMoveProbeStrippedJumpSweep`) and {-1.0, 0.0} at 0x80097A80
  (`AAIMoveProbeStrippedNegOne`), both TSTRIPPED stand-ins.

<!-- archive: L13595-L13598 -->
- `.bss` 0x8012CBA0-0x8012CC20 (IsStandablePosition's four corners, the jump
  gravity, the TClass); `.sdata` 0x80195CD4-0x80195CE8 (cache pointer and
  four tuning values); `.sbss` 0x8019748C-0x80197494 (the two statics'
  guards).

<!-- archive: L13599-L13607 -->
- Not matching (their symbols keep their `fn_` names, declared with
  `__asm__`):
  - fn_7F1BADFC (SteppedGroundTest): 464 vs 495 instructions. The original
    frame is 0x168 (step flags at 0x114) and it tests the flags at entry
    (`andi.`, `mfcr r24`, bits 2 and 3 kept); ours tests them where used.
  - fn_7F1BBC4C (CheckJumpMove): 255 vs 258, register choice in the loop.
  - fn_7F1BC054 (CheckFlyMove): 109 vs 110. The original keeps the address
    of the direction in r25 and loads the world pointer early; declaring
    the vector first or a world local didn't help.

<!-- archive: L13608-L13616 -->
- Matching shapes:
  - `a = b = x` through references stores b first.
  - Separate locals for each dot product fix TriangleIntersectsBox's
    registers; IsStandablePosition's loop-invariant `w` store comes from
    `vProbe.w = 1.0f` before the loop.
  - A reference local (`TObject &r = *p; &static_cast<ANTWorldEntity &>(r)`)
    avoids the cast's null test.
  - ProbeGround needs one `return TFALSE` at the end after an if/else.

## operator*= / operator/= sweep (+2520)

<!-- archive: L21690-L21696 -->
- `tools/trysub.py` rewrote `v.Multiply(f);` as `v *= f;` and `v.Divide(f);`
  as `v /= f;` in the 59 units with differing functions; 9 places kept.
  Matched: Unk7F0B6614 fn_7F0B856C (+1620), TUnk7F053E80::Unk7F054054
  (+900). Closer: TMath fn_7F290F14 (267 -> 19), AAIMoveProbe fn_7F1BC054
  (102 -> 45), AProjectileGhostFist Unk03, Unk7F0B6614 fn_7F0B7290,
  AFleabotBoss, Unk7F1DB3D8 fn_7F1DC20C, TUnk7F1DC898Beam::Unk7F1DD090.

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21762-L21769 -->
- Matches lost: ABINKMoviePlayer `CreateSurfaces` (16 off, 32 bytes; maybe
  four `TVector2` temporaries for `m_oRect`), AGndMotorComponent
  `fn_7F0B6918` (87), APlayerBehaviour `Unk7F0B1CB0` (6; unit unlinked),
  AGiantClam `Unk7F082B5C` (32; unit unlinked), ACalamitous `Unk7F11757C`
  (15), AFleabotBoss `Unk7F0FF8CC` (23), TUnk7F06A114 `Unk7F06B528` (32;
  the camera reader keeps a target and eye at those offsets), AAIMoveProbe
  `ProbeGround` (46; OpenToshi's has a `vNormal` there), plus this
  session's AAIPathFinder, AActor, TUnk7F053798 and ADoomsdayTrooper ones.

