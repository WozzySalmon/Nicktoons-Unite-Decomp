# Unit notes: `game/AAINavigator.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6015-L6015 -->
- `game/AAINavigator.cpp` (was `game/Unk7F1BC44C.cpp`) has its real source but stays NonMatching. It follows an `AAIPath` with the owner's ground motor, steers around blocked moves, advances waypoints, and builds local/network paths (including the ground-ray variant). OpenToshi's `AAINavigator.cpp` supplied the method names and control flow; this older build has one path, a 0x30-byte `AIMoveGoal_t`, and its own four console variables. The constructor, destructor, class registration, clear/facing/destination/query helpers and all five `T2DList<AAIWaypoint>` copies verify; 18/32 functions verify overall. The remaining differences are chiefly control-flow/register lowering in the movement and path-building functions. The two iterator constructors and the typed `Size` wrapper must be declared out of line and explicitly instantiated here to reproduce the original helper copies.

## Unk7F037D6C.cpp: the animated picture and the menu element base

<!-- archive: L15130-L15146 -->
- **AAINavigator::SetGoalWaypoint** (NonMatching, 154 vs 152): follows the
  original's flow (a `bOptimise` flag cleared by a jump link to the next
  node; a "has a previous node" flag; a "move type from the flags" flag).
  The link path sets the move type, then `m_pCurrentLink`, then clears the
  flag (OpenToshi's order). The only difference left is the flags'
  move type: the original keeps the two bit tests and the result in one
  register (`li r0,1; bne store` after the first test, and the second test's
  0 is stored as the result). The closest form (7 words off, same length)
  is `if (IsFlagSet(1) == TTRUE) type = 1; else type = IsFlagSet(2) ? 2 : 0;`:
  the first test becomes `cmpwi r0,1; beq` where the original has
  `cmpwi r0,0; li r0,1; bne`, and the second keeps an extra `li r0,0`.
  About 40 `?:`, `if`, `switch` and `TTRUE`/`TFALSE` forms were tried.
  - The function at 0x7F1BD97C is `T2DList<AAIWaypoint>::Begin() const`,
    not the `Iterator(const T2DList *)` constructor it was named after: the
    bodies are the same (`lwz r0,0(r4); mr r9,r3; stw r0,0(r9)`), but every
    call has a `crclr`, which ProDG gives a by-value return and never a
    constructor call. Renamed to `Begin__Ct7T2DList1Z11AAIWaypoint`.

<!-- archive: L15147-L15162 -->
- **AAINavigator::BuildPathNetwork / BuildPathLocal** (verified): neither
  takes a `BuildPathState &`. Network is `(AAINode *start, AAINode *goal,
  void *unk, TFLOAT radius, const TVector4 *facing)` (r4, r5, r6 unused, f1
  unused, r7), Local is `(AAINode *goal, void *unk, TFLOAT radius, const
  TVector4 *facing)` with the start a local TVector4 filled by
  `ANTWorldEntity::Unk7F0840F0`. Local copies f1 before r6, which puts the
  radius before the facing. Symbols renamed to the new manglings;
  APlayerSchedule's calls pass `0.01f` (its f1) and TNULLs.
  - Network moves the entity to the start node through ANTWorldEntity slot
    14 (`Unk7F084118`), not the motor.
  - Local's `DistanceSq(...) > 16` reads `lbl_801981C8` from `.sdata2`: an
    `extern const TFLOAT` defined at the end of the file. The skip is
    `if (!(d > lbl_801981C8))` (`bgt`). The entity is reloaded from
    `m_pUnk0C` each time (no local), and the network branch fills the start
    again before PathFindNetwork. Both early-out tests are `m_fUnkE4 <= 0.1f`
    (`cror un,eq,lt`).

<!-- archive: L15163-L15173 -->
- **AAINavigator::Unk7F1BD1FC** (verified): the path build to a point. Its
  parameters are `(const TVector4 &goal, void *unk, TFLOAT radius, const
  TVector4 *facing)` like BuildPathLocal's (f1 is saved before r6); the
  symbol and all 30 call sites in 16 units were switched to that order (no
  unit's verified count changed). It tests the entity's motor
  (`m_pUnk0C->m_oComponents.m_pMotor`, slot 15), not the navigator's own,
  and passes the ray query `-0xB1` in r10 and `0x27` on the stack. The goal
  is `TVector4 vGoal = VEC_ZERO;` before the null test and then
  `vGoal = vRayStart + TVector4::VEC_POSY * fDistance;` (the inline
  operators give the original's two temporaries and two copies). The unused
  `BuildPathState` struct was removed.

<!-- archive: L15174-L15188 -->
- **AAINavigator: GetEndGoal, IsNearEndGoal, OnReachedGoal, CheckProgress
  verified.**
  - GetEndGoal is one test, `if ((state != Moving && state != Finished) ||
    IsEmpty()) return TFALSE;` (two `if`s put the return elsewhere).
  - IsNearEndGoal nests: `if (state == Moving) { TINT iSize = Size(); if
    (iSize > 0) return DistanceSq(...) <= r * r; return TFALSE; } return
    TTRUE;` (the signed `ble` needs the TINT).
  - OnReachedGoal reads 1/60 from `.sdata2` (`lbl_80197D78`, an extern with
    an address name; Unk9 reads it too) and tests the waypoint's bit 3 with
    `AAIWaypointIsFlagSet`. It stores the result before the state.
  - CheckProgress calls OnReachedGoal in each case, not through a flag: GCC
    merges the tails of cases 0 and 1. Case 0 keeps `&m_vTranslation` in a
    register, but case 1 reloads `m_pUnk0C`. Case 1's radius is
    `TMath::Max(lbl_80195CE8, m_fRadius)` (a reference, so the address
    is chosen, then loaded). Case 2 is `d <= r || !(d > 0.3f)`.

<!-- archive: L15189-L15199 -->
- **AAINavigator::Unk9** (the tick, verified): it returns without saving
  the position when CheckProgress ends the move and in the stuck case. It
  stores the 1/60 update interval in both arms of the state test. The
  stuck test is `!(DistanceSq <= lbl_80195CEC)` (an `.sdata` float) then
  `!(m_fStuckTime < 5.0f)`. The move-result switch is `case 2:` (falls into
  the failure unless the move type is 1, AAIBehaviour slot 30 returns
  FALSE and AttemptSteer succeeds), `case 0: case 1:` (failure),
  `case 3: break;` (the label gives the original's compare tree).
  - AAIBehaviour slot 30 (`Unk7F1B88A4`) takes the move result (r4): it is
    now `TBOOL Unk7F1B88A4(TINT)`, renamed `Unk7F1B88A4__12AAIBehaviouri`.
    No vtable overrides it.

<!-- archive: L15200-L15218 -->
- **AAINavigator::Unk8 and AttemptSteer verified.**
  - Unk8 reloads `m_pUnk0C` for each FindComponent. The motor is
    `FindComponent<AMotorComponent>()` cast down to `AGndMotorComponent *`
    (the original's IsA uses AMotorComponent's class).
  - AttemptSteer:
    - `(m_uiFlags & 1) == 0`; the form with `!` gives an `xori`.
    - `TFLOAT fNow = g_oTheApp.m_fUnk84;` is read before the entity's
      slot-91 call, as the original does.
    - The expiry test is `!(m_fSteerEndTime >= now)`. It clears the flag
      before it zeroes the time.
    - The steer component is reloaded from the entity each time. The
      debug call is `AAISteer::RenderConstraints`, not slot 8.
    - The tail is `if (pWaypoint != TNULL) { ...; return TTRUE; } return
      TFALSE;`.
  - 0x7F1BD934, which was named the `Iterator(const T2DList *, T *)`
    constructor, has a `crclr` at its only call, so it returns by value: it
    is now the member `T2DList<T>::Unk7F1BD934(T *) const` (the name is not
    known); the constructor is gone. AttemptSteer passes its result straight
    to `InsertBefore`.

