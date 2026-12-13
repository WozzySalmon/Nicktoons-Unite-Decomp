# Unit notes: `game/AFloatHudElement.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L11489-L11581 -->
- `game/AFloatHudElement.cpp` (was `game/Unk7F018898.cpp`) has real source
  for the HUD elements in 0x7F018898-0x7F01C4FC but stays NonMatching: 54
  of its 60 functions verify. The unit holds `TUnk7F018898` (score labels,
  vtable `lbl_80046700`), `TUnk7F019BD4` (Calamitous's popup with the four
  villains' pictures and names, `lbl_80046810`), `TUnk801959B8` (the
  counter HUD, `lbl_80046928`), the two boss bars
  `TUnk7F01B184`/`TUnk7F01B398` and the registered `AFloatHudElement`
  (`lbl_80046C20`).
  - 2 functions are empty bodies with the original's size:
    `TUnk801959B8::Unk7F01AB70` (the colour fade; the original copies
    uninitialised registers around) and `AFloatHudElement::Unk7F01BE10`
    (0x5FC bytes: moves the shown numbers up, frees the expired ones and
    inserts the visible ones into the array at 0x650 by a binary search on
    the distance).
  - `AFloatHudElement` layout: the font at 0x18 ("Speechfont_10pt"), 64
    `AFloatHudItem`s at 0x1C (0x18 bytes: a `TGUIColour` at 8, the text at
    0xC, the screen position as two shorts at 0x10, the squared distance at
    0x14), two `TArray<AFloatHudItem *>` at 0x61C/0x650 with their own
    counts at 0x62C/0x660, and two `TNodeList<AFloatHudEntry>`s at 0x630
    (shown) and 0x640 (free). An `AFloatHudEntry` (0x38 bytes) is an item
    with its list node at 0x18, a position at 0x24 and two floats.
    `OnAttach` needs `TArray::SetNumElements(64)` (new, made-up name: grow
    to exactly the size, then set the count) and `InsertHead`; the font's
    pool is read into a local before the `FindFont` expression (else the
    singleton loads first). `Unk7F01BB5C` moves every shown entry to the
    free list with `RemoveHead`/`InsertTail`.
  - Near miss: `AFloatHudElement::Unk7F01BC98` (93 vs 94: the original
    copies `this` back into r3 for the `Unk7F01BE10` call; a cast data
    pointer, an inline getter, a reference to the array and early returns
    all failed). The merge loop needs the two candidates in locals.
  - The bars' constructors verify with file-local inline setters taking the
    `TUnk24` record and the rectangle by value (`SetRecord`, `SetRect`):
    the original copies the record twice before `fn_7F018998` and the
    rectangle once before storing it at 0xA8 (it inlined `TUnk7F016E88`'s
    slots 14 and 17 there).
  - `TUnk801959B8` (the counter HUD, made of a frame `m_pUnk1C`, a
    background `m_pUnk20`, the "TickBit" icon `m_pUnk24` and the count text
    and its shadow `m_pUnk28`/`m_pUnk2C`): the 0x28-byte look at 0x30 is a
    struct with an inline constructor (`TextStyle`; the original stores its
    members through `this + 0x30`), the count's text buffer is the 0x40
    `TWCHAR`s at 0x64 (`fn_7F0124B0` takes a `const PPropertyValue &`, so the
    temporary is built in place), 0xE8 is a `TVector2`. `Unk7F01AD98` takes
    the text (symbol renamed to `...PCUs`). The huddata block at
    `TUnk8019565C+0x24` is the counter's (`TUnk8019565C24`), and 0x14/0x18
    are Crocker's and Calamitous's blocks.
  - `T2GUITransform` got OpenBarnyard's `SetTranslation(x, y)` and a
    `GetTranslation(TVector2 &)` out-parameter form: both keep the
    transform's address in a register, as the counter HUD's code does (a
    returned reference is folded away).
  - Near misses: `TUnk801959B8`'s constructor (store scheduling), `Update`
    (5: load order in one branch) and `Unk7F01AEE8` (5: the singleton test's
    registers).
  - `TUnk7F018898` (all verify except `OnDetach`): its two arrays at 0x24
    and 0x38 are `TArray`s (grow size 10; the destructor body is empty, the
    members free their data). 0x24 holds the pictures (`TUnk7F20E260 *`,
    made by `Unk7F0192B0`), 0x38 holds `TextPair`s (a text box and its
    shadow, made by `Unk7F019610`, whose second parameter is a
    `T2GUIFont *`: symbol renamed to `...PCUsP9T2GUIFontiiii`). 0x20 points
    at the picture shown and 0x34 at the pair shown; 0x74/0x78 are their
    indices. The record at 0x4C (`Record`) is what `fn_7F018998` copies in.
  - `TArray::Push` stores through `operator[]` after the count has grown
    (`TINT iIndex = m_iNumElements; m_iNumElements++; (*this)[iIndex] = ...`);
    the old `m_pData[m_iNumElements++] = ...` put the element load first.
    `TArray::Iterator::operator->` returns TNULL past the end (index -1), as
    `OnDetach`'s second loop shows.
  - `OnDetach` (NonMatching, 241 vs 254 instructions): the original builds
    the `Begin()` iterator in a temporary and copies it, and copies each
    `End()` before comparing; ours constructs in place.
  - `TUnk7F019BD4::Unk7F019ED0` (1 instruction): the original tests
    `== -1`, then `< -1` on the same compare, then `> 3`; ours gives `ble`
    for the middle test, and `&&` forms fold into an unsigned compare.
  - `TUnk7F019BD4`'s constructor passes its `TUnk24` record to
    `fn_7F018998` while it is still all zero and only fills it in after
    (dead stores), so `OnAttach` makes nothing and the two loops make the
    four pictures and texts. Its zero stores come out last-first: the
    source order gives the original's store order. Each loop needs its own
    counter. In `Update`, Calamitous's character 1 and 3 swap places.
  - The placeholder `include/game/TUnk7F20DA24.h` (an unused byte layout
    that clashed with the real class in `TUnk7F219FDC.h`) was removed;
    `ASandy.cpp` now reaches the popup picture's colour through the real
    `TUnk7F20E260` members (one load, as in the original).
  - `fn_7F018998` and `fn_7F019BCC` (slot 13, which returns the word at
    0x18) are also called on `TUnk7F017890` and `TUnk7F016E88` objects,
    whose headers declare them with those labels, so they keep the labels
    here too. `fn_7F019B70` (`TUnk7F01C4FC`'s) is the same.
  - `TUnk7F019BD4`'s and both bars' constructors pass their caller's r4
    straight to the parent constructor, so they take a pointer argument
    (the bars' is the boss, as AFleabotBoss's call shows).
    `include/game/TUnk7F01B398.h` now holds the real bar class.
  - `TUnk801959B8`'s word at 0x38 is the `TUnk7F2AECAC` record pointer
    (`fn_7F01AEE8` stores `fn_7F1C5104`'s result there).
  - `TUnk80195DE0` moved from AApplication.cpp to its own header: the
    counter HUD reaches the root GUI element through its 0x4.

## AFloatHudElement: Unk7F01BE10 (near-miss, 375 of 383)

<!-- archive: L17660-L17687 -->
Written: counts the shown numbers' time down (moving finished ones from
m_oShown to the head of m_oFree), raises them by their speed, and puts the
ones within the fog distance (TUnk7F055728::m_fUnk14 squared) and in front
of the camera into m_oVector650, nearest first, keeping 64 (a full array
drops its last entry when the new one is nearer). m_oVector650 is now a
`TSortedArray<AFloatHudEntry *, AFloatHudEntrySort>` (name made up, in
game/AFloatHudElement.h): T2SortedVector's binary search on a TArray, with
its own iterator whose copy constructor copies member by member (giving
TArray::Iterator that copy constructor makes six near-misses elsewhere
shorter: AGUITextureFactory, LexerT IfDef, PPropertyWriter::Put,
TGUIActionMap, TGUIScreen, TUnk7F018898::OnDetach). The comparator is
`-(d < -1e-6 ? -1 : d > 1e-6)` with `d = second - first`, written with
`!(d >= -1e-6f)` to get the `cror un,eq,gt`. Its insert copies the front
part forward with a loop counter shared by all three loops (a fresh `for`
counter gives `mtctr/bdnz` instead of `subic./bne`) and adds the count in
both branches.
Copies of the camera rows and the entry position must come from by-value
returns (GetRow3, AFloatHudEntry::GetPosition): a copy-initialisation from
a reference stores through the local's address. The subtraction from the
camera position is written per component (operator-= takes the camera
vector's address).
Left: the original zeroes a 16-byte local at 0x10 that is never read (the
stores are those of TArray's default constructor; an unused TArray gives
them but adds a destructor) and starts its locals 0x18 bytes later; in the
found branch of the search it also keeps the result's array pointer store,
and reads the insert index through a pointer.

## game/ACamera — TUnk7F01DBCC (overlay-shadow HUD) scroll helpers (5 verified)

<!-- archive: L18139-L18145 -->
- `TUnk7F01D9B8`/`TUnk7F01F154` constructors (verified): the record and the rectangle
  go through the by-value `SetRecord`/`SetRect` inline setters (the double copies),
  now shared in `include/game/TUnk7F016E88.h` (moved from game/AFloatHudElement.cpp).
  `TUnk7F01D5E0` constructor (verified): `m_oTransform.Scale(...)` (a local
  `T2GUITransform` and `PreMultiply`), `MakeColour(r, g, b, 0xFF)` for the colour,
  `SetTranslation(x, y)`; the new element's two words are written through the local
  pointer from `new`, in the order `m_iUnk2C`, `m_iUnk30` (scheduled the other way).

## AFloatHudElement, ABarHudElement, AShieldBob, AGoddardSaveState: split by "bad_alloc"

<!-- archive: L20315-L20323 -->
- `AFloatHudElement.cpp` was six source files (six "bad_alloc" blocks,
  0x80046690-0x80046CA0): TUnk7F018898.cpp, TUnk7F019BD4.cpp,
  TUnk801959B8.cpp, TUnk7F01B184.cpp, TUnk7F01B398.cpp and
  AFloatHudElement.cpp. Each needs `toshi/TRenderName.h` right after `<new>`
  (`""` then the 8-aligned "[ERROR]"). All five helper files' `.rodata`
  matches; TUnk7F019BD4 links. Its `Update` writes `m_fUnkC4 =
  (TFLOAT)m_iUnkD8` before the two `0.0f` stores: the same code, but the
  int-to-float double then comes before `0.0f` in the pool, as in the
  original. `fn_7F019B70` (TUnk7F01C4FC) is in TUnk7F018898.cpp.

<!-- archive: L20324-L20328 -->
- `ABarHudElement.cpp`: TUnk7F015BD8.cpp and TUnk7F015E8C.cpp link. Their
  `.rodata` has constants of removed functions (`""`, -5.0f, 1.0f, 0.0f; and
  "Jimmy", "Timmy", "Bob", "Danny", 1.0f, 0.0f, 2.0f) supplied by TSTRIPPED
  stand-ins defined in each `.cpp`. In a header they come out after the
  vtable, the original has them before it.

<!-- archive: L20329-L20330 -->
- `AShieldBob.cpp`: TUnk7F1F0768.cpp and TUnk7F1F0CBC.cpp link; their zero
  word after "bad_alloc" is `AShieldDanny.h`'s stripped `""`.

<!-- archive: L20331-L20335 -->
- `AGoddardSaveState.cpp`: TUnk7F1D7108.cpp links. The zero word after
  "bad_alloc" in it, AGoddardSaveState.cpp and AGoddardSlotSelect.cpp is
  `TUnk7F20EFA4.h`'s `L""`; `AGoddardSlotSelect.h`'s `""` stand-in was
  removed (two zero words pushed the vtable 8 bytes down).

## Inline getter sweep (+1108)

<!-- archive: L21730-L21732 -->
- Rejected by hand: AFloatHudElement's `GetPosition()` returns a TVector3
  copy, so `GetPosition().y += ...` dropped the write and only looked better.

