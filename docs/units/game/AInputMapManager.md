# Unit notes: `game/AInputMapManager.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11620-L11627 -->
- `game/AInputMapManager.cpp` (was `game/Unk7F0289C8.cpp`) has its real source but stays NonMatching: 54 of the 63 functions fncmp compares verify ; all are written, none stubbed.
  The class is OpenBarnyard's `AInputMapManager` (0xFC bytes): a `T2Vector<AInputMap *, 20>`, the active map, three `T2Map`s (doodad -> name, doodad -> action, command -> `Command`) and a `TStack<AInputMap *, 20>` of pushed maps. The helpers are the real templates, not invented classes (no `TInputMapVector`, no raw byte storage for the maps, no typed node subclasses): every helper in the unit is an explicit specialisation of `T2Map`, `T2RedBlackTree`, `T2Vector`, `TStack` or `T2DynamicVector<TINT>`, declared at the top of the file and defined in the original's order.
  Shared changes: `include/toshi/TStack.h` is new; `T2Vector` gets `IsEmpty`/`PushBack`/`Back`/`PopBack`/`Begin`/`End` declarations and iterator operators; `T2DynamicVector` declares `Capacity`; `T2Map` gets `Find` (compares the key itself, no pair is built), `IsValid` and `T2Pair::GetSecond` (by value, as in OpenBarnyard); the tree's `Iterator` gets a default constructor that zeroes it; `AInputMap::CommandMap` gets inline `FindLast`/`FindNext`.
  `Unk7F02CE1C` is OpenBarnyard's `GetCommandLocalisedName` (returns the command's text pointer); `GetCommandCode`, `GetDoodadFromKey` and `Unk7F02CD4C` lose `const` (the original calls the maps' non-const `End`). AGoddardSaveState.h's stand-in labels follow the renames.
  The "Unknown" and "CUSTOM COMMAND" command entries use text code 0, not -1. `Command`'s default constructor leaves the code and flags uninitialised (the map's `Insert` doesn't zero them).
  The 9 that differ are the same length as the original or within one instruction, with register, stack-slot or store-order choices that differ: the constructor, `ReadControlsData`, `Unk7F02CD4C`, `GetCommandLocalisedName`, `GetCommandCode`, `GetDoodadFromKey`, `GetEventCommands`, and the name and command maps' `DeleteNodes`.
  The singleton keeps its `lbl_801956AC` label (`TSingleton<AInputMapManager>::ms_pSingleton __asm__("lbl_801956AC")`): many units read it under that name.
  The constructor sets the vector's count in its body. The original zeroes it with the member initialisers, which a zeroing `T2Vector` constructor (OpenBarnyard has one) reproduces, but that constructor un-matches `APropPlayerTeleport`'s constructor, whose original zeroes its vector's count once, late, in the body. Which container is which is still open.

## game/AInputMapManager

<!-- archive: L20843-L20850 -->
- Owns `.rodata` 0x80048330-0x80048778 (its `"bad_alloc"` to the next), `.bss`
  0x800E8CA4-0x800E8CD4 and `.sdata` 0x801956AC-0x801956B4; with them objdiff
  counts `InitCommandMap` and the rest (4,468 -> 20,936 bytes matched).
  `lbl_801956B0` is defined here (`"Data/Options/Controls_GC.ini"`), after the
  class registration and the singleton (else `_GLOBAL_.I/.D` take its name and
  the `.sdata` order flips); an unreferenced `"Controls"` follows its string
  (a `TSTRIPPED` stand-in).


## GetEventCommands (45 differ)

- The loop's command check compares `itCommand != m_oCommandMap.End()`
  directly; through `IsValid` the flag of the conditional `Command` copy is set
  before the `End()` call (66 differ).
- What is left, with the forms that reproduce it (none natural yet, see the
  attempts log): the doodad key of `FindLast` is a 4-byte slot the frame gets
  last (0x38) and the search reloads each time (a by-value `Doodad` parameter
  read as a `Mapping`); the `PushBack` argument is copied to 0x40 only after
  the `Size() < Capacity()` test (an rvalue at the `PushBack`); and an empty
  destructor on the tree iterator puts the cleanup flag in r8. With all three,
  13 instructions differ, all register choices in `FindLast`'s search.
