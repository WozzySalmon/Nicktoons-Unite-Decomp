# Unit notes: `game/AFleabotBoss.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10741-L10743 -->
- `game/AFleabotBoss.cpp` (was `game/Unk7F0FEC20.cpp`) has its real source but stays NonMatching: 16 of 33 functions verify byte-for-byte (the class registration, create functions, waypoint initialiser, component constructors, the damage/animation slots 33/46/140/141/150/98, projectile release and both globals emitted after the static initialiser). The constructor, destructor, waypoint/steering helpers and the large update and animation-callback functions still differ. Slot 11's first test is `Unk7F084688() != 0` (vtable offset 0x168, slot 45) and-ed with the state test, not a call to slot 16. The unit owns `.rodata` 0x8006D930-0x8006E120 and `.bss` 0x8012954C-0x80129588.

  The class is a 0x5B0-byte AEnemyBoss with two 0x60-byte leg helpers at 0x450, five waypoint entities at 0x514, two counted model effects at 0x5A0/0x5A4 and a particle helper at 0x530. It picks a waypoint from its AI action (0x410), moves the legs and the boss's model, and fires a spread of projectile bombs on an animation breakpoint. `Unk7F0FF730` and `Unk7F0FF8CC` are members returning a `TVector4` by value (hidden return buffer in r3, `this` in r4). Slots 138/140 keep main's `(AAnimationBreakpoint*, void*)` signatures; the entry is cast to `AAnimationBreakpointFrame` and its `m_strName` compared with `TPString8::operator==`. Slot 150 in `AEnemy.h` was widened to the three arguments `fn_7F0BE1E4` reads (r4 and r6); other units still build. `m_pUnk3B4` and `TUnk7F1E5D34`'s fields come from main's headers. Slot 147 (`fn_7F102050`) reads an action flag in r4 that main's declaration lacks; its source has the flag-set branch without the test. `TMatrix44::IDENTITY` supplies the identity matrix.

## Permuter hints (tools/permute.py, 2026-12-05)

<!-- archive: L14107-L14109 -->
- game/AFleabotBoss.cpp `Unk7F08467C__12AFleabotBossP14ANTWorldEntityPv`:
  matches when the 1 stored to `m_iUnk414` comes from a `char` local set
  before the `if` (the original loads the 1 early).

## Model-release fixes (AShieldBob, AFleabotBoss, AProjectileVlad, TUnk7F1DC898Beam)

<!-- archive: L15834-L15837 -->
- `_._10AShieldBob`, `_._12AFleabotBoss`, `Unk06__15AProjectileVlad` and
  `_._16TUnk7F1DC898Beam` match once each release is written
  `if (ref) { AModelInstance *p = ref.Get(); ref = TNULL; mgr->Unk7F05F410(p); }`
  (test the TRef itself, not a pointer copied out of it first).

<!-- archive: L15838-L15841 -->
- ~AFleabotBoss had a hand-written loop calling `Unk7F1E4E2C` on its three legs;
  the original has no such call. GCC's own array destruction (`_._12TUnk7F1E3E68`)
  is all there is, so the loop was removed.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16066-L16083 -->
- `game/AFleabotBoss.cpp` (21/33 VERIFIED):
  - Unk7F07C86C: in state 2 (slot 24) a timer counts down; when it runs out
    and the first idle animation is not playing, it plays it and picks a new
    time from 2 to 6 seconds; otherwise it keeps the second idle playing.
  - Unk7F100590 sets the boss state at 0x410 (it had compared and stored
    0x41C). State 2 picks its timer from the tuning words 0x60/0x64 when
    health (0x190) is below `max (0x18C) * tuning 0x68`, else 0x58/0x5C.
    Case 6 must store 0x430 before 0x42C, or cross-jumping shares case 2's
    `stw r0,0x42c` and the code shifts.
  - Unk7F10036C: state 2 compares the hit count 0x42C (as float) with
    `max * tuning 0x6C`; state 4 calls ANTCharEntity slot 122 (Unk7F07DA44)
    with 1, not slot 65. The three states are an if / else-if chain.
  - Unk7F0FF730 and Unk7F100E68 pick the waypoint with the highest
    Unk7F0C3818 score (`!(f <= fBest)`), not the lowest. Both are register
    numbering off only (Unk7F0FF730: `this` and the return pointer swap;
    Unk7F100E68: the hoisted 0 and 1 stack arguments swap). The permuter
    can't parse this unit. Unk7F100E68 counts mini fleabots with the
    behaviour's slot 67 (AFleabotBossBehaviour::Unk67).

