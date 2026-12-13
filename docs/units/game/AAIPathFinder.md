# Unit notes: `game/AAIPathFinder.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9482-L9495 -->
- `game/AAIPathFinder.cpp` (was `game/Unk7F1BE4D0.cpp`) has its real source but stays NonMatching: 10 of the 18 real functions differ, 8 verify (including `PathFindLocal`, restored by the layout fix), the destructor is UNVERIFIED for the shared vector vtable, the static initialiser verifies and the two `_GLOBAL_` functions are UNVERIFIED until linking. The class is OpenToshi's AAIPathFinder: a direct move (walk/jump/fly), a route through the AI network's three-node caches, and the pushable-obstruction/detour cases. The path entry points keep main's names (`PathFindLocal`, the three `PathFindNetwork` overloads, `DestinationValid`); the other functions keep their addresses.
  - The layout is 0x18 of ANTEntityComponent, the last AAIMoveProbe at 0x18, path flags at 0x1C, two 0x30-byte AAINodeCaches (nodes at +0, position at +0x10, fill count at +0x20) at 0x20 and 0x50, and a `T2DynamicVector<AAINode *>` at 0x80. The TClass size is 0xA0, eight bytes more than its fields. `AAIMoveProbe` needed `m_aUnk18[8]` before its obstruction pointer: ANTEntityComponent is 0x18 bytes, and without the padding the pointer was read at 0x18 instead of 0x20.
  - Main's `ANTWorldEntity` 0x88..0x9B members are untouched: fn_7F084810 stores a TINT at 0x88 and two floats at 0x8C/0x90, and fn_7F084624 returns the word at 0x88 as an int. The object in `Unk7F1BE650` is read at +0x88 of the argument, which is the entity's `TObject` part at +0x18, so it is the entity's `m_pUnkA0` at +0xA0: the entity's `AAIBehaviour` (`m_oComponents.m_pBehaviour`; its old name was `TUnk7F0AFC6C`). Its vtable slot 31 is fn_7F1B854C, whose asm reads r4/f1 and returns a 0/1 result; main's `AAIBehaviour::Unk7F1B854C()` was changed to `TBOOL (const TVector4 &, TFLOAT)` from that asm (no other unit calls it). No dummy interface, union or shared-member cast remains.
  - `ANTWorldEntity::m_pUnk34` keeps main's real type `TObject *`: the asm and AEntityAnimUnitTest show it is the entity's TObject part at +0x18. No union or second type is used. `Unk7F1BE650` takes that TObject pointer, tests `GetClass()->IsA(ANTCharEntity)` and converts it back with `static_cast<ANTWorldEntity *>` (the compiler's own -0x18 adjustment) to read `m_pUnk88`. 
  - The constructor still does not match: ProDG emits the vector member's constructor before the body's flag/probe/cache stores, while the original stores those first and constructs the vector last.
  - `Unk7F1BE650` computes the direction, box size, 2.5f/1.1f constants and calls the behaviour's slot 31 with (vector, radius) twice, as the asm does. `EntityFromObject(*a_pObstruction)` gives the entity from its TObject part.
  - The owner is `ANTCharEntity` everywhere. Its slot 89 (`fn_7F07EB78`, two vectors, TBOOL) is an extra jump precondition, so main's void no-argument declaration was corrected from this unit's code; no other unit calls that slot. Slot 92 stays main's `TINT Unk7F0803CC()`. `Unk8` and the motor search use `FindComponent<T>()`; the latter is `FindComponent<AMotorComponent>()`, with main's `Unk23()` facing and `Unk11()` speed. There is no second motor class.
  - Two motor slot calls disagree with main's declarations: slot 31 takes a vector and a radius in this unit but is `AMotorComponent::Unk31()` with no arguments, and the speed is read one slot earlier than `Unk11()`. Following main's declarations does not emit those arguments; a second declaration bound to the same slots was not added.
  - `IsBlocked` is nested ifs that all return TTRUE except `x == 5`; ProDG still emits `li r3,0` before the `beq` and merges the three identical return blocks, so five/six instructions differ.
  - The explicit specializations for 0x7F1C00BC/C4/D8 were deleted: this unit now uses main's generic `T2DList<AAIWaypoint>::Front` and `T2DynamicVector<AAINode *>::Begin`/`End`, and the original's three out-of-line helper copies are therefore not emitted (their names remain `fn_7F1C00BC/C4/D8` in `symbols.txt`). `T2DynamicVector.h` is main's file plus `operator!=` and prefix `operator--` on its Iterator, as OpenBarnyard writes them; the network loop uses those operators instead of editing `m_iIndex` directly. The class ends with `__attribute__((aligned(16)))`, which pads it to the 0xA0 TClass size (the original's `TVector4` is 16-aligned).
  - `Unk7F1BFBC0` now uses four `Multiply` calls and two explicit `IsBlocked` calls, matching the original's ten-call sequence; it is still shorter than the original because ProDG merges the vector temporaries. The repeated waypoint flag clear is one plain inline `AAIWaypoint::ClearFlags()` in main's `AAIWaypoint.h`, which assigns `m_uiFlags` and `m_aUnk29[0..2]`; the waypoint flag writes in `PathFindNetwork(start, node, path)` are direct member stores.
  - The closest-node AI network is main's `AAINetwork` singleton (`lbl_80195C58`), extended with `GetClosestNodes`, `FindPath` and the result struct. `AAINode` gained `m_uiUnk3C` at 0x3C. The search radius and refresh threshold are literals `4.0f` and `0.04f * 1.0000001f` (the original's float word is one ULP above 0.04f).
  - `PathFindLocal_Imp` now writes the waypoint creation separately for the clear ground probe and the clear obstruction re-probe (as the asm does), plus the motor/speed comparison, detour magnitude and triangulate-before-obstruction-type order; the duplicated `if (!bAddGround)` is gone. The node cache is the address-named `TUnk7F1BF6C0`, not a descriptive name. It is still much smaller than the original because ProDG hoists and merges the vector temporaries differently.
  - The three removed helpers still have names in `symbols.txt` (the unit is NonMatching, so their original bytes are linked); `fncmp --all` pairs those names with an unrelated compiled function, so use explicit `SYM=TGT` pairs when checking this unit.

