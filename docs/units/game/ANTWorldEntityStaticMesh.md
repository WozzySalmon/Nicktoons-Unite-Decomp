# Unit notes: `game/ANTWorldEntityStaticMesh.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6913-L6922 -->
- `game/ANTWorldEntityStaticMesh.cpp` (was `game/Unk7F086C64.cpp`) has its real
  source but stays NonMatching: slot 20 (`Unk7F083414__24ANTWorldEntityStaticMeshPvi`)
  is 166 vs 185 instructions, 173 differing; `tools/fncmp.py --all` reports
  16/19 VERIFIED, 2 UNVERIFIED (the `_GLOBAL_` pair) and that one difference.
  This is a 0x100-byte world entity whose mesh object at 0xD0 holds a
  rotation/translation-derived bounding volume and a model instance. Slot 34
  reads the "Model" property and asks the manager at lbl_80195870 to attach
  it; slot 20 transforms the mesh's two vectors, tests a 0x10-byte plane list,
  and switches the state word at 0xCC; slots 17/18 are the getter/setter of
  the flag at 0xF0.

<!-- archive: L6923-L6928 -->
- The manager is main's `TUnk80195870::ms_pSingleton` with the real
  `const TString8 *` name argument and no default: this unit passes
  `&TPooledString8::m_oString` or `&TPString8::ms_sEmpty`, and main's
  `ACrystal.cpp` passes `TNULL` as the name with the comment about r4.
  `Unk7F059FB8` and `TUnk7F086FF4` were added to main's headers where this
  unit needed them; no other unit's source was changed.

<!-- archive: L6929-L6933 -->
- `TUnk7F059C10+0x8` is now declared as `TUnk7F086FF4 *m_pUnk8` with a
  `TVector4 m_vUnk00` at 0, so slot 20 copies the four words as the original
  does. The state word at +0x24 is `TINT m_iUnk24`. The second vector is
  reached from `m_oUnkD0.m_pUnk2C` (the model instance) through two
  `TUnk7F2A7624` pointers, not from the first record, as the asm shows.


## Current blocker (`Unk7F083414`, 6 differ)

Two scheduling swaps in the bounding-sphere centre setup, and the two later
`bVisible` tests branch to different places (GCC threads the second test
into the `m_ucUnkB8` flag branches). File-local helpers `TransformCentre(TVector4 &,
TVector3 &)` and `SetVisible(TINT8 &, TBOOL)` matched and the unit linked,
but the review rejected them as workarounds. An `ANTWorldEntity` member
setter doesn't stop the jump threading (2 differ with TransformCentre). The
review's lead: a one-byte flags wrapper type for `m_ucUnkB8` across the repo.
