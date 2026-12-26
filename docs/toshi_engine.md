# Toshi engine and Nicktoons Unite! conventions

Durable engine-level patterns for Blue Tongue's Toshi engine (between Toshi 1.0
and 2.0) in *Nicktoons Unite!* (`GNOE78`).

See [`prodg_notes.md`](prodg_notes.md) for ProDG (GCC 2.95) compiler rules and
[`unit_notes.md`](unit_notes.md) for per-unit notes.

## Reference Toshi repositories

Three PC (MSVC) decomps of other Toshi games provide class names, layouts, and
logic (never exact GameCube/ProDG codegen):

- **OpenBarnyard** (`/root/tools/OpenBarnyard`, *Barnyard* 2006, Toshi 2.0):
  largest engine coverage (~1,900 functions) and matching `AApplication` /
  `TApplication` / `T*` / `A*` naming.
- **OpenJPOG** (`/root/tools/OpenJPOG`, *Jurassic Park: Operation Genesis* 2003,
  Toshi 1.0): older engine, closer in several places (e.g. `TObject.cpp` has the
  same `TClass` layout, packed version word, and `~TClass` store order).
- **OpenToshi** (`/root/tools/OpenToshi`, *de Blob* 2008): newer engine; useful
  for AI/pathfinding classes (`AAINetwork`, `AAISteer`, `AAIMoveSolver`) and
  one Wii texture file.

Because *Nicktoons Unite!* sits between Toshi 1.0 and 2.0, check classes against
both OpenJPOG and OpenBarnyard.

## Toshi RTTI / class registration (`TClass`)

Units that register a Toshi class construct a static `TClass` object
(`ms_oClass`, size `0x30`) in their static initialiser and start with:
`GetClass`, the two create functions, and static `InitialiseClass` /
`DeinitialiseClass`.

- **Macros** (`include/toshi/TObject.h`):
  - `TDECLARE_CLASS()` declares the registration boilerplate inside the class.
  - `TDEFINE_CLASS_NORUNTIME` defines them with create functions returning `TNULL`.
  - `TDEFINE_CLASS` defines them with `new` and placement `new`.
- **Inspection:** `tools/class_units.py [--simple] [UNIT]` lists each unit's
  class, parent, version argument, and vtable slots.
- **Version word:** `TClass`'s version argument is `(major << 16) | minor`
  (usually `0x10000`; also `0`, `0x10001`, and `0x20000` for `TObject`).
- **`GetClass` constness:** `GetClass` is `const` (as in OpenBarnyard; the
  assembly cannot show it, only the mangled name `GetClass__C...`).
- **Pure virtuals:** Pure virtual vtable slots point to `__pure_virtual`
  (`0x80012EBC`).
- **`.rodata` layout:** For a registered class, the vtable appears first in
  `.rodata` after `"bad_alloc"`, followed by the class name string. (Exception:
  `toshi/TObject.cpp` has `"TObject"` before its vtable, reproduced with a
  never-emitted inline function referencing `"TObject"`.)
- **Class tests: write `p->IsA(&T::ms_oClass)`** (the inline
  `TObject::IsA`), not `p->GetClass()->IsA(...)`: the original loads the
  class address before the `GetClass` call (docs/prodg/inlines_calls_args.md).
  Many units still spell it out; `tools/sweep.py` keeps only the places that
  get better.
- Minimal examples: `game/ANavigatingComponent.cpp` and
  `game/AParticleEmitStrategy.cpp` (registration only); `game/ARandom.cpp`
  (adds constructor and destructor).

## Generated class stubs (`tools/gen_class_stubs.py`)

`tools/gen_class_stubs.py` generated `NonMatching` placeholder sources for
Toshi-class units; remaining stubs are tracked in
`config/GNOE78/class_stubs.txt`. Use `--regen` to regenerate existing stubs.

What stubs generate:
- Class registration with a placeholder class of the right size, and renamed
  boilerplate symbols (`GetClass`, empty initialise/deinitialise, `_GLOBAL_.I/.D`,
  and `NORUNTIME` create functions).
