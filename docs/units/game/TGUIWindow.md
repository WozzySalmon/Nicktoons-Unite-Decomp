# Unit notes: `game/TGUIWindow.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8638-L8643 -->
- `game/TGUIWindow.cpp` (was `game/Unk7F276650.cpp`) has its real source but
  stays NonMatching: 17 of 29 functions verify, 2 are UNVERIFIED only because
  `_GLOBAL_.I/.D.GetClass__C10TGUIWindow` can't be checked until the unit is
  linked. The rest differ in register allocation / temporary placement (the
  large property-list, focus-map and serialise functions) and in the
  `GetAutoFocus` branch order.

<!-- archive: L8644-L8649 -->
- The class is the abstract focus/state-slave window of OpenBarnyard's
  `TGUI/TGUIWindow.cpp`: it registers a `default_focus` property, a widget
  description with `background`/`border` components, and reads/writes the
  `focusmap` and `stateslaves` property blocks. Its 0x98-byte parent is
  TGUIWidget, with the state-slave list at 0x50, the name at 0x60 and 43
  virtual slots; this class adds `GetAutoFocus` as slot 44.

<!-- archive: L8650-L8653 -->
- A class's `operator delete` declared with the original's name
  (`fn_7F265368`) makes ProDG emit the deleting destructor's `flag & 1` free
  in a virtual destructor that is otherwise implicit; the empty destructor
  then matches exactly, including the parent destructor's flag 0.

<!-- archive: L8654-L8658 -->
- `__asm__` on a virtual or non-virtual destructor breaks ProDG's destructor
  calls. `fn_7F26E9B0` and `fn_7F26E01C` had to be renamed with
  `tools/rename.py` to `_._10TGUIWidget` and `_._14TGUIWidgetInfo` so the
  plain declarations could be used. `fn_7F265D40` is the full
  TGUIPropertySpecSimple constructor, not `Clone` as the stub named it.

<!-- archive: L8659-L8662 -->
- `focusmap`, `neighbour`, `default_focus` and `stateslaves` are four
  `TPString8Static` objects (0xC each) after the widget description; the
  focus map elements need an empty destructor for GCC to emit the original's
  backwards destroy loop in the destructor.

