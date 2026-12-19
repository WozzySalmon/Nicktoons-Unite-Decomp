# Unit notes: `game/TGUIWidget.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F06FAC0.cpp (0x7F06FAC0-0x7F07496C): TUnk80195960, the camera controller (NonMatching)

<!-- archive: L12159-L12219 -->
- `game/TGUIWidget.cpp` (was `game/Unk7F26D928.cpp`, a generated class stub) has
  its real source but stays NonMatching: 117 of 136 functions verify under
  `tools/fncmp.py --all` (3 more are UNVERIFIED only because a call target or
  the freelist label has no name yet; objdiff reports 113/136 functions
  matched). The unit is `TGUIWidgetInfo` (its description, 0x48 bytes), the
  base widget `TGUIWidget` (OpenBarnyard's `TGUI/TGUIWidget.cpp`, same layout
  and virtuals), the free-list class `TGUIWidgetAction` and the property spec
  `TGUIStateVarSpec` (vtable `lbl_800ABB88`).
  - Layout: `TGUIWidget` is `TGUIDeserialisable` + `TNodeList<TGUIWidget>::TNode`
    at 0x4 (list, next, prev) with two 0xC emitters at 0x10 and 0x1C, style at
    0x28, parameter count (byte) 0x2C, parameters 0x30, component caches 0x34,
    layout manager 0x38, parent 0x3C, the children list at 0x40 (the root node
    is seen as a widget at 0x3C), state slaves 0x50, actions 0x58, name 0x60,
    x/y 0x64/0x66, a float at 0x68, width/height 0x6C/0x6E, size modes 0x70/0x74,
    place mode 0x78, animsync 0x7C, alpha 0x80, "validated" 0x84, layout-valid
    0x8C, a flag 0x90 (`Unknown_0x40`), state 0x94. `TGUIWidgetInfo` starts with
    a `TNodeList<TGUIWidgetInfo>::TNode` (name at 0xC, label 0x10, class 0x14,
    component names array 0x18, state variables array 0x28, property sets 0x38
    and 0x3C, input actions 0x40, concrete 0x44). The earlier header had the
    strings at 0x0, which only worked for one reader.
  - `fn_7F276380` is the non-pure `GetWidgetInfo` (returns `lbl_8012E28C`, the
    unit's own `TGUIWidgetInfo`); all 43 vtable slots now match the original's
    table (`lbl_800ABBC0`) slot for slot.
  - Slot names from OpenBarnyard: `Unknown_0x40` (`fn_7F271FAC`),
    `NotifySlaveStateChanged` (27412C), `OnButtonHit` (2742C0),
    `OnPointerEnter/Exit` (274370/27439C), `OnPaint` (274650),
    `DeserialiseState/Parameters/Children` and `SerialiseState/Parameters/Children`
    (the six slots after `Layout`). `TGUIScreen.cpp` called slot 274650 without
    its argument; it now passes the display context (compile fix only).
  - `RecurseTree` takes plain function pointers (`fn(widget, userdata)`), not
    member pointers: the order is pre, post, filter, user data. The window's
    state-slave callback became a static function of the widget for that.
  - `fn_7F275084` is `Get_name_property`, not `TGUIWidgetInfo::GetPropertyInfo`:
    that function is `fn_7F26E3FC` (a binary search with a stack key spec).
  - The two ancestor stacks (`lbl_8012E2D8`, `lbl_8012E35C`) are 32-entry
    `TUnk8012DFF4` objects with three accessors emitted here (`fn_7F276134`
    size, `fn_7F27613C` indexed from the top, `fn_7F276164` top); the stack
    helpers `Unk7F268580/85A4/85B4` are the screen's.
  - The direction names are an array of six `TPString8 *` (`lbl_8012E3E0`)
    filled at start-up; the pooled strings themselves (`lbl_8019752C` and
    the other `sbss` names) belong to `Unk7F2847A4`'s table.
  - Matched by evaluation order: `GetTPString16Pool()->m_pAllocator->Malloc(len)`
    evaluates the pool before the string argument (a local reference to the
    string, taken earlier, moves the call order); `SerialiseChildren` reads the
    child pointer into a local before `new PProperties`; the booleans
    `IsEnabled()`/`IsVisible()` must go through a shared `IsState(mask)` inline
    to keep the original's materialised `li 1 / li 0` chain.
  - The four GUI array helpers (`NewGUIArray`/`DeleteGUIArray` for
    `PPropertyValue` and `TGUIComponentCache`, pile or heap) and the five
    `TGUIStateVarSpec` virtuals are renamed in `symbols.txt`: they match.
  - Still differing: `AddStateVars` (and `DeclareStateVar`, which inlines the same
    insertion) differ in how the original builds its `TArray::Iterator` copies on the
    stack; `~TGUIWidgetInfo` calls `TArray<TGUIStateVarInfo>::~TArray` out of
    line (`fn_7F2762DC`) where ProDG inlines it for us; `Clear` differs in the
    temporary `TPString8` addressing; `InitialiseClass` is 241 instructions short
    (ten inlined `AddPropertySpec`s keep more iterator temporaries in the
    original); `DeinitialiseClass`, `Deserialise` (4 instructions), `DeserialiseChildren`,
    `Serialise`, `GetPropertyCount`, `OnButtonPress`, `Paint` (the colour local
    stays in a register for us), `AddAction` and the static initialiser differ in
    register choices and store order only.


## Linking blocker (all functions verify)

Every function verifies since TPString8 holds a TRef. The unit doesn't link
because of the direction-name array (`lbl_8012E3E0`, 6 pointers):

- In the original it sits in this unit's `.bss` after the two ancestor
  stacks, and the static initialiser fills it with `stw`/`stwu` stores of the
  six pooled-string addresses (`li rX, lbl@sda21`). The unit has no `.sbss`.
- Here it is a class static defined without an initialiser, so a common
  symbol the linker places elsewhere, and the filling is the constructor of
  an empty `s_oDirectionNamesInit` object, which takes 4 bytes of `.sbss`.
- A file-scope struct holding the array, filled by its own constructor,
  gets the layout right but the stores differ (39 instructions: GCC adds
  `this`). Writing through the object's name in the constructor matches,
  but no one would write that.
- A plain aggregate initializer (`= { &s_strNorth, ... }`) is constant
  data in `.data`. GCC 2.95 makes it runtime code (with this exact
  `stw`/`stwu` shape, into `.bss`) only when an element isn't a constant,
  for example a reference: `static TPString8 &r = lbl;` then loads `r`
  with `lwz`, not the original's `li`. The original's non-constant
  element, with a constant address, is still unknown.
