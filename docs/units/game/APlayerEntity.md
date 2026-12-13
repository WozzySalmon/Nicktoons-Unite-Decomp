# Unit notes: `game/APlayerEntity.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/APlayerEntity.cpp (was game/Unk7F09B16C.cpp; NonMatching)

<!-- archive: L12478-L12478 -->
- Class `APlayerEntity` (0x540 bytes), the base of the playable characters. `APlayerEntity.h` now names every field the constructor (`fn_7F09B190`) writes, with float or int types from its stores, and splits the old padding; the fields `m_pUnk3AC` (the invulnerability `AShield`), `m_pUnk458` (a `TUnk7F01DBCC` HUD element), `m_pUnk510` and `m_pUnk51C` (a `TUnk7F0A8010`, new placeholder header) are typed. `TDECLARE_CLASS()` replaces the bare `ms_oClass`.

<!-- archive: L12479-L12479 -->
- Verified with `fncmp.py --all` (80 of 168, counting the class registration functions, plus seven callbacks, see below): all the small slot overrides (`fn_7F0A7624`-`fn_7F0A772C`), the state tests, the shield/effect/sound slots (`fn_7F09BD5C`, `fn_7F09C7FC`, `fn_7F09B89C`, `fn_7F0A3E30`-`fn_7F0A433C`, `fn_7F0A33DC`), the `T2`-free helpers (`fn_7F0A0190`, `fn_7F0A0334`, ...) and the four calls through the `m_pUnk51C` object.

<!-- archive: L12480-L12480 -->
- Idioms that fixed matches: a range test like "state 0-2 or 15-16" is a `switch` with those `case` labels (an `||` of comparisons gets merged into an unsigned range test); `subfic r0,r3,0 ; adde r30,r0,r3` is `x == 0` (m2c shows it as `(0 - x) + x + carry`); `fcmpu ... cror un,eq,gt ; bso` is `!(a < b)`; the constant stores of one function can come out in a different order than the source (use a permutation search; `fn_7F0A3240` needed `384, 380, 31C, 3B8`); a local `TClass *pClass = &X::ms_oClass;` declared in the branch where it is used keeps the `lis/addi` where the original has it; an `if (a == b) result = 0; else result = ...;` with a `TBOOL bResult` gives the original's block order where early `return`s don't.

<!-- archive: L12481-L12481 -->
- **Slots whose code reads r4/r5 that no caller sets** (slot 21 `fn_7F0A5740`, 150 `fn_7F09D14C`, 151 `fn_7F0A2D5C`, 152 `fn_7F0A2DE0`): the existing callers (APlayerSchedule, APlayerInputComponent, ADanny and ABob overrides) compile without argument set-up, so the declaration keeps no parameters and the function is written as a free function with the label (`TINT Unk7F09D14CImpl(APlayerEntity *, TINT, TINT) __asm__("fn_7F09D14C")`). A virtual call that needs the arguments (`fn_7F0A4EBC` calls slot 150 with 1, 1) can't be written, so that function is still the original's.

