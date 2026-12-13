# Unit notes: `game/AWalker.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9930-L9930 -->
- `game/AWalker.cpp` (was `game/Unk7F0F25A8.cpp`) has its real source but stays NonMatching: 14 of 35 functions verify (19 differ, 2 UNVERIFIED global initialisers); the constructor, destructor, slot 11, most state-machine slots and the four pooled-string/effect helpers still differ. The frequent causes are ProDG choosing `addi rN,rN,-1` where the original has `subi rN,rN,0x1`, different register allocation around the counted model/TPString8 temporaries, and different vtable-call/address-calculation order. The unit is linked as NonMatching so the build keeps the original bytes; its .rodata range starts at the preceding unit's "bad_alloc" (0x8006A9C0) because this file emits none of its own.

<!-- archive: L9931-L9931 -->
- AWalker is the 0xB20-byte walking boss (parent AEnemyBoss). It owns two AWalkerShockwaves at 0x410, a state block at 0x6F0, an attack state block at 0x780, an AWalkerShield at 0x890, four named ghost points and teleport points at 0xA98/0xAA8, and a camera/search block at 0xAD0. Slot 11 drives the attack states (1/2/3/4/5/6); slot 133 handles animation events, slot 140 breakpoint events and slot 76 animation completion.

<!-- archive: L9932-L9932 -->
- Shared header declarations proved wrong by this unit's code and changed: `ANTWorldEntityAnimated::Unk7F085EEC` (slot 76) takes an event pointer and returns TBOOL; `ANTCharEntity`/`AEnemy`/`AGhost`/`ADoomsdayTrooper`/`ASyndicateGrunt` slot 140 `Unk7F07BB8C` takes two pointers; `AEnemy` slot 150 takes `(TINT, void *, void *)`; slot 156 stays no-argument. Slot 138 `Unk7F080534` now uses AGiantClam.h's `(AAnimationBreakpoint *, void *)` declaration; the original treats its second argument as an `AAnimationBreakpointFrame *`, which is why the code still differs. `AEnemy`'s slot-147 `Unk7F0BCCC0()` is still declared with no arguments because five existing decompiled sources define the no-argument override; AWalker's version reads its first argument in the original, so its code cannot match without changing those sources.

<!-- archive: L9933-L9933 -->
- `TUnk7F1DB3D8.h` (the 0x90-byte block at +0x6F0) names all 36 words so it is not a padded view; only +0x7C is read by this unit. `TUnk7F0F5A7C.h` is the slot-76 event object with a name pointer at +0x10; `TUnk7F01F154.h` is the 0xB8-byte element allocated at the end of the constructor.

<!-- archive: L9934-L9935 -->
- The first float constant used in slot 76 is 0.0f (`lbl_8006ABC8` is four zero bytes), not 0.35f.

<!-- archive: L9936-L9936 -->
- The settings word at TUnk7F0F5E48Object+0x4 is a plain `TINT m_iUnk04` (no union); AWalker slot 11 reads floats from +0x8/+0xC, not +0x4. The added node field at TUnk7F0247A4+0x8 keeps the class 0x24 bytes; losing those 4 bytes shifted AAnimatableObject's model reference and broke vmtext.bin.

<!-- archive: L9937-L9937 -->
- Slot 156 `Unk7F0BFB04` stays no-argument because main's AJackFenton.cpp defines that override; AWalker's original reads r4, so its code differs.

<!-- archive: L9938-L9939 -->
- `AWalker`'s effect block is a typed `TUnk7F1E37D8 m_oUnkAD0` member (constructed in the initialiser list, its TPString8 field released by its implicit destructor), the 0x6F0 block is used as `m_oUnk6F0`, the breakpoint in slot 140 is an `AAnimationBreakpointFrame *` and its name read through `m_strName`. No `reinterpret_cast` remains in the unit. These changes kept all 15 verified functions.

<!-- archive: L9940-L9940 -->
- `TUnk7F02496C` gained the 8-byte padding before `m_pPooled8` (offset 0x8); `TUnk7F0247A4::GetNextSet()` was removed and its two callers now use `&pSet->m_oList08`; `TUnk7F1DB3D8`'s opaque word at 0x7C is now `m_iUnk7C`; `AEnemy::Unk7F0BE1E4` (slot 150) now takes `(TINT, void *, void *)` because `fn_7F0BE1E4` reads r4 and r6 (r5 is unused), matching `AFleabotBoss`'s declaration. `ANTWorldEntityAnimated::Unk7F085EEC` (slot 76) stays `TBOOL(void *)`.

