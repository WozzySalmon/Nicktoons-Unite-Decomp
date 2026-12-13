# Unit notes: `game/TGUIStyle.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10499-L10520 -->
- `game/TGUIStyle.cpp` (was `game/Unk7F268898.cpp`) is linked as NonMatching: 27/61 functions verify under fncmp; the rest still differ. The class is the
  TGUI style of a widget class: root components (margins + states with rules
  and component lists), style parameters and fixed widget properties.

  The destructor uses `delete[]` for the root-component
  and parameter arrays with a TSTRIPPED destructor on TGUIStyleRootComponent
  that deletes its states, and TPString8/TNodeList destructors handle the rest;
  the inline members that the original linker stripped (margin getters/setters,
  GetName/SetName, GetMargins, GetRootComponent, GetParameterCount/Name,
  GetWidgetInfo, TGUIStyleParameterInfo getters, TGUIStyleRootComponent::GetState,
  the TGUIStyleState and TGUIStyleFixedWidgetProperty constructors, the
  3-argument DeclareParameter) are declared TSTRIPPED and defined in-class;
  `TGUIWidgetInfo`'s anonymous component-name struct is now named
  `TUnk7F26D954`; the `TGUIWidgetInfo` forward declaration uses `struct`.
  The object still has 61 functions.

  Surprises worth keeping:
  - TGUIStyle's margins are top, right, left, bottom (0x38, 0x3A, 0x3C, 0x3E),
    TINT16, not OpenBarnyard's order.
  - TGUIWidgetInfo has two component-name arrays; the one TGUIStyle reads has
    count at 0x1C and data at 0x24, kept as the named struct `m_oUnk1C`.
  - TNodeList::Iterator comparisons need a named end iterator.

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19550-L19553 -->
- TGUIStyle `DeinitialiseClass` verifies, rewritten from the original as
  TGUIWindow's: it only frees the two property sets. The draft also called
  the destructor of every `str_*` pooled-string static, which the original
  does not do (the static destructors already run at exit).

<!-- archive: L19554-L19566 -->
- TGUIStyle: `FindState`, `CreateState`, `GetState`, `GetParameterInfo(name)`
  and `TGUIStyleState`'s copy constructor verify.
  - `TGUIStateRule` is OpenBarnyard's (default constructor zeroing both
    words, `Matches`, `operator==`) plus a member-by-member copy
    constructor; `Matches` is `(m_uiMask & a_uiState) == m_uiValue`.
    `TGUIStyleState` gains OpenBarnyard's `GetStateRule(TGUIStateRule &)`.
  - The state lookups walk the list with named `Begin()`/`End()` iterators,
    take the state as `TGUIStyleState *pState = it`, copy its rule into a
    default-constructed local with `GetStateRule(oRule)` and test that.
  - The copy constructor clones each component with `InsertTail(it->Clone())`
    and copies the rule last.
  - `GetParameterInfo(name)` is `if (iIndex == -1) return TNULL; return
    &m_pParameters[iIndex];` (the `?:` form swaps two registers).

<!-- archive: L19567-L19599 -->
- TGUIStyle, second round: `FindParameter`, `SerialiseStates`,
  `SerialiseComponents`, `SerialiseWidgetProps`, `DeserialiseComponents`,
  `DeserialiseWidgetProps`, `SetFixedWidgetProperty`,
  `UpdateDependentWidgets` and `TGUIStyleState`'s destructor verify.
  - Node-list loops take named `Begin()`/`End()` iterators and read the
    element into a local pointer (`TGUIStyleState *pState = it;`).
  - `TGUIStyleState::~TGUIStyleState` is empty (the component list's own
    destructor deletes the components).
  - `UpdateDependentWidgets` ends with `if (pList) delete pList;` (the
    list's destructor deletes the entries; the draft also called
    `DeleteAll()` first).
  - `SerialiseWidgetProps` writes an enumerated value's name from
    `GetEnumName(value.GetInteger())`: the fixed value holds the index (the
    draft looked the name up from a string value).
  - `DeserialiseComponents` and `DeserialiseWidgetProps` keep one
    `const PPropertyValue *pValue` for every lookup in the function (the
    original reuses one register for all of them), call the static
    `GetOptionalProperty(properties, name, type)`, and re-read
    `m_pWidgetInfo->m_pProperties` on each pass. `DeserialiseComponents`
    loops `while ((pProperty = FindProperty(...)) != TNULL)`, passes
    `strError.Format(...)` straight to `Error`, and builds the unknown-class
    message in one expression.
  - `TGUIStyleFixedWidgetProperty` takes its key and value by value
    (`SetFixedWidgetProperty` copies both into temporaries first) and has a
    member-by-member copy constructor (the style's copy constructor uses
    `new FixedWidgetProperty(*it)`).
  - `HitTest` and `Paint` copy the cache's box into a local `TGUIRectangle`
    (new member-by-member copy constructor), add the margins to it, and
    `HitTest` tests it with a new inline `TGUIRectangle::Contains` (made-up
    name). Both re-read the component count on each pass. Each is still one
    instruction off: the original adds the root-component offset to the
    base (`add rD, rOffset, rBase`), this source gives the other order.
  - `DeclareParameter` is 5 off by register choice.

