# Unit notes: `toshi/Unk7F2A40E0.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

**Why it doesn't link yet, and why objdiff doesn't count RenderIfVisible
(99.6%):** all its instructions match, but its constants are in another order.
The original has 1.0f before 0.0f, 0.2f, 0.25f and 16.0f, so something before
the `m_fRadius <= 0.0f` test used 1.0f and left no instruction. The untouched
64 bytes (the DEADLOCAL matrix) lie between vDiff at 0x8 and the sphere at
0x58, although vDiff is used last. Both fit one inline function called before
the sphere is made, with a frame of 0x50 bytes and 1.0f in it, whose code all
went away; vDiff (in an inline too: OpenBarnyard's RenderIfVisible ends in
`return Render(pContext->GetClipFlags(), bounding.GetOrigin());`) then reuses
the first 16 bytes. Which function isn't known. A float local that starts at
1.0f and is set again gives the order but swaps f0 and f13 in the seven
instructions that work out `m_fFadeStart` and `m_fFadeRangeInv`.

<!-- archive: L290-L318 -->
- The old `game/Unk7F2A3C18.cpp` and `game/Unk7F2A4BBC.cpp` (class
  stubs) held five render files, one `"bad_alloc"` each:
  `toshi/TCameraObject.cpp` (0x7F2A3C18-0x7F2A40E0, OpenBarnyard's with
  out-of-line setters and getters; 13 of 15 match, the centre setters
  differ in one register), `toshi/Unk7F2A40E0.cpp` (OpenBarnyard's
  TSceneObject; here `TSceneObject` is another class, a TResource plus a
  flag in `toshi/TSceneObject.cpp`, so it keeps an address name; 8 of 9 match,
  RenderIfVisible all but the order of its constants), `toshi/TManagedModel.cpp`,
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