- Trivial destructors (`~T() {}` with vptr at 0 that store their vtable and call
  the parent destructor), deriving from the parent and naming the class vtable
  and parent destructor. Destructors appearing after the static initialiser are
  inline (`virtual ~T() {}`).
- Runtime create functions (`new T()` / `new (p) T()`) calling a constructor
  declared with `__asm__("fn_...")` (not renamed) and cast to `TObject *`.
  - `li r4, 0` before the call indicates a default argument (`T(TINT = 0)`).
  - `addi r0, r3, N` with a null check after the call means `TObject` sits at
    offset `N` after a data-bearing base class (stub uses `TStubBase18` etc.;
    common offsets are `0x18`, `0x8`, `0x28`, `0x4`).

When replacing a stub with real source:
1. Remove the unit's line from `config/GNOE78/class_stubs.txt`.
2. Fix stub limitations before linking:
   - Stub vtables only declare stubbed slots (destructor matching only checks
     the vtable symbol name, not all slots).
   - Stub `_GLOBAL_.I/.D` names assume `GetClass` is the unit's first global
     symbol — wrong whenever another global function precedes `GetClass`.
   - Static initialisers don't pass strict mode until the unit owns its
     `.rodata` (for the class name string).
   - Split any oversized `ms_oClass` label in `symbols.txt` to `size:0x30`
     before linking:
     ```sh
     grep "ms_oClass = .bss" config/GNOE78/symbols.txt | grep -v size:0x30
     ```

## Singletons (`TSingleton<T>`)

- `TSingleton<T>` (`include/toshi/TSingleton.h`) stores its instance pointer in
  a template static member (`_t10TSingleton1Z7ARandom.ms_pSingleton`), explicitly
  initialised to `0`, so it lives in `.sdata`.
- Under `-frepo`, it is emitted in the first unit that uses it (normally the
  class's own unit): give that unit its 4-byte `.sdata` range in `splits.txt`
  and `tools/prodg_cc.py` emits it there.
- The `-frepo` instance comes after the file's own data. When the original's
  `.sdata` has the pointer first (TGUIManager: the pointer, then the file's
  `static TBOOL` init flag), define it with an explicit specialisation above
  the file's statics: `template <> TGUIManager *TSingleton<TGUIManager>::ms_pSingleton = TNULL;`.
- A class with `TObject`, `TRefCounted` and `TSingleton` bases (TGUIManager)
  has the count at 0x4 and the empty singleton base at 0x8: the constructor
  stores 0 at 0x4 and the singleton pointer before the vtable; the destructor
  clears the pointer and then stores -1 at 0x4.

- **Recognising one:** a constructor that stores `this` into an `.sdata`
  word before its vtable store or member constructors, and a destructor
  that zeroes that word after the member destructors, is a `TSingleton`
  base, not a body statement (a body store comes after the members). A
  4-byte "unknown" member at the base's offset (0x0, or 0x4 after
  `TObject`) is the empty base. Converted so far: ANTEntityManager,
  AAssetStreaming, AWeaponManager, ASpawnRingManager, AExplosionManager, AAnimatableObjectManager,
  APowerupEffectManager, AJoinManager/B8, APowerupData, AWeatherManager, ACrystalPool,
  AToyPool, AInputDeviceManager, ANickToonsWorldState, AInGameHud. Rename the pointer's label to
  `_t10TSingleton1Z<len><Class>.ms_pSingleton` and update every
  `__asm__` alias first: ngcld fails silently on a missing one.
- **As a second base:** when the store comes right *after* the first base's
  constructor call (and before the class's own vtable store), and the
  destructor clears it after the member destructors but before the first
  base's destructor call, the class is `class X : public Base, public
  TSingleton<X>`; the 4 bytes sit right after `Base`'s data
  (ANickToonsWorldState: `ANTWorldGameState` ends at 0x5C, singleton at 0x5C).
- **Vtable after the data:** a class whose only virtual is its destructor
  and whose first base is the (vtable-less) `TSingleton` gets its vtable
  pointer after its own data (GCC 2.95 appends the vptr field), e.g.
  ACrystalPool at 0x288 and AToyPool at 0x5C.

## `.rodata` boundaries and `"bad_alloc"`

- Most ProDG units start `.rodata` with `"bad_alloc"` because GCC's `<new>`
  defines an inline `bad_alloc::what()` whose string is emitted when the header
  is parsed. Put `#include <new>` (`include/new`) first in the unit to match.
- A source file's `.rodata` runs from its `"bad_alloc"` to just before the next
  file's `"bad_alloc"` (8-byte aligned if the file has a vtable or `double`,
  4-byte aligned otherwise; multi-file units contain multiple `"bad_alloc"`s).
