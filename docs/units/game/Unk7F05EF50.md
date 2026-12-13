# Unit notes: `game/Unk7F05EF50.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Split into ten units

- The original was ten source files (ten `"bad_alloc"` blocks in its
  `.rodata`); it is now `Unk7F05EF50`, `Unk7F060420`, `Unk7F060754`
  (effect mesh maker), `Unk7F06095C` (skin), `Unk7F060AB4` (world),
  `Unk7F060BF0`, `Unk7F060D94`, `Unk7F06139C`, `Unk7F062310` (code from
  0x7F062284) and `Unk7F062634`. The notes below that say
  `game/Unk7F05EF50.cpp` refer to the whole range.
- Linked: `Unk7F060420`, `Unk7F060BF0`, `Unk7F060D94`, `Unk7F062634`.
  `Unk7F062634` owns `.bss` 0x80125800-0x80126804 (the block pool), defines
  the CollisionMask table, and its `_GLOBAL_.I` was renamed
  (the original's is named after the map tree's constructor, a template
  instance the original emitted in that file and the linker dropped).
- `AModelLoader.h` no longer includes `AGUITextureFactory.h`: its
  `TTextureFactory.h` static inlines put two HAL name strings into every
  pool. `AModelLoader.cpp` and `TUnk7F057970.cpp` include it themselves.

## game/Unk7F055728.cpp (0x7F055728-0x7F05DBBC, in progress, NonMatching)

