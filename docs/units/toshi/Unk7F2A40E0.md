# Unit notes: `toshi/Unk7F2A40E0.cpp`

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

