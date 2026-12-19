# Unit notes: `game/TGUIActionMap.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7270-L7276 -->
- `game/TGUIActionMap.cpp` (was `game/Unk7F25E5D8.cpp`) has its real source but
  stays NonMatching: `TGUIActionMap` maps doodads to a bit mask of GUI actions
  and a table of 32 labels (OpenBarnyard `TGUI/TGUIActionMap.h`). This game
  leaves the labels uninitialised, stores a `TArray<Mapping>(10, 0)` at +4 and
  finds the highest set action bit in `GetActionLabel` (as in OpenBarnyard). The constructor's three remaining store-order differences
  and the out-of-line `FindMapping`/`AddActionMapping` are still unmatched;
  `AddActionMapping` now uses `TArray::InsertBefore` as OpenBarnyard does.

<!-- archive: L7277-L7283 -->
- The first thirteen functions of the unit (0x7F25E5D8 to 0x7F25F2C8) are
  OPCODE's AABB-tree code (`OPC_AABBTree.cpp` / `OPC_TreeBuilders.cpp` in
  OpenBarnyard's vendor source). OPCODE is third-party, so those functions and
  their helper classes are deliberately not decompiled here: they were removed
  from the source/headers, their `fn_` names were restored in symbols.txt, and
  only the TClass registration and TGUIActionMap's own functions are in the
  source. The build links the OPCODE code as the original's bytes.

<!-- archive: L7284-L7287 -->
- The unit is linked NonMatching, with no rodata/bss ranges: its vtable, name
  string and TClass object still come from the original binary. `fncmp --all`
  pairs the missing OPCODE functions with the constructor, so only the explicit
  pairs for TGUIActionMap's own functions are meaningful.

