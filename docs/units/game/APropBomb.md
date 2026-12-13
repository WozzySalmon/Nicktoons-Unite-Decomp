# Unit notes: `game/APropBomb.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6254-L6254 -->
- `APropBomb` derives from `APropPickupable`, which already declares slots 84-91; declaring those slots again in a placeholder produced duplicate `__asm__` labels for the same original functions. Only its own slots 92 and 93 are needed for the manager's virtual call at vtable offset 0x2EC.

<!-- archive: L6255-L6255 -->
- The original's `fcmpu`/`cror un,eq,lt`/`bso` sequence for the fade cutoff is not reproduced by any tested spelling of the `> 2.0f` comparison with ProDG 3.7 (`ble`, `bns` or `blt` come out instead). The two-byte difference in `fn_7F127B5C` is the order of the last cursor-index load and the result's array store.

<!-- archive: L6256-L6256 -->
- The manager is its own source file, now `game/TUnk7F1277E8.cpp` (0x7F1277E8-0x7F127BD8): the original has a separate `"bad_alloc"` block at 0x80074A40 holding "bad_alloc", TRenderName's "[ERROR]" string and `_vt.12TUnk7F1277E8`, before the barrier's own block at 0x80074AA8. With the split the barrier's static initialisers are `_GLOBAL_.I/D.GetClass__C22APropCalamitousBarrier` in both, and the extra vtable no longer sits at the end of the barrier's `.rodata`.

<!-- archive: L8243-L8257 -->
- `game/APropBomb.cpp` (was `game/Unk7F124A04.cpp`) has its real source but
  stays NonMatching: the constructor and destructor, slot 11, slots 33/49/31,
  the two search helpers, the animation/collision helpers, slot 92 and the
  callback's filter do not verify; 16 functions verify. Slot 11 is written
  as the original's eight-state switch with every call and branch shape
  from the asm, but its 1448 instructions still differ from the original's
  1270; the class registration and all small helpers verify. The state-6
  branch now includes the particle spawns, OPCODE search, matrix rotation,
  the four-player effect loop, the sound and the state-7 fade; the state-8
  branch returns the bomb to the manager and the switch ends with the
  model-position helper It is a 0x290-byte
  APropPickupable thrown by the bubble wand: it keeps four counted bubble
  models at 0x260..0x26F, a countdown at 0x258, a state word at 0x254 and a
  colour vector at 0x280. The vtable is `_vt.9APropBomb` at 0x80074710;
  slots 92 and 93 are the two functions the bomb manager calls.

<!-- archive: L8258-L8262 -->
- The class registers with `APropPickupable::ms_oClass`; its three vtables
  (`_vt.9APropBomb`, `.7TObject` at 0x80074A08 and `.12TUnk7F13ED24` at
  0x800746F0) and the callback's one-slot table at 0x800746D8 are emitted
  by GCC. The fourth TObject vtable slot is APropBall's `Unk7F0836B8`, so
  APropBomb derives from APropPickupable directly, not from APropBall.

<!-- archive: L8263-L8273 -->
- `include/game/APropPickupable.h` gained the members this unit reads at
  0x180, 0x194, 0x198, 0x204 and 0x208; slots 86 and 90 had to change from
  `void` to `TBOOL` because this unit's overrides test their return values
  (`fn_7F1273C0` uses `xori` on slot 86, `fn_7F12766C` returns 1).
  `TUnk8019599CEntry` gained the floats at 0x4C, 0x58, 0x5C and 0x60, and
  `APlayerEntity` gained a pointer at 0x320 (the original compares it with
  the bomb pointer in the search callback); all were inside existing
  padding, so no other unit's bytes changed. The callback compares the
  candidate entity and the player's 0x320 field as pointers, and the
  helper at 0x7F126EE8 copies the search results into an array of
  `ANTWorldEntity *`, not `TINT`.

<!-- archive: L8274-L8279 -->
- A `TUnk80197CFC` placeholder class is needed for the `.sdata2` flags word:
  reading it as a plain `extern` makes ProDG emit an absolute reloc rather
  than the original's `sda21`. The "centreway" string between TRenderName's
  message and TTextureFactory's strings comes from a `TSTRIPPED` stand-in
  (`TUnk800745AC`); without it the constructor's float constants are four
  bytes too early and `fncmp` reports a wrong value at `lbl_80074620`.

<!-- archive: L8280-L8283 -->
- Slot 11's first comparison has to be against 7.8f (not 8.0f): that is the
  first constant of its pool at 0x80074630, and getting it wrong shifts every
  later float by four bytes and makes `check_consts.py` read 0.75f where the
  original has 0.9090906f.

<!-- archive: L8284-L8286 -->
- The animation object is used through `AAnimatableObject::GetModelRef()`
  rather than a cast to `TUnk7F021524`, and the collision filter is built
  with `static_cast<TObject *>(this)`: its constructor takes `TObject *`.

<!-- archive: L8287-L8291 -->
- The static initialiser, five class-registration functions, slots 12, 14,
  18, 22, 90 and 84, the two reset helpers (fn_7F127444/7F1274CC) and
  fn_7F127234 verify exactly. The destructor's four explicit TRef releases
  reproduce the original's dead null branches and the implicit reverse
  release loop; only instruction scheduling keeps it from matching.

## Slots 49 and 84 given their real arguments (header change across the prop units)

