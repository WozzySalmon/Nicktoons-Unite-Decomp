# Unit notes: `game/AKeyFrameLibraryManager.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8122-L8143 -->
- `game/AKeyFrameLibraryManager.cpp` (was `game/Unk7F051598.cpp`) has its real
  source but stays NonMatching. The dtk unit is 0x2200 bytes: only
  0x7F052BAC-0x7F053798 belongs to AKeyFrameLibraryManager. The 47 functions
  at 0x7F051598-0x7F052A74 are another source file's code (a TGenericEmitter
  subclass and the movie/viewport code) and are NOT decompiled here. They
  need their own unit before this one can be linked Matching; their original
  bytes are still linked. They are, in address order:
  fn_7F051598, fn_7F0515F8, fn_7F051654, fn_7F051664, fn_7F051670,
  fn_7F051674, fn_7F051678, fn_7F051680, fn_7F0516AC, fn_7F0516B4,
  fn_7F0516BC, fn_7F0516C4, fn_7F0516CC, fn_7F0516D0, fn_7F0516D4,
  fn_7F051708, fn_7F051784, fn_7F0517B4, fn_7F051820, fn_7F051878,
  fn_7F051984, fn_7F051A5C, fn_7F051B74, fn_7F051BC4, fn_7F051D04,
  fn_7F051F30, fn_7F052004, fn_7F05208C, fn_7F05224C, fn_7F052284,
  fn_7F0522D8, fn_7F052308, fn_7F052338, fn_7F052394, fn_7F052430,
  fn_7F052464, fn_7F052524, fn_7F0525CC, fn_7F0525F8, fn_7F052618,
  fn_7F052638, fn_7F05265C, fn_7F052664, fn_7F05266C, fn_7F052674,
  fn_7F052A34, fn_7F052A74.
  OpenBarnyard supplies the class, member and LoadLibrary/UnrefLibrary/
  UnloadAllLibraries names; the tree helpers keep their addresses' names.
  The class is OpenBarnyard's AKeyFrameLibraryManager in an older form: a
  TString8-keyed T2Map of TKeyframeLibrary* at 0x8, a TMutex at 0x20, and its
  singleton pointer in .sdata.

<!-- archive: L8144-L8152 -->
- The T2Map/T2RedBlackTree template copies match after explicit
  specialisation of the eleven copies the original emits here. The generic
  T2Pair is used: its two constructors now copy m_First with TString8's copy
  constructor, as fn_7F0534E4/fn_7F05363C prove (the previous body assigned
  it). T2Map::Clear and T2RedBlackTree::Erase are defined in the .cpp:
  inline definitions get folded into Clear/UnloadAllLibraries, while the
  original calls them out of line. Erase's loop (fn_7F053378,
  42 vs 43 insns) and the five real member functions differ in register
  allocation/loop shape.

<!-- archive: L8153-L8156 -->
- TRenderInterface's member at 0x160 is named m_pKeyframeLibraryManager: this
  unit and TModel.cpp both read it (main's helper used a cast from
  GetSingleton()+0x160). The header change keeps the object's size and the
  compiled addressing identical.

<!-- archive: L8157-L8160 -->
- The unit's .rodata starts at the "bad_alloc" at 0x8004E9E0, but the
  "%s.tkl" string its LoadLibrary functions use is at 0x8004EA2C, inside an
  earlier source file's block. Splitting the unit further is needed before
  this .cpp could be linked Matching.

## game/Unk7F014118.cpp split into three files (AModelViewState, TUnk7F0147DC, ADialogHudElement)

<!-- archive: L13361-L13362 -->
- `AKeyFrameLibraryManager::LoadLibrary(const TCHAR *)` takes a second,
  unread `TTRB *` (OpenBarnyard's): both callers pass `r5 = 0`.

## game/Unk7F05EF50 and game/AKeyFrameLibraryManager: map Clear

<!-- archive: L17845-L17850 -->
- Both maps' `fn_7F0600B0` / `0x7F053378` are `T2RedBlackTree::DeleteNodes
  (Iterator *, Iterator *)` written as in AInputMap (VERIFIED); the
  keyframe one had been named `Erase(Node *&, Node *&)` (now in
  rejected_renames.tsv). Clear calls `this->DeleteNodes(&it, &end)` and
  verifies too.

## Routine .rodata fixes (batch)

<!-- archive: L21151-L21157 -->
- AKeyFrameLibraryManager (done by hand): `TRenderName.h` after `<new>`;
  the manager's functions in the original order (ctor, dtor,
  UnloadAllLibraries, UnrefLibrary, UnloadLibrary, the two LoadLibrary);
  the map's explicit specialisations are declared at the top and defined
  after them, in the original's order. `.rodata` matches; UnloadAllLibraries
  and UnloadLibrary still differ as before.