- `objdiff` cannot pair unnamed compiler strings against dtk's `lbl_` labels, so
  a unit's reported data percentage stays low; the final `main.dol: OK` /
  `vmtext.bin: OK` check proves exact bytes.

## Counted models: `AModelInstance` and `TRef`

`AModelInstance` (`include/game/AModelInstance.h`, unit `game/ARenderer.cpp`)
derives from `TRefCounted` (its count at offset `0`; the constructor's first
store is 0 and the destructor's last store is -1, after the member
destructors) and has one virtual function, its destructor
(`_._14AModelInstance`, vtable `_vt.14AModelInstance`). Because the class
itself introduces the virtual, GCC 2.95 puts its vptr after its data at `0xB8`
(`delete pModel` reads `lwz r9, 0xB8(r11)`).

Every counted model pointer is a `TRef<AModelInstance>` (`include/toshi/TRef.h`):
- Its destructor assigns null (`*this = TNULL`): the original stores `0` and
  then tests it for increment even when known to be `0`.
- `Destroy()` calls `m_pPtr->Delete()`. `AModelInstance::Delete()` is inline
  `delete this` (null check + virtual destructor at `0xB8`). `TObject`
  subclasses use `TObject`'s virtual `Delete()` (vtable slot 1, no null check).
- Copy assignment re-reads the source `TRef`'s pointer after releasing the old
  one (`AWeaponWaterSpray`'s `fn_7F19C988`).
- `TRef(T *)` stores the pointer and counts it with no compare (the
  `TRef<PPropertyBlock>(new TGUITextureBlock())` arguments of TGUIManager's
  constructor); the copy constructor sets null and then compares, as the
  assignment does (ATimmyWeapon copies the model `TRef` with `GetModelRef()`).
  A `TRef` passed by value is destroyed by the called function.
- Declare counted model members as `TRef<AModelInstance> m_pX;` and assign
  `m_pX = p;` / `m_pX = TNULL;` rather than manual refcounting.
- Bone positions: when the original's frame has the bone matrix, then the
  vector, then the model `TRef` (for example matrix at 0x8, vector at 0x48,
  `TRef` at 0x58), declare the vector before the model block and copy with
  `TMatrix44::GetTranslation(TVector4 &)`:
  `TMatrix44 m; TVector4 v; { TRef<AModelInstance> r(...); r->GetBoneMatrix(i, m); } m.GetTranslation(v);`.
  `TVector4 v = m.GetTranslation();` after the block puts the `TRef` first,
  and `v = m.GetTranslation();` keeps the vector's address in a register
  (AVlad, ADanny). The same holds for any row: OpenBarnyard's
  `m.GetBasisVector4(BASISVECTOR_UP, v)` stores straight to the vector's
  slot where `v = m.AsBasisVector4(...)` goes through an address register
  (ANTWorldEntityAnimated 115 -> 9 differing, AWalker 296 -> 51, a sweep
  with `tools/sweep.py` found four more).
- Moving a matrix along its own axes by constants is
  `TMatrix44::Translate(x, y, z)` (OpenBarnyard keeps it as a static
  `TranslateMatrix` and notes it was the original's `TMatrix44::Translate`):
  a named `TVector4 vPos(x, y, z, 1.0f)` inside, then
  `TransformVector(GetTranslation(), *this, vPos)`. Through it, x and w
  are stored straight to the vector's stack slot and y and z through its
  address register; written out in the caller, w also goes through the
  register (AWeaponFoamGloves 19 differing -> 0).
- A model's bounding sphere is `TModel::GetLOD(0).m_BoundingSphere`, reached
  from an `AModelInstance` as `m_pUnk04->m_pModelInstance->m_pModel` (the
  scene object's Toshi model instance). Read through the wrong type (a
  matrix row of a second base class) the copy adds the base offset twice.

## Core Toshi types and idioms

- **An inline default constructor used only by `TDEFINE_CLASS`'s create
  functions** is still emitted out of line in the unit with the class's
  vtable (GCC 2.95 with `-fno-weak` emits every inline member there). When
  the original has no such function, declare it `TSTRIPPED` in the class and
  define it `inline` after the class (game/AControllerRemovedState.h).
- **Allocations (`new` / `delete`):** Every `new` inlines Toshi's allocator
  `TMalloc(size, 0, 0, -1)`, and `delete` of a class without a destructor calls
  Toshi's free (`include/toshi/TMemory.h`). The size in `li r3, N` must match,
  so unknown classes need padding to their exact size.
- **`TBOOL` comparisons:** Toshi compares `TBOOL` values explicitly with
  `== TTRUE` (`cmpwi rX, 1`), not plain `if (b)` (`cmpwi rX, 0`). GCC may hold
  the result in a saved condition register across calls (`cmpwi cr4, ...` with
  `mfcr`/`mtcrf` in prologue/epilogue).
- **`T2DynamicVector<T>`:** Unlike OpenBarnyard's, *Nicktoons Unite!*'s
  `T2DynamicVector<T>` has a virtual destructor: its vptr is at `0x14` and the
  object size is `0x18`.
- **Iterator loops over a `T2DynamicVector`:** the game calls the
  out-of-line `End()` into a local first, then `Begin()` into the loop
  iterator, and tests `it != itEnd` (index, then vector) at the bottom:
  `Iterator itEnd = v.End(); for (Iterator it = v.Begin(); it != itEnd; ++it)`.
  `it.Value()` is re-read for every use. The model cache's update, draw and
  remove loops and the viewfinder's per-model callback are written this way.
- **`TArray<T>::Iterator` has a member-by-member copy constructor.** With
  it the iterator is a memory object: temporaries and locals get ordinary
  stack slots in source order. Without it, an iterator whose address an
  inline function takes lives in a register pair and gets a slot at the end
  of the frame, which shifts every later temporary (PPropertyReader's
  LoadProperty only verifies with it). `Back()` reads the last element
  through an iterator built on the array (index 0) whose index is then set.
- **`TArray<T>::Begin()` returns `End()` when the array is empty**, else a
  default iterator (index 0) with only its array set; `End()` sets the array
  before the index. The `if`/`return End()` form gives the original's two
  iterator stack slots (Begin's object zeroed and filled in each branch, then
  copied). TInputDevice's `StartRepeat`/`StopRepeat` loop as
  `Iterator it = a.Begin(); Iterator itEnd = a.End(); for (; it.Index() !=
  itEnd.Index(); ++it)` and read the element with `(*it)`: the inline
  `operator!=` (a TBOOL) leaves a materialised 0/1 in the loop test, which
  stops GCC copying the test above the loop, and `operator->` adds the `-1`
  check.
- **`PProperties`' list is a `TQList<PProperty>`, not OpenBarnyard's
  `TDList`.** Its destructor inlines the list's clearing loop (`while
  (root.next != &root) root.next->Remove();`) and then the root node's
  unlinking destructor, so `TQList`'s destructor calls `Clear()`; `TDList`
  destructors call the out-of-line `TGenericDList::RemoveAll`. `AddProperty`
  and `Sort` link at the tail with `TQList::Push` (`InsertBefore`: the old
  tail's next pointer before the root's previous pointer), and `Sort` takes
  nodes off with `RemoveHead()` (TNULL when empty). With the list as a
  `TDList` the destructor and `Sort` were the unit's last two misses.
- **`T2RedBlackTree::Clear` / `T2Map::Clear`** take `Begin()` and `End()`
  into locals and call the out-of-line `DeleteNodes(&it, &end)`, which walks
  with `it != *a_pEnd`, `++it` and `Delete(node)` (AInputMap's,
  AInputMapManager's, AAISchedule's, the model map's and the keyframe
  library map's all verify written that way; a node-pointer `Erase(Node *&,
  Node *&)` was a wrong guess, 38 of 43 off).
- **Walking entity component lists (`ANTWorldEntity::m_oRoot`):** A component's
  list node sits at offset `4`. Convert node to component with
  `(T *)((TUINT8 *)pNode - 4)` — a reference cast or inline helper changes
  register allocation and stack frames (likely a macro in the original).
- **`TPString8` / `TPString16`:** `Create(...)` is a `static` member returning
  by value (caller passes return-slot address in `r3`, pool in `r4`). See
  `toshi/TPString8.cpp` in [`unit_notes.md`](unit_notes.md) for details.
- **`TPString8::operator==` and `!=` return C++ `bool`**, as in
  OpenBarnyard, not `TBOOL`: `(a == b) | (a == c)` only matches that way
  (see `docs/prodg/inlines_calls_args.md`, the mixed store-flag pair).
- **Pooled-name globals are `TPString8` objects** (`extern TPString8 lbl_X
  __asm__("lbl_X")`), not `TPooledString8 *`. Copying one into a member goes
  through the copy constructor (null, then assign): a store of 0 and a
  `cmpw r0, rNew` against the old value. A `TPooledString8 *` global goes
  through the pointer constructor and has no compare.
- **A local `TPString8` that is assigned right after its declaration may be
  `TPString8 strName(TNULL);`** (the pointer constructor). Its folded
  `Increment()` ends a block for CSE, so the `operator=` that follows keeps
  its second read of the source (`lwz rX,0(rSrc)` after the compare) and
  `this` sits in a register (`addi r8,r1,8`). A plain `TPString8 strName;`
  lets CSE fold both (ABob's `CreateSoakedModel`).

## `TBitField<N>`

OpenBarnyard's `Toshi/TBitField.h` (`include/toshi/TBitField.h`): an array of
`TUINT32` words, zeroed by the constructor in a counted loop. `Set(bit, bSet)`
compiles to `li rN,0; lwzx; ori|rlwinm; stwx` even for a constant bit, which
identifies it in the original. `TFileLexerUTF8`'s flags at 0xE8 are a
`TBitField<32>` (bit numbers `FLAG_COMMENTS` 0 to `FLAG_LOWERCASE` 3).
`Clear()` is the constructor's up-counting loop again (OpenToshi's
`T2_FOREACH_ARRAY`). AEnemy's constructor matches with either loop form,
but AProjectileDoodleBob's constructor and
`AAIBehaviour::Unk8` (which load the stored 0 before the count) matched only
with the up-counting form.


## Sorted arrays (`TSortedArray<T, SortResults>`, toshi/TSortedArray.h)

The game has a TArray kept sorted that none of the reference decomps has (the
name is made up). Its destructor is emitted out of line for
PPropertyReader's definition blocks (`fn_7F28A854`, now
`_._t12TSortedArray2Z...`), and two Push copies are inlined:
PPropertyReader::AddDefinitionBlock (by pooled name, as OpenBarnyard's
`-strName.Compare(...)`), AFloatHudElement::UpdateItems (by distance) and
the ten inserts of ASubquestItemManager's table fill `fn_7F1C305C` (by number) and
the twelve hint inserts of AAbilityPod's constructor.
- The search is T2SortedVector::FindInsertionPoint, but it calls
  `-SortResults()(stored, new)` (the comparators are written in natural
  order) and returns an iterator built with its default constructor, the
  array pointer set before the index.
- It uses TArray::Iterator itself (a typedef): since TArray's iterator
  got its member-by-member copy constructor, the two compile the same.
- Push keeps `TBOOL bNotUnique = TFALSE;` before the search: the table
  fill stores 0 to the flag twice per insert.
- `Find(key)` (the first equal item, or `End()`) is the same search with
  `SortResults()(key, stored)`, stepping back over equal items. Its callers
  build the key as a temporary in the call, `Iterator it =
  Find(T(id));`, so the iterator's slot comes first, then the key's, then
  the returned iterator's (ASubquestItemManager's lookups, AAbilityPod's hint).
- Insert opens a gap: a full buffer is replaced by `new T[size +
  max(1, grow)]`, the items before the gap copied forward and the rest one
  place up, all three loops sharing one counter; otherwise the items move up
  in place. The count is added in both branches.
- The new item is stored through `(*this)[index]`.

## Fixed vectors (`T2Vector<T, N>`, `T2SortedVector`)

- A `T2Vector` whose items start at 0x10 instead of 0x4 holds a 16-aligned
  element (one with a `TVector4` member). The
  collision unit's `T2Vector<ASphereHit, 100>` (0x12D0 bytes, sorted
  by a `T2SortedVector`) is one.
- A unit's out-of-line T2Vector members can be written as explicit
  specialisations (`template <> TINT T2Vector<T, N>::Size() const { ... }`);
  ProDG emits them as ordinary functions in file order.

## GUI property sets

`TGUIDeserialisable`'s ordered property set is a sorted array
(`TSortedArray<TGUIPropertySpec *, TGUIPropertySpec::SortResults>`), not a
hand-written binary search: `AddPropertySpec` pushes to the plain set and
then `Push`es to the sorted one (`FindInsertionPoint` + `Insert`, inlined).
The sets are passed by reference (`PropertySet *&`).

`TArray::Iterator::operator->` returns `TNULL` for a negative index with an
`if`/`return` (not `?:`; the branch layout differs), and the GUI focus map
(`TGUIWindow`) is a `TSortedArray` too. Toshi 1's `TArray` has an inline
`Erase(const Iterator &)` that shifts the later elements down.

## Containers the game code uses directly

- **`TNodeList<T>`** (`include/toshi/TNodeList.h`): the node is `{list, next,
  prev}`, the list a node and a count. A game struct with those four words is
  this list, and its elements derive from `TNodeList<T>::TNode` (AEntityHash's
  cells and refs).
- **`T2ObjectPool<T, N>`** (`include/toshi/T2ObjectPool.h`): a ten-slot vtable
  (`Malloc` ... `IsAddressInPool`, destructor), the free-list head at 0x4 and the
  objects from 0x10. Every `T` and `N` has its own copies of the ten functions.
- **`TKeyedArray<K, V, Sort>`** (`include/toshi/TSortedArray.h`): a sorted
  `TArray` of key and value pairs: the HUD's icon tables, the GUI's action map
  and the focus map.
- **`TNodeTree<T>::Remove`** has a pointer and a reference form. They differ in
  where the node's base address is worked out: `Tree()->Remove(this)` does it
  after the count.
- **`TPString8(TNULL)`** isn't the same as `TPString8()`: it goes through `TRef`'s
  pointer constructor, whose null test ends CSE's path (LexerT's tokens).

## Class names taken from Volcano Island, OpenToshi and OpenBarnyard

These classes had address names. Each is the same class as the one that has the
name there: the same members at the same offsets and the same functions in the
same order, most of them the same code (proof per class in Volcano Island's
`docs/toshi_engine.md`).

| Class | Was |
|---|---|
| `AGameStateController`, `ARenderer`, `AVibrationManager`, `AEntityParams` | `TUnk7F0115C4`, `TUnk7F055728`, `TUnk801956B8`, `TUnk7F069E78` |
| `ATriggerUtil`, `ATriggerUtilNode`, `AAIJumpTrajectory`, `AAIScheduleManager` | `TUnk7F13ED24`, `TUnk7F13F218Node`, `TUnk7F1ACC00`, `TUnk7F1C2810` |
| `ACollisionManager2`, `ACollisionObject`, `ACollisionModel`, `ACollisionModelSet`, `ACollisionModelInstance` | `TUnk801958E8`, `TUnk7F068444`, `TUnk7F064C68`, `TUnk7F067434`, `TUnk7F067DE0` |
| `T2GUIElement`, `T2GUIElementNode`, `T2GUIPolygon`, `T2GUIRectangle`, `T2GUITextBox`, `T2GUIRenderer`, `T2GUITextureSection`, `A2GUIRenderer` | `TUnkGUIElement`, `TUnkGUIElementNode`, `TUnk7F2AE338`, `TUnk7F2AE5C0`, `TUnk7F2AE940`, `TUnk7F2AE894`, `TUnk7F2AECAC`, `TUnk7F038FFC` |
| `TVibrator` | `TUnk7F2ABEBCEntry` |
| `ACollisionFunctor`, `AEnemyLOSCollisionFunctor` | `TUnk7F1808E0Base`, `TUnk8005D1E8` |
| `ACollisionHitPool`, `ACollisionManager2BoxQuery`, `AFollowPositions`, `ATeleportSearch` | `TUnk7F0628F4`, `TUnk801958E8BoxQuery`, `TUnk7F0A8010`, `TUnk7F0B2034` |
| `AGUIFrame`, `AGUIFrameStyle`, `ALocationIcon`, `ALocaleEnumMap`, `ADiscErrorScreen` | `TUnk7F21A4EC`, `TUnk7F21A4ECStyle`, `TUnk7F21B410`, `TUnk80195F28`, `TUnk80195F48` |
| `AMaterialLibrary`, `AMaterialLibraryManagerList`, `ATextureLibraryManager`, `ATPLFile` | `TUnk7F060FA4`, `TUnk7F060BF0`, `TUnk7F05A498`, `TUnk7F24547C` |
| `AMusicManager`, `AMusicCommand` and its five commands, `AMusicPosition` | `TUnk80195710`, `TUnk80195710Command` ..., `TUnk80195710Params` |
| `ASaveFile`, `ASaveFileData`, `ASaveSlot`, `AGameSettings`, `AGameProgress` | `TUnk7F240314`, `TUnk7F240314_C`, `..._CSlot`, `..._C0`, `TUnk7F2402AC` |
| `T2GenericDynamicStack`, `T2DynamicStack`, `TModelSceneObject`, `TRenderContextGC` | `TUnk7F299EC0`, `TUnk7F299EC0Stack`, `TUnk7F2A40E0`, `TUnk7F2B3F60` |
| `TGCBufferNode`, `TGCBuffer`, `TGCSingleBuffer`, `TGCDoubleBuffer`, `TGCImmediateBuffer` | `TUnk7F2B3908`, `TUnk7F2B38EC`, `TUnk7F2B39D4`, `TUnk7F2B3B28`, `TUnk7F2B3DA0` |
| `TResetMonitor`, `TResetThread`, `TTextureFactoryHAL`, `TTextureResourceHAL` | `TUnk80196104`, `TUnk7F2AF838`, `TUnk7F2B5658`, `TUnk7F2B45F4` |

Similar only in role, so they keep their address: `AAnimatableObjectManager` (the model
factory there) and `ACollisionHitBlockOwner` (the entity factory).

## Function names

The disc has no names except the ones in strings. Of the 15,672 functions of
the game and the engine, 155 still have an address or a slot number for a name:
empty functions, slots that return a constant nobody reads, and code whose
purpose isn't clear. The middleware units aren't counted.

- Names shared with OpenToshi, OpenBarnyard or Volcano Island (`ResetComponent`,
  `HitNonSolidObject`, `MoveToGoal`) are the engine's own. The rest describe
  what the code does, in our words; they are not Blue Tongue's.
- **The cutscene commands are Blue Tongue's own too.** The Polar Express (PC,
  2004) isn't built on Toshi (it uses RenderWare), but its script player reads
  the same commands with the same numbers and nearly the same sizes, and a debug
  function in `PolarExpress.exe` (`0x4506E0`) prints each command, flag and
  field by name. `ASSeq::CommandType`, `CommandFlag`, `ActorFlag` and most
  fields of the command structs in `include/game/ASSeq.h` come from there.
  Its other strings share nothing useful with ours, and it has no symbols or
  class names.
- A virtual function has one name in all classes that override it, so
  `CanBeFrozen` on a water prop and on an enemy is the same slot.
- A new name can change the compiled code without an error. Before renaming,
  look for the new name in the base and derived classes:
  - the same name and parameters there make it an override (a boss's own
    `SetPhase(TINT)` would replace a new virtual `SetPhase(TINT)`);
  - with other parameters it hides the base's function;
  - a file's own helper function of that name is hidden inside the class: call
    it as `::Name(...)`.
  The byte check catches all three.

## Variable names

7,393 of 9,038 class variables have a name; of the rest, 766 are padding and
879 have no use that shows what they are (most are only set in a constructor).

- **The best proof is a string:** `GetFloat(m_fShrinkTime, "ShrinkTime")` reads
  a level property, so the variable has the property's name.
  `tools/propnames.py` lists the ones that differ.
- **Then the code, not the comment.** Header comments were often written while
  only one user was known. About 40 names taken from comments were wrong (the
  "volume" that `GetCuePitch` fills, "TriggerOnce" and "ForceUnshadow" the
  wrong way round). Look at two or three uses before naming.
- `tools/rename_member.py` renames them: `m_iUnk18` is in 23 classes, so the
  compiler says which one a use belongs to.
- **Data tables:** the pointers in `AGameplayData` and `ABossData` each point to
  their own table (`AEffectTuning`, `AWaterTuning`, `ABossTuning`, ...). When one
  class serves several pointers, its names are wrong for all but one: split it.
- **Globals:** a shared string is `g_str` and its text (`g_strFlame` holds
  `"flame"`), from the table in `game/APooledStrings.cpp`; `g_strPooled...` when
  a file already has that name. An enemy's data is `APopperData::ms_pSingleton`, after its
  file `PopperData.trb`. A name in the symbol list is also the one in the
  source: `s_` for a file's own, `_9AHudData.ms_pSingleton` for a class's. A
  symbol can also be named in `config/GNOE78/config.yml` (its relocation
  overrides): a rename has to change it there too, or objdiff compares with the
  old name.
- **No partial copies:** a second declaration of a class with only the members
  one file reads (they were called `...View`) hides what the object is. They are
  all replaced; don't add new ones. To find the real class, match the offsets
  against the class list (an enemy's object starts 0x10 before its entity, so
  its offsets are 0x10 less than the entity pointer suggests), and the size
  against the `new` that makes it.
- **One declaration:** a function or global that several files use is declared
  in one header, under the name it has in `symbols.txt`. An `__asm__("...")` name is
  only for a symbol that is still an address, a second overload of a C function,
  or a vtable slot that shares another class's function.
- **Nintendo's SDK** (`include/dolphin/`): `GX...`, `OS...`, `CARD...` and the
  like are named in `symbols.txt` from what their code does (each GX function
  writes its own graphics registers). `atoi` and `atol` are the same code, so
  those two keep their addresses.
- **An unused argument** still needs a type and a name: read them from the other
  classes' versions of the function, or from what the callers pass.

## Lists of numbers

- Texts: `ALocaleString` (`include/game/ALocaleString.h`) has the developers' own names of all
  1,312 texts, from `Data/Locale/enumMap.trb`. `tools/trbdump.py --texts [FILTER]` prints number, name
  and English text; without `--texts` it prints a settings file by offset.
- Nintendo's: `GX_` (`include/dolphin/gxenum.h`), for every fixed argument of a GX call.
- Bink: `BINK`'s members have the names of Bink 1.5k's `BINK.H` (in OpenJPOG).
- OPCODE: the members of `Opcode...` in `game/ACollisionLibrary.h` and `game/ACollisionModel.h` have the names of its
  source (OpenBarnyard, `Toshi/Vendor/Opcode`). Its points have three floats here, four in Volcano Island.
- `FORMAT_` (`game/AMaterialLibrary.cpp`): the developers' names, from a debug text in Volcano Island.
- `BLENDMODE_`: `ASysMaterial`'s are the words of the particle files (`AParticleManager::GetBlendMode`).
  The other shaders count differently; theirs are named only where the GX call shows what the number does.

## Variables that nothing uses

`m_fUnused48`: no code reads it. In a structure that comes from a settings file the type and the
value in the comment are from the file (`tools/trbdump.py`), so it is no gap.
The enemies' files share one order (health, sight range, speed, ...) and have an `AAttackRange`
for each weapon, so a member that one enemy's code doesn't read has its name from another's.
`HudData.trb`'s "Main" ends at 0x40: what `AHudData` had after that never existed.
