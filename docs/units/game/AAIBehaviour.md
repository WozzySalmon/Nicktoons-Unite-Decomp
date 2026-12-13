# Unit notes: `game/AAIBehaviour.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10521-L10522 -->
- `game/AAIBehaviour.cpp` (was `game/Unk7F1B73E4.cpp`) has its real source but stays NonMatching: 27/68 VERIFIED, 6 UNVERIFIED (pool vtable calls to undecompiled `fn_7F29A584/598/560` and the two `_GLOBAL_.I/.D`), 35 differ. The class is the base AI behaviour (OpenToshi's `AAIBehaviour`): it owns the enemy `T2DList` at 0x24, a fixed 5-entry 0x18-byte enemy pool at 0x30 (`TUnk7F1B9D9C`, vtable `lbl_80097930`), target/escort links at 0xC4/0xC8, and the timers at 0xD0-0xDC. `TDEFINE_CLASS(AAIBehaviour, ANTEntityComponent, 0x10000, 16)` emits the class registration; the pool is a non-virtual POD with `__asm__`-named methods matching `lbl_80097930`.

<!-- archive: L10523-L10524 -->
- The 12 functions reported MISSING by `fncmp --all` were caused by missing `TDEFINE_CLASS`/static init emission and by pool methods having mangled names instead of `fn_7F1B9D*` labels; adding `TDEFINE_CLASS` and `__asm__` labels to `TUnk7F1B9D9C`'s methods restored them (no MISSING remain). `AAIBehaviourAux.h` was removed: `AAIBehaviourEnemy`, the search callback, and the 0xC4/0xC8 view classes now live in `AAIBehaviour.cpp`; the five non-virtual helpers are members declared in `AAIBehaviour.h`. The header keeps real typed members at their offsets (pool at 0x30, `m_fUnkC0` at 0xC0, timers at 0xD0-0xDC).

<!-- archive: L10525-L10532 -->
- `AAIBehaviour.h` is included by 5 Matching units (`AFleabotBossSchedule.cpp`,
  `ABikiniBottomRebelSchedule.cpp`, `AGorillaSchedule.cpp`, `APopperSchedule.cpp`,
  `ACalamitousSchedule.cpp`) plus NonMatching units. The typed layout (declarations
  only, no inline bodies in the header; `TUnk7F1B9D9C` is a POD header with no
  inline method definitions) leaves their output unchanged. An earlier claim that
  typed members broke `vmtext.bin` does not reproduce; the likely cause was an
  inline definition or a non-POD/virtual member type emitting extra code or
  vtables into the including units.

## Slots 49 and 84 given their real arguments (header change across the prop units)

<!-- archive: L12650-L12650 -->
- Slot 49 (`ANTWorldEntity::Unk7F0846A4`, base `fn_7F0846A4`) is `TBOOL Unk7F0846A4(ANTWorldEntity *a_pOther)`: `APropPickupable::Unk7F08469C` (slot 48) calls it with `li r4,0` (`TNULL`) and `fn_7F09BDF0` with `mr r4,r29` (the player). No override reads r4. The mangled names of the four overrides in `symbols.txt` now end in `P14ANTWorldEntity` (`APropBall`, `APropBomb`, `APropBreakable`, `APropPickupable`). `AAIBehaviour.cpp` never called slot 49: its two "slot 49" calls were really slot 45 (`Unk7F084688`, `fn_7F1B8028`) and `ANTCharEntity` slot 85 (`Unk7F0803B8`, `fn_7F1B91EC`, entity first, then the owner); both now call those (the functions still differ for other reasons).

## AAIBehaviour: TBitField flags, T2ObjectPool enemy pool (9 more functions match)

<!-- archive: L15913-L15917 -->
- The words at 0x1C and 0x20 are `TBitField<32> m_oFlags1C / m_oFlags20` (each has
  the constructor's clearing loop in `__12AAIBehaviour`; `m_fUnk18` is in the
  initializer list so its store comes first). Uses keep `.m_Values[0]` unless
  `Set`/`IsSet` was shown to match (`/dev/shm` bitfix sweep: Unk7F1B75E4,
  Unk7F1B8318, Unk7F1B91EC and parts of four other functions).

<!-- archive: L15918-L15918 -->
- Unk7F1B91EC returns 1 when bit 4 of 0x1C is *clear*; the old source had it inverted.

<!-- archive: L15919-L15922 -->
- The enemy pool at 0x30 is `T2ObjectPool<AAIBehaviourEnemy, 5>` (0x90 bytes with the
  16-aligned objects; the old `m_aUnkB8` filler was its padding). Its ten virtual
  functions and vtable are renamed to the template's names; the old
  `TUnk7F1B9D9C` stand-in is gone.

<!-- archive: L15923-L15930 -->
- Unk7F1B83D4 (add an enemy) tests the enemy *list's* `Size() == 5`, not the pool's
  free count; it builds a new enemy with `m_oEnemyPool.NewObject()` (virtual Malloc,
  placement new, `AAIBehaviourEnemy()` constructor) and inserts it sorted by threat
  through an inline push returning `InsertBefore` (its result slot sits before the
  loop's iterator temporaries). Still 1 short: the original copies the current node
  to r11 for the compare (`mr r11, r9`); a functor, reference local or pointer
  comparator all give the same code.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16001-L16005 -->
- **AAIBehaviour (2026-12-06).** The enemy pool frees through OpenBarnyard's
  `T2ObjectPool::DeleteObject` (virtual `Free`); the destructor uses the same
  `while (m_pUnk24.IsEmpty() == 0)` loop as Unk8 and matches. Unk8 clears
  both flag words and calls slot 40 `Unk7F1B9C64(TNULL)` (not the owner's
  slot 25); it is 5 instructions off (r10/r11 swapped in the two clears).

## AAIBehaviour: slot 23 is `TBOOL Unk7F1B7DA0(TVector4 *)` and matches

<!-- archive: L16237-L16237 -->
- Slot 23 takes an output point and returns whether it found one (symbol renamed to `Unk7F1B7DA0__12AAIBehaviourP8TVector4`; no class overrides it). With a non-empty list at 0x24 and a target (slot 21), it writes the target's position (`Unk7F0840F0`), then subtracts the target's facing, flattened, scaled to 15% of the way from slot 25's minimum to its maximum, and turned by `GetFloatMinMax(-lbl_801984C8, lbl_801984C8)`. The facing vector is declared first and assigned from the call (a temporary, then a copy); the subtraction is `*a_pOut -= vOffset`.

<!-- archive: L16238-L16238 -->
- `Unk7F1B79E8` no longer calls slot 23: its result is the player's position plus the direction times slot 44 (`Unk7F1B9C44`) when the list at 0x24 is not empty, else slot 45 (`Unk7F1B9C50`), as in the original's tail. The rest of that function is still far off (211 vs 238).

<!-- archive: L16239-L16239 -->
- `Unk7F1B79E8` (slot 20) now follows the original's logic; same length, 118 differences left in register choice and a 16-byte-smaller frame. Its first argument is `APlayerEntity **` (it receives `m_apPlayers[iFound]`; symbols renamed for `AAIBehaviour` and the `APlayerBehaviour` override). The per-player claim slots are `TUnk80195D14::m_aUnk60[4]` (new 0x90-byte `TUnk80195D14Slots` holder: `TUnk7F0958F0` is 0x84 bytes here, padded like `AEnemy`'s copy at 0x310); the old code passed `&m_aiControllers[i]`. The second argument is an input: when given, the rotated direction is normalised and scaled by it (the old code wrote a length into it). Otherwise the direction is scaled by slot 44 or 45. The fallback player is tested with slot 81 and no null check, the radius is `GetFloatMinMax(lbl_80195CC8, lbl_80195CCC)` computed before the slot call, and `lbl_801984F8` is a scalar read through r13.

## AAIBehaviour slot 24 and Unk7F1B9520

<!-- archive: L16363-L16363 -->
- `Unk7F1B9520` takes (target position, output) in that order: the original writes the vector passed in r5, and slot 24 passes the target's translation in r4. The source had them swapped. The symbol is renamed to `Unk7F1B9520__12AAIBehaviourRC8TVector4R8TVector4ff`.

<!-- archive: L16364-L16365 -->
- Slot 24 (`Unk7F1B97F0`) returns a `TBOOL`. It picks a spot at `max(size.x, size.z) * 1.05` from the target on the owner's side, lowered by the owner's slot 36 (not slot 50). It returns TTRUE when `fn_7F1B6FD8` accepts the spot; otherwise it tries once more at that angle plus `GetFloatMinMax(-60, 60)` (wrapped into 0..360). The old code used the size's z only, slot 50, and returned nothing. It is still off by register choice: the original keeps a second copy of the target-position pointer for the second call.

## AAIBehaviour slot 28 and AGhostPirateSchedule (partial)

<!-- archive: L16419-L16419 -->
- AAIBehaviour slot 28 is `TBOOL Unk7F1B9350(TINT, TFLOAT a_fDistSq)` (renamed from `...i` to `...if`): it tests the float argument (f1) against slot 25's range with a 0.5 margin, and never reads the int. The old source converted the int to a float. It verifies with a result local that starts at TFALSE.

## AAIBehaviour: slots 36-39, 43 and the enemy-list refresh (9 more functions match)

<!-- archive: L18651-L18656 -->
- Signatures shown by the code: slot 38 `Unk7F1B8A80(TFLOAT)` (Unk9 and slot
  36 pass the 0.5 s refresh timer `m_fUnkC0` in f1), slot 37
  `Unk7F1B9C30(ANTWorldEntity *)` and slot 43 `Unk7F1B9C38(ANTWorldEntity *)`
  (r4: APlayerBehaviour's override tests its class). Symbols renamed to the
  new manglings. `TUnk7F0AEBDCNodeList::IsEmpty` (fn_7F00FC90) returns `bool`:
  slot 38's `SetBit(5, !IsEmpty())` has the original's `xori r3,r3,1`.

<!-- archive: L18657-L18664 -->
- Verified: the constructor (all members past the pool in the initialiser
  list), `Unk9` (calls slot 38, then clears `m_fUnkC0`; the second timer is
  `m_fUnkDC` with bit 4 of `m_oFlags1C`), slot 14 (no null test on the
  schedule), slot 22 and `Unk7F1B8344` (iterator pairs `it = Begin(), itEnd =
  End()`), slot 26 (success path first, slot 21 called twice), slot 39 (a
  `TBOOL bResult = TFALSE` flag), APlayerBehaviour slot 43 (a do-while over
  the index with the class loaded into a local before `GetClass`; its table
  is still `$$`, as the unit's data is not owned yet).

<!-- archive: L18665-L18675 -->
- Slot 38 (`Unk7F1B8A80`): 472 vs 475. The failing-entity removal is written
  first as `if (... ) { remove; continue; }` and again in the lost-too-long
  path; cross-jumping keeps the later copy, as in the original. The lost test
  is `!(m_fLostTime <= 10.0f)` (lbl_80097750 is 10, the in-sight test at the
  end uses 20). Left: (1) `PushEnemy`'s compare loop (shared with
  `Unk7F1B83D4`, 1 instruction short there): the original copies the node
  (`mr r11,r9`) for `++it` and schedules `li r0,-1` after the `fcmpu`; tried
  six deref forms, five `CompareThreat` bodies and a functor. (2) The
  original's `SetBit(0, TTRUE)` in the last loop and `SetBit(5, ...)`'s set
  path go through the hoisted `this+0x20`/`this+0x1C` registers; ours fold to
  `0x20(r31)`. Tried `Set` vs `SetBit` in all combinations.

<!-- archive: L18676-L18680 -->
- Slot 36 (`Unk7F1B8028`): rewritten from the original (the draft tested the
  wrong flags and missed slots 37, 42 and 27): 184 vs 188. Same `this+0x1C`
  register issue for the second bit and the loop's `SetBit(4, TTRUE)`; the
  original keeps 5.0f in f30 and the AEnemyBoss class high half in r27 across
  the loop, ours keeps 5.0f's bits in a GPR.

<!-- archive: L18681-L18688 -->
- Later in the same pass: slot 19 (`GetFloatMinMax(-dt, dt)` added to x and z
  only; the draft also moved y), `Unk7F1B9520` (the end point is
  `TMath::DistanceAlongSegment(owner, vStart, target + dir * fMax)` in its own
  statement, then `out = vStart + dir * t`: one statement frees the temporaries
  so the three expressions share 0x28-0x48; the old local `fn_7F28F958`
  declaration had the wrong type) and slot 24 (write `pTarget->m_vTranslation`
  at each use: the original's second copy of that pointer is CSE's copy of the
  second evaluation) verify.

<!-- archive: L18689-L18696 -->
- Slot 31 (`Unk7F1B854C`): the first test is `m_iUnk10 == 0` (0x10, not the
  owner at 0xC), slot 13 is only asked while a schedule runs, the busy bit is
  `Set(1, TTRUE)` (it reuses `IsSet`'s `this+0x20` register through `lwzx`),
  the move probe is read into a local before the goal is built, `case 3: case
  4: break;` is listed, and the result is a `bool` (`bFound &= slot12(3)`).
  22 differ: the original ends with `(x != 0) & 1` (`clrlwi r28,r3,31` after
  the call); `bool bStarted = true; bStarted &= x != 0;` gives it and leaves 9
  register differences, but that is an extra variable, so it is not used.

<!-- archive: L18697-L18701 -->
- Slot 20 (`Unk7F1B79E8`): 111 differ, all from one extra saved register: the
  original keeps `&vDir` (from the `Unk7F095A74` argument) in r26 for the
  scaled-direction `Multiply` and the `operator+` loads. Passing the random
  radius inside the call, or `vDir *= *a_pfDistance`, moves the copy elsewhere.

## game/AAIBehaviour (.rodata counted)

<!-- archive: L21009-L21011 -->
- Original order (one-piece splitunit). `Unk7F1B889C` and `Unk7F1B88A4` are
  ordinary functions (in place); `TUnk7F1B8028Callback::Unk1` is `inline`
  (after the static initialiser). Trailing -1.0f stand-in.

<!-- archive: L21012-L21015 -->
- `AAIBehaviour::IsUnkC4AtZero` (stripped inline, 0.0f) moved its body to
  `game/AAIBehaviourTarget.h`, included only by the five behaviours that
  call it: the original AAIBehaviour (and AEnemyBehaviour) have no 0.0f
  for it after "AAIBehaviour".

<!-- archive: L21016-L21018 -->
- The template pool's functions still come out in a different order (no
  constants, so the data is not affected).

