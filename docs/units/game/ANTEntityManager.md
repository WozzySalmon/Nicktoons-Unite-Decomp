# Unit notes: `game/ANTEntityManager.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8398-L8398 -->
- `ANTEntityManager::Unk7F081A3C` is not used here: the prop's player checks are `fn_7F1C67D4`, not the name lookup.

<!-- archive: L8399-L8400 -->
- `include/game/TUnk7F12FBC8.h` (new) is a TSTRIPPED stand-in whose empty string gives the four zero bytes after "bad_alloc" before TRenderName's "[ERROR]" message. With it the unit's .rodata has the original bytes and layout (only the linker-filled vtable slots differ in the object); its .data animation table and .bss TClass/TPString8Static objects also have the original sizes.

<!-- archive: L8401-L8401 -->
- Synced with the newest main: only the gaps for `m_fUnk28` and `m_iUnk98` remain in shared headers, with each member's own offset in its comment. No use was found here for main's changed entity slots 14/31/32/66, `AAIBehaviour::m_uiUnk20`, platform slots or the other new declarations. The TSTRIPPED stand-in is address-named `TUnk7F12FBC8`. `TRef`/`AModelInstance` and `Unk7F02322C`'s `TBOOL` return are main's; the animation table and pooled-string globals are class-prefixed; no new use was found for main's `FindComponent<T>`, `Unk7F1B88AC` behaviour slot, `Unk7F082814` entity slot, `Unk7F081A3C` name lookup, `Unk7F05BBDC`, schedule slot 17 or the pickup slots, and no `TMatrix44::IDENTITY` is used here. There are no operator-new overloads, placement-new member calls or static forcing helpers in this unit.

