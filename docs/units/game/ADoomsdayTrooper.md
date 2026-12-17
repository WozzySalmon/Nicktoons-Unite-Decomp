# Unit notes: `game/ADoomsdayTrooper.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7568-L7572 -->
- `fn_7F0D11F4` has one shared declaration, in AModelInstance.h, with the
  `TRef<AModelInstance> *` type the asm and APickupSubquestToken prove; this unit
  no longer declares it locally with `const void *`. `TUnk7F1E6C70.h` keeps only
  the one `Unk7F1E6CE4` method this unit needs added to main's class; the delta
  components are stored in `m_vUnk210`, not in the glow object.

<!-- archive: L7573-L7577 -->
- APickup2's fields at 0x134..0x15C use the same names as the APickup2 unit
  (`m_iUnk134`, `m_aUnk138`, `m_vUnk140`, `m_fUnk150`, `m_fUnk154`). Main's
  `APickupSphere.h` already had the correct constructor, slot-79 `TINT` and float
  slot-80..82 signatures; only `TDECLARE_CLASS()`, the verified members and
  removal of `__asm__` labels on this unit's functions were needed.

<!-- archive: L7578-L7583 -->
- Matching details: the effect code needs a `TBOOL` local computed from the
  particle pointer before the branch, and the helper call must be outside the
  if/else. Counted models use main's `TRef`, the matrix is `TMatrix44::IDENTITY`,
  `Unk7F05BBDC` is main's const member, and `lbl_801958A0` is read through main's
  declaration. Changing APickupMega's slot-79 signature shifts later `.rodata`
  by 0x10 and breaks the OK check, so main's declaration is kept.

<!-- archive: L10533-L10534 -->
- `game/ADoomsdayTrooper.cpp` (was `game/Unk7F0CDF68.cpp`) has its real source but stays
  NonMatching.

<!-- archive: L10535-L10541 -->
- `Unk7F0CF304` verifies: the direction is `(a_iUnk == 1) ? Unk7F084050() :
  Unk7F084050() * -1.0f` (one temporary on the second path), the angle is
  `Unk7F312390(DegreesToRadians(90.0f))` through a file-local inline (a
  written-out product is folded to one constant), and AEnemy's slot 173
  takes the direction, two floats, two ids and a by-value vector (see the
  AGhost entry). `Unk7F0CF434` is three instructions off (the first float
  is loaded later than in the original).

