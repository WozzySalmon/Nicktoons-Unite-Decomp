# Unit notes: `game/TUnk7F14BA28.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8206-L8211 -->
- Split into two units: `game/TUnk7F14BA28.cpp` (0x7F14BA28-0x7F14C018) has
  its own "bad_alloc" block at 0x8007FF78 ("bad_alloc", "data\\common\\%s",
  "Powerup.trb", its vtable; no TRenderName strings, so only the headers it
  needs) and owns the `.sdata` pointer lbl_80195BDC to its format string.
  `APropBubblePlatform` (from 0x7F14C018, block 0x8007FFB8-0x80080348) is
  linked.

## More TSingletons: TUnk7F02132C (animation table) and TUnk7F1F9CB0 (effect manager)

<!-- archive: L15636-L15640 -->
- TUnk7F14BA28 (the "Powerup.trb" table, APropBubblePlatform) is a
  TSingleton too: destructor matches; the constructor is 5 off (the
  original stores the table's allocated size and entries before loading
  the file name; a member-constructor form and both store orders did not
  change that).

<!-- archive: L15641-L15642 -->
- TUnk7F1FFB9C's constructor matches with a plain indexed loop over its fifteen pairs (the draft's counted-down do/while gave other registers).

