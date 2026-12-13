# Unit notes: `game/TUnk7F1D517C.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8524-L8524 -->
- `game/AWeaponUpgradeInfoState.cpp` (was `game/Unk7F1D517C.cpp`) has its real source but stays NonMatching: the unit also holds the GUI info box `TUnk7F1D517C` (constructor fn_7F1D517C), whose vtable (lbl_8009A108) and 1.0f/0.0f/-5.0f/5.0f constants are emitted by the *previous* unit, before this unit's `"bad_alloc"` block. Declaring its virtual destructor here makes ProDG emit its own vtable and put an extra 0xE8 bytes in this unit's `.rodata`, so the unit cannot be linked byte-for-byte without either a hand-written vptr store (not allowed) or moving the previous unit's data. The unit evidently holds two original source files: fn_7F1D517C, fn_7F1D520C, fn_7F1D5448, fn_7F1D5590, fn_7F1D5630, fn_7F1D5634 and fn_7F1D5698 (the info box), which use lbl_8009A0F4/lbl_8009A0F8/lbl_8009A0FC/lbl_8009A100 and lbl_8009A108, belong to the earlier one; everything from fn_7F1D5710 on belongs to AWeaponUpgradeInfoState's file. Splitting the unit there moves those seven functions and their constants with it. Done: the info box is now `game/TUnk7F1D517C.cpp` (0x7F1D517C-0x7F1D56A0, `.rodata` 0x8009A0A8-0x8009A188, its own "bad_alloc" block), and AWeaponUpgradeInfoState (from 0x7F1D56A0) is linked. Two fixes made its `.rodata` identical: its virtual functions are ordinary (not `inline`) definitions, so the vtable follows OnInsertion's floats (the original's static initialiser comes after all of them), and `ms_aUpgradeText`/`ms_wszFormat` are `extern const` tables defined after the constructor (its "GoddardInterfaceMap" string comes first).

## MemClear argument order (solved)

<!-- archive: L15490-L15497 -->
- Several originals load the size (`li r4`) before the address (`addi r3`)
  for `TUtil::MemClear`. Solved by declaring `MemClear` as returning `void *`
  (`return memset(...)`, same code in TUtil): the constructors of AFXMesh,
  ASkinMesh, APropGoddard, ANTCharEntity (0x7F078DE0), TUnk7F03800C,
  TUnk80195D1C and TUnk7F2029D8 now match, and no function of the 16 units
  that call it got worse. TUnk7F1D517C and Unk7F0C4D80 still differ for other
  reasons.

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L17039-L17044 -->
- `TUnk7F1D517C::Unk11` (game/AWeaponUpgradeInfoState.cpp) took `void *`
  instead of the event pointer, so it never overrode the base slot. With
  the base's `Unk11` pure, the class failed to compile; with the right
  parameter type the override is real
  (`Unk11__12TUnk7F1D517CiPCQ215TInputInterface10InputEvent`) and one more
  function of that unit verifies (19/24).

<!-- archive: L17057-L17064 -->
- AWeaponUpgradeInfoState.h's stand-in `TUnk7F203B2C` (with `Create`
  methods named after the constructors) is gone; the header includes the
  real game/TUnk7F203B2C.h, and game/AWeaponUpgradeInfoState.cpp and
  game/Unk7F1D41B4.cpp build the prompts with `new TUnk7F203B2C(...)`
  instead of `TMalloc` + `Create`. TUnk7F1D517C::Create now has the
  original's `mr r0, r3; stw r0, ...` store of the new prompt (133 → 128
  instructions differing); Unk7F1D41B4's constructor is unchanged (519
  differing).

