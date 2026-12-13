# Unit notes: `game/APlayerSchedule.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10253-L10259 -->
- `game/APlayerSchedule.cpp` (was `game/Unk7F0B2868.cpp`) is real source,
  NonMatching (10 of 24 functions match; slots 16/17 `Unk7F1C0EC0` and
  `Unk7F1C0358` and the task helpers still differ). `APlayerSchedule`
  registers six schedules at base id 0x70 in `InitialiseClass`; its table
  `g_oAPlayerScheduleDefinitions` (0x7C bytes at 0x801279D8) gets its base id
  in the static initialiser. The unit claims no `.bss` range: the table runs
  into `_19ASanyEscortSchedule.ms_oClass` at 0x80127A84.

## APlayerSchedule (partial)

<!-- archive: L16368-L16368 -->
- `InitialiseClass` verifies. The see-saw table's last task is {4, 0.0} (the old code had 8.0). The one-task shield and chained-struggle tables are external objects in `.sdata2` (`s_aAPlayerScheduleChainedStruggleTasks` at 0x80197D4C, `s_aAPlayerScheduleShieldTasks` at 0x80197D54). They are declared without a size before `InitialiseClass` and defined after `GetClass`, so the code reaches them with `lis`/`addi` and `GetClass` stays the first global (it names `_GLOBAL_.I/.D`). `lbl_801279D8` is `g_oAPlayerScheduleDefinitions`.

<!-- archive: L16369-L16369 -->
- `Unk7F1C0C58` is a switch whose 0x12/0x13 cases are empty. The 0x14/0x15 body comes first in the source, then 6, then 0x17.

<!-- archive: L16370-L16371 -->
- `Unk7F0B4634` wraps its body in `if (Unk7F1C168C(0x71)) { ... return bResult; } return 0;`. `Unk7F0B2C40` builds its result in a local that starts at 0.

## APlayerSchedule slot 17 (Unk7F1C0358) verified

<!-- archive: L18595-L18597 -->
- Rewritten as a switch in the original's case order (0x12/0x14/0x15, 0x17,
  6, 0x13, 0x11, 0xBD, 0x16/0xBC, 0xF, 0x10, default). 0x17 has the same body
  as 0x12 but its own copy in the original, so it is its own case.

<!-- archive: L18598-L18601 -->
- Fixes to the old draft: case 6 calls slot 14 (`Unk7F1C0B78`) when the
  behaviour's state is 2 (the draft called slot 15), and after a failed slot
  16 call it also calls slot 14; case 0xF tests the behaviour's flags at 0x1C
  (`m_oFlags1C.IsSet(5)`, the draft read 0x20).

<!-- archive: L18602-L18605 -->
- Case 0xF's two fall-backs to `AAISchedule::Unk7F1C0358` are one call after
  an `if (GetSchedule() == 1) { ... }` block; returning early from
  `!= 1` gives a second copy with `li r4, 0xF`.

## APlayerSchedule slot 16 (Unk7F1C0EC0): 630 of 630, 7 differ

<!-- archive: L18608-L18612 -->
- Rewritten from the original's case tree (order 0x11, 0x12, 0x14, 0x13,
  0x15, 0x10, 6, 0xBC, 0xBD, 0x16, 1, 0x17, default). The behaviour pointer
  is read into a local before the switch (`pBehaviour`, used by 0x11, 0x14, 6
  and 0x16); other uses read `m_pUnk20` again. Failing paths `break` to a final
  `return TFALSE`.

<!-- archive: L18613-L18616 -->
- Fixes to the old draft: 0x13 calls the player's slot 95 with 0 and slot 153
  with (0, the behaviour's target) (the draft called slots 94 and 151 with no
  arguments); 0x17 calls slot 150 with (0, 0) and returns its result as a
  bool; 0x11 returns false when the navigator call fails.

<!-- archive: L18617-L18621 -->
- Forms that mattered: 0xBC's other node is an `if/else` (not "start with A,
  swap to B"); case 1's direction is `TVector4 v; v = TVector4::VEC_POSZ;`
  inside the loop; the goal is passed straight into `Unk7F1BD1FC` with the
  owner in a local declared just before (loads owner and navigator before the
  `Multiply` call).

<!-- archive: L18622-L18625 -->
- Left: the copy of `vDirection * fRadius` into its return slot uses r9/r10/r8
  where the original has r10/r8/r9 (7 instructions). Tried: a navigator local,
  a named offset, a bool local, a position reference, `? TTRUE : TFALSE`.

## APlayerSchedule helpers (Unk7F0B3E24 verified; Unk7F0B4024, Unk7F0B4350 close)

<!-- archive: L18628-L18631 -->
- `Unk7F0B3E24`: a switch on `CheckGroundMove` with `case 3: case 4: break;`
  listed (the compare tree tests 3-4 separately from the default), cases 0-2
  falling into case 5; the goal is `rPosition + a_rDirection * *a_pfRadius`
  (init, then assigned again for the jump probe). Verifies.

<!-- archive: L18632-L18640 -->
- `Unk7F0B4024`: the same two switches; the first case 0-2 test is
  `!(d >= r * r)` (cror form), the second `d < r * r`, and both case-5 blocks
  are cross-jumped into the last one. The radius is
  `TMath::Max(target->Unk7F084640()->x, target->Unk7F084640()->z)` (the
  reference form gives the pointer select), the side vector is negated with
  `Negate3()` when `!(vCross.y >= 0)` (the draft tested z), and the second goal
  is `rPosition - vSide` while its probe call reads `m_pUnk0C` again.
  19 instructions differ: the original loads the target's y and z before the
  first store of `vToOwner = owner - target`.

<!-- archive: L18641-L18648 -->
- `Unk7F0B4350`: the possessed character is only added when set (the draft
  always added it). Stack layout: the two vectors are declared at the top,
  the player is added through a new `TUnk7F0B475CList::Add(ANTWorldEntity
  *const &)` (now a template member: see game/APlayerSchedule below) (the conversion makes the original's temporary at 0x40) and the
  possessed one through a named local (its slot comes last). 85 differ, all
  register numbering: the original holds the high half of 1.1f's address in
  r19 across the outer loop.

## game/APlayerSchedule (.rodata, .bss, .sdata2 counted)

<!-- archive: L20991-L20994 -->
- Original order (one-piece splitunit). The four task tables are `extern
  const` defined in place (static ones went to the end); the interrupt id
  table is `static const` (the original has it after the vtable and the
  class name string).

<!-- archive: L20995-L20999 -->
- `TUnk7F0B475CList` is a template (`<ANTWorldEntity *, 4>`): the original
  has Add/Count/Get after `T2DynamicVector<AAILink *>::Begin`, with the other
  `-frepo` instances, and Add takes `const T &`. Its members are defined in
  the .cpp after `Unk7F0B4350` so they are called, not inlined; the symbols
  carry the template names so `prodg_cc.py` emits them.

<!-- archive: L21000-L21003 -->
- `Unk7F1C0EC0`: `const TFLOAT fStartRadius = 2.5f;` at the top of case 1's
  loop body pools 2.5f before the int-to-float double (code unchanged, still
  7 off). `Unk7F0B4350`: `fMaxDistance` (1.0f) and `fStep` (0.1f) consts at
  the top give the original pool order. Trailing -1.0f stand-in.

<!-- archive: L21004-L21006 -->
- `GetClass` is defined before the tables so the `_GLOBAL_` functions keep
  its name.