<!-- archive: L8440-L8440 -->
- `game/ANTEntityManager.cpp` (was `game/Unk7F0805A8.cpp`) has its real source but stays NonMatching: 22/37 functions VERIFIED, 2 UNVERIFIED (`_GLOBAL_.I/.D`), 13 differ (constructor/destructor, `fn_7F080878`, `fn_7F0809E4`, `fn_7F080B88`, `fn_7F0811DC`, `fn_7F08186C`, `fn_7F081990`, `fn_7F081A64`, and the tree's `fn_7F081C44`, `fn_7F081CE0`, `fn_7F081D34`, `fn_7F081E4C`).

<!-- archive: L8441-L8441 -->
- The class owns the world-entity list at 0x8 (main's `T2SList<ANTWorldEntity>`) and a red-black tree of `{id, count, total}` at 0xC. It loads a level's TRB "Main" table (`ADetailInstanceMesh`, `AWorldSectionVolume`, `ALightAmbient`, `ALightPointSource`, entity classes), creates entities, connects trigger names to props/timers/counters, moves/updates entities, reports id counts at shutdown and creates model attachments for pooled names at `lbl_801959D8`.

<!-- archive: L8442-L8442 -->
- `fn_7F081B60`/`fn_7F081B90` are the out-of-line `T2RedBlackTree<TUnk7F0805A8Value,TUnk7F0805A8Comparator>` constructor/destructor; `fn_7F081BB0`/`fn_7F081BE0` are `TUnk7F0805A8Tree(T2Allocator *)` and its destructor, in that order. Both pairs are renamed in `symbols.txt` so `-frepo` emits the template copies here. `Unk7F081C00` is static with `(Node **, T2GenericRedBlackTree *)`, like `Unk7F081C38`. The list root's `m_pNext` comes from `T2GenericSList::Node`'s inline constructor; a second explicit store adds a saved register.

<!-- archive: L8443-L8443 -->
- The entity-list node is a real base of `ANTWorldEntity` at 0x1C (`T2SList<ANTWorldEntity>::Node`), so main's `T2SList<ANTWorldEntity>::Iterator` is used directly — no hand-made iterator and no byte casts. `ANTWorldEntity::GetEntityNode()` returns `this` as that base: the member-function form makes ProDG emit a plain `addi rX,rY,0x1C` with no null check, which is what `fn_7F080774` and `fn_7F080828` need. `Unk7F080774` converts `TClass::CreateObject()`'s `TObject *` with `static_cast<ANTWorldEntity &>(a_rObject)` via `EntityFromObject`; the reference form has no null check, unlike the pointer form.

<!-- archive: L8444-L8444 -->
- The leftover `[ERROR] ...` string is a `TSTRIPPED` inline member (`UnkStripped00`) of ANTEntityManager, not a free function; `.rodata` 0x80054AE8-0x80054C38 matches the original except the three vtable words the linker fills. The original's `ADetailInstanceMesh` branch also copies `rEntry.m_pPosition` into a dead stack slot at 0x220; writing that assignment to a function-scope `TVector4 vPosition` supplies the ten instructions that align fncmp's colour-string loads, so `check_consts.py` is clean. `fn_7F080B88` is now 394 vs 405 instructions.

## ANTEntityManager: TSingleton second base (constructor and destructor matched)

<!-- archive: L15591-L15598 -->
- `ANTEntityManager : TObject, TSingleton<ANTEntityManager>` (as TGUIManager):
  the constructor stores the singleton pointer between `TObject()` and the
  vtable store; the destructor clears it after the members. The empty base
  is the 4 bytes at 0x4 (was `m_pUnk04`). The pointer is defined with an
  explicit specialization before `ms_iUnk04`, as the original's `.sdata`
  has it first. `_16ANTEntityManager.ms_pSingleton` is now
  `_t10TSingleton1Z16ANTEntityManager.ms_pSingleton` (Unk7F1FD52C.cpp's
  alias updated).

<!-- archive: L15599-L15601 -->
- The constructor's AEntityHash call passed its arguments in the wrong
  order (ints where the floats go): it is
  `Unk7F075F0C(this, -1000.0f, -1000.0f, 1000.0f, 1000.0f, 0xC, 0xC)`.

<!-- archive: L15602-L15604 -->
- The destructor body does not call `m_oEntities.Clear()`; the list's own
  destructor does.

## Wrong virtual slots found by comparing call slots (APropPickupable, APropDoorElectric)

<!-- archive: L16084-L16110 -->
- `game/ANTEntityManager.cpp` (30/37 VERIFIED):
  - The id tree is a map: its value is a key/value pair (entity id,
    TUnk7F0805A8Data {count, total}), as in Toshi's T2Map.
    Unk7F081C00/Unk7F081C38 are Begin()/End() out of line, and
    Unk7F081D34/Unk7F081E4C are Insert(value)/Insert(key, data). All four
    return an Iterator through the hidden return pointer (renamed in
    symbols.txt from the old `Node **` out-parameter forms). Declaring them
    that way fixes the callers' stack layout (Unk7F08186C).
  - Unk7F08186C inlines a Find that returns `End()` when the id is missing
    (ours had used a null pointer, so a new id counted as found). Data is
    read through a `GetSecond()` accessor returning a reference: the count
    folds into `lwz 0x14(rN)`, the total keeps `addi 0x14` + `lwz 4`.
  - Unk7F0809E4 calls slot 11 (Unk7F082B5C, the update), not slot 23. It
    tests `it != Iterator(m_oEntities.End())`: comparing with a temporary
    Iterator keeps `this + 8` computed on every pass, as in the original.
  - Unk7F080878 uses `T2SList::Erase(Iterator)`, now written through the
    item type (`static_cast<T *>(a_oIt)->Next()` converted back), which
    gives the original's null-checked conversions; AAINetwork is unchanged.
  - Unk7F081990 walks the tree with an Iterator and `++it`.
  - Unk7F081A64 tests the flag with `TestUnkB8(4)` (the bool temporary).
  - Unk7F081C44 deletes `[*a_pFrom, *a_pTo)` with Iterator pointers and
    `m_pAllocator->Delete(DeleteNode(pNode))` (the allocator is loaded
    before the destructor call); 1 off (register choice for the node).
  - Unk7F081D34 is the template's Insert body (`New<Node>(value)`, compare,
    link, `T2GenericRedBlackTree::Insert`); 2 off: the original copies the
    12-byte value with direct stack and node offsets, ours through a base
    register.