## Unk7F037D6C.cpp: the animated picture and the menu element base

<!-- archive: L15219-L15238 -->
- **AAIPathFinder: constructor, IsBlocked and the three PathFindNetwork
  overloads verified.**
  - The constructor sets `m_pProbe` and `m_iUnk1C` in its initialiser
    list. The caches (`TUnk7F1BF6C0`) got an inline constructor that zeroes
    `m_iFilledSize`. `lbl_80197624` is declared with its `__asm__` label,
    which gives the original's `li r4, lbl@sda21`.
  - IsBlocked is a switch: cases 0-4 return TRUE, Clear returns FALSE, the
    default returns TRUE (three return blocks).
  - The waypoint makers clear the flags with the one-byte loop
    (`for (i = 0; i >= 0; i--) (&m_uiFlags)[i] = 0;`), not
    `AAIWaypointClearFlags`. They append through the generic
    `T2GenericDList::PushBack` (fn_7F00FBB4). They set the move-kind
    flags with `switch (kind) { case 2: SetFlag(2); break; case 1:
    SetFlag(1); break; }`, case 2 first.
  - `(node, node)` has no null test on `GetLinkTo`'s result. Its success
    path is inside `if (FindPath(...)) { ... return 1; } return -1;`, and
    the entity is passed as `m_pUnk0C` with no local.
  - `(vec, vec)` nests its tests the same way (one shared `return -1`). Its
    flags are the other way round from the names: the start node's move
    kind goes on the new last waypoint and the end node's on the front.

