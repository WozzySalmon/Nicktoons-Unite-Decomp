# Unit notes: `toshi/TSceneObject.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L290-L318 -->
- The old `game/Unk7F2A3C18.cpp` and `game/Unk7F2A4BBC.cpp` (class
  stubs) held five render files, one `"bad_alloc"` each:
  `toshi/TCameraObject.cpp` (0x7F2A3C18-0x7F2A40E0, OpenBarnyard's with
  out-of-line setters and getters; 13 of 15 match, the centre setters
  differ in one register), `toshi/Unk7F2A40E0.cpp` (OpenBarnyard's
  TSceneObject; here `TSceneObject` is another class, a TResource plus a
  flag in `toshi/TSceneObject.cpp`, so it keeps an address name; 8 of 9 match,
  RenderIfVisible doesn't), `toshi/TManagedModel.cpp`,
  `toshi/TIndexFactoryResourceInterface.cpp` and
  `toshi/TIndexPoolResourceInterface.cpp` (the last three linked; TResource,
  `include/toshi/TResource.h`, has five virtual functions after the
  destructor). Found there:
  - Each file's `.rodata` has `""` and the `"[ERROR] %s is to long..."`
    message after `"bad_alloc"` (so the message is at +0x10, not +0xC as in
    TSkeleton.cpp): `include/toshi/TRenderName.h` has an inline SetName
    with both, OpenBarnyard's TMaterial::SetName plus a TNULL test.
  - In `toshi/TCameraObject.cpp`, Min/Max through references matched as
    `const T *p = &a; if (!(a >= b)) p = &b; return *p;` (the first argument
    preset, `cror; bso`); every `?:` form presets the other one.
    (`TMath::Min` in `include/toshi/TMath.h`, used by `AParticleDrag`,
    matches in another shape: see the AParticleDrag entry.)
  - `(1.0f / 180.0f) * PI` is folded one step at a time (0x3C8EFA36);
    `PI / 180.0f` gives 0x3C8EFA35.
  - fncmp compares one function at a time, but the link needs the file's
    function order: TIndexPoolResourceInterface has Create before OnDestroy,
    and in the other order every function verified but both OKs failed.
  - `m_eFlags(0)` in the initialiser list and `m_eFlags = 3;` in the body
    kept the zero in a saved register across the member's constructor
    (TUnk7F2A40E0's constructor).

<!-- archive: L1144-L1156 -->
- `toshi/TSceneObject.cpp` (was `game/Unk7F2B1AA0.cpp`) has its real source but
  stays NonMatching: `TSceneObject` (OpenJPOG's scene resource, `TResource` plus
  a 4-byte flag at 0x2C, initialised to 2 and marked as a scene object) and its
  empty subclass `TNullSceneResource`. The constructor, both destructors, the
  class registration, the static initialiser and the matrix-copy override all
  pass `fncmp`; the three recursive child walkers
  (`fn_7F2B1C00`/`fn_7F2B1C78`/`fn_7F2B1D08`) are one instruction longer:
  the original folds the loop-entry test into the copy (`mr. r11,r30; beq`),
  while every source form tried emits `cmpwi r30,0; beq; mr r11,r30` (or puts
  the `Child()` load in r11). The rest of each loop is instruction-identical.
  Their flags use `m_eState` directly; `Update`/`Render` are OpenJPOG's, the
  other two keep address names. The four virtuals are the last four slots of
  the two 12-slot vtables; the constructor writes flag 2 and `STATE_SCENEOBJECT`.

<!-- archive: L1157-L1163 -->
- The unit's `.rodata` is `0x800B10C8-0x800B1220` (`bad_alloc`, the two
  `"[ERROR] ..."` strings, two vtables and two class names; the next unit's
  `"bad_alloc"`, in `toshi/TViewport.cpp`, starts at 0x800B1220). Both labels
  crossing the ends needed `split_labels` (0x800B10C8 and 0x800B1220). Its two
  `TClass` objects are `0x801338F0-0x80133950`; the compiled `.rodata` differs
  from the original only in the 96 vtable relocation words, which the linker
  fills.

<!-- archive: L1164-L1169 -->
- Adding `inline TBOOL TResource::IsSceneObject() const` to
  `include/toshi/TResource.h` to write the loops in OpenJPOG's style made GCC
  emit an out-of-line copy of it in every unit with a `TResource`-derived
  vtable, shifting all vmtext code by 12 bytes and breaking the `OK` check.
  It was reverted; the loops use `m_eState` directly. Do not add inline
  members to a header class whose vtable is emitted elsewhere.