<!-- archive: L19600-L19615 -->
- TGUIStyle, third round: `DeserialiseStates` and `DeserialiseRootComponents`
  verify.
  - `DeserialiseStates` uses the same `while (FindProperty)` loop and one
    shared `pValue` as `DeserialiseComponents`. For each state variable it
    reads the boolean first, then the mask into a local, ORs the mask in, and
    re-reads the mask from the variable for the value:
    `TBOOL bSet = pValue->GetBoolean(); TUINT uiMask = pStateVar->m_uiMask;
    oRule.m_uiMask |= uiMask; if (bSet) oRule.m_uiValue |= pStateVar->m_uiMask;`
    It then returns `TFALSE` if `DeserialiseComponents(..., CreateState(oRule)
    ->GetComponents())` fails.
  - `DeserialiseRootComponents` shares one `pValue` across all lookups,
    nests the margin reads in `if (pValue) { ... }`, and writes each margin
    through `m_pRootComponents[i].SetMarginX(pValue->GetInteger())`
    (indexing again each time, not through a cached pointer).
  - A decomp-permuter run on `HitTest` found nothing better than the
    1-instruction-off source.

<!-- archive: L19616-L19629 -->
- TGUIStyle, fourth round: the destructor, `Serialise`, `HitTest`, `Paint` and
  `DeclareParameter` verify.
  - `TGUIStyle` has its own inline `operator delete` (`TGUIDelete`): the
    deleting destructor calls it after the base destructor (base called with
    0) instead of passing the flag on.
  - The 1-instruction `add` order in the other four came from calling inline
    methods on the array element at every use:
    `m_pParameters[i].GetName()` (Serialise),
    `m_pRootComponents[i].GetMarginLeft()` etc. (HitTest, Paint, no cached
    element), and new inline `TGUIStyleParameterInfo::SetName`/`SetType`
    (made-up names) that set the field and the spec's
    (`m_pParameters[iIndex].SetName(name)`, then `.SetType(type)`).
  - `Serialise` pushes `*new PPropertyValue(name)` for each parameter name:
    the original allocates each value on the heap and never frees it.

<!-- archive: L19630-L19650 -->
- TGUIStyle, fifth round: `Deserialise` verifies; `SetParameterCount` and the
  root component's `operator=` are 1 instruction off.
  - `Deserialise` reuses one `const PPropertyValue *pValue` for the widget,
    name and param lookups, keeps `FindWidgetClass`'s result for `Create`,
    builds each error as temporaries in the `Error` call
    (`Error(TString8(GetClass()->GetName()), TString8("Unknown widget class ")
    + pValue->GetTPString8())` and `TString8().Format(...)`), and walks the
    params with `PPropertyValueArray *pArray` (`pArray->Size()`,
    `pArray->GetValue(i)`, non-const element). Converting the array to a
    `TArray *` local adds a null check; a `TArray &` gives other registers.
  - `SetParameterCount` (99 -> 110 of 110 words): the original keeps the old
    count in a local and re-evaluates `TMath::Min(a_iCount, iOldCount)` in the
    copy loop's condition (both kept in memory because `Min` takes
    references), copies each entry and sets its index in that loop, tests
    `a_iCount == 0` first, and stores the count from the parameter's stack
    slot. Left: the original only takes `&a_iCount` inside the allocating
    branch; this source also sets it up on the zero-count path (one extra
    `addi`, then the two address registers swap).
  - Root component `operator=`: named `Begin()`/`End()` iterators; one extra
    `mr` remains (the original uses `this` for the list end in `InsertTail`,
    this source copies it to another register).

<!-- archive: L19651-L19662 -->
- TGUIStyle, sixth round: the copy constructor and
  `TGUIStyleParameterInfo::operator=` verify.
  - The copy constructor initialises its base with
    `TGUIDeserialisable(a_rcOther)` (the implicit copy constructor, inlined as
    the vtable stores; leaving the base out calls the out-of-line default
    constructor), walks the fixed widget properties with named
    `Begin()`/`End()` iterators, and reads `m_pWidgetInfo->GetComponentCount()`
    again for the `new[]` and on every pass of the copy loop.
  - `TGUIStyleParameterSpec` has its own `operator=` (stripped inline): the
    base spec's `operator=` plus the three accessors, not `m_pParameter`.
    `TGUIStyleParameterInfo::operator=` copies the spec with
    `*m_pSpec = *a_rOther.m_pSpec`.

