# Unit notes: `toshi/Unk7F2A40E0.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

**Why it doesn't link yet:** every function matches; only the order of
RenderIfVisible's constants differs. The original has 1.0f before 0.0f, 0.2f,
0.25f and 16.0f, so something before the `m_fRadius <= 0.0f` test used 1.0f and
left no instruction. A float local that starts at 1.0f at the top and is set
again before it is read (five locals tried, eight places) gives that order but
swaps f0 and f13 in the seven instructions that work out `m_fFadeStart` and
`m_fFadeRangeInv`, so it isn't the whole answer.

<!-- archive: L290-L318 -->
- The old `game/Unk7F2A3C18.cpp` and `game/Unk7F2A4BBC.cpp` (class
  stubs) held five render files, one `"bad_alloc"` each:
  `toshi/TCameraObject.cpp` (0x7F2A3C18-0x7F2A40E0, OpenBarnyard's with
  out-of-line setters and getters; 13 of 15 match, the centre setters
  differ in one register), `toshi/Unk7F2A40E0.cpp` (OpenBarnyard's
  TSceneObject; here `TSceneObject` is another class, a TResource plus a
  flag in `toshi/TSceneObject.cpp`, so it keeps an address name; all 9 match), `toshi/TManagedModel.cpp`,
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

