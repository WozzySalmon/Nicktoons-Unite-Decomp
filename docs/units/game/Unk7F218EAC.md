# Unit notes: `game/Unk7F218EAC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Unk7F218EAC (a column of one element per player, TUnk7F218EAC)

<!-- archive: L12843-L12843 -->
- `game/Unk7F218EAC.cpp` (NonMatching, 12 of 13 verify): `TUnk7F218EAC` (0x94 bytes, vtable `lbl_800A4E08`, only the destructor overridden) keeps four (player, huddata value, character value) entries at 0x64, sorts them by the character value, makes a 0x130-byte `TUnk7F219740` (constructor `fn_7F219740`, declared in `include/game/TUnk7F218EAC.h`) for each player into a `T2Vector<TUnk7F219740 *, 4>` at 0x4C and stacks them. The six `T2Vector` copies are explicit specialisations (renamed in symbols.txt). The constructor fills the four entries without a loop (the original has four copies of the code). `fn_7F219568` reads `TUnk8019565C2C::m_afUnk100` (new in `TUnk8019565C.h`, split out of `m_aUnk78`); its cases are written in the order 0, 1, 3, 2, as the original's blocks are.

<!-- archive: L12844-L12845 -->
- Left: `fn_7F219108` (the sort and layout, 259 vs 260 instructions). The swap keeps the copies of an `Entry` returned by value from its `operator=` (stores to 0x18-0x20 after each assignment) and builds the temporary with 1.0f and -1; the layout loop copies its iterator into `itPrev`, steps it, copies it into `itNext` and assigns `itPrev` back (the original's `this != &other` test is hoisted into a saved condition register). The register allocation and frame (0x90) still differ. In the `.rodata` the original's floats start at 0x800A4DF8 after a zero word, and this function's 1.0f (the temporary's default) is still missing from the compiled object.

## game/Unk7F218EAC (.rodata matches)

<!-- archive: L21582-L21583 -->
- fn_7F219108's swap temporary `Entry oTemp` is declared at the top of the outer loop body: the original keeps its constructor's 1.0f and -1 stores (1.0 hoisted to f13 at entry, -1 in r28), which gives the pool's second 1.0 (+92 code, +136 data). The function is still 16 instructions short (the original's `operator=` copies through a return temporary at 0x18 three times).

