# Unit notes: `game/ASSeqState.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8446-L8446 -->
- `game/ASSeqState.cpp` (was `game/Unk7F23D16C.cpp`) is linked as NonMatching: its real source replaces the class stub. ASSeqState (0x3AC bytes, ANTGameState child) is the scripted-sequence/cutscene state: it builds the letterbox and four portrait elements, loads the sequence's input map, looks up three pooled entity names, tracks character states in OnUpdate and restores them in OnRemoval. OpenBarnyard's ASSeqState has the same role but a completely different constructor, layout and logic (its 0x29C-byte state takes a .tso file name), so no member names were taken from it.

<!-- archive: L8447-L8447 -->
- ASSeqState pool: `Unk7F23E474` (code still far off) made its double conversion constant before 25.0f, shifting every later constant by 4. A `const TFLOAT fIconOffset = 25.0f;` local at its top restores the original order, and the whole `.rodata` pool matches word for word (Unk7F23E918 and Unk7F23EC34 counted).

<!-- archive: L8448-L8448 -->
- The class's virtual slots are AGameState's (slot 12 is ShowMessage even though this override reads only its first two arguments) plus ANTGameState's two; the overrides use the parent headers' declarations. The two inline return-1 functions (slot 8 Unk7 and slot 24 Unk23) are emitted after the static initialiser, matching the original's function order.

<!-- archive: L8449-L8449 -->
- The unit's `.rodata` starts at 0x800A7D38 with "bad_alloc", "[ERROR] %s is to long...", TTextureFactoryHAL/TTextureResourceHAL (from including TRenderName.h and TTextureFactory.h), then the function floats/strings and its vtable and class name at 0x800A82F8/0x800A83E0. The int-to-float pairs in Unk7F23E474 need the double constant 0x4330000000000000 that ProDG emits for `(TFLOAT)(TINT)(x - y)`.

<!-- archive: L8450-L8450 -->
- The four embedded 0x70-byte GUI elements, the letterbox, the overlay and the name string are real typed members of ASSeqState now, constructed through the member initialiser list and destroyed by the compiler. `TUnk7F2AE5C0::m_aUnk48` is 0x24 bytes: the original constructor calls `TMalloc(0xDC, ...)` for the overlay and allocates these elements at a 0x70 stride (`li r3, 0x70` in fn_7F21863C), so 0x4C (the GUI base with its vptr) + 0x24 = 0x70 keeps the class 0x3AC bytes. The GUI helpers `Unk7F2AC9D8`, `Unk7F2AE610`, `Unk7F2AE640` and `Unk7F2AE684` are members of TUnkGUIElement (they take an explicit this). The added store of `pOverlay2+0x9C` was removed: the original OnInsertion has no store to that offset (fn_7F21863C sets the field itself). Register allocation and member destruction order still keep the constructor, destructor and six large functions from matching; the other 16 verify.

<!-- archive: L8451-L8451 -->
- ProDG's `ANTWorldEntity` vtable offsets are one slot later than the comments in its header say for `Unk7F082814`: the call at vtable+0x90 is `Unk7F08461C(TINT)`. The vtable itself has an extra zero word before every function pointer, so slot n's function is at +4+8*(n-1).

<!-- archive: L8452-L8452 -->
- The pointer at `TUnk80195960+0x164` is the `TUnk7F01F518` already declared in `ASBL1SandyEscortState.h`; its field at +0x98 is now a real member (`m_fUnk98`) of that class, not a byte cast in the accessor. The rename `fn_7F23E46C` to the compiled `Unk7F23E46C__10ASSeqStatei` is in `symbols.txt`.

## ASSeqState: TSingleton second base; constructor and destructor match

<!-- archive: L15716-L15719 -->
- Same shape as ANickToonsWorldState: `this` goes to `.sdata` 0x80195F08
  right after `ANTGameState`'s constructor, and is cleared after the member
  destructors, so the class is `ANTGameState, TSingleton<ASSeqState>` (the
  old `m_aUnk58[4]`). Label renamed and defined in this unit.

## Inline getter sweep (+1108)

<!-- archive: L21725-L21729 -->
- tools/sweep.py tried every one-line inline getter in include/
  (`T GetX() const { return m_x; }`, 139 field/getter pairs) in place of
  direct reads of its field. Matched: AWalkerShield::Unk7F082B5C (+688) and
  one ASSeqState function (+420); closer in 13 more units (Unk7F27ADA4
  104 -> 39, APropWater 207 -> 129, ANickToonsWorldState 98 -> 75, ...).