<!-- archive: L15239-L15247 -->
- **AAIPathFinder::Unk7F1BE650** (verified): it tests `a_pObstruction->IsA`
  with the inline (the class address is loaded before GetClass). The tests
  are nested around the body with one `return TFALSE` at the end. The
  direction is `TVector4 vDirection = a_rvGoal - a_rvStart;` (operator-'s
  result slot becomes the side vector's). The size is
  `TMath::Max(box->z, box->x)` over two calls of `Unk7F084640` (a
  reference, so the larger one's address is chosen). The other side is
  `vSide.Negate3(vSide)`. The tail is `if (test(side) == 0) { negate;
  return test(other side); } return TTRUE;`.

<!-- archive: L15248-L15263 -->
- **AAIPathFinder::GetClosestReachableNode** (NonMatching: every
  instruction matches, but the frame is 0x80 bytes where the original's is
  0x90; nothing reads the extra 16 bytes at 0x38). It builds an unused
  vector `(0, -box.y, 0, 1)` from slot 28 at 0x8 (a stripped debug use).
  The goal (0x18) is declared before the start (0x28). The entity flags
  are `m_oUnk84.IsSet(2/4/3)` in that order. The node test is
  `IsFlagged(8)`. The ground loop resets the goal to the position when it
  searches from the node. The jump and fly loops start with
  `vStart = vGoal = a_rvPosition`. The 4.0f range is `.sdata2`'s
  `lbl_801981C4` (declared only: it is outside this unit's data, and a
  definition in the file folds it to a pooled 4.0f). Both vectors are
  copy-initialised (`TVector4 vGoal = a_rvPosition;`): an assignment copies
  through an address register and shifts every register after it. Left:
  8 instructions, the frame only (0x80 vs 0x90); the original has a 16-byte
  slot at 0x38, right after `vStart`, that nothing touches. A
  `TVector4 vUnused;` there verifies, but it is a dummy, so it is not used.

## game/AAIPath (.rodata counted), game/AAIPathFinder (partly)

<!-- archive: L21085-L21089 -->
- AAIPathFinder: `TRenderName.h`/`TTextureFactory.h` after `<new>`, original
  order (one-piece splitunit), trailing -1.0f; `_vt.13AAIPathFinder` is 0x58
  and is followed by a second copy of `_vt.t15T2DynamicVector1ZP7AAINode`
  (0x80097F70). Still open: PathFindLocal_Imp (Unk7F1BFBC0 now matches;
  GetClosestReachableNode is a FRAMEGAP).

<!-- archive: L21090-L21106 -->
- AAIPathFinder `PathFindLocal_Imp` (514 of 510, pool now right through
  PathFindNetwork, so the three PathFindNetwork functions count):
  - Waypoints are cleared with the pointer loop and flagged with
    `AAIWaypointSetFlag` (bit 1 jump, bit 2 fly), as AAIWaypoint.h says.
  - The owner is read from `m_pUnk0C` at each use (no entity local).
  - After the switch: `if (IsBlocked(iResult) && a_eMoveKind == 0 && obstruction
    is a character with a motor)`; the squared XZ distance uses the local
    `vStart`; over 4.0f it re-probes `vGoal` directly, otherwise when
    `facing > 0 && our speed > 0.1 && (|our - their speed| < 0.2 || theirs >
    ours) || Unk7F1BE650(...)` it sets `vGoal = a_rvGoal` and re-probes.
  - `vApex` is declared before the delta, which is assigned from a
    temporary (slots 0x30, 0x40, temporary 0x50); PushBack goes through
    `static_cast<T2GenericDList &>` (not T2DList's template wrapper).
  - Left: every success path in the original jumps to one shared
    `li r3,1` (ours keeps one per `return 1`, so the cross-jump merges all
    PushBack tails into the last one; a `goto success` gives the shared
    block but pairs the tails the other way round).

<!-- archive: L21107-L21111 -->
- AAIPathFinder `GetClosestReachableNode` (8 off, parked): `vGoal` and
  `vStart` are copy-initialised from the position. The 8 are the frame: the
  original has an unused 16-byte slot after `vStart` (0x90 vs 0x80). An
  unused `TVector4` there matches but is not written (FRAMEGAP).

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