<!-- archive: L19663-L19678 -->
- GUI property sets (TGUIDeserialisable, TGUIStyle, TGUIWidget, TGUIWindow):
  the ordered property set is a `TSortedArray<TGUIPropertySpec *,
  TGUIPropertySpec::SortResults>` (`OrderedPropertySet`; `SortResults`
  returns `CompareStrings` of the names, the array negates it). The inline
  `AddPropertySpec(PropertySet *&, PropertySet *&, TGUIPropertySpec *)`
  takes the two sets by reference (each is loaded only when used, after the
  spec is made) and is `a_rpSet->Push(a_pSpec);
  static_cast<OrderedPropertySet *>(a_rpOrderedSet)->Push(a_pSpec);`.
  `TSortedArray::Insert` now takes its iterator by const reference (the
  original reads the index for the store through the iterator's address).
  `CreatePropertySets` verifies (was 74%); `InitialiseClass` went from 60% to
  98% (TGUIStyle), 70% to 97% (TGUIWidget), 75% to 82% (TGUIWindow). No
  other function changed. TGUIStyle's `InitialiseClass` makes each spec in
  its own statement (`pSpec = new ...; AddPropertySpec(...)`, so the name
  string is released before the insert) and counts the sort hint from 0
  with `iSortHint++`.

<!-- archive: L19679-L19687 -->
- `TSortedArray::Find` compares like `FindInsertionPoint`:
  `-SortResults()(m_pData[iMiddle], a_rcValue)` (with integer keys both forms
  compile the same, so the verified users did not tell them apart), and the
  found iterator sets `m_poArray` before `m_iIndex`.
  `TGUIDeserialisable::FindPropertyInfo` verifies (was 72%): a key
  `TGUIPropertySpecSimple`, `Find(&oKey)` on the ordered set, then
  `PropertySet::Iterator end = GetPropertyInfoSet()->End();
  if (it.Index() != end.Index()) return *it; return TNULL;`. AAbilityPod's
  `Unk7F11FFF4` and `fn_7F1C5104`/`fn_7F1C5268` moved closer.

<!-- archive: L19694-L19698 -->
- TGUIStyle `InitialiseClass` (98%): the original gives each of the five
  specs its own stack slot and stores the new spec there straight after its
  constructor. Passing the spec by `const &` to `AddPropertySpec` with one
  block-scoped `pSpec` per property gets the length right (1364) but shares
  one slot; five differently named locals do not help.

<!-- archive: L19699-L19728 -->
- TGUIWindow's focus map is a `TSortedArray<FocusNeighbour,
  FocusNeighbourSort>` (`FocusMap`; widget pointer difference, then
  direction difference). `GetFocusNeighbour` is `m_aFocusMap.Find(oKey)`,
  then `it == End()` and `it->m_pNeighbour` (52% -> 85%, 105 of 110 words;
  the unused `FindFocusNeighbourEntry` is gone). Clues for the rest, not yet
  applied: (1) `FocusNeighbour` has a default constructor
  (`m_pWidget(TNULL), m_eDirection(NeighbourDirection_NUMOF)`): the
  original's `DeserialiseFocusMap` stores 6 into each element after the
  `new[]` of a growing array, and `GetFocusNeighbour` stores 0 and 6 into
  the key first; (2) `DeserialiseFocusMap` inserts with the sorted array's
  `Push` (it has the `neg.` of `FindInsertionPoint`), but a plain `Push`
  gives 599 words to the original's 564; (3) both functions fill the key
  from an 8-byte {widget, direction} object in another stack slot (two
  loads, then two stores), as if the key part were its own struct that is
  assigned.
  - Follow-up: the focus entry is `FocusNeighbour : FocusKey` (made-up name
    for the 8-byte widget/direction part, default `TNULL`/`NUMOF`), with a
    constructor that assigns a `FocusKey`. `GetFocusNeighbour` is
    `FocusMap::Iterator it = m_aFocusMap.Find(FocusNeighbour(FocusKey(a_pWidget,
    a_eDirection)));` (86%; left: stack slot order, `it` sits first in the
    original's frame) and `DeserialiseFocusMap` rose from 68% to 71% (the
    grown array now default-constructs its elements, as the original does).
  - `DeserialiseFocusMap` (71% -> 85%, 544 of 564 words): the loop body is an
    if/else chain (each error branch falls through to the end of the body;
    `continue` repeats the two `TPString8` releases per branch), and the
    entry is `FocusNeighbour oEntry(FocusKey(pWidget, eDirection));
    oEntry.m_pNeighbour = pNeighbour; m_aFocusMap.Push(oEntry);`. Of the 16
    mixes of `continue` and `else` for the four checks, `continue` for the
    unknown widget and nested if/else for the rest scores best (87.7%, 559
    of 564 words); all-if/else gives 544 words, all-`continue` 603.

