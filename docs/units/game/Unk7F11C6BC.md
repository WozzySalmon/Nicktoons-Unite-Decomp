# Unit notes: `game/Unk7F11C6BC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10394-L10399 -->
- `game/Unk7F11C6BC.cpp` (AAbilityPod) is real source, NonMatching (17 of 30
  functions match). AAbilityPod is a 0x290-byte `AWorldPropAnimated` (align
  0x10, vtable `lbl_80072F28`). Its constructor (`fn_7F11C754`, 2307
  instructions) is not written yet. The 0x60-byte helper at 0x200 is the
  0x58-byte `TUnk7F1E6E18` plus 8 bytes; its two `TPString8`s are at
  0x260/0x264. `fn_7F11FFF4` binary-searches the hint table by `m_iUnk174`.

<!-- archive: L10400-L10401 -->
- Slot 54 (`fn_7F0846CC`, `li r3, 0`) returns `TINT`. `fn_7F312518` is
  `sinf`.

## game/Unk7F11C6BC: AAbilityPod constructor written (near-miss, 2309 vs 2307), destructor verified

<!-- archive: L17853-L17857 -->
- Pool fixed (+1,100 counted): `Unk7F082B5C` had a dead `fScale`, so its
  0.1875 and -0.1 were dropped; the value is the transformed vector's y,
  `TVector4(0, -((sinf(t) + 1) * 0.1875f + -0.1f), 0, 1)` transformed into
  `mBone.GetTranslation()` (the original's `fnmadds` needs the `+ -0.1f`).
  A trailing `-1.0` stand-in follows `Unk7F084834`'s constants.

<!-- archive: L17858-L17866 -->
- 0x178-0x187 is a `TSortedArray<AAbilityPodHint, AAbilityPodHintSort>`
  (grow 10, size 0): hints of {ability id, `TWCHAR *` text}, sorted by id
  (the old `TAbilityPodHintArray` view was the new[] cookie). The
  constructor adds twelve through an inline `AddHint(id, string)`: ids
  9, 10, 11, 13, 14, 15, 1, 2, 3, 5, 6, 4 with strings 0x83-0x8E, then
  calls `Unk7F11ED24()` as a member (the original passes `this`; it was
  declared static). Members: m_iUnk170 0, m_iUnk188 0, m_fUnk18C/198 0.0f,
  m_iUnk1B0 0, m_iUnk1B4 1, m_iUnk1B8 0, m_oUnk200(GasCloudDP, 0x20, 0.0f),
  m_oUnk268/27C(0.1f, 0.0f).

<!-- archive: L17867-L17868 -->
- `AAbilityPodHint` needs a copy constructor (one shared temporary slot)
  and a member-wise `operator=` (the insert loops copy word by word).

<!-- archive: L17869-L17871 -->
- Left: register numbering at the start (the original computes the hint
  temporary's address after the first GetString; ours holds it from the
  top), so one more spill (2 instructions).

<!-- archive: L17872-L17875 -->
- `TUnk7F1E1E94`'s `fn_7F1E1EE8` is its real destructor
  `_._12TUnk7F1E1E94` (verified; `Unk7F1E1EE8(TINT)` rejected), so the
  destructor body is only the four releases (the last one clears 0x1C4
  again, as in the original) and the members destroy themselves: VERIFIED.

<!-- archive: L17876-L17880 -->
- `Unk7F11FFF4` now uses `TSortedArray::Find(AAbilityPodHint(id))` with the
  iterator declared first (112 vs 114: the original keeps `&it` and the
  key pointer in registers). TUnk80195D08's two lookups were rewritten the
  same way (`if (m_iUnk14 != 11) { Iterator it = ...; return ...; } return
  0;`), each 2 instructions off for the same reason.

<!-- archive: L17881-L17883 -->
- `TUnk7F1CE928::Unk7F1CE6C4` takes two `const TWCHAR *` (its mangled
  name says so).

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21594-L21594 -->
  - game/Unk7F11C6BC `AAbilityPod::Unk7F082B5C`: case 2 tests `m_fUnk18C < 3.0f` (not 0.15f).

## game/Unk7F11C6BC: AAbilityPod::Unk7F084834 matches (behaviour fixes)

<!-- archive: L21636-L21645 -->
- The old source was wrong in three places, now fixed from the
  disassembly: the closed/owner case returns (0, 0, 0, 1), not (0, 0, 1, 1);
  the push direction (owner minus pod, normalised in XZ, times 4) is used
  when `a_rcVec.y > 0.95` (NaN-safe `!(y <= 0.95f)`), not when `y >= 0.95`;
  and the other case scales by `a_pMotor->Unk11()` (slot 0x58 on the motor
  itself), not by its owner's. The returns construct in the return slot
  (`return TVector4(...)`, `return v * 4.0f`), and both positions come from
  `ANTWorldEntity::GetTranslation()` (a reference: the pod's components are
  loaded first).