<!-- archive: L12650-L12650 -->
- Slot 49 (`ANTWorldEntity::Unk7F0846A4`, base `fn_7F0846A4`) is `TBOOL Unk7F0846A4(ANTWorldEntity *a_pOther)`: `APropPickupable::Unk7F08469C` (slot 48) calls it with `li r4,0` (`TNULL`) and `fn_7F09BDF0` with `mr r4,r29` (the player). No override reads r4. The mangled names of the four overrides in `symbols.txt` now end in `P14ANTWorldEntity` (`APropBall`, `APropBomb`, `APropBreakable`, `APropPickupable`). `AAIBehaviour.cpp` never called slot 49: its two "slot 49" calls were really slot 45 (`Unk7F084688`, `fn_7F1B8028`) and `ANTCharEntity` slot 85 (`Unk7F0803B8`, `fn_7F1B91EC`, entity first, then the owner); both now call those (the functions still differ for other reasons).

<!-- archive: L12651-L12651 -->
- Slot 84 of the prop classes (`APropInteractable`, `APropPickupable`, `APropBomb`) is `void Unk84(TINT)`: `APropPickupable::Unk84` stores r4 at 0x1A0 and tests it again at the end (`if (a_iUnk == 1)`); `APropBomb`'s is an empty function. Callers: the player passes 1 when it picks a prop up and 0 on release (`fn_7F0A5498`, `fn_7F0A55FC`, `fn_7F0A2564`), `Unk7F163144` passes 0. `APhaseSoldierSummon::Unk84` (TBOOL), `APlayerEntity`'s slot 84 (`Unk7F07DB8C`) and the `TUnk7F0DB188Target` placeholder are slot 84 of other class trees and were not changed. Names: `Unk84__9APropBombi`, `Unk84__15APropPickupablei`.

## ASyndicateGruntBehaviour and APropShieldGenerator (2026-12-06)

<!-- archive: L16450-L16450 -->
- `game/APropBomb.cpp` (25 of 34 verify, was 20): `Unk7F126998`, `Unk7F126BB4`, `Unk7F127260`, `Unk92`, `Unk7F084650` and `TUnk7F127678::Unk1` match. Fixes found on the way: the model references are temporaries (`m_pAnimD0->GetModelRef()->...`, released right after the call); `Unk7F126998` clears the probe's 0x38 field even when the probe already exists; `Unk7F126BB4` passes `m_pAnimD0` to slot 72 and takes the name through `TPString8::GetString8()`; `Unk92` stores its argument and only uses state 2 (+2.0) when it is 1; `Unk7F084650` returns without the base call for an ignored target and calls the base after setting state 6. `Unk7F126EE8` (10 off, was 209): the original copies the search results into a `TArray<ANTWorldEntity *>(iCount, iCount)` with `SetNumElements`, tests slot 17 (`Unk7F084614`, not 45) and hits through slot 33 (`Unk7F084650(this as TObject, id, &m_vTranslation)`, not 58), and the search arguments are `0, 500, 0` (the old source had `0, 0, 500`). `TUnk7F127678` got a constructor taking the bomb. What is left there: the original computes the entity's `TObject` address before the slot 17 call. `Unk7F126804` is 1 off (`lwzx` operand order of `aResults[i]`), `Unk7F126DE0` 22 and `Unk7F084834` 16 off (both the scheduling of an inline `TVector4` add/subtract: the original loads the right operand's x, y, z before the first store).

<!-- archive: L16451-L16451 -->
- The PowerDrain permuter run (52752 tries) kept nothing.

<!-- archive: L16452-L16452 -->
- `APropBomb` constructor and destructor match (27 of 34 now). Constructor: `m_fUnk270 = 0.0f; m_fUnk274 = 1.0f; m_vUnk280.Set(0.2f, 0.2f, 0.2f, 1.0f)` (the old source left w unset), and the off model (`m_oRef264`) also gets the 0x10 flag. Destructor: each model is released with `if (ref) { pModel = ref.Get(); ref = TNULL; Unk7F05F410(pModel); }`.

## game/APlayerEntity.cpp: slot 11 (the update)

<!-- archive: L20032-L20046 -->
- `game/APropBomb.cpp`: slot 11 (`Unk7F082B5C__9APropBombf`) was rewritten
  from the asm: 1275 vs 1270 instructions, 95.3% fuzzy (was 42.8%). States 1
  and 2 grow the bomb with `TVector4(s, s, s, 1.0f)` written to the models'
  `m_vUnk20` and slot 66 (`Unk7F082B04`) given `m_vUnk280 * m_fUnk270`; their
  `1.0f` initialisers sit inside the growing branch. State 6 passes the second
  effect's position straight as the argument (`m_vTranslation +
  VEC_NEGY * 1.8f * 0.2f`), and the hit position, normal and ray start are
  declared after the effects so they reuse the freed temporary slots; the
  scorch matrix swaps the up and forward rows (forward negated) and the hit
  point is lowered by 0.02. The players' rumble loop caches
  `TUnk80195D14::ms_pSingleton` in a local (the original walks the array
  with a pointer). The effect names `lbl_80196E94`/`lbl_80196E98` are 4-byte
  `TPString8` objects reached through r13 (not `TPString8Static`). Left: the
  `TVector4(s, s, s, 1.0f)` temporaries are built through a base register,
  the original saves one register fewer, and some copy scheduling.

## AProjectileFreezeRay trace helper and query callback

<!-- archive: L20160-L20162 -->
- `game/APropBomb.cpp`: Unk7F126804 matches once its result loop reads the
  entity through `AEntityHashResultAt(aResults, i)` (index-first `lwzx`, as
  in AWeapon's fn_7F18B644).

