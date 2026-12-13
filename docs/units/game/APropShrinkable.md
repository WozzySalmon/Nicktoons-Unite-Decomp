# Unit notes: `game/APropShrinkable.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6669-L6704 -->
- `game/APropShrinkable.cpp` (was `game/Unk7F16B3A8.cpp`) has its real source
  but stays NonMatching: 17/21 functions verify; slot 34 (property loading) and
  slot 11 (shrinking animation) still differ in register allocation/scheduling.
  - The 0x190-byte class registers a runtime TClass under AWorldPropStatic.
    It holds a 0x30-byte TUnk7F059C10 at 0x110, the collision filter at
    0x140 (and a saved copy of the entity's filter at 0x144), a colour vector
    at 0x150, a state word at 0x160, two timers at 0x164/0x168, a scale
    vector at 0x170, and a flag at 0x180 and animation timer at 0x184. There
    is an 8-byte gap at 0x148 and a 4-byte gap at 0x16C.
  - Slot 34 reads the pooled "ShrukenModel" (the game's own spelling),
    "ShrinkTime" and the four scale properties, loads the model through the
    manager at lbl_80195870, and installs a camera-collision list. Slot 11
    runs a three-state grow/shrink animation using TMath::Min and a static
    TVector4 at 0x8012B420 that the static initialiser fills with 1.0f.
  - The constructor's scale vector starts at (0.5f, 0.5f, 0.5f, 1.0f):
    lbl_800897BC is 0.5f, not 1.0f. Matching needs a local
    `TVector4 *pScale = &m_vUnk170;` to make GCC emit the original's `addi`
    for that address; slot 33 needs a local `pFilter` to get the original's
    constant-load order. With a TSTRIPPED empty-string stand-in the `.rodata`
    has the original's byte layout from "bad_alloc" through the properties.
  - `ms_vUnk`'s `.bss` range is 0x8012B420-0x8012B430, immediately after the
    TClass: link_unit.py's suggested 0x8012B420 end would have cut it off.
  - Against the newest main, the shared declarations now come from main:
    slot 41 is TINT, TUnk801958E8::Unk7F062DA0 takes pointer arguments, and
    AModelInstance's +0x18 object is TUnk7F022F6C with `m_iUnk44` (the word
    read as the collision-set pointer here). TUnk80195870's fn_7F059F60 now
    has a `void *` first argument so both ACrystal's one-pointer call and
    this unit's (TString8 *, mesh) call compile; ProDG rejects two C++
    overloads carrying the same __asm__ name, and fn_7F059FB8 had to be added
    since this unit calls it. Only slot 42 had to be changed from main's
    `void` to `TINT` (ANTWorldEntity.h, ANTCharEntity.h): the original's
    fn_7F084674/fn_7F080404 return an int. All units still build.
  - `!(x ^ 1)` is needed in slots 41/42: `x != 1` compiles to a compare and
    branch instead of ProDG's xori/subfic/adde idiom. The float tests need
    `!(a >= b)` and TMath::Min to produce the original's `cror un,eq,gt/lt`
    with `bso` instead of plain bge/ble.