<!-- archive: L9941-L9941 -->
- Slot 150 callers in undecompiled units pass different registers (APlayerInputComponent and Unk7F0B2868 set r4/r5, Unk7F0BC9B8 sets r4-r7): those may be another class branch's slot 150.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16141-L16146 -->
- AFleabotBoss, AJellyFishHarvester and AWalker `Unk7F07C2F0` (hit case
  3/0xB/0x81): like AJackFenton's, the hit animation's length goes to slot
  26 (`Unk7F08462C(m_pAnimD0->Unk7F020F98(...))`). The sources had dropped
  it and called slot 46 (AFleabotBoss), nothing (AJellyFishHarvester, which
  also read the bottom part's animation) or Unk7F07E24C (AWalker). The
  three functions are still far off for other reasons.

## AWalker: ghost-guard spawner follows the original (1 instruction off)

<!-- archive: L16227-L16227 -->
- `Unk7F0F53E4` spawns guards from the count the walker's behaviour reports (slot 67 `AWalkerBehaviour::Unk67()`, vtable 0x218) up to 3; the old code tested this entity's slot 45 and spawned four. For each guard it scores the four ghost points `m_aTargetsA98` (not `m_aPointsAA8`) with `Unk7F0C3818(copy, 5.0f)`, keeps the highest (`!(score <= best)`, best starts at 0 per guard, the index carries over), and spawns enemy 0xF there named after the matching "Bossghost_sNN" entity (null for any other index).

<!-- archive: L16228-L16228 -->
- The only difference left is that the original keeps the constant 1 of the last stack argument of `Unk7F0C4380` in `r19` across the loop (`li r19,1` before it); ours loads it inside the loop. Declaring the target vector before the loop gives the original's stack layout.

<!-- archive: L16229-L16229 -->
- `Unk7F0F4DA8` verifies: it picks the free point (flag 0) farthest from the walker's own `m_vTranslation` (the old code measured from `ANTCharEntity::m_vUnk70`), with the 0.0 best set before the index is cleared.

<!-- archive: L16230-L16231 -->
- `Unk7F084690` verifies with `TUnk7F1EA950::IsActive()` (`m_iUnkF4 != 0`) and `AWalkerShield::IsActive()` (`m_iUnk150 != 0`), new inline members: the original takes the object's address once and tests the flag as a bool. `Unk7F084708` uses the shield's one too (no change in its match).

## AWalker: six more functions match

<!-- archive: L16308-L16308 -->
- `Unk7F07BB8C` (breakpoint handler) verifies: the frame name comes from the entry (`a_pEntry`), the first two events set the collision object's flags (`m_pUnk20->m_iUnk38`, the old code wrote the motor's 0x24), the last calls slot 18 (`Unk7F08461C(0)`, not slot 140), and unknown events go to `AEnemy`'s handler with the original arguments. The character's virtuals are called through `this` (the original loads the vtable from `this + 0x24`) while its data is read through the `pChar` local.

<!-- archive: L16309-L16309 -->
- `Unk7F084650` (slot 33) verifies: states 2, 4 and 5 ignore the hit (the old code handled 1, 4 and 5 only); state 1 also checks the count against the first word of the 0xC object; any other state goes straight to the hit test.

<!-- archive: L16310-L16310 -->
- `Unk7F0BCCC0` is `FindComponent<AWalkerSchedule>()` plus the state change only when the argument is non-zero.

<!-- archive: L16311-L16311 -->
- `Unk7F085EEC` (slot 76) is `ANTWorldEntityAnimated`'s sequence-animation step without the return to idle (it uses 0xF0/0xF4/0x30, not 0xA50/0xA54/0xA90 as the old code did).

<!-- archive: L16312-L16312 -->
- `Unk7F084708` writes the transformed shield offset into the bone matrix's translation and builds the facing basis in the same matrix (the old code dropped the position); the offset is `Unk7F084050() * 0.4` with y - 0.5 in one expression.

<!-- archive: L16313-L16313 -->
- `Unk7F0F5684` keeps each found entity in a local until the pooled name is released, then stores it.

<!-- archive: L16314-L16315 -->
- `Unk7F0F53E4` (168 vs 168) still differs: the original keeps the constant 1 for the last stack argument in a register across the loop.

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19345-L19352 -->
- The draft had the wrong calls and data. From the original: state 1 calls
  slot 151 (`Unk7F0BFDC4`, no arguments) and clears `m_aFlagsAB8` from the
  top down (`for (i = 3; i >= 0; i--)`), with no `m_iUnkA6C` store;
  state 3 draws its time from the tuning floats 0x10/0x14, calls slots 142
  (`Unk7F07F5BC`) and 109 (`Unk7F07F678`) with 1, sets the collision
  object's flags (`m_pUnk20->m_iUnk38 = 0x10`), calls slot 151, then aims at
  `m_pUnk16C` (not the current point) and passes the direction to slot 73
  (`Unk7F085164`) and the motor. State 5 is the same with 0 and 3.

<!-- archive: L19353-L19356 -->
- The random draws are stored after the draw (`TFLOAT fTime =
  GetFloatMinMax(lo, hi); m_iUnkA70 = 0; m_fUnkA78 = fTime;`), and the
  virtual calls go through `this` (the vtable load is `0x24(this)`, not
  `0x14(pChar)`), with only the field stores through `pChar`.

<!-- archive: L19357-L19359 -->
- AWalker `Unk7F0F53E4` is one register off, the same open problem as
  AVlad `Unk7F0F0EF8`: the spawn call's stack argument 1 is kept in a saved
  register across the loop in the original (`li r19,1`), not in ours.

