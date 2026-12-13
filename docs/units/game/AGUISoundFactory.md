# Unit notes: `game/AGUISoundFactory.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1826-L1838 -->
- `src/game/AGUISoundFactory.cpp` (was `game/Unk7F035548.cpp`) has its real
  source but stays NonMatching. `AGUISoundFactory` (0x14 bytes, parent
  `TGUISoundFactory`) is the game's sound-name lookup: a sorted array of
  0xC-byte entries (name, sub name, 16-bit sound ID), found by binary search
  over pooled-string pointers, with an empty sub name sorting first. Both
  `GetSoundID` and the second virtual slot contain the same search code, and
  the third slot returns a default-constructed `PPropertyName`. The
  constructor, destructor, both create functions, GetClass, the empty
  class-initialisation functions, both static wrappers and
  `Unknown_0x1C` are verified; the two searches (142 vs 157 instructions)
  and the constructor (two store/move instructions swapped) are not. ProDG
  chooses different registers and stack slots in the searches and puts the
  return-register move before the last field store in the constructor.

<!-- archive: L1839-L1848 -->
- `include/toshi/PPropertyName.h` is new, with OpenBarnyard's layout: two
  `TPString8` members, `m_strName` and `m_strSubName`, and its `GetName` /
  `GetSubName` accessors. The empty constructor is `fn_7F2869F8`, the
  assignment is `fn_7F286EC4`. `Compare` is a helper only inlined here: it
  compares the pooled name pointers and then the sub names, sorting an empty
  sub name before a non-empty one. `fn_7F0288D4` is the compiler-written
  destructor, with GCC's in-charge bit (2 = release both strings, 3 = also
  free the object); it is declared `~PPropertyName()` with no `__asm__`
  label and renamed to `_._13PPropertyName` in `symbols.txt`. An `__asm__`
  label on a non-virtual destructor makes ProDG drop the call.

<!-- archive: L1849-L1855 -->
- `include/toshi/TGUISoundFactory.h`: the original's slots 4 and 5 are not
  `void` functions as OpenBarnyard's header had: `AGUISoundFactory`'s code
  gives slot 4 the same `(const PPropertyName&)` argument and `TINT16` return
  as `GetSoundID`, and slot 5 returns a `PPropertyName` by value (hidden
  result pointer in r3, unused `this` in r4). The declarations were changed
  accordingly; `GetSoundID` keeps OpenBarnyard's name and slots 4 and 5 keep
  the header's `Unknown_` names.

<!-- archive: L1856-L1858 -->
- The unit's `.rodata` is 0x80048E50-0x80048EB8 (`bad_alloc`, vtable,
  class name); the next unit's `bad_alloc` starts at 0x80048EB8. Its `.bss`
  is the 0x30-byte `ms_oClass` at 0x800E8DF4.

<!-- archive: L1859-L1861 -->
- `fn_7F0288D4` (in `game/AInputMap.cpp`'s range) is renamed
  `_._13PPropertyName` so that the `~PPropertyName()` calls here verify by
  address.

