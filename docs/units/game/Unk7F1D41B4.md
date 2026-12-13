# Unit notes: `game/Unk7F1D41B4.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F1D3A94.cpp and game/Unk7F1D41B4.cpp (0x7F1D3A94-0x7F1D517C, the weapon upgrade screen's character selection)

<!-- archive: L12720-L12720 -->
- The old unit was two source files: the four upgrade lists (0x7F1D3A94-0x7F1D41B4, `TUnk7F1D3A94`/`3AD0`/`3B0C`/`3B48`, one per character: Jimmy, Timmy, Danny, Bob/DoodleBob, derived from `TUnk7F1D08E0`) and the selection screen `TUnk7F1D41B4` with its jittering hint text `TUnk7F1D4F50` (0x7F1D41B4-0x7F1D517C, the only one with a static initialiser). Its `.rodata` starts at 0x80099C88 (its own `"bad_alloc"` is first; dtk's label at 0x80099C80 swallowed it), the second file's at 0x80099EB8, and the third file (`TUnk7F1D517C`, the info box of `AWeaponUpgradeInfoState.cpp`) starts at 0x8009A0A8 (its own `"bad_alloc"`), not at 0x8009A188: the info box's floats at 0x8009A0F4 and vtable at 0x8009A108 are its own, not "emitted by the previous unit".

<!-- archive: L12721-L12721 -->
- The lists: the character-name strings come from the in-class `GetPictureName` bodies (so they are parsed at the end of each class); the implicit destructors and those bodies are emitted after all the out-of-line functions, in class definition order (Jimmy, Danny, Timmy, Bob) while the vtables come out in reverse (Bob first). The ctor/title/`Unk5`/`GetPlayerIndex` out-of-line functions are in their original source order. A TSTRIPPED `UnkEmpty` defined in the .cpp leaves the empty string the original has after "Bob". All 20 functions verify except the four `Unk5` (`add r4,r29,r4` has its operands swapped in the original; every source form tried, incl. `i + p`, produces `add r4,r4,r29`).

<!-- archive: L12722-L12723 -->
- `TUnk7F1D41B4` derives from `TUnk7F1CEFE4` (not `TUnk7F1CF054`, as the header said). `Tick`, `Unk11` (the "no list is moving" test is a value first: `bIdle` then `continue`), `Unk13`, the hint's `Tick`/`Render`/destructor, the random-offset callback (`GetFloatMinMax(-1.0f, 1.0f)`) and the static initialiser verify; `SetFlag(1, bAnySelected)` gives the shared store. Still differing: the 525-instruction constructor (register allocation: the original keeps 0x10/0x20/0x30 and the list offsets in registers, so the four list constructions were probably an unrolled/inline construct) and `fn_7F1D4E3C` (the neighbour table lookup keeps three induction variables in the original). The table is `.rodata` 0x8009A040 (`s_aNeighbours`).

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L17057-L17064 -->
- AWeaponUpgradeInfoState.h's stand-in `TUnk7F203B2C` (with `Create`
  methods named after the constructors) is gone; the header includes the
  real game/TUnk7F203B2C.h, and game/AWeaponUpgradeInfoState.cpp and
  game/Unk7F1D41B4.cpp build the prompts with `new TUnk7F203B2C(...)`
  instead of `TMalloc` + `Create`. TUnk7F1D517C::Create now has the
  original's `mr r0, r3; stw r0, ...` store of the new prompt (133 → 128
  instructions differing); Unk7F1D41B4's constructor is unchanged (519
  differing).

