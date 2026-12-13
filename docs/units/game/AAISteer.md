# Unit notes: `game/AAISteer.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11628-L11635 -->
- `game/AAISteer.cpp` (was `game/Unk7F1B4744.cpp`) is decompiled afresh from OpenToshi's `PathFinding/AAISteer.cpp`. NonMatching: 19 functions written, 30 not yet (they keep their `fn_` names). Of the 19: 13 VERIFIED, the constructor and destructor UNVERIFIED (only their vtable labels, `lbl_80097528` and `lbl_80096458`, aren't named), `ProbeYaw` differs in one branch's sense (2 instructions) and `AddNPCConstraint` in two places (see below).
  Not written: the AI node (`fn_7F1B4744`..`fn_7F1B4A70`) and its link vector (`fn_7F1B4ACC`..`fn_7F1B4CA0`), `AAINodeHash` (`fn_7F1B4D10`..`fn_7F1B5220`), the "testpatch" test game state (`fn_7F1B55FC`..`fn_7F1B5CA0`), and AAISteer's `AttemptSteer`, `AdjustSuggestions`, `AddMoveConstraints` and the stack's `Size`/`operator[]` (only those two use them).
  New headers: `game/AAIMoveSolver.h` (OpenToshi's solver; two constraint lists of 0x18-byte `Constraint`s, whose constructor sets the arc in its body) and `game/AStack.h` (OpenToshi's stack, top -1 when empty, no constructor: AAISteer's constructor calls `Reset`). `game/AAISteer.h` is the real class (0xE0 bytes).
  Renames in the solver's unit (`game/AAIMoveSolver.cpp`), shown by AAISteer's code: `AAIMoveSolver`'s constructor and destructor, and the constraint vector's `Clear` and `PushBack`.
  `AAIMoveProbe::m_pUnk20` is the obstruction's collision object (`TUnk7F068444`: owner at 0x34, owner kind at 0x3C), not an entity; `AAIPathFinder` now reads the entity through the owner, as its original does (its far-off `PathFindLocal_Imp` moves from 410 to 415 of 510 instructions; nothing it verified changed). The probe also gets the obstruction normal at 0x30.
  `AddNPCConstraint`: the original converts the owner to the entity without a null check, which ProDG only does for `this` in an inline member (no such helper is known), and it builds the vector to the blocker with stores interleaved with the loads.
  Main's `AAISteer.h` had slot 8 as `fn_7F1B6D94`; the vtable shows slot 8 is `fn_7F1B6D78` (OpenToshi's `ResetComponent`), and `fn_7F1B6D94` is the empty `RenderConstraints`.

## Unk7F037D6C.cpp: the animated picture and the menu element base

<!-- archive: L15097-L15112 -->
- `game/AAISteer.cpp`: AAINode, AAILink (`SetStale` is only the set branch;
  `IsStaleImp` tests the flag itself) and AAINodeHash are written; all but
  `AAINodeHash::Hash` (9 words off, register and add order) verify. NU's
  hash is OpenToshi's shifted by the singleton word (free list 0x4, buckets
  `[64][64]` 0x8, offsets 0x4008, results 0x4020). Compare forms that match:
  GetX/GetY `if (!(fX >= 0.0f)) return TINT(fX - 1.0f);`, the clamps are
  `TMath::Max(f, 0.0f)` (the stack temporaries are the by-reference 0.0f),
  the range test is `if (fDistSq > fRangeSq) continue;`, and AddFreeRefs
  counts up (`for (i = 0; i < 1024; i++)`, so the null constant gets its
  register before the counter). The destructor uses `T2SList::DeleteAll`.
  VicinityHashCompare declares its two iterators before the loops (the
  original zeroes them there), which needed a default `T2SList::Iterator`
  constructor. The vector templates for `AAILink *` (Clear, Find, PushBack,
  Erase, the destructor) are emitted here. The test game state at
  0x7F1B55FC..0x7F1B5CA0 (vtable lbl_80097378, AGameState's GetClass) has
  no constructor left in the game.

<!-- archive: L15113-L15120 -->
- AAISteer's AStack members other than Reset are defined outside the class
  (the original calls `Size`, `operator[]`, `IsFull`, `Push` out of line;
  the constructor's `-1` store comes after the body's, so Reset stays inline
  there although AttemptSteer calls its copy). AdjustSuggestions and
  AddMoveConstraints are written but NonMatching (see their comments): both
  probe loops of AddMoveConstraints are `while (!(fProbed >= 180.0f) &&
  !bFound)` with bFound reset before each; the static arc is initialised at
  run time from the int 30, and the frame has an unused 16-byte slot.

<!-- archive: L15121-L15129 -->
- AAISteer: AttemptSteer is written, 5 words off (only the flags store, see
  its comment). AStack's constructor is inline (`: m_iTop(-1)`) and the
  other members are out of line; AAISteer's constructor sets the blocker
  fields in its initialiser list, so the stack's `-1` store comes after them.
  The blocker-side test keeps `vCross` in an inner block; the solved goal is
  one expression (`GetTranslation() + YawToDirection(...) * fDistance`). The
  sdata floats lbl_80195CAC/CB0 (1.414) and CB4 (0.1) are statics, used
  through their labels. AIMoveGoal_t is now 0x2C bytes of members aligned
  to 16 (was a trailing `m_aUnk2C[4]`).

## APropInteractable (game/Unk7F1617F0.cpp): statics, debris spawner, two more matches

<!-- archive: L16932-L16939 -->
- `game/AAISteer.cpp`: the debug state before AAISteer is
  `ANetworkEditState` (the name is a string in its file's `.rodata`, next
  to `"data/testpatch.ttl"`): an `AGameState` with no constructor or TClass,
  like `AModelViewState`, whose code it follows. It loads the `testpatch`
  model and gives it a collision object, set and list (0x58-0x64).
  Destructor, OnInsertion, OnRemoval, OnActivate, OnDeactivate and
  ProcessInput (returns TFALSE) match; OnUpdate (`fn_7F1B562C`) only swaps
  the saved registers holding `&fDistance` and `&oHits`.

## game/AAISteer split into AAINode, AAINodeHash, ANetworkEditState, AAISteer

<!-- archive: L21245-L21251 -->
- Four source files (`"bad_alloc"` blocks 549, 551, 553, 554). AAINode
  (0x7F1B4744-0x7F1B4D10: AAINode, AAILink's two methods and the
  `T2DynamicVector<AAILink *>` instances) links: its block holds only
  `"bad_alloc"` and `_vt.t15T2DynamicVector1ZP7AAILink` (named). Blocks 550
  and 552 (only `"bad_alloc"`) belong to files with no code: giving AAILink's
  methods their own piece with block 550 left the vector instances
  unwritten (nothing there uses them).

<!-- archive: L21252-L21257 -->
- AAISteer: `TRenderName.h`/`TTextureFactory.h`, trailing -1.0f stand-in,
  `_vt.8AAISteer` and a second copy of
  `_vt.t15T2DynamicVector1ZQ213AAIMoveSolver10Constraint` (0x80097588; the
  first, 0x80096458, now has the same name, so AAIMoveSolver's references
  pair too). `.rodata` matches; AdjustSuggestions and AddMoveConstraints
  still differ.