<!-- archive: L12297-L12303 -->
- `game/Unk7F05EF50.cpp` (0x7F05EF50-0x7F062D44, `NonMatching`; source started, first ~25 functions): the model manager `TUnk7F05EF50` (AApplication+0x40), then `AModelLoader`'s TRB callbacks and the mesh makers; the rest (about 0x7F060BF0 onwards: a scene/"IFSYS" TRB loader with `VFactories`/`IFactories`/`Storage` strings) is not written yet.
  - Layout: a 4-byte singleton base (`TUnk7F05EF50Base`, stores `lbl_801958A0`, not a `TSingleton` because the pointer is the main program's), `T2Map<TString8, TUnk7F05ABDC *, Unk7F05EF50Comparator> m_oModels` at 4, and two `T2SList<JobNode>` at 0x1C (jobs loading) and 0x20 (spare jobs). `JobNode` is 0x80 bytes: a list link, an `AModelLoaderJob` at 4 and the entry it loads at 0x7C. `TUnk7F05ABDC` (0x58 bytes, vtable at 0x54) is the map's entry; its code is still in the previous unit, so it keeps address names. Keys are lower-cased (`oName = oName.MakeLower()`).
  - The map's out-of-line members (tree ctor/dtor, map ctor/dtor, `Begin`, `End`, `Erase`, `Clear`, tree `Insert`, map `Insert`, `Remove`) are written as explicit specialisations exactly as in `AKeyFrameLibraryManager.cpp`: all of them match the original's `fn_7F05FFCC`..`fn_7F060374`.
  - Matching so far (code identical; shown UNVERIFIED by fncmp only because the map members still have `fn_` names in symbols.txt): `fn_7F05EF50` (ctor), `~TUnk7F05EF50`, `fn_7F05F088`, `fn_7F05F15C`, `fn_7F05F25C`, `fn_7F05F37C`, `fn_7F05F410`, `fn_7F05F5A4`, `fn_7F05F5F4`, `fn_7F05F640`, `fn_7F05F680`, `fn_7F05FAA0`, `fn_7F05FD70`, `fn_7F05FE2C`, `fn_7F05FF4C`.
  - Idioms: the loop tests that compile to a direct `cmpw`/`beq` are written on the node pointers (`it.m_pNode == oEnd.m_pNode`), while a `TBOOL` made from `it != oEnd` gives the `li 1 / li 0 / cmpwi` form the original has in `fn_7F05F15C`/`fn_7F05F25C`; `Find` goes into a named `oFound` local that is then assigned to `it` (the original's stack has `it`, the `Find` result and the `End` result in separate slots); map loops use the prefix `++it` (the postfix makes a copy on the stack). `fn_7F05F9DC`/`fn_7F05F45C` (T2SList iteration) and `fn_7F05F710`/`fn_7F05F858` (stack slot order of the `Find` temporary and the iterator) still differ by a few instructions.
  - `AModelLoader::Unk7F05DEEC` and `GetMaterial` are `static` (their first argument is the shader in r3, not a `this`): `Unk7F05DEEC` is now VERIFIED in `AModelLoader.cpp`. `AModelLoader::Unk7F0605D0` (the TRB callback, now `TBOOL (TTRB *, TModel *)`) and its three mesh makers (`fn_7F06095C` skin type 0, `fn_7F060AB4` world type 2, `fn_7F060754` effect type 7) are written; they are 5-20 instructions off, only in the order of the loop pre-header (the original hoists `lis` of the format string and `li 1` before `li 0` of the byte offset) and in `Unk7F0605D0`, where it computes `&m_LODs[0]` inside the `if`.

## APropInteractable (game/Unk7F1617F0.cpp): statics, debris spawner, two more matches

<!-- archive: L16940-L16945 -->
- `game/Unk7F05EF50.cpp`: `Unk7F0626F4` (collision group name to mask,
  was `fn_7F0626F4`) is a counted loop over the five-entry table (the
  original's `cmpw` on the pointer); `Unk7F062634` (fills the 0x50-byte
  block pool, was `fn_7F062634`) is a plain `for` over 0x400 (GCC counts it
  down itself; a written `do`/`while` count-down sets the counter first).
  AApplication's and the collision header's declarations follow the names.

## game/Unk7F05EF50 and game/AKeyFrameLibraryManager: map Clear

<!-- archive: L17845-L17850 -->
- Both maps' `fn_7F0600B0` / `0x7F053378` are `T2RedBlackTree::DeleteNodes
  (Iterator *, Iterator *)` written as in AInputMap (VERIFIED); the
  keyframe one had been named `Erase(Node *&, Node *&)` (now in
  rejected_renames.tsv). Clear calls `this->DeleteNodes(&it, &end)` and
  verifies too.

## game/Unk7F05EF50: Unk7F06139C verified

<!-- archive: L17909-L17914 -->
- `TUnk7F0613D4::Unk7F06139C` keeps the region address in a local
  (`TUINT8 *pRegion = lbl_80125780; Unk8003CA5C(pRegion); return
  pRegion;`): the original builds the full address once in a saved
  register; using the array name twice rebuilds the low half each time.
  Renamed from `fn_7F06139C`.

## game/Unk7F05EF50: model loads by file and by name verified

<!-- archive: L17933-L17938 -->
- `Unk7F05F710(TFile *, const TString8 &)` and
  `Unk7F05F858(const TString8 &, const TString8 &)` return `TTRUE` when the
  name is already in the model map; otherwise they make the entry and
  insert it. Both declare a map iterator they never read: the original
  stores its 0 to the stack before `pEntry = TNULL` (a stripped assert's
  operand, likely). VERIFIED.

<!-- archive: L17939-L17946 -->
- `Unk7F05F45C` (the shutdown: wait for each active job, delete it, then
  free the spare jobs and the models) is 82 vs 82, 19 differ. The original
  keeps `&pNode->m_oJob` in a register across the spin on
  `IsFinished()` and reuses it as the job destructor's `this`; ours folds it
  into `12(r31)`. The free-list loop also reads `Begin()` through the
  `&m_oFree` register. A reference, a helper, `IsEmpty()`, `DeleteAll()`
  and a node accessor changed nothing (`DeleteAll()` made it worse).

## game/Unk7F05EF50: the block and owner pools all verify

<!-- archive: L17949-L17953 -->
- `TUnk7F062758`'s two drains (`Unk7F06283C`, `Unk7F062898`) and
  `TUnk7F0628F4`'s (`Unk7F062AB0`, `Unk7F062B1C`) return `void`. With a
  stack pointer return the exit path gets its own `mr r3,rStack`; with
  `void` the scheduler hoists the loop body's `mr r3,rStack` above the
  `beq`, as in the original. Both `m_oFree.X()` and `pStack->X()` match.

<!-- archive: L17954-L17958 -->
- `TUnk7F0628F4::Unk7F0629E0` takes an owner from `m_oFree` (0x0) and
  pushes it on `m_oInUse` (0x18); the old source had the stacks swapped.
  It and `TUnk7F062758::Unk7F0627AC` declare the result `= TNULL` after
  the early return and then assign it: the original stores the 0 (it is in
  memory because `Push` takes it by reference) before the `Top()` call.

<!-- archive: L17959-L17962 -->
- The owner pool's constructor is `: m_oFree(-1), m_oInUse(-1)` with a
  `for (i = 0; i < 5; i++)` loop; its destructor calls `Unk7F062B1C()`
  then `delete m_oFree.Top(); m_oFree.Pop();` until empty (`delete` does
  the null test).

<!-- archive: L17963-L17966 -->
- The seven are renamed to their compiled names; the stand-ins in
  `TUnk7F0628F4.h`, `AGameLoader.cpp`, `Unk7F062D44.cpp`,
  `Unk7F064A8C.cpp` and `Unk7F069444.cpp` use the new labels.