<!-- archive: L10542-L10546 -->
- The class is a 0x610-byte AEnemy (TClass parent AEnemy, 0x10000, align 16, runtime).
  It embeds a 0x28-byte `TUnk7F1E34B0` helper at +0x400, a `TRef<AModelInstance>` at
  +0x428, bone ids at +0x430/+0x434/+0x438/+0x5FC, an `AShieldDoomsday m_oShield` member
  at +0x460 (constructed in the constructor's initialiser list), and 33 pooled
  `TPString8Static` animation names in the static initialiser.

<!-- archive: L10547-L10552 -->
- The shield is a real `AShieldDoomsday m_oShield` member (not raw
  storage/cast); `TUnk7F0D0E44Entry.h` overlay removed and `g_pUnk80195AFC->m_pUnk0` typed
  as `TINT *` with `AEnemy::m_iUnk3BC` used directly; object-as-first-arg free decls for
  AModelInstance/APlayerEntity/TUnk7F1E5D34 members removed and called as members;
  `m_pMotor` component accesses use the `((TUnk7F074AC0 *)&pChar->m_pMotor)->m_pUnkXX`
  form; `m_oUnk400` comment corrected to 0x400..0x427.

<!-- archive: L10553-L10554 -->
- `Unk7F0C0834` (slot 155) and `Unk7F07E24C` (slot 99) are now written
  and verified (see the later ADoomsdayTrooper entries).

## Near-miss pass findings (2026-12-05, second round)

<!-- archive: L14122-L14123 -->
- game/ADoomsdayTrooper.cpp `Unk7F07FAB0`: returns `m_fUnk44C` when it
  isn't 0.5 (instructions match; the unit's `.rodata` doesn't yet).

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16054-L16065 -->
- **ADoomsdayTrooper (2026-12-06).**
  - Unk7F080490 tests its argument (not Unk7F0D0ADC) and calls slot 95
    `Unk7F0803DC(0xA or 9)` and slot 25 through `this` (virtual). Matches.
  - Unk7F0D0260 calls the motor's slot 26 (not Unk7F0BB150(2)), scales by
    `m_fUnk15C + m_fUnk15C * m_fUnk160` (not 0x158), and declares the
    `ANTCharEntity *` inside each branch. Matches.
  - Unk7F084810 clears the ground motor's 0x180 (no behaviour call) and calls
    the motor's `Unk7F0BB174(1)` and `Unk43(1)`; 9 off (scheduling).
  - Unk7F0D0AF4 reads the motor's velocity (slot 17), sets its z and x from
    the facing (a `const TVector4 &` bound to Unk7F084050's result) times the
    speed at 0x5F0, tests the point ahead with the navigator and writes the
    velocity back (slot 18); 21 off (the goal sum's load order).

## AJellyFishHarvester (2026-12-07)

<!-- archive: L18888-L18896 -->
- ADoomsdayTrooper: slot 20 `Unk7F083414`, `Unk7F08048C` and slot 154
  `Unk7F0BDF80` verified. Slot 20 calls the member shield's slot 86
  (`m_oShield.Unk7F1ED4DC()`), which the original inlines: AShield's three
  small accessors (slots 84-86) are now inline definitions after the class
  in AShield.h (AShield's unit still emits them last; no other unit emits a
  copy). `Unk7F08048C` makes the virtual calls on `this` (slot 95 with 9,
  then slot 25 with 0x23, -1); the draft passed 0 and called AEnemy's slot
  25 directly. Slot 154 starts from AEnemy's result and a switch on slot 24
  (0x23/0x2C clear it, 0x24/0x25 give `Unk7F0D0C60() ^ 1`).

<!-- archive: L18897-L18910 -->
- ADoomsdayTrooper: `Unk7F0D10E0` verified: `m_oShield` is an
  `AShieldDoomsday`, so slots 81/82 are called unqualified (direct calls to
  AShieldDoomsday's overrides), and the shield-up tests use the inlined
  `m_oShield.Unk7F1ED4DC()` (it computes `&m_oShield` first). `Unk7F0BE470`
  verified: clears ANTCharEntity's 0x294 then 0x180 (the draft cleared 0x190
  and 0x22C) and calls `FindComponent<ADoomsdayTrooperSchedule>()` slot with
  0x10; written in the other order the stores swap. `Unk7F084810` verified
  later: the motor is read as `pChar->m_oComponents.GetMotor()` (that is what
  sets up `this + 0x10` in the first block) while the slot-24 calls go through
  `this`; state 2 plays `"idle_lp"` (the draft had `"knockDB_Hit"`). Still
  near: `Unk7F0D0AF4` (21 of 91: the original loads
  goal and position x/y/z before storing any sum; `Set(...)` with a position
  reference or a two-vector `Add(a, b)` gets that but shifts the temporaries'
  copy order, 30 differ).

<!-- archive: L18920-L18923 -->
- ADoomsdayTrooper destructor verified: it releases the model at 0x428
  like AIceCube's (`if (m_pModel428) { pModel = m_pModel428; m_pModel428 =
  TNULL; TUnk7F05EF50::ms_pSingleton->Unk7F05F410(pModel); }`); the draft
  only cleared the reference and never returned the model to the manager.

<!-- archive: L18924-L18936 -->
- ADoomsdayTrooper slot 33 `Unk7F084650` verified, rewritten from the
  original. Differences from the draft: when `Unk7F0D0ADC()` is 0 the hit
  goes to AEnemy (the draft dropped it); a null output vector, not a zero
  kind, ends it; the attacker comes from the behaviour at ANTCharEntity's
  0x170 (`AEnemyBehaviour::Unk7F0C13B8(kind)`), and with no attacker the
  hit is dropped (the draft passed it on); the direction is from the
  trooper's position (`GetTranslation()`, 0x70), not from ANTWorldEntity's
  `m_vUnk70` (this + 0x80); AEnemy gets the hit only when both angle tests
  fail (the draft had it the other way round). Codegen: no `pChar` local
  (the slot-24 call's `this + 0x10` is copied to a saved register for the
  later `Unk7F084050` call); `GetTranslation()` on both sides of the
  subtraction gives the original's load order; the two AEnemy calls are an
  if/else.

<!-- archive: L18937-L18942 -->
- ADoomsdayTrooper `Unk7F086BE8` rewritten from the original (18 of 77): the
  bone matrix is read through a `TRef` assigned in a block (released at the
  block's end), and the offset is from the position (0x70); the draft
  subtracted ANTWorldEntity's `m_vUnk70`. The original's frame has 16 more
  bytes below the matrix; an unused leading `TVector4` reproduces it and
  matches, but it is not written (FRAMEGAP, parked).

<!-- archive: L18943-L18951 -->
- ADoomsdayTrooper slot 46 `Unk7F084690` (death) verified, rewritten from
  the original: clears ANTCharEntity's 0x294 and 0x180, calls slot 172
  (`Unk7F0BE268(0)`), plays `fx_ddaytrooperexplosion`/`...add` at slot 29's
  centre with AJellyFishHarvester's colour and arguments (0, colour, 1,
  0.75), drops the shield, runs `AEnemy::Unk7F084690` once and then slot 146
  (`Unk7F0C07D8`). The draft ran AEnemy's handler twice, used the
  `doomsday_block*` names, a colour from 0x444 and the ints swapped, and
  called ANTWorldEntityAnimated's slot 55 directly. The singleton is read
  with `TUnk80195DB8::GetSingleton()` (loaded before the slot-29 call).

<!-- archive: L18952-L18957 -->
- ADoomsdayTrooper slot `Unk7F0C0908` verified, rewritten from the
  original: a player's kind-0x40 contact sends the schedule to 4 when the
  player's `Unk7F0A6F0C()` or its slot 84 (`Unk7F07DB8C`) is set; the draft
  tested the trooper's own slot 45 instead of the player's slot 84. The class
  pointer is a local (`TClass *pClass = &APlayerEntity::ms_oClass`) so it is
  held in a saved register across the `GetClass` call.

<!-- archive: L18958-L18964 -->
- ADoomsdayTrooper `Unk7F0CF504` verified, rewritten from the original:
  skips when bit 3 of 0x3D4 is set; the target is the behaviour's slot 21
  (or, with 0x2B4 set, the player's `Unk7F0A0CE8(5, 0)` through a
  `reinterpret_cast` as in AGhost); `fn_7F311380` gets `0.59 / distance`
  (the draft declared it with no argument), the offset vector's y is set to
  0 (the draft cleared w), and the result goes to the motor's slot 25 (the
  draft turned the model instance with `Unk7F05BEC0`).

<!-- archive: L18965-L18974 -->
- ADoomsdayTrooper slot `Unk7F0BCCC0` verified, rewritten from the
  original. The model reference is `TRef<AModelInstance>
  oModel(m_pAnimD0->GetModelRef())` in a block (the copy compares with the
  null it starts from, and the release runs at the block's end, before
  AEnemy's call); the bone name is a `TString8("c_spine")` temporary; the
  schedule comes from `FindComponent`. The float/int pair at 0x43C is now a
  small struct (`m_oUnk43C`, with a constructor and `Reset()`): the
  original clears it through the pair's address (`addi rN,this,0x43C`) here,
  in slot 11 and in the constructor. `Unk7F086BE8` with the same
  `GetModelRef()` copy is 15 off (frame layout only).

<!-- archive: L18975-L18987 -->
- ADoomsdayTrooper slot 11 `Unk7F082B5C` verified, rewritten from the
  original. The 0x43C pair gained `Tick(dt)` (`if (!(t <= 0)) { t -= dt;
  return t < 0; } return false;`, which gives the `mfcr`/`extrwi` bool).
  State 0x2C runs a nested switch on 0x450 (case 2 slows the slide at 0x5F0
  by 50 a second, clamped at 0, and falls into case 1's `Unk7F0D0AF4`); the
  0x2C case is written before the 0x27-0x29 one. The 0x444 timer ends with
  `Unk7F0D10E0(1)` and, if the `doomsday_blockstart`/`blockloop` animation
  is playing, starts `doomsday_blockend` (the draft used the knock-down and
  impact names, and zeroed the timer). The bone's translation goes to
  `m_oUnk400.Unk7F1E36CC`. Codegen: an `ANTCharEntity *pChar` declared in
  the expiry block (gcse hoists `this + 0x10` above the test and reuses it
  for the slot-24 call) and a second one for the model read; the animation
  tests use `m_pAnimD0` through `this`.

<!-- archive: L18988-L18996 -->
- ADoomsdayTrooper `Unk7F0D0550` and `Unk7F0D0744` verified, rewritten
  from the original. `0550` (missile start) makes the first particle with
  `GetEmitter(lbl_80196F1C)->Unk7F233D80()` (the draft called
  `Unk7F22CF78`) and assigns the glow model straight from
  `TUnk7F05EF50::ms_pSingleton->Unk7F05F25C(TString8(...))` into the
  `TRef`. `0744` copies the bone translation into a `TVector4` declared
  before the matrix; the flicker timer restarts when it drops below 0
  (`!(t >= 0)`, the draft had `!(t > 0)`), and the two-pi scale is read into
  a local after the first random call, so it sits in f31 across the second.

<!-- archive: L18997-L19005 -->
- ADoomsdayTrooper slot 155 `Unk7F0C0834` and slot 99 `Unk7F07E24C`
  written from the original and verified; renamed from fn_7F0CEF6C and
  fn_7F0CF108. Slot 155: once the 0x440 counter is above 1, the entity's
  behaviour range (its slot 25, min and max) must contain the distance the
  trooper's behaviour at ANTCharEntity 0x170 reports (slot 54), and the
  distance must be within the trooper's own behaviour's slot-60 range
  (second output, argument 9); then the schedule goes to 0x1F. Slot 99:
  sets 0x5F4; with 0x2B4 == 1 it enters state 3 (slot 25, -1), else the
  schedule goes to 0x17 when slot 158 returns 1 and to 0x1E otherwise.

<!-- archive: L19006-L19015 -->
- ADoomsdayTrooper slot 138 `Unk7F080534` verified, rewritten from the
  original. The frame is the second argument; the events are ImpactStart /
  ImpactEnd (0x41C to 1 / 0 plus `Unk7F0D054C`), TriggerFront / TriggerBack
  (`Unk7F0CF304(1/0)`), Trigger (`Unk7F0CF434`), dash_charge (0x450 = 1, the
  ground motor's 0x64 gets its velocity's XZ length, its 0x180 = 1, the
  slide speed 0x5F0 = 13, `Unk7F0D10E0(0)`), dash_slowdown (0x450 = 2, the
  facing is normalised and dropped), dash_brake (0x450 = 3, 0x44C = 0, the
  motor's 0x180 = 0) and SoundImpact (`Unk7F0BDF20(0xF9)`). The draft
  matched different names (Recoil, KnockStand, ...) and called the
  behaviour's `Unk7F1B88AC`, which the original does not.

<!-- archive: L19016-L19027 -->
- ADoomsdayTrooper slot 140 `Unk7F07BB8C` verified, rewritten from the
  original in ASyndicateGrunt's shape (`GetUnk2B4()` tests, the
  breakpoint argument used as the `AAnimatableObject`): spin and
  doomsday_missile_fire with 0x2B4 == 1 stop the motor (slot 37) and enter
  state 2 (GCC merges the two identical bodies); doomsday_missile_aim with
  0x2B4 == 1 enters 0x28 unless the animation interface's `Unk7F024BC8`
  is set (then `m_oUnk400.Unk7F1E363C`); knockDown plays restart and stops
  the motor; restart restarts the motor (slots 43, 44, 26), enters state 2
  and calls `Unk7F07A5C4(Unk7F080388())`; a plain spin calls `Unk7F0D054C`;
  doomsday_blockstart plays blockloop and enters 0x25; blockend enters 2.
  AEnemy's handler always runs last. The draft's branches and calls were
  mostly different.

<!-- archive: L19028-L19043 -->
- ADoomsdayTrooper slot 137 `Unk7F07C2F0` rewritten from the original
  (verified). The state animations: 0x2B dash_charge, 0x2C doomsday_dash,
  0x24 blockstart (and the 0.8 block time at 0x444), 0x25 blockloop, 0x26
  drops the shield and enters state 2, 0x23 spin (with 0x2B4 == 1 the motor
  stops with slots 26 and 37(1)), 0x27 missile_aim (same stop), 0x28
  missile_charge (`m_oUnk400.Unk7F1E350C`), 0x29 missile_fire (fires
  projectile type 4, the doomsday laser, from the weapon tip along the
  facing at speed 10, on the ground aimed at the behaviour's target height
  (slot 26); the shot gets `Unk12(slot 85)` and its owner at 0xA4; then
  `Unk7F0D0550`), 0x2A missile_end, 0x7C knockDB_Hit, 0x7A knock_down_back,
  0x81 knockBStart, 0x80 knockStand, 0x83 death, 0x1F/0x20/0x1E the stunned
  set; others go to AEnemy. The draft had most names shifted by one case
  and never fired the missile. The `addi r9,r31,0x10; lwz r11,0xd0(r9);
  mr r27,r9` before the `TRef`'s null store is the inline
  `GetAnimatable()->GetModelRef()` on `this`, with `pChar = this` after the
  block (GCSE copies the first `this + 0x10`).

<!-- archive: L19044-L19059 -->
- ADoomsdayTrooper constructor verified, rewritten from the original. The
  four words at 0x418..0x424 are the trooper's own fields (`m_iUnk418`,
  `m_iUnk41C`, `m_iUnk420`, `m_pUnk424`), not part of `TUnk7F1E34B0`
  (now 0x18 bytes): the constructor sets them in its initialiser list with
  0x42C, 0x448, 0x44C (0) and 0x450 (-1); the 0x43C pair's constructor
  clears it (its `Reset()` must be defined before the constructor in the
  struct, or GCC calls it out of line). The body: 0x5F4 then 0x600 cleared,
  the three ANTCharEntity setup calls on `this`, the path finder's 0x1C = 4,
  then through an `ANTCharEntity *pChar` (declared after the search):
  `ANTWorldEntityAnimated::Unk7F08461C(1)`, `Unk7F07A5C4(0)`,
  `ANTCharEntity::Unk7F082B04` (a direct call) with (0.4, 0.7, 0.4, 1),
  0x158 then 0x15C = 2, the `Unk7F0D0E44()` result to 0x17C and 0x190, the
  motor's slot 13 with 0.6, the three bone indices (each a `TRef` from
  `GetModelRef()` in its own block with a `TString8` temporary), bit 2 of
  0x84 cleared, `Unk7F1D947C(pChar, 1.0)`, and a new `TUnk7F1E5D34(pChar,
  -0.4)` stored at 0x3B4 (the draft stored it in the missile-effect field).

## game/ADoomsdayTrooper (.rodata counted)

<!-- archive: L21021-L21022 -->
- Original order (one-piece splitunit); the trailing virtuals (Unk145 ...
  Unk7F07FAB0) are `inline`, so they come after the static initialiser.

<!-- archive: L21023-L21024 -->
- The old "BH" stand-in was wrong: "BH\0\0" in the original is 50.0f
  (0x42480000), Unk7F082B5C's constant. Removed.

<!-- archive: L21025-L21029 -->
- Unread constants of removed functions: 7, 6, 5, 4, 13.5, 0.01 after
  Unk7F0D0744 (one stand-in), 10.0 before Unk7F0BECEC, and -1.0 at the end
  (UnkStrippedMinusOne, now an ordinary function so it comes before the
  vtables).

## GetTranslation() sweep (closer only)

<!-- archive: L21717-L21722 -->
- `tools/trysub.py` tried the inline `GetTranslation()` for `m_vTranslation`
  reads in 88 units. `p->m_vTranslation` never improved; a bare
  `m_vTranslation` (on `this`) did in 6 files (AJellyFish 69 -> 40,
  ADoomsdayTrooper 41 -> 25, AJellyFishHarvester 2848 -> 2685, ACrocker,
  AMiniFleabot, APropGeneratorMain). No new matches.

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