<!-- archive: L12482-L12482 -->
- The nine entity-search callbacks of `fn_7F0A0CE8` (`TUnk7F0A77A4` ... `TUnk7F0A7C68`, vtables `lbl_80058A20`-`lbl_80058AE0`) are written as inline `Unk1` functions after the class stubs; `fn_7F0A77A4`, `fn_7F0A7864`, `fn_7F0A78AC`, `fn_7F0A7A64`, `fn_7F0A7B3C`, `fn_7F0A7BC0` and `fn_7F0A7C68` verified with a temporary function that instantiated them (GCC only emits them when the class is used, so they don't appear until `fn_7F0A0CE8` is written). `fn_7F0A7938` differs only in where the `TClass` addresses are loaded; `fn_7F0A7CCC` is not written.

<!-- archive: L12483-L12483 -->
- Not matching, register or scheduling only: `fn_7F09F7A0` (the position argument is kept in r10), `fn_7F0A4044` (7 words), `fn_7F0A0374` (store order), `fn_7F09F718` (the returned vector's temporary), `fn_7F0A5740`.

<!-- archive: L12484-L12484 -->
- Not written: the constructor `fn_7F09B190` (needs the five 0x3C-byte component classes `fn_7F0895D8`, `fn_7F087F70`, `fn_7F08A78C`, `fn_7F0899C0`, `fn_7F08B260`, each followed by `fn_7F08875C`, and a `T2DynamicVector<TINT>` with vtable `lbl_80058AF8` at 0x510), the destructor, `fn_7F09D9F8` (slot 11, 0x1400 bytes), `fn_7F09BDF0`, `fn_7F09C968`, `fn_7F09F0B0`, `fn_7F0A0CE8` (the target finder), `fn_7F0A13D8` and the static initialiser (the player's `TPString8Static` name table).

<!-- archive: L12485-L12485 -->
- Calls through `m_pUnk320` (the carried `APropBomb`) to its slot 84 with an argument (`fn_7F0A55FC`, `fn_7F0A5498`, `fn_7F0A2564`) are blocked: `APropBomb::Unk84()` and `APropPickupable::Unk84()` are declared without the argument the callers pass.

<!-- archive: L12486-L12487 -->
- Shared headers changed: `APlayerEntity.h` (fields, `Unk7F0A6934(TINT, TFLOAT)`, return types of slots 82, 154, 170, 172, 179, 180, 182-184, `Unk7F09C650(TINT, ANTWorldEntity *)`), `TUnk8019599C.h` (`m_pUnk28`, `m_pUnk38` and the new `TUnk8019599CObject38`), `TUnk801956B8.h` and `AGUIAudioContext.cpp` (`Unk7F02F6F4` and `Unk7F02F74C` return the entry index), `TUnk80195D14.h` (`Unk7F1C6ED8`), `ASoundManager.h` (`Unk7F03CFA8`), the new `TUnk7F0A8010.h`; `ABob.cpp` and `ATimmy.cpp` pass the slot-25 time on to `Unk7F0A6934`.

## game/APlayerEntity.cpp: constructor, destructor, static initialiser (round 2)

<!-- archive: L12603-L12603 -->
- Written and matching (0 instructions differ; UNVERIFIED only because the data names are not in `symbols.txt` yet): the constructor `fn_7F09B190` (a member init list in offset order gives the original's store order; the tuning singleton test is `TBOOL b = ms_pSingleton != TNULL; if (b == 1)`; the five components are `new`ed, `Unk7F08875C()` called, then added by `AddComponent` = `fn_7F09B870`), the destructor `_._13APlayerEntity` (the 0x51C object is destroyed with `TUnk7F0A8010::Unk7F0A806C(3)`, a plain member with the destructor's label, since `delete` would call `TFree`), `fn_7F09B870` and the static initialiser (24 `TPString8Static` names from `lbl_80127410`, then `s_iIconColour = MakeColour(0xFF,0xC4,0,0x7F)`, a dynamic initialiser through an inline colour helper). The static names are prefixed `s_strPlayerJumpAttackApex/End` because `s_strJumpAttackApex/End` exist in `symbols.txt`.

<!-- archive: L12604-L12604 -->
- The vector at 0x510 is `T2DynamicVector<TUnk7F08861C *>` (not `TINT`); its instances were renamed in `symbols.txt` (`Clear/Begin/End/PushBack__t15T2DynamicVector1ZP12TUnk7F08861C`, `_vt.` and `_._` of it).

<!-- archive: L12605-L12605 -->
- `fn_7F09BDF0` (slot 164) is written but still differs (about 530 instructions, the code is the same; `this` and the target position pointer swap `r29`/`r31`, which shifts every register after the lever test). The original also passes `this` in r4 to slot 49 (`Unk7F0846A4`) and 1 to `APropBomb`'s slot 84 (`Unk84`); both declarations take no argument, so two instructions will differ until those virtuals (and their overriders) get the parameter.

<!-- archive: L12606-L12607 -->
- Not done: `fn_7F09C968`, `fn_7F09F0B0`, `fn_7F0A13D8`, `fn_7F09D9F8`, and `fn_7F0A0CE8`. Findings for the target finder: kinds 0/6/3/5/10/1/7/8/9 use the callbacks with vtables `lbl_80058AE0/AC8/A98/A80+A68/A68+A80/A50/A20/AB0/A38` (classes 77A4, 7864, 7938, 7A64+7B3C, 7B3C+7A64, 7BC0, 7CCC, 78AC, 7C68; the 7CCC class is not written yet); slot 173 (`fn_7F09D4EC`) takes (entity, a 16-byte query {0.5f, radius, best entity, int}, mode, flag); the sorted-results vector is a class derived from `T2DynamicVector<TUnk7F076240Elem *>` (vtable `lbl_800589F0`, base `lbl_80058A08`).

## game/APlayerEntity.cpp: slot 33, slot 149, slot 83, the carried box, the target finder (round 3)

<!-- archive: L12610-L12610 -->
- `fn_7F0A13D8` (slot 33, `Unk7F084650`: what another entity did to the player) **verifies**, but for one `$$` (the `""` that `TString8("")` makes lives at 0x800586FC in the original and in the unit's own rodata here; it matches once the unit owns its rodata). A `switch` on the event: cases 4 and 0x6F return, 5 and 0x65 call `Unk7F0A6F44(1/0)` and return, the rest `break` to a common tail (event tests `fn_7F0777D0`/`7700`/`7714`, the `m_pUnk4E0` walker, then `ANTCharEntity::Unk7F084650`). Case order in the source is the original's block order: 0x68, 5, 0x65, 0x84, 0x79, 0x77, 0x7A, 0x78, 0x7C-0x7E, 0x82, 0x80, 0x7F, 0x81, 0x5D. The sender is an `APickup2` (slot 73 is the amount); its pointer is made **inside each case** (`static_cast<APickup2 *>(&static_cast<ANTWorldEntity &>(rObject))` from the `TObject &`), because one pointer made before the switch is hoisted and changes every register; a local made in the case keeps the original's `subi r11,r24,0x18` per case. In case 0x82 the strings, the vector and the colour sit in an inner `{ }` so that their destructors run before the `if (pEffect)` test (the original destroys them first). `TUnk80195DB8::Unk7F1FF90C` returns the effect it made in the original (`void` in the header and a stub body in ADPL1RatCatchingState.cpp), so the unit calls it through a free function under the same mangled label (`Unk7F1FF90CEffect`). `m_aUnk45C` became `TUnk7F0124B0 m_oUnk45C` (no constructor, same size); `TUnk7F0124B0::Unk7F0124B0(int, int, const PPropertyValue &)` and `TUnk80195D48::Unk7F1D9898(void *, int, int)` are new.

<!-- archive: L12611-L12611 -->
- `fn_7F09F0B0` (`Unk7F09F0B0`, the box the player's collision object takes while carrying a bomb: the player's box and the bomb's box merged, stored as half sizes at 0x360, centre at 0x370 and the carry offset at 0x350) is written and differs only in scheduling at the start and at the end (404 vs 403 instructions). What fixed the middle: the six min/max pairs go in the order y, z, x (`vMax = (maxX, minY, maxZ)`, `vMin = (minX, maxY, minZ)`: the original keeps y flipped), `TMath::Min/Max` give the `cror un,eq,lt/gt ; bso` pairs, and the bomb's slot-29 position and slot-28 box are declared with their initialisers (`TVector4 vOffset = ...` writes straight into the slot; an assignment goes through a temporary). `TVector4::operator/(TFLOAT)` (a `Divide` into a local) is new; `m_vUnk350` is a named `TVector4` in `APlayerEntity.h`.

<!-- archive: L12612-L12612 -->
- `fn_7F09C968` (slot 149, called every frame with 1 while the action button is held) is written and has the original's 415 instructions; 47 differ, all register numbering. The original saves `a_iPressed` in `r30` and keeps its compare in `cr0` across the slot-42 call (`cmpwi r30,0 ; mfcr r28 ... mtcrf`); here `a_iPressed` is `r28`, and nothing tried changes that. What mattered: `TMath::Max(m_vUnk330.x, m_vUnk330.z)` for the carried object's reach, `vForward`/`vBomb` declared with initialisers (direct writes of the vector results), the collision-world pointer in a local before the call, the vector for slot 29 as an **argument temporary** (not a named local), and the final `m_iUnk50C = 1` as the common tail of every failing test (`return` blocks that jump there give the original's block order). `if (!(dot >= 0))` gives the original's `cror un,eq,gt ; bso`.

<!-- archive: L12613-L12613 -->
- `fn_7F0A4EBC` (slot 83) is written; it verifies (60 of 60) with slot 150 declared `(TINT, TINT)` and called `(1, 1)`. The header still has the old declaration (queued), so the source calls it with no arguments and shows 2 differing words.

<!-- archive: L12614-L12614 -->
- `fn_7F0A0CE8` (the target finder) is written for the nine kinds. It needs slot 173 (`Unk7F09D4EC`) to take `(ANTWorldEntity *, void *query, TINT mode, TINT flag)`; no other unit calls or overrides slot 173, so the header now declares it so. Result: 438 vs 444 instructions; the differences are the order of the argument set-up at each `Unk7F075B94` call (the original sets `f1` right after `r4`; here it comes last), two register copies that the original makes of the position and count pointers in kinds 5 and 10 (`mr r24,r30 ; mr r23,r29`), and the sorted-results vector, which is a class derived from `T2DynamicVector<TUnk7F076240Elem *>` (`TUnk7F0A0CE8Results`, vtables `lbl_800589F0` and `lbl_80058A08`). The callback classes got inline constructors (`m_pPlayer(a_pPlayer)`). `TUnk8019599CEntry::m_fUnk9C` replaces a byte array.

<!-- archive: L12615-L12615 -->
- `fn_7F0A7CCC` (`TUnk7F0A7CCC::Unk1`, kind 7: enemies in range that are not busy; a boss only when it is a jellyfish harvester that is open, other enemies by slot 158) is written: 105 vs 103 instructions, 65 differ (register numbering; the original makes the `AEnemy` pointer (`r31 - 0x10`) after the first `IsA` and the `xori r3,r3,1` after slot 41 needs a `TBOOL`-returning declaration). The enemy pointer is made through an `ANTWorldEntity &` (a pointer cast adds a null test the original doesn't have).

<!-- archive: L12616-L12617 -->
- Not written: `fn_7F09D9F8` (slot 11, 0x1400 bytes).

## game/APlayerEntity.cpp: seven small functions (round 4)

<!-- archive: L12619-L12620 -->
- Now verify: `fn_7F0A26D0`, `fn_7F0A30A4` (the loop reads the entry array through a local base pointer, `pEntries[i]`, which puts the `lwzx` operands index-first), `fn_7F0A3124` (the seesaw search: the player singleton cached in a local before the loop gives the pointer-walk loop; it calls `APlayerBehaviour` slot 48, now `Unk7F0B0F9C(ANTWorldEntity *, APropSeesaw *)`, which verifies too: the nearer of the seesaw's two nodes is picked with `if (!(fDistA <= fDistB)) pNode = pA; else pNode = pB;`, the `cror`/`bso` form), `fn_7F0A3260` (`!(v.y < -5.0f) && v.y <= 3.5f`), `fn_7F0A3D8C` (a float local set before the motor call stays in `f31` and the negate comes after the call), `fn_7F0A6334` (the spawned enemy goes to `Unk7F0A5ACC`, now `ANTCharEntity *`; the implicit upcast adds 0x10; ADanny's call casts its `void *`), `fn_7F0A7040`.

## game/APlayerEntity.cpp: round 5 (eleven more; 117 of 168 verify)

<!-- archive: L12622-L12622 -->
- `fn_7F0A00C4` builds the single-element HUD element (`TUnk7F01D234`, ACamera.cpp). Its two 8-byte arguments are `TUnkHudPair`s passed by value (a position and a size: the callee copies each into a fresh stack copy before passing it on). The pair needs a user copy constructor that copies the whole object (`*this = a_rcOther`): as a plain struct GCC loads both words into registers at the entry; with a float-by-float copy constructor the copy is `lfs`/`stfs` instead of the original's `lwz`/`stw`. The three floats come before the three ints in the parameter lists of `TUnk7F01D234`'s and `TUnk7F204E20`'s constructors and of `fn_7F0A00C4` (the registers are the same either way; only the order the arguments are set up in before the call shows it, and several orders match). With that, `TUnk7F01D234`'s constructor verifies too (the element in a local, `m_iUnk2C` before `m_iUnk30`, `pRoot->AddChildTail(m_pElement)` and `SetTranslation`).

<!-- archive: L12623-L12623 -->
- Also verify: `fn_7F0A61F8` (slot 98), `fn_7F0A6F44` (the `iReady` test of fn_7F0A0CE8's shape, then `iReady == 0 && a_iUnk != 0` returns), `fn_7F0A34A8` (a `const TVector4 &rPosition = m_vTranslation;` before slot 28 keeps the address in a register; the box test is the collision object's list or `TMath::AABBVsAABB`), `fn_7F0A2B08` (slot 146), `fn_7F0A2C20` (slot 46), `fn_7F0A2F74` (slot 166: the ground probe result is a `TUnkGroundHit`; `IsExactly` loads the class address before the call; the seesaw is the hit owner minus 0x18 with no null check), `fn_7F0A3BDC` (slot 155), `fn_7F0A01F4` (the 0.01 s timer that moves the pending amount at 0x2F4 into 0x2E4; `TUnk8019599CInner`'s 0x20 is read as an int here), `fn_7F0A2758` (the respawn; void, like `fn_7F0A2940`; the last two stores are written in the reverse order).

<!-- archive: L12624-L12624 -->
- `fn_7F0A2940` (the tokens dropped when knocked out) is written but 37 instructions off: the sum `m_vTranslation + TVector4::VEC_NEGY` is scheduled with all loads first in the original (and the call's vtable load before it), and the token-count pointer sits in `r3`.

<!-- archive: L12625-L12625 -->
- The 24 static strings are now global `s_strAPlayerEntity*` (`lbl_80127410`..`lbl_80127524`, the static initialiser's order).

<!-- archive: L12626-L12627 -->
- Still unwritten at the end of the unit: `fn_7F0A71B8` (a `T2DynamicVector<T *>::Clear`), the `T2Vector`/`T2DynamicVector<AAINode *>` helpers, and the three vector destructors `fn_7F0A7E68`/`7ED8`/`7F48` (`7F48` is `T2DynamicVector<AAINode *>`'s, the other two call `fn_7F0A71B8`); they depend on the source of fn_7F0A0CE8 and the AI functions.

## Slots 49 and 84 given their real arguments (header change across the prop units)

<!-- archive: L12650-L12650 -->
- Slot 49 (`ANTWorldEntity::Unk7F0846A4`, base `fn_7F0846A4`) is `TBOOL Unk7F0846A4(ANTWorldEntity *a_pOther)`: `APropPickupable::Unk7F08469C` (slot 48) calls it with `li r4,0` (`TNULL`) and `fn_7F09BDF0` with `mr r4,r29` (the player). No override reads r4. The mangled names of the four overrides in `symbols.txt` now end in `P14ANTWorldEntity` (`APropBall`, `APropBomb`, `APropBreakable`, `APropPickupable`). `AAIBehaviour.cpp` never called slot 49: its two "slot 49" calls were really slot 45 (`Unk7F084688`, `fn_7F1B8028`) and `ANTCharEntity` slot 85 (`Unk7F0803B8`, `fn_7F1B91EC`, entity first, then the owner); both now call those (the functions still differ for other reasons).

<!-- archive: L12651-L12651 -->
- Slot 84 of the prop classes (`APropInteractable`, `APropPickupable`, `APropBomb`) is `void Unk84(TINT)`: `APropPickupable::Unk84` stores r4 at 0x1A0 and tests it again at the end (`if (a_iUnk == 1)`); `APropBomb`'s is an empty function. Callers: the player passes 1 when it picks a prop up and 0 on release (`fn_7F0A5498`, `fn_7F0A55FC`, `fn_7F0A2564`), `Unk7F163144` passes 0. `APhaseSoldierSummon::Unk84` (TBOOL), `APlayerEntity`'s slot 84 (`Unk7F07DB8C`) and the `TUnk7F0DB188Target` placeholder are slot 84 of other class trees and were not changed. Names: `Unk84__9APropBombi`, `Unk84__15APropPickupablei`.

<!-- archive: L12653-L12654 -->
- `APlayerEntity`: `fn_7F0A55FC`, `fn_7F0A5498` verify; `fn_7F0A2564` (slot 68) has 0 instructions differing (UNVERIFIED only because its `"pickup_start"` `TPString8Static` is not named yet: it is `lbl_8012747C`). `fn_7F09BDF0` is still NonMatching: `this`/target position pointer swap `r29`/`r31`; a function-wide pointer, a reference, and direct reads of the position were tried. `AActorTokenMiniGame`'s class pointer must be loaded before the `GetClass()` call (`pToken = &...ms_oClass, a->GetClass()->IsA(pToken)` inside the `||`).

## Virtual slot signatures fixed (AEnemy slot 156, APlayerEntity slot 150)

<!-- archive: L12732-L12733 -->
- `APlayerEntity::Unk7F09D14C(TINT a_iOn, TINT a_iRetry)` (slot 150): every caller sets both r4 and r5 (`APlayerInputComponent` sets `li r5,1`; the earlier "r5 not set" reading was wrong). r5 is read only when `a_iOn != 1`. `ASandy` and `APatrick` `Unk7F0A946C` also sit in slot 150 but belong to `AFriendEntity`, an unrelated class. `fn_7F0A4EBC` now verifies.

## Permuter hints (tools/permute.py, 2026-12-05)

<!-- archive: L14099-L14101 -->
- game/APlayerEntity.cpp `fn_7F0A0374` (`APlayerEntity::Unk7F0A0374`):
  matches with the last `if`/stores wrapped in `do { ... } while (0)`: the
  store to `m_fUnk30C` must stay ahead of the load of `m_iUnk304`.

## Unk7F037D6C.cpp: the animated picture and the menu element base

<!-- archive: L14994-L15011 -->
- `game/APlayerEntity.cpp` `fn_7F0A58D0` is now
  `APlayerEntity::Unk7F0A58D0(APlayerEntity *, const TVector4 &)` (static,
  returns the aiming direction **by value**; it verifies). The body ends
  with `mr r3, <return slot>`, the sign of a by-value class return; the old
  `void (TVector4 &out, ...)` declaration let the callers compile, but a
  `TVector4 &` return reorders one caller's argument set-up. Callers now
  write `TVector4 vDirection = Unk7F0A58D0(this, pos);` (ABob, ADanny,
  AJimmy unchanged in code; ADanny's slot 140 went from 25 to 19 differing
  words), and ATimmy's slot 138 now verifies with the weapon's slot-
  `Unk74` vector passed straight in (`Unk7F0A58D0(this,
  m_pActiveWeapon->Unk74())`, so `vDirection`'s slot comes before the
  temporary's). Shape of the body: the target block declares `TVector4
  vDiff = target - from;` (copied from the subtraction's temporary); the
  facing test is in the `if` condition, `if (!m_pUnk16C ||
  !(DotXZ(Unk7F084050(), vResult) >= 0.707f)) { fallback }`, so the
  facing's temporary still holds its stack slot while the fallback's first
  statement is expanded (a separate `if` with a block-scoped facing vector
  lets the fallback reuse that slot).

<!-- archive: L15012-L15035 -->
- `game/APlayerEntity.cpp`, more functions written and verified:
  - `Unk7F0A52D4` (fn_7F0A52D4): is there room in front for the carried
    bomb (its box grown by 0.15/0.3/0.15 and moved 0.25 past its depth,
    tested with `TUnk801958E8::Unk7F062DA0`). `TVector4 vBox =
    *m_pUnk320->Unk7F084640() + TVector4(...)` puts the constant vector in
    the slot that `vOffset` reuses next.
  - `Unk7F0A63B8(TINT a_iPressed)` (fn_7F0A63B8): slot 149's handling while
    Danny possesses a character; slot 149 passes its own `a_iPressed`
    straight through (it was declared without the argument). The ground
    test is `m_pUnk44C->FindComponent<AGndMotorComponent>()->Unk15()`.
  - The placeholder `TUnk7F0AEAF8` (the object at 0x44C) is gone: its
    fields (0x158, 0x15C, 0x160, 0x2D0) and the slots 113-115 called on it
    are `ANTCharEntity`'s, so `m_pUnk44C` is an `ANTCharEntity *` (the six
    units that used the placeholder compile the same). 0x514 is `TINT
    m_iUnk514`.
  - Slot 149 (`Unk7F09C968`) now verifies: passing `a_iPressed` on fixed
    the register numbering; `pFound->m_vTranslation - GetTranslation()`
    fixed the subtraction's load order; the last part is two plain if/else
    pairs (`if (Unk7F09C7FC()) { set } else { m_iUnk50C = 1; }`, the
    second with `Unk7F09D298(0)` before the store), not early returns; and
    the sweep's mask argument is `m_pUnk320->GetUnk24()`, a new inline
    `ANTWorldEntity` accessor (`TSTRIPPED`, defined after the class): an
    inline call argument is worked out before the stack arguments are
    stored, which is the original's order.

<!-- archive: L15036-L15046 -->
- `game/APlayerEntity.cpp`: slot 165 (`Unk7F09D298`, picks the target:
  keeps 0x16C while it is in the behaviour's slot-25 range, within
  `DotXZ >= 0.5` of the motor's facing (slot 24), not busy (slot 45) and a
  target (slot 52 or 47), else `Unk7F0A0CE8(5, 0)`; then slot 153) and
  slot 190 (`Unk7F0A46B0(TFLOAT)`, the turn to the stored direction once
  the navigator has finished; it takes the frame time, which is added to
  0x408) verify. Slot 190 is nested if/else blocks with the "path failed"
  `Unk7F0A4940()` last, and its second angle test is `!(fAngle >=
  -0.1f)`. 0x3EC is now `m_iUnk3EC` and `TVector4 m_vUnk3F0` (w -1 means
  no direction). Both slots' navigator and ground-motor lookups are
  `FindComponent<...>()`.

<!-- archive: L15047-L15052 -->
- `game/APlayerEntity.cpp`: slot 189 (`Unk7F0A4400`, walk to a position
  under AI control) and slot 191 (`Unk7F0A4940`, end the walk) verify.
  Slot 189 reads the navigator through `m_oComponents.GetNavigator()` (the
  original keeps `&m_oComponents` in a register; direct `m_pNavigator`
  reads don't), stores `m_iUnk400` before `m_iUnk404` in the source to get
  0x404 first, and calls the ground motor's slot 51 (`Unk7F0BAC6C(1)`).

<!-- archive: L15053-L15060 -->
- `game/APlayerEntity.cpp`: `Unk7F0A4FF4` (fn_7F0A4FF4, called by slot 11
  while 0x40C is set) verifies: the five steps of using an ability pod
  (`AAbilityPod *m_pUnk410`, was a `TINT`; 0x40C is the step). Each case
  ends with its `m_iUnk40C = n;` store, which the original shares; the
  "walk failed" path is written `m_iUnk40C = 0; m_pUnk410 = TNULL;` (GCC
  emits the two zero stores in reverse, so the 0x40C one comes last and
  joins the shared store). The camera position is
  `TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation()`.

<!-- archive: L15061-L15070 -->
- `game/APlayerEntity.cpp` slot 141 (`fn_7F0A1DC0`, the movement
  animation per motor state) is written, 6 words off: the found-animation
  path's branch should skip the shared null test (see the source comment
  for what was tried). The lookup is a helper taking the player (the
  original re-reads `m_pAnimD0` before `PlayAnimation`) and the name by
  reference (the "pickup_run" address is kept whole in a register), with
  the result in an out-reference (returning it puts the found value in r3
  first). The pooled names "run" (lbl_801971EC), "walk" (lbl_801972C4) and
  "idle" (lbl_801970A8) and the 0.4 speed floors (lbl_80195A2C/30) are
  declared at the top of that part of the file.

<!-- archive: L15071-L15076 -->
- `game/APlayerEntity.cpp`: `Unk7F0A6600` (fn_7F0A6600, slot 11's update
  while Danny possesses a character) verifies. It needed `!(a < b)` forms
  for the timer tests, `!(m_fUnk450 <= 0.2f)` for the charge, and the
  energy read before the `Unk7F0A6908()` call, which an inline accessor
  gives (`GetUnk2E4()`, new, `TSTRIPPED` and defined after the class). The
  tuning time is `g_pUnk80195B1C->m_pUnkC->m_fUnkE0` (was padding).

<!-- archive: L15077-L15082 -->
- Including `game/ADanny.h` in this unit moves the `"[ERROR] %s is to
  long..."` string ahead of the unit's `""` in `.rodata` (one of its
  headers emits it when included), which breaks `fn_7F0A13D8` and
  `fn_7F0A2758`'s `""` references. The unit names ADanny's class as
  `extern TClass g_oDannyClass __asm__("_6ADanny.ms_oClass")` instead (as
  Unk7F08A78C.cpp does).

<!-- archive: L15083-L15089 -->
- `game/APlayerEntity.cpp`: `Unk7F0A5E1C` (ends a possession) verifies.
  The launch velocity is one declaration, `TVector4 vVelocity =
  m_pUnk44C->Unk7F084050() * TVector4(3.0f, 0.0f, 3.0f, 1.0f);` (its slot
  comes before the temporaries'); the behaviour is reached through
  `m_oComponents.GetBehaviour()`; the AEnemy call uses the reference-cast
  rule in prodg_notes (`ANTCharEntity &r = *p; static_cast<AEnemy &>(r)`).
  The collision constants are `extern const TINT lbl_80197CF8/CFC`.

<!-- archive: L15090-L15096 -->
- APlayerEntity slot 173 (fn_7F09D4EC, the target finder's per-entity test):
  written, 7 words off (the two flags `bIgnored`/`bAnyFacing` swap r24/r25).
  Slot 169 (fn_7F09D7D0) is the "ignore this entity" test it calls (with the
  entity still in r4). The query struct `TUnk7F09D4ECQuery` is forward-declared in
  APlayerEntity.h (defined in the .cpp). fn_7F0A5ACC (possession start) needs `TUINT i < 4` for the
  player loop (`cmplwi` at the bottom, the inline GetPlayer keeps `cmpwi`).
  0x434 is the lever being pulled (`ANTWorldEntity *m_pUnk434`).

## game/APlayerEntity.cpp: slot 11 (the update)

<!-- archive: L19972-L19989 -->
- `APlayerEntity::Unk7F082B5C` (was `fn_7F09D9F8`, 1289 instructions,
  slot 11) is written and verifies; the symbol is renamed, and the header's
  duplicate non-virtual `Unk7F09D9F8` declaration is gone. What it took:
  - every float test uses the unordered-aware form (`!(a <= b)` /
    `!(a >= b)`), except the motor velocity test (`!(v.y > 0.2f)`, a lone
    `bgt`);
  - `m_fUnk504` is set before `m_iUnk508 = 1`;
  - the random pick is read into a local before `Unk7F0A7724(iPick)` (the
    original calls `GetInt` before it loads the virtual slot);
  - the lever reset (`m_iUnk430`) writes `m_iUnk430 = 0` before
    `m_pUnk434 = TNULL` in both zero tails, so the three tails cross-jump
    as in the original;
  - the respawn copy is `oTeleport.SetRespawnPoint(...)`, a new `TSTRIPPED`
    inline on APropPlayerTeleport taking the `TVector4` by value: the
    by-value temporary at 0x20 is stored as well as `m_vUnkD0` (a named
    local or a plain assignment does not give the second store);
  - `TUnk8019599CInner`'s 0xB4 is now a union (`m_iUnkB4` / `m_fUnkB4`):
    this function reads a float there.

<!-- archive: L19990-L19992 -->
- A local `TVector4 vRight = Unk7F083F24().AsBasisVector4(BASISVECTOR_RIGHT)`
  is taken before the parent's update (`ANTCharEntity::Unk7F082B5C`) and
  used afterwards for the defend animation's side.

## game/APlayerEntity (.rodata counted)

<!-- archive: L20862-L20865 -->
- Function order fixed with `tools/reorder_defs.py`; the 19 small virtuals
  (slots 50-198) are `inline` in the .cpp because the original has them after
  the static initialiser, and the search callbacks' `Unk1` follow them.
  Declarations and static inline helpers had to move above the first function.

<!-- archive: L20866-L20867 -->
- `IsEmpty`, `HasUnk2F4`, `HasUnk4E0` are `TSTRIPPED` in the class and inline
  after it (the vtable unit emitted out-of-line copies the original doesn't have).

<!-- archive: L20868-L20870 -->
- Pool order: `const TFLOAT` locals for 0.1f (Unk7F09C968) and 7.0f
  (fn_7F0A07C4); stand-ins for "SelectArrow" (after TTextureFactory's strings)
  and a trailing -1.0f.

<!-- archive: L20871-L20873 -->
- The three `T2DynamicVector` vtables (`<TUnk7F08861C*>`, `<TUnk7F076240Elem*>`,
  `<AAINode*>`) only come out here once the unit owns its `.rodata` range
  (prodg_cc.py's repository list comes from the ranges).

<!-- archive: L20874-L20878 -->
- Still open: the deferred tail order (`~T2DynamicVector<TUnk7F08861C*>` should
  come before the callbacks; `~TUnk7F0A0CE8Results` before
  `~T2DynamicVector<TUnk7F076240Elem*>`), template order Clear/Begin/End, 8
  functions that differ, `.sbss` (`lbl_80197398` is used as an extern).