<!-- archive: L8663-L8666 -->
- The original's `DestroyPropertySets` deletes the specs through the
  unordered set only, then frees both arrays; an inline definition in
  `TGUIDeserialisable.h` reproduces that (still 11 instructions short of a
  match in this unit's DeinitialiseClass).

<!-- archive: L8667-L8672 -->
- The RecurseTree callback and CanFocus are non-static members of TGUIWidget
  (called on the widget), not static functions taking a widget pointer; the
  unused clone_stateslaves_callback stand-in was removed. The class-specific
  `operator delete` is also declared non-static (ProDG still emits the deleting
  destructor's `flag & 1` call with r3 = this), so TGUIWindow.h has no static
  function taking an object pointer.

<!-- archive: L8673-L8683 -->
- This unit uses main's declarations: `TGUIWidget`'s slot 11 signature was
  changed from `Unk7F082B5C(TFLOAT)` to `GetPropertyInfoOrderedSet()` because
  this unit's vtable slot 11 is `fn_7F26D94C`; slot 12 is main's
  `void *GetWidgetInfo()`, so the override and its callers cast the pointer to
  `TGUIWidgetInfo *`. `TGUIWidgetInfo` is now the struct in main's
  `TGUIWidget.h` (extended at its real offsets),
  `include/toshi/TGUIWidgetInfo.h` was removed, `TGUIScreen` gained `ms_oClass`,
  and `PPropertyReader.h` gained the parent-taking PProperties constructor and
  `Sort()`. `m_pActionListHead` stays at 0x58; the state-slave list fills
  0x50..0x57. `fn_7F2794F4` was renamed to `GetWidgetInfo__10TGUIWindow` for the
  new signature.

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19535-L19542 -->
- TGUIWindow `DeinitialiseClass` verifies with the set clean-up written out
  in the function (on `ms_oPropertySet` directly) instead of the shared
  `DestroyPropertySets(PropertySet *&, PropertySet *&)` inline: through the
  reference parameters GCC keeps no pointer to the iterator. The two
  pointers are cleared set first, then the ordered set (the stores come out
  reversed). The inline now has the same body, which brings TGUIScreen's
  and TGUIWidget's `DeinitialiseClass` to about 93%; TGUIStyle's differs
  more.

<!-- archive: L19543-L19545 -->
- TGUIWindow `SerialiseFocusMap` reads the entry's widget, direction and
  neighbour into locals (212 vs 214: the original loads all three fields
  and then copies the widget pointer into a second register).

<!-- archive: L19546-L19549 -->
- The three icon lookups in `Unk7F202744.cpp` (`fn_7F20992C`,
  `fn_7F209A9C`, `fn_7F209C0C`) compare `it.Index() != itEnd.Index()`. They
  are still 94 vs 92: the original keeps the key's address in r4 for the
  inlined binary search (as `TUnk80195D08::Unk7F1C5104` does).

<!-- archive: L19729-L19734 -->
- TGUIWindow: `GetAutoFocus` and `Serialise` verify. `GetAutoFocus` has all
  four `FindFocusNeighbour` tries (south, north, east, west) inside the
  `if (m_pDefaultFocus)` block. `Serialise` keeps the new state-slaves
  `PProperties` in a local (`pStateSlaves`) besides the callback data, and
  ends `if (!pStateSlaves->GetProperties().IsEmpty()) { Sort; AddProperty }
  else delete pStateSlaves; return TTRUE;`.

<!-- archive: L19735-L19739 -->
- `TArray::Iterator::operator->` is `if (m_iIndex < 0) return TNULL; return
  &m_poArray->m_pData[m_iIndex];` (the `?:` form puts the null branch on the
  other side). No function got worse; AFloatHudElement `OnDetach` 77% ->
  90%, AAbilityPod `Unk7F11FFF4` 94% -> 97%, the three Unk7F202744 icon
  lookups 90% -> 94%, TGUIWindow `GetFocusNeighbour` 86% -> 90%.

<!-- archive: L19740-L19747 -->
- `TArray` gained `Erase(const Iterator &)` (moves the later elements down
  by assignment, then `m_iNumElements--`) and `Iterator::operator--` (stops
  at -1). TGUIWindow `NotifyDescendantRemoval` (53% -> 86%) walks the focus
  map with named `Begin()`/`End()` iterators and, for an entry naming the
  widget (`it->m_pWidget == a_pWidget || it->m_pNeighbour == a_pWidget`),
  does `FocusMap::Iterator itPrev = it; --itPrev; m_aFocusMap.Erase(it);
  it = itPrev;`. Left: the original copies an entry as three plain words
  (ours goes through `FocusKey`'s assignment) and saves two fewer registers.

<!-- archive: L19748-L19757 -->
- Sorted-array lookups that still miss (Unk7F202744 `fn_7F20992C`/`9A9C`/
  `9C0C`, Unk7F1C27E4 `fn_7F1C5104`/`5268`): the original passes the key to
  the inlined `Find` in a register (`addi r4, r1, key`; the loop reads the
  key through it), where this source's key is read at a fixed stack offset.
  TGUIWindow's `GetFocusNeighbour` gets the register because its key is
  built through a constructor (`this` in a register). For the icon lookups
  the original's frame also has the end iterator first (0x8), a second
  iterator at 0x10 and the key at 0x18; declaring `itEnd` before the key
  reproduces that layout but scores lower (90% vs 94%) without the register.

<!-- archive: L19758-L19763 -->
- Unk7F202744 `TUnk80195DE0::Unk7F20992C`: building the key as a temporary
  (`Find(TUnk80195DE0Icon(a_iKey))`, int constructor) gives the original's
  `addi r4,r1,..` key register (94.34% -> 94.39%). The key and return slots
  are still swapped. The same change on the `Icon2` lookups (fn_7F209A9C,
  fn_7F209C0C) drops them from 94.3% to 90.0%, so they keep a named key.