<!-- archive: L19360-L19370 -->
- AWalker `Unk7F0F3AF4` (the hand sweep) rewritten from the original
  (264 vs 265 instructions). The draft hit every character; the original
  hits only players (shield first when its slot 86 says so), only when the
  angle is under 0.8727 and the height difference under 0.2, uses bone
  0xA60 and pushes from the hand's position. Vectors are declared at the
  top and assigned (`vDir = vTo - GetTranslation();` gives the two copies),
  and the search position is block-local so its slot is reused. Still off:
  the original hoists the two class addresses (`lis r16`/`lis r17`) and
  more out of the loop (16 saved GPRs to our 13). Loop-invariant hoisting
  in GCC 2.95 depends on the loop's size, so the original loop body may
  hold code we don't have.

<!-- archive: L19371-L19381 -->
- AWalker slot 141 (`Unk7F07C86C`) rewritten from the original (269 vs
  272). Fixes: the turn-speed block runs when the behaviour has a target
  (slot 21) and reads it with slot 26 (`Unk7F1B7F84`), not the motor; the
  speed is 0.0 (not 1.0) when the turn on the positive side is past the
  limit; the animation-time draw happens only while `m_fUnkA7C < 0`. The
  limit is `DegreesToRadians(120.0f)` (an inline, so the product is
  computed at run time) and the behaviour comes through
  `m_oComponents.GetBehaviour()` (keeps `&m_oComponents` in a register).
  Left: the original keeps a dead `fcmpu` of the target distance against
  6.0f (a branch whose body was removed); an empty `if` drops the compare,
  and so do `fSpeed = fSpeed` or a dead local store.

<!-- archive: L19382-L19391 -->
- AWalker breakpoint handler (`Unk7F080534`) rewritten from the original
  (325 vs 327). The draft ignored the breakpoint names; the original is an
  `else if` chain on six frame names (two also test the state), as in the
  other enemies: 0x4E sweep, 0x58 beam from between two finger bones
  (each raised 0.5, the midpoint passed to `m_oUnk6F0`'s fn_7F1DBA54), the
  foot shockwave in the first free slot (`m_fUnk158 == -1`), the shield's
  two calls, and the stomp. The beam block's frame has an unused 16-byte
  vector at 0x28 (kept as `vUnused`). Left: the shockwave search loop keeps
  a pointer where the original keeps the `i * 0x170` offset, and the
  second finger's copy uses direct offsets in the original.

<!-- archive: L19392-L19398 -->
- AWalker slot 133 (`Unk7F07C2F0`) verified, rewritten from the original.
  Fixes: state 0x59 calls slot 18 (`Unk7F08461C(1)`) and slot 14
  (`Unk7F084118`) with the target's (or a random point's) position, not
  `Unk7F07BB8C`/`Unk7F084810`; state 0x56 scales the direction by
  `1.965f * distance` and sets the collision flags (`m_pUnk20->m_iUnk38`)
  rather than the motor's; state 0x55 calls slot 151 (`Unk7F0BFDC4`); state
  0x58 stores the behaviour's target (slot 21) in `m_pUnk16C`.

<!-- archive: L19399-L19407 -->
- AWalker slot 11 (`Unk7F082B5C`) rewritten from the original (394 vs
  393). Fixes: the beam, attack and shield are tested with their
  `IsActive()` inlines (the original's `li r9,1 / li r9,0` flags; a new
  `TUnk7F1DB3D8::IsActive`), states 3 and 6 call slot 151, the schedule is
  found with `FindComponent<AWalkerSchedule>()` (slot 12 with 0x10), and
  the time at 0xA7C counts down only while above 0 (not -0.2; the -0.2 is
  the effect's height offset). The beam block has the same frame layout
  (and unused vector at 0x28) as the breakpoint handler's beam block, so
  both may be one inline in the original.

<!-- archive: L19408-L19415 -->
- AWalker constructor (`__7AWalker`) verified, rewritten from the original.
  The draft read three tuning values that are really constants:
  `m_fUnk158 = 3.0f`, `m_fUnk15C = 6.0f`, and health `m_iUnk17C` comes from
  `g_pUnk80195B1C->m_piUnk0[1]`. The seven counters and timers at
  0xA50..0xA7C are init-list members (stored before `m_oUnkAD0` is built).
  The AAIPathFinder lookup comes before the 0x158 block, the AMotorComponent
  one after; bone lookups use the AFleabotBoss TRef + `TString8(name, TNULL)`
  pattern.

## FRAMEGAP sweep (padding locals removed)

<!-- archive: L21770-L21774 -->
- Already near misses, now marked too: AJellyFishHarvester `Unk7F0E4AA8`
  (64 bytes), AMiniFleabot and AFleabotBoss `Unk7F080534`, AWalker
  `Unk7F082B5C` and `Unk7F080534`, Unk7F064A8C `fn_7F065644`,
  `fn_7F065F5C`, `fn_7F065CCC` (32 bytes: neither its `vWorld` nor the
  padding vector was ever used).