<!-- archive: L16141-L16146 -->
- AFleabotBoss, AJellyFishHarvester and AWalker `Unk7F07C2F0` (hit case
  3/0xB/0x81): like AJackFenton's, the hit animation's length goes to slot
  26 (`Unk7F08462C(m_pAnimD0->Unk7F020F98(...))`). The sources had dropped
  it and called slot 46 (AFleabotBoss), nothing (AJellyFishHarvester, which
  also read the bottom part's animation) or Unk7F07E24C (AWalker). The
  three functions are still far off for other reasons.

## AFleabotBoss Unk7F0BCCC0 (verified)

<!-- archive: L19103-L19106 -->
- The shadow-particle test is `!m_oUnk530.HasParticle()`, an inline
  `TBOOL HasParticle() const { return m_pParticle != TNULL; }` on
  TUnk7F1E8F14: the inlined bool gives the `li r9,1 / li r9,0 / cmpwi r9`
  sequence and keeps `&m_oUnk530` in a saved register (r29).

<!-- archive: L19107-L19110 -->
- Unk7F100E68 (summon loop) is 4 off: the loop-invariant 0 and 1 stack
  arguments of fn_7F0C4380 take r23/r22 in the original and r22/r23 here.
  Loop shapes and a 240 s permuter run found nothing.

## AFleabotBoss Unk7F100744 (verified), Unk7F0FF8CC (rewritten, 52 off)

<!-- archive: L19129-L19134 -->
- Unk7F100744, the camera-shake phases 1-7: every float test is the negated
  form (`!(x <= 0)`, `!(fTime <= 1)`, `!(m_fUnk44C >= start)`), and the X
  angle is `-TMath::Abs(fAngle) * tuning 0x94` (`fabs` on a float goes
  through double). The draft compared the elapsed time with the wrong tuning
  field, null-checked the players and called the player schedule's slot 15;
  the original calls `Unk7F1C1548(6)` (slot 12) on each player's schedule.

<!-- archive: L19135-L19141 -->
- Unk7F0FF8CC: the state tests are separate compares, so they go through an
  inline getter (`GetUnk410() == 1 || GetUnk410() == 2 ...`; a direct `||`
  is folded into range tests). The behaviour is `m_oComponents.GetBehaviour()`
  (0xB0), not `m_pUnk14` as in the draft. Still off: the original loads all
  three translation components before storing the first difference in the
  target branch (`-=`, two-argument Substract and `Set` all store x first or
  store w), and has one more 16-byte stack slot before the pooled string.

<!-- archive: L19142-L19144 -->
- Unk7F0FF730 (36 off) has this/return-slot registers swapped; the
  permuter can't compile it (it returns a TVector4 by value).

## AFleabotBoss slot 133 Unk7F07C2F0 (rewritten, 2 instructions short)

<!-- archive: L19146-L19150 -->
- Rewritten from the original. The draft switched on m_iUnk41C instead of
  m_iUnk410 in case 0x62, went through `AEnemy::Unk7F0BFAB4` instead of the
  animation object's IsPlaying/PlayAnimation pair, and was missing the bomb
  throw (case 0x65), the motor calls of cases 0x61/0x62/0x63 and the turn
  vectors of case 0x64.

<!-- archive: L19151-L19154 -->
- Matching parts: the turn test is `!(y < 0) && ...` then `!(y >= 0) && ...`;
  case 0x61's vector sets w before y; case 0x62's state test is an `if`
  chain (a `switch` merges the three `Unk7F100590` calls); the bomb's bone
  goes through an inline `SetBone` that stores 0x50 before 0x54.

<!-- archive: L19155-L19159 -->
- Still off: the original keeps 0.0f in f31 across the IsPlaying call;
  both subtractions (`vTarget - m_vTranslation`, `vVelocity -=
  m_vTranslation`) load all of m_vTranslation before storing. A
  constructor-form `operator-` gives that, but breaks about 70 verified
  functions in 36 units, so the header keeps the current form.

<!-- archive: L19160-L19164 -->
- `AFleabotBoss::GetUnk410` and `AProjectileFleabotBossBomb::SetBone` are
  `TSTRIPPED` inlines defined after their classes: both classes' vtables are
  emitted by their own units, and `-fno-weak` would emit an out-of-line copy
  there (the bomb's unit is linked; the copy made vmtext.bin 32 bytes longer).

## AFleabotBoss slot 138 Unk7F080534 (rewritten, 2 instructions short)

<!-- archive: L19166-L19172 -->
- Rewritten from the original. Draft errors fixed: the first event calls
  slot 151 (`Unk7F0BFDC4`), not `AEnemy::Unk7F084690`; the fire event aims
  at `(target + target->Unk7F082C48()) / 2 - gun bone` (the draft used the
  target's forward vector and the boss's position), clamps the speed from
  below with `m_pUnk8->m_afUnk10[0]` (not `m_pUnkC->m_fUnkC`), sets y to
  -5, fires the held bomb (spawning one first if there is none) and spawns
  the two side bombs at the gun bone, turned by -/+ m_fUnk80 degrees.

<!-- archive: L19173-L19176 -->
- Like AMiniFleabot's breakpoint handler, the fire event has a 16-byte local
  at 0x18 that nothing touches (`vUnused`). The grab event's world matrix is
  a temporary (`m_oUnk5A0->Unk7F05BBDC(pChar->Unk7F083F24())`) after
  `oTransform` is declared, so the TRef reuses its slot.

<!-- archive: L19177-L19179 -->
- Remaining differences are register choices: the original keeps
  `&vVelocity` in a saved register and the behaviour pointer in r11.

## AFleabotBoss slot 11 Unk7F082B5C and Unk7F0FF8CC (verified)

<!-- archive: L19181-L19188 -->
- Slot 11 rewritten from the original: the draft called slot 0x174
  (`Unk7F084714(0)`) instead of slot 46 (`Unk7F084690()`), read the
  behaviour through `m_pUnk14`, compared the angle with 8 instead of
  `g_fPi * 0.25f`, tested the timers without their `> 0` guards, missed the
  state-0x62 fall (`!(m_fUnk444 >= 0)` moves the boss to the tuning height)
  and the motor's wall flag, never called the leg's `Unk7F1E3FBC`, and
  compared the hit count with tuning 0x7C instead of 0x78 (an int there:
  `TUnk7F0F5E48Object` now has `m_fUnk78`/`m_iUnk78` in a union).

<!-- archive: L19189-L19194 -->
- The legs' update is a loop (`for (i = 0; i < 2; i++)`), the state test
  `GetUnk410() != 4 && GetUnk410() != 3` goes through the getter, and the
  in-place subtraction is `vTarget -= GetTranslation()` (with
  `m_vTranslation` the stores interleave with the loads). The same
  `GetTranslation()` fix applies to Unk7F0FF8CC and both subtractions of
  slot 133.

<!-- archive: L19195-L19196 -->
- Unk7F0FF8CC's trigger branch has an untouched 16-byte local after the
  name string (`vUnused`), as the breakpoint handlers have.

<!-- archive: L19197-L19201 -->
- Slot 133 is now 1 instruction short: the original hoists the
  this-to-ANTCharEntity conversion of case 0x64 into r28 before the
  behaviour call (`addi r0,r31,16; mr r28,r0`); none of a pChar local at
  the top, in the else branch, or a reference gives that.

## AFleabotBoss constructor (verified)

<!-- archive: L19203-L19211 -->
- Rewritten from the original: the 0x418..0x44C fields are member
  initialisers (stored before the legs and the particle helper are
  constructed), the health comes from `g_pUnk80195B1C->m_piUnk0[3]` (the
  draft read `m_pUnkC->m_iUnk00`), the 0x84 flag cleared is
  `m_oUnk84.Set(2, TFALSE)` (the draft wrote `m_uiUnk94 &= ~4`), and the
  order is: helper setup, TUnk7F1E5D34 (-0.4) into m_pUnk3B4, m_pUnk510,
  Unk7F100590(0), m_iUnk414, then the two effect models, the ch_origin bone
  and the TUnk7F01B398 controller (no Unk7F1E8F14 placement new: it is a
  member).

<!-- archive: L19212-L19216 -->
- The first calls go through `this`; the 0x158/0x15C/0x17C stores need a
  `pChar` in an inner block (one for the whole function merges the
  conversions; none folds the stores into `this`), 0x158 written before
  0x15C, and a second `pChar` afterwards for the bones and the controllers.

## game/AFleabotBoss (.rodata counted)

<!-- archive: L21132-L21135 -->
- Unk7F0C07D8 moved after Unk7F084690 (original order); the degree factor in
  Unk7F080534 is `0.017453294f` (0x3C8EFA36, as everywhere else; it was
  `0.017453292f`); trailing -1.0f stand-in.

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

<!-- archive: L21770-L21774 -->
- Already near misses, now marked too: AJellyFishHarvester `Unk7F0E4AA8`
  (64 bytes), AMiniFleabot and AFleabotBoss `Unk7F080534`, AWalker
  `Unk7F082B5C` and `Unk7F080534`, Unk7F064A8C `fn_7F065644`,
  `fn_7F065F5C`, `fn_7F065CCC` (32 bytes: neither its `vWorld` nor the
  padding vector was ever used).

