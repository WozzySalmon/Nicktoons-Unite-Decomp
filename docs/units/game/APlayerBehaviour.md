# Unit notes: `game/APlayerBehaviour.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10880-L10992 -->
- `game/APlayerBehaviour.cpp` (was `game/Unk7F0AFAF8.cpp`) has its real source
  but stays NonMatching: 15 of 51 functions match byte for byte (the class
  registration, slots 12/14/9, `Unk7F0B05B4`, `Unk7F0B067C`, `Unk7F0B10DC`,
  `Unk7F0B1A94`, `Unk7F0B1C28`, the search object's destructor and
  `Unk7F0B2194`, plus the static initialiser's helpers). `Unk7F0B10E8`'s
  first call is the behaviour's own slot 36 (`Unk7F1B8028`, vtable 0x120 at
  0 of `this`), not the entity's slot 16. The other helpers
  have their logic and calls recovered but differ in register allocation and
  data layout. The schedule slot-13 call is the one the original makes.
  - The class is the 0x1110-byte AI behaviour shared by the four players.
    `APlayerBehaviour+0x130` holds a 0xFE0-byte target-search object whose
    compiler-written destructor is fn_7F0B2034; it is a separate class here
    (`TUnk7F0B2034`) so that the destructor is a real destructor.
  - `fn_7F0B21B0` (222 of 302 instructions) and `fn_7F0B1334` are written from
    their m2c drafts, including the component search, the candidate loop and
    the collision query. Their remaining differences are the shared headers'
    declarations and register allocation.
  - `AAISchedule` slot 13 and `AEnemy` slot 58 take or return values the shared
    headers do not declare; those headers were left unchanged because the
    derived behaviour objects are linked and exact.
  - The original initialises the search object with scalar zero stores, not
    `TVector4::VEC_ZERO` or a vector constructor: assigning a `TVector4`
    produces a stack temporary and 27 instructions instead of 15.
  - Calling a base constructor explicitly inside a constructor body creates a
    temporary (two base-constructor calls plus a cleanup); the implicit base
    call is the only correct form.
  - Exact float constants, read from `fncmp.original_bytes`:
    `lbl_8005B0B4 = -1.0f`, `lbl_8005B0C4 = 2.5f`, `lbl_8005B0C8 = 25.0f`,
    `lbl_8005B0CC = 6.0f`, `lbl_8005B0D0 = 0.0f`, `lbl_8005B0D4 = 0.5f`,
    `lbl_8005B0D8 = 1.5f`, `lbl_8005B0DC = 0.15f`, `lbl_8005B0E4 = -0.3f`.
    Using 5.0f/0.5f/0.75f from neighbouring slots fails fncmp's `$$` check.
  - This unit's `.rodata` has "[ERROR] %s is too long, ..." (with "too"), not
    TRenderName.h's "to long". `game/TUnk7F0AFAF8.h` emits the exact string and
    the two HAL names as TSTRIPPED inline members; changing TRenderName.h would
    change every render unit's data.
  - Inline members of a class with no emitted vtable are not written out just
    because a TSTRIPPED function calls them (fn_7F0B2760). Defining it out of
    line after the TClass object puts it after the static initialiser.
  - Byte-arithmetic casts were replaced with typed members:
    `TUnk7F074AB4::m_pUnk8C`, `TUnk7F0AEBDCNode` now derives from
    `T2DList<TUnk7F0AEBDCNode>::Node`, `TUnk80195960::m_pUnk164` points at a
    `TUnk7F0AFDF0Boxes` with `m_aBoxes` at +0xB0, and `AAIBehaviour` has
    `m_fUnkD0`/`m_iUnkD4` at 0xD0/0xD4. The only byte casts left are the two
    accepted enemy owner adjustments in slot 42, each with a comment.
  - Schedule calls follow the vtable offsets in the original: `+0x68` is
    `Unk7F1C168C(TINT)` (slot 13) and `+0x60` is `Unk7F1C1548(TINT)` (slot 12).
    This unit passes 0x73 and 4 in slot 35, 2 in slot 47, 0x72 in `fn_7F0B1AA0`
    and the selected schedule id in `fn_7F0B1334`; there is no argument-less
    call to either slot. Main's declarations are used unchanged.
  - Main's APlayerBehaviour.h slot declarations are used.
    The functions this unit defines are declared without `__asm__` labels and
    renamed in symbols.txt to their compiled names;
    the slot labels main had are therefore not kept on those definitions.
  - External calls now use the classes that own them: the list at
    lbl_80127998 is `TUnk7F0AEBDCList`, the collision query is
    `TUnk801958E8::Unk7F062DA0`, the schedule probe is
    `AAISchedule::Unk7F0B4634`, the steering nodes are
    `TUnk80195C58::Unk7F1AE1A8`, and the event broadcaster is
    `TUnk80195D48::Unk7F1D9870`. The node's entity pointer at +8 is
    `TUnk80195B28Inner::m_pUnk08` (a union with m_fUnk8).
  - Main declares slot 40 as
    `Unk7F1B9C64(TUnk7F0AEBDCNode *)` and slot 41 as returning that node, so
    slot 40 now performs the full deregister/register/store sequence and is
    code-identical (UNVERIFIED only for the .bss global). Slot 1AA0 walks the
    entity's components with `T2SList<ANTEntityComponent>::Iterator`.
  - The target registry's class is main's `TUnk7F1C2928` (the duplicate
    declarations in the added headers were removed); this unit's global is
    `TUnk7F1C2928 s_aAPlayerBehaviourList` at its own address. The teleport
    boxes are members of main's `TUnk7F01F518` in
    ASBL1SandyEscortState.h (`m_aBoxes` at +0xB0), not a new class.
  - `fncmp` now marks Init/Deinit/slot 40 UNVERIFIED only because the renamed
    .bss label is our class-prefixed global; the instructions match exactly.
  - Slot 20 returns `TVector4` (hidden return pointer in r3), slots 43/44/45
    return `TFLOAT`; main's AAIBehaviour.h and APlayerBehaviour.h now use
    those signatures and the unit returns the values it computes. The enemy
    value table is `s_afAPlayerBehaviourValues[4]`, so slot 43 indexes a real
    float array instead of byte arithmetic.
  - The target registry's register/query functions take `ANTCharEntity *`
    (main's TUnk7F1C2928.h); the +0x124 behaviour member is
    `TUnk7F0AFC6C::m_iUnk124` and AAIBehaviour has `m_iUnkD4` at 0xD4. No
    `(void)x;` discards remain.
  - `ANTWorldEntity::m_pUnkA0`
    is now `APlayerBehaviour *` (the include at the end of ANTWorldEntity.h and
    ANTCharEntity.h in the two derived behaviour headers keep all units
    compiling). The motor's +0x8C child pointer is on `AGndMotorComponent`.
  - All four strings are emitted by TSTRIPPED inline members of
    TUnk7F0AFAF8.h. The search array has `TUnk7F0B2034Pair` elements, and the
    unit's constants are class-prefixed statics or literals.
  - The enemy table is now a struct with three `TClass *` members and one
    `const TFLOAT *`, not a union. Slot 49 takes the target as an argument and
    returns TBOOL, as its asm shows; the compiler-written destructor now calls
    the search object's destructor only once. Both functions match exactly.
  - The search object has two distinct arrays: `m_aUnk04` (count at +0x0,
    8-byte pairs at +0x4, cleared by fn_7F0B2668) and `m_iUnkFA4` /
    `m_papNodesFA8` (fn_7F0B21B0's node array). Their members have real types;
    no unions remain in the unit's headers.
  - The remaining object-first helpers were made members of the
    classes that own them (TUnk80195C58, TUnk80195D14, APlayerEntity,
    TUnk7F0B2034, TUnk7F21D4E8). The old `TUnk7F0AFC6C.h` is gone; its class is `APlayerBehaviour`.
  - The four remaining own externs became class-prefixed statics; the target
    list's `m_pUnk24` is a typed `TUnk7F0AEBDCNodeList`, and the search object's
    +0x4 array is typed so no pointer casts are needed. ASBL1SandyEscortState.h's
    TUnk7F01F518 grew to 0xF0 because fn_7F0AFDF0 loads four TVector4 teleport
    boxes from lbl_80195960+0x164+0xB0; its other users' offsets are unchanged.
  - TUnk7F01F518's size is proved by fn_7F0AFDF0: 7F0AFEEC loads
    lbl_80195960+0x164, 7F0AFF00 adds 0xB0, and the four-iteration loop at
    7F0AFF04..7F0AFF58 reads `lfs` at +0x0/+0x4 with a +0x10 stride, reaching
    byte 0xEC of the object (rounded size 0xF0). Other users only read lower
    offsets and still compile with the same VERIFIED functions.
  - The unit has `.rodata`, `.sdata` and `.bss` ranges in splits.txt. A `.data`
    range is rejected by dtk with a cyclic link-order error (the unit has no
    `.data` symbols). The unit's own `.sdata` values are class-prefixed statics
    in its compiled object.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16030-L16037 -->
- **APlayerBehaviour (2026-12-06).** Unk7F0B19B0 and Unk7F1B79E8 call the
  players' slot 81 `Unk7F080388()` (not slot 45) and read the players through
  a local `TUnk80195D14 *` (the original walks a pointer). Unk7F0B19B0
  returns 1 when the list at 0x24 is *not* empty. Unk7F1B79E8 keeps the
  lowest `Unk7F0A69E0()` as a TINT (it was a float), stores the call result
  before the player, tests `m_pUnk128` (not the local) before slot
  `Unk7F0A6998`, and returns the target's `Unk7F0A6A04(owner)` vector (the
  call was the other way round) or the owner's position directly. Both match.

## APlayerBehaviour: slots 41, 47 and Unk7F0B192C verified

<!-- archive: L18704-L18705 -->
- `Unk7F0B192C`: `for (i = 0; i < 4; i++)` over `pPlayers->m_apPlayers[i]`
  with the singleton in a local (the pointer-walking do-while swapped r30/r31).

<!-- archive: L18706-L18707 -->
- Slot 41 (`Unk7F1B9C6C`): `it = Begin(); while (it != End()) { pItem = it;
  ++it; if (!pItem) break; ... }` (UNVERIFIED only for the list label).

<!-- archive: L18708-L18710 -->
- Slot 47 (`Unk7F0B0E4C`) returns `TBOOL`: `if (m_iUnkF0 != 0) return
  TFALSE;` then `if (slot13(2)) return slot12(2); return TFALSE;` (the draft
  dropped both results).

<!-- archive: L18711-L18714 -->
- `Unk7F0B1CB0`: returns 0 at once when there is no target (the original's
  `li r3,0` before the test); the search object goes through a pointer taken
  before the two `TUnk80195960` calls (`addi r30,r31,0x130` before the first
  call). 6 differ: the original's frame is 16 bytes larger (an unused local).

<!-- archive: L18715-L18729 -->
- Same pass, also verified: `TUnk7F0B2760::Unk7F0B2760` (`IsExactly(&ATeleportBlocker::ms_oClass)`, the
  `TObject` inline that loads the class before `GetClass`), `Unk7F0B1AA0`
  (one `FindComponent<AAISchedule>()->Unk7F1C1548(0x72)`, no null test),
  `Unk7F0B10E8` (rewritten: flags 4/0/5/3/1 of `m_oFlags1C`, the draft read
  other bits and `m_oFlags20`), `Unk7F0B121C` (the motor is tested with
  `IsExactly`, the child with `TObject::IsA`, success path first), slot 27
  (`IsA(ANTChar) && m_iUnk2B4 != 0` returns 0 (the draft had `== 0`), then a
  `for (i = 0; i < 1; i++)` over the class table without a null test) and
  slot 42 (rewritten: it tests the entity passed in, not the owner; bit 0x10
  of `m_ucUnkB8` clear returns 1; trooper `Unk7F0D0ADC() == 1`, boss
  `slot158 ^ 1`, clam/Jack Fenton by `IsExactly`, enemies slots 161/163; else
  the base slot 42). The enemy casts go through named references
  (`ANTCharEntity &rEntity = *a_pEntity; AEnemyBoss &rBoss = ...`) so there is
  no null test, and `rBoss` makes the original's `subi r3,r31,0x10` before the
  vtable load.

<!-- archive: L18730-L18732 -->
- Slot 45 (`Unk7F1B9C50`): returns `Max(size.x, size.z) + 3` when that is over
  0.15, else 1.5 (the draft read the position's z). 7 differ: the original
  places the `return 1.5f` block before the `+ 3.0f` one.

<!-- archive: L18733-L18736 -->
- `TUnk7F0B2034`'s constructor: every member in the initialiser list gives
  the original's store order; 3 differ, the original loads the FLT_MAX float
  after the first two stores.

## APlayerBehaviour: Unk7F0AFDF0 and TUnk7F0B2760::Unk5 verified

<!-- archive: L18739-L18742 -->
- `TUnk7F0B2760` is a `TUnk7F1808E0Base` filter subclass (vtable
  `lbl_8005B0F0`, fields `m_bUnk04`, `m_iUnk08`, `m_iUnk0C`); its one virtual
  is `Unk5(TUnk7F068444 *)` (renamed from `Unk7F0B2760(ANTWorldEntity *)`),
  which tests the hit with `IsExactly`.

<!-- archive: L18743-L18752 -->
- `Unk7F0AFDF0`: a stack filter (`FALSE`, 1, 0) passed to
  `fn_7F062DA0(..., 2, -0xB1, 0x27)`; then the owner's bit 0x10 of `m_ucUnkB8`
  or `m_fUnk120 > 0` returns 0; then the largest signed distance from the
  owner's position to the camera's four planes at `ACamera+0xB0`. Over the
  bound it sets `m_fUnk120` and returns 1/2 from `Unk7F0B1CB0`. The match needs
  the plane pointer before `fBest = 0.0f` (store order) and both references
  (`rPlane = pPlanes[i]`, `rPos = owner->m_vTranslation`) taken inside the
  loop body: that gives the original's `mr r8,r11` copy of the owner and the
  `0x60(r8)` load of `x`. With `rPos` outside the loop the owner is not
  copied (58 differ).

<!-- archive: L18753-L18757 -->
- `TUnk7F0B2034::Unk7F0B2070` verified: the closest node is dropped when it
  is outside the camera's frustum (`GetUnk4()->IsPointInsideFrustum`) or has
  flag 0x100 (two `if`s, two stores); the draft tested `a_pPosition`. The
  four field stores are written `FD4, FD0, FBC, FB8` to get the original's
  `FB8, FD4, FBC, FD0` order. `m_pUnkFAC` is now `AAINode *`.

<!-- archive: L18758-L18765 -->
- `Unk7F1B8028` (slot 6 of the AI update) verified, rewritten from the
  original: per player (`*ppPlayer++`, which gives the load-then-increment
  pointer walk) slot 81, `m_pUnk16C`, behaviour slot 27 on it, slot 94 or
  `!(m_fUnk168 > 4)`, slot 117 set `m_afUnkE0[i]`; else
  `!(m_afUnkE0[i] <= 0) && slot 117` (that form gives `cror un,eq,lt`; `> 0`
  gives `ble`). Then `SetBit(3, bFound)`, the base call, `m_fUnkCC = IsSet(4)
  == TTRUE ? slot 29 : 2`, `m_fUnkD0 = slot 29 + 2`, and `m_pUnk12C` cleared
  when its slot 45 is non-zero.

<!-- archive: L18766-L18778 -->
- `TUnk7F0B2034::Unk7F0B21B0` (302 vs 302, 31 differ), rewritten from the
  original: camera vectors copied as in APlayerEntity's leader search, a
  path vector, `FindComponent<AAIPathFinder>()->m_iUnk1C` with no null
  test, the target's `m_apUnk298[0]->m_vUnk20` flattened, then per candidate:
  same segment and no flag 0x100, the flattened direction to the target dot
  that `>= -0.3`, outside the frustum, a path cheaper than `m_fUnkFD4`, and no
  hit from `fn_7F062DA0` with a `TUnk7F0B2760` filter (0, 0, 1) built once
  before the loop. `vDelta` declared before the loop and assigned (`vDelta =
  a - b`) gives the original's three-copy temporaries; the collision
  singleton is a local before the loop. Left: the original does not keep
  `&vDir` in a saved register in the loop (`addi r4,r1,0x50` each time), so
  its frame is 8 bytes and one register smaller. `TUnkTrailState` moved from
  ANTCharEntity.cpp to ANTCharEntity.h for it.

<!-- archive: L18779-L18782 -->
- APlayerBehaviour's static initialiser verified: the player-target list
  (`s_aAPlayerBehaviourList`, was `lbl_80127998`) is defined after
  `ms_oClass` (the unit's .bss is the class, then the list), and the unused
  `s_oAPlayerBehaviourEndNode` the draft had is gone.

<!-- archive: L18783-L18787 -->
- `TUnk7F0B2034`'s constructor verified: `m_fUnkFD4` starts at the shared
  `.sdata2` FLT_MAX `lbl_801984EC` (an `extern const`, as in ADanny and
  others), not a local static; the `const` load lets the scheduler place it
  after the first stores. The unit's own `s_fAPlayerBehaviourMaxDistance`
  copy is gone.

<!-- archive: L18788-L18804 -->
- `Unk7F0B1334` (called by `Unk7F1B7760` when `m_iUnkF0` is 0) verified, rewritten
  from the original. `m_fUnk18 > 0` or owner state (slot 24) 0x83 returns;
  with `m_pUnk4E0` (new `APlayerEntity::HasUnk4E0()`, a TBOOL built in a
  register) the schedule gets 0x74 in state 2, else 1; an active target
  search either gives 1, or with no result sets `m_fUnk18 = 1` and returns,
  or moves the player to the found node (`Unk7F0A33DC`, slot 14 with
  `m_vUnkFC0`). Then slot 36, `Unk7F0AFDF0() == 1` returns, owner bit 0x10
  clear gives schedule 2. Otherwise `bReady` (flags20 bit 2, flags1C bits 4
  or 3, or `lbl_80195CC0 == 1`, each `IsSet(n) == TTRUE`) and a chain:
  flags20 bit 0, not flags1C bit 1, slot 21, `bReady` → clear flags20 bit 2,
  0x70; `Unk7F0B121C()` → 0; `Unk7F0B10E8(0)` → 2; `Unk7F1C6A0C()` →
  `Unk7F0B19B0()`; else 0. Each schedule call is
  `FindComponent<AAISchedule>()->Unk7F1C1548(n)` (slot 12, no null test).
  `iSchedule` has no initial value: an `= 0` at the top puts a register
  known to hold 0 in place, and the flag reads change form. The draft's
  logic (two `Unk7F0B121C` calls, a `bFlag` from flags20 bit 2 only) was
  wrong.

<!-- archive: L18805-L18818 -->
- Slot 35 override `Unk7F1B88AC` (a hit from a sender) verified, rewritten
  from the original; it mirrors ANTCharEntity's slot-33 hit code. The owner's
  slot 45 returns early; `Unk7F0B067C()` held in a TBOOL that ids 0x4A, 0x42
  and 0x52 clear; schedule slot 13 with 0x73 then slot 12 with 0x73, else
  slot 13 with 4 must pass; then `m_fUnk178 > 0` returns. The switch on
  `fn_7F077784` lists an empty `case 0` (the `ble` to the default), case 1
  is slot 122 with `-fn_7F0768D4`, case 2 the player's `Unk7F0A0190`. The
  player-class test goes through `TObject &rObject = *pChar` declared right
  after `pChar` (the original makes `pChar + 0x18` before the
  `m_fUnk178` test). The sender path uses `pSender->GetTranslation()` (the
  inline's reference gives the hoisted `addi r9,r23,0x48` and early loads).
  APlayerBehaviour.h no longer declares its own `Unk7F1B75E4` (the call is
  AAIBehaviour's).

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20812-L20813 -->
- `game/APlayerBehaviour.cpp` `Unk7F0B1CB0` (6 off): only the frame size;
  the original reserves 16 unused bytes, like a dead 16-byte local.

## game/APlayerBehaviour (.rodata counted)

<!-- archive: L20977-L20979 -->
- The original's error text is TRenderName.h's ("is to long", after its
  `""`); TUnk7F0AFAF8.h's stand-ins ("is too long") are gone in favour of
  `TRenderName.h` and `TTextureFactory.h` after `<new>`.

<!-- archive: L20980-L20983 -->
- `TUnk7F0B2760.h` is included after `AAIPathFinder.h`, so
  `T2DynamicVector<AAINode *>` is instantiated first and its vtable copy
  (0x8005B138, named) comes after TUnk7F0B2760's (vtables come out
  last-defined first). Vtables named; trailing -1.0f stand-in.

<!-- archive: L20984-L20988 -->
- The `.sdata` statics are named (`s_fAPlayerBehaviourSpeed`...); the "no
  health" start value of `Unk7F1B79E8` is the shared `.sdata2` constant
  0x7FFFFFFF at lbl_801984F8 (next to FLT_MAX at lbl_801984EC), not a
  unit static.

## APlayerBehaviour is LINKED; the playerAIParams data unit

<!-- archive: L21601-L21602 -->
- `Unk7F0B1CB0` matches with an unused `TVector4` local (the original's frame
  has 16 more bytes; see prodg_notes "unused locals").

<!-- archive: L21603-L21608 -->
- The `"bad_alloc"` at 0x8005AFE8 (before APlayerBehaviour's own at
  0x8005B018) with `"data/Common/playerAIParams.trb"` after it is a unit with
  no code: game/Unk8005AFE8.cpp owns that `.rodata` and `.sdata`
  0x80195A50-0x80195A5C (the file's TRB, its symbol, the file name pointer).
  game/Unk7F06A114.cpp loads and frees the file; APlayerBehaviour reads the
  symbol as an int array (`lbl_80195A54`).

<!-- archive: L21609-L21614 -->
- APlayerBehaviour's `.sdata` (0x80195A5C-0x80195A90) holds four words no code
  reads (0.5f, 1.0f after the 100 at 0x70, 40.0f after the search range,
  a 0 after the node count). `.sdata` objects are at most 8 bytes, so the old
  12- and 8-byte labels were split into 4-byte ones. They are globals (an
  unreferenced static is not written) defined after `GetClass` (the first
  global names `_GLOBAL_.I/.D`).

<!-- archive: L21615-L21619 -->
- Link order needed three swaps (`Unk7F0B05B4`/`Unk7F0B067C` before
  `Unk7F1B88AC`, `Unk7F0B0E4C` before `Unk7F1B9C14`, `Unk8` before
  `SetUnk10`), and `TUnk7F0B2760::Unk5` is `inline` so it comes after the
  static initialiser.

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

