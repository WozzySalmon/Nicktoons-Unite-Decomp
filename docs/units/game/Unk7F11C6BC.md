# Unit notes: `game/Unk7F11C6BC.cpp`

Active `NonMatching` unit (remove this file once `Matching`). The older
notes are in [`docs/archive/unit_notes.md`](../../archive/unit_notes.md).

- `game/Unk7F11C6BC.cpp` (AAbilityPod) is real source. All functions match
  except the constructor (99.1%) and `Unk7F11FFF4` (99.4%). AAbilityPod is
  a 0x290-byte `AWorldPropAnimated` (align 0x10, vtable `lbl_80072F28`).
  The 0x60-byte helper at 0x200 is the 0x58-byte `TUnk7F1E6E18` plus 8
  bytes; its two `TPString8`s are at 0x260/0x264. Slot 54 (`fn_7F0846CC`,
  `li r3, 0`) returns `TINT`. `fn_7F312518` is `sinf`.

- 0x178-0x187 is a `TSortedArray<AAbilityPodHint, AAbilityPodHintSort>`
  (grow 10, size 0): hints of {ability id, `TWCHAR *` text}, sorted by id.
  The constructor adds twelve through an inline `AddHint(id, string)`: ids
  9, 10, 11, 13, 14, 15, 1, 2, 3, 5, 6, 4 with strings 0x83-0x8E, then
  calls `Unk7F11ED24()` as a member. Members: m_iUnk170 0, m_iUnk188 0,
  m_fUnk18C/198 0.0f, m_iUnk1B0 0, m_iUnk1B4 1, m_iUnk1B8 0,
  m_oUnk200(GasCloudDP, 0x20, 0.0f), m_oUnk268/27C(0.1f, 0.0f).
  `AAbilityPodHint` needs a copy constructor (one shared temporary slot)
  and a member-wise `operator=` (the insert loops copy word by word).

- Constructor, left: register numbering at the start (the original
  computes the hint temporary's address after the first GetString; ours
  holds it from the top), so one more spill.

- `Unk7F11FFF4` uses `TSortedArray::Find(AAbilityPodHint(id))`: only r5
  and r6 are swapped (the array pointer and the search start 0) in the
  inlined search. TUnk80195D08's two lookups have the same kind of miss.

- The matrix moves in `Unk7F082B5C` and `Unk7F11FD24` go through a
  file-local `TranslateLocal(matrix, x, y, z)`: the original sets the
  offset's w (1.0f) inside an inline function, which stores w through the
  stack pointer instead of the vector's address register. A 3-argument
  `TVector4` constructor that sets w itself gives the same code here, but
  it breaks 8 matched functions in other units that build (x, y, z, 1)
  with the default argument, so it isn't in `TVector4.h`.

- `Unk7F082B5C`'s case 2 tells every target but the first (the iterator
  is advanced once before the loop's first test).
