# Unit notes: `game/Unk7F02E34C.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Hidden source files split out and linked

<!-- archive: L13105-L13109 -->
- `game/AGUIAudioContext.cpp` (Matching, 0x7F02FF58-0x7F03014C, `.rodata`
  0x80048860-0x800488B8): the destructor is out of line. The rest of the old
  range is `game/Unk7F02E34C.cpp`. The `.rodata` first assigned to the old
  unit belonged to the earlier file, not to AGUIAudioContext: check whose
  code references a block before assigning it.

<!-- archive: L13112-L13117 -->
- `game/Unk7F02E34C.cpp` was two files: `game/TUnk801956B4.cpp`
  (0x7F02E34C-0x7F02F338, the command queue; its block 0x80048778-0x800487A0
  is "bad_alloc" and its vtable) and the rest (TUnk801956B8 and TUnk7F02FA7C,
  block 0x800487A0-0x800487F8; the "bad_alloc" at 0x800487F8 is the next
  file's).

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L17336-L17338 -->
- `game/Unk7F02E34C.cpp`: the command array's end iterator constructor
  (`TUnk7F02F1DCIterator(array, TUnk7F02F1F0Tag)`: index = the array's
  count) verifies.

## Small fixes from the one-instruction-longer list

<!-- archive: L17996-L17999 -->
- `TUnk7F02FA7C::Unk7F02FAC8` (game/Unk7F02E34C.cpp): `m_pEntries = new
  TUnk7F2ABEBCEntry[4]; m_iCount = 4;` (the array pointer straight into the
  member gives the original's register order) and
  `Unk7F02FCFC(m_bUnk9 == 1)` (`xori; subfic; adde`). VERIFIED.

<!-- archive: L18000-L18004 -->
- Left in game/Unk7F02E34C.cpp: `TUnk801956B4::Unk7F02E498` (31 vs 61)
  never reads its `TINT` argument; the original stores the never-set r28
  into the entry's 0x10 word after building a default entry
  (`{-1, -1, 7, 0}, 5, 4, 0`) and copies the command through a temporary
  twice.

