# Unit notes: `game/APropIgnitableBreakable.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8402-L8439 -->
- `game/APropIgnitableBreakable.cpp` (was `game/Unk7F1304F4.cpp`) has its real
  source but stays NonMatching: 22/30 functions verify, the destructor verifies
  by code, and five functions differ (constructor, slot 34 and three effect
  helpers). It is linked NonMatching so the build's `OK` check still passes.

  It is a 0x2F0-byte breakable prop derived from APropBreakable. It reads
  IgniteType/IgniteState/IgniteTime/FireType/SmokeType/SmokeOffType/
  SmokeOffset/GlowSize/GlowOffset/GlowModel and the two animation names,
  starts and stops flame and smoke effects, plays a looping sound, and
  notifies the TUnk7F13ED24 base (at 0x150) on ignition.

  Findings worth keeping:
  - The counted glow model is a `TRef<AModelInstance>` member (release through
    `m_pUnk2C8 = TNULL` and the member's destructor), the pooled strings are
    `TPString8` members, and the two effects are `TUnk7F22CF48Obj *` (the
    class in AWeaponWaterSprayImpl.h has both m_vUnk20 and Unk7F22CF48Ex).
    With that layout the destructor's release order (2D4, 2D0, model, 2B8,
    2B4, 2B0, then the parent destructor) is exactly the original's.
  - `include/game/APropBreakable.h` is a minimal placeholder: main has no
    header for that class yet. Its slot declarations use the real
    APropBreakable job's signatures so the two jobs can be merged without
    changing this unit's code. No edits remain in shared headers.
  - The two lookup tables are defined in this file, with class-prefixed names,
    at the point in the source where GCC puts their strings in the right
    .rodata slots; no TSTRIPPED stand-in is needed.
  - The class has three vtables: the main one at 0x14 (98 slots), TObject's
    at 0x18 (3 slots) and TUnk7F13ED24's at 0x154 (2 slots). All three
    compiled tables have the original's words once the labels are renamed.
  - "SmokeOffset" (0x800767C8) and "GlowSize" (0x800767D4) are separate float
    properties: GlowSize/GlowOffset default to 0.5f, SmokeOffset to 0.3f, and
    the glow vector's w is GlowSize * 0.5f + GlowOffset.
  - The original's `cror un, eq, lt` compares come from assigning the float
    comparison to a `TINT` and testing that variable. A switch on the
    ignition state keeps the two `cmpwi` checks and the earlier `cr7` result
    the original reuses.
  - The remaining differences are register-allocation/stack-frame differences
    in the constructor and the three effect helpers; reordering local
    declarations changed the assigned registers but did not reproduce them.

## APropCalamitousBarrier / APropIgnitableBreakable constructors

<!-- archive: L15438-L15439 -->
- APropCalamitousBarrier's constructor resets its three model TRefs in the
  body (`m_aModels19C[i] = TNULL` in a loop of 3).

<!-- archive: L15440-L15444 -->
- APropIgnitableBreakable's constructor: all of its own scalars are member
  initialisers; the body sets the base fields (m_fUnk254/250 from the size
  vector's y/x, ObjectWeight 0, m_iUnk204 1, m_vUnk170). lbl_80196F90 and
  lbl_80197230 are TPString8 globals (the copy constructor's compare).

