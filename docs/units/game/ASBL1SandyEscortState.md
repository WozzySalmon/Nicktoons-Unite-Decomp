# Unit notes: `game/ASBL1SandyEscortState.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1781-L1790 -->
- `game/ASBL1SandyEscortState.cpp` (was `game/Unk7F201FD8.cpp`) has its real source
  but stays NonMatching: `Unk27` (fn_7F202140) differs only in the register
  of the clamp's pointer select (r11 against r9) and the slot of the 255.0
  load, in both fades (16 instructions). Its constants were once shifted by
  one slot; the original fades a 0..1 value (`+= dt * 0.5`, clamped,
  `* 255.0f` for the colour), walks the owner state's child list
  (`m_pOwnerState`, 0x48), adds x/y/z only (`TVector4::Add`, `-=`), and its
  three tests are written negated (`!(a <= 0.0f)`, `!(d >= 10.0f)`,
  `!(t <= 10.0f)`) for the `cror` + `bso` branches. The constructor sets both
  floats to 0.0. The other 10 functions and the unit's `.rodata`/`.bss` match.

<!-- archive: L1791-L1797 -->
- The class (0x90 bytes, version 0, alignment 16) is a mini-game state that
  looks up the pooled character "sandy" (a `TPString8Static` at lbl_8012D568)
  and runs four steps: wait for a virtual check on that character, move to a
  point 2 units along VEC_NEGY and 1 unit off in x and z, back away to 10
  units from the character in state 2 with a message, and end the level
  after 10 seconds of accumulated frame time. `SetColour(1, (TINT)(m_fUnk64 * 255.0f))` drives
  an overlay colour from a value clamped to 0..1.

<!-- archive: L1798-L1801 -->
- `Unk7F0835F0` is `ANTWorldEntity::Unk7F0835F0(const TPString8 &)`, a static
  member declared in `include/game/ANTWorldEntity.h` with an `__asm__` label:
  its argument is a pooled-string key (the tree node at +0x10 is compared to
  it).

<!-- archive: L1802-L1806 -->
- Matching details: the constructor needs `m_pUnk5C(TNULL)` in the initializer
  list for the original's store order; the TClass must be constructed before
  `s_strSandy`; the capitalised "Sandy" between the TRenderName error string
  and the floats comes from a `TSTRIPPED` inline member. `TMath::Max` was
  added to the existing header for the symmetric clamp in state 2.

<!-- archive: L1807-L1810 -->
- `Unk7F01F518` is a member of the object at `pController->m_pUnk164`
  (it writes that object's vector at +0x40); `Unk7F2AF660` is a member of the
  text table at lbl_80196100 (it reads +0x1C8 of its object). Both have
  `__asm__` labels. `Unk7F00FE58` stays free: its r3 is only a switch value.

<!-- archive: L1811-L1817 -->
- The character it returns has 0x14 bytes of data, then its vtable pointer,
  then the vector at +0x60. ProDG's vtable has an 8-byte header and 8 bytes
  per slot (this-delta, function); the original reads the delta at
  `vptr+0x168` and the function at `vptr+0x16C`, which is slot 44. A real
  virtual call reproduces the original's `lha`/`lwz`/`add` sequence exactly (a
  hand-made function-pointer table does not put the vptr at +0x14). The
  controller uses `include/game/TUnk80195960.h`.

