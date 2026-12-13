# Unit notes: `game/AAIMoveSolver.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11628-L11635 -->
- `game/AAISteer.cpp` (was `game/Unk7F1B4744.cpp`) is decompiled afresh from OpenToshi's `PathFinding/AAISteer.cpp`. NonMatching: 19 functions written, 30 not yet (they keep their `fn_` names). Of the 19: 13 VERIFIED, the constructor and destructor UNVERIFIED (only their vtable labels, `lbl_80097528` and `lbl_80096458`, aren't named), `ProbeYaw` differs in one branch's sense (2 instructions) and `AddNPCConstraint` in two places (see below).
  Not written: the AI node (`fn_7F1B4744`..`fn_7F1B4A70`) and its link vector (`fn_7F1B4ACC`..`fn_7F1B4CA0`), `AAINodeHash` (`fn_7F1B4D10`..`fn_7F1B5220`), the "testpatch" test game state (`fn_7F1B55FC`..`fn_7F1B5CA0`), and AAISteer's `AttemptSteer`, `AdjustSuggestions`, `AddMoveConstraints` and the stack's `Size`/`operator[]` (only those two use them).
  New headers: `game/AAIMoveSolver.h` (OpenToshi's solver; two constraint lists of 0x18-byte `Constraint`s, whose constructor sets the arc in its body) and `game/AStack.h` (OpenToshi's stack, top -1 when empty, no constructor: AAISteer's constructor calls `Reset`). `game/AAISteer.h` is the real class (0xE0 bytes).
  Renames in the solver's unit (`game/AAIMoveSolver.cpp`), shown by AAISteer's code: `AAIMoveSolver`'s constructor and destructor, and the constraint vector's `Clear` and `PushBack`.
  `AAIMoveProbe::m_pUnk20` is the obstruction's collision object (`TUnk7F068444`: owner at 0x34, owner kind at 0x3C), not an entity; `AAIPathFinder` now reads the entity through the owner, as its original does (its far-off `PathFindLocal_Imp` moves from 410 to 415 of 510 instructions; nothing it verified changed). The probe also gets the obstruction normal at 0x30.
  `AddNPCConstraint`: the original converts the owner to the entity without a null check, which ProDG only does for `this` in an inline member (no such helper is known), and it builds the vector to the blocker with stores interleaved with the loads.
  Main's `AAISteer.h` had slot 8 as `fn_7F1B6D94`; the vtable shows slot 8 is `fn_7F1B6D78` (OpenToshi's `ResetComponent`), and `fn_7F1B6D94` is the empty `RenderConstraints`.

<!-- archive: L11636-L11636 -->
- `game/AAIMoveSolver.cpp` is split off the front of the old `game/Unk7F1AD1B8.cpp` (0x7F1AD1B8-0x7F1ADB7C); the rest is `game/AAINetworkCreationState.cpp` (0x7F1ADB7C-0x7F1B4744). The original's `_GLOBAL_.I/.D` are named after `GetClass__C23AAINetworkCreationState`, so the solver was a separate source file: with both in one file, GCC names them after the solver's constructor. Both units stay NonMatching. The solver is OpenToshi's (de Blob's `PathFinding/AAIMoveSolver.cpp`): 13 of its 16 functions verify; the constructor, the destructor and the constraint vector's out-of-line virtual destructor are UNVERIFIED only because the vector's vtable label (`lbl_80096458`) has no name. `Solve` differs (265 vs 267 instructions): register allocation in the bucket loop and where the loop's float constants are loaded.

