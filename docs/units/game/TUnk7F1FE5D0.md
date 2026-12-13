# Unit notes: `game/TUnk7F1FE5D0.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## ADPL1RatCatchingState split into five files

<!-- archive: L20510-L20515 -->
- TUnk7F1FE5D0 (`Unk7F1FF6C8` differs) and TUnk7F1FFB9C (`Unk7F1FFE94`
  differs) have matching `.rodata` now: TRenderName.h then
  TTextureFactory.h, a `TSTRIPPED` -1.0f stand-in at the end of each, and
  TUnk7F1FE5D0.cpp defines the debris model name table `lbl_800B82B4`
  (`.data` 0x800B82B4, not yet in its `splits.txt` range).

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20664-L20670 -->
- `game/TUnk7F1FE5D0.cpp` `Unk7F1FF6C8` (66 off, same count): register
  allocation; the original keeps the 0 for `m_pUnk40 = TNULL` in a saved
  register outside the loop (one more saved register). `tools/loopdump.sh`
  shows why: the outer loop is 72 real insns in the second loop pass and
  the zero (one use, life 1) is "not desirable" to move, so the
  original's loop must have been 70 or fewer. `for (;;)`/`break`,
  `++iName > 3`, `>= 4` and a `do`/`while` outer loop leave it unchanged.

