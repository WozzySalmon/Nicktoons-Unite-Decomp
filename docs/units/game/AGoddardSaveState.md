# Unit notes: `game/AGoddardSaveState.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1818-L1825 -->
- `game/AGoddardSaveState.cpp` (was `game/Unk7F1D7108.cpp`) has its real source but stays NonMatching: 22 of 23 functions are byte-equal (including the static initialiser, VERIFIED via `game/AGoddardSaveState:__static_initialization_and_destruction_0`); `fn_7F1D74D8` (`AGoddardSaveState::OnUpdate`, 155 vs 155 instructions, 90 differ) and the two-source-file `.rodata` layout do not match.
  - The unit holds two files. The first defines a `TUnk7F240BBC` subclass (the slot list, 0xB4 bytes, vtable `lbl_8009A628`) whose ctor takes the save state and its save/load memory object, and whose `Unk17` handles commands -7/-9/-2/1; the second is `AGoddardSaveState` (0x6C bytes): a step machine (0-7) that creates the slot list, a save slot menu, and a number dialog, and adds them as child states. The state remembers an input map from `"FrontEndInputMap"`. Its virtual slots are the 27 inherited/overridden `ANTGameState` functions; all names except `AGoddardSaveState` come from addresses or the parent headers.
  - The linked `.rodata` range is 0x8009A618-0x8009A758: the first file's `"bad_alloc"` and the slot list's vtable (renamed `_vt.12TUnk7F1D7108`, size 0x130 after the split). The next file's `"bad_alloc"` at 0x8009A758, `"FrontEndInputMap"`, the state's vtable and its class name stay outside the unit; the out-of-unit splits at 0x8009A868/0x8009A880 left by the first (wider) range were undone. GCC emits all of a file's strings before its vtables, so one source file cannot place the second file's strings between the two vtables.
  - `TUnk801956AC::GetInputMap` must take `const TPString8 &`, not a by-value `TPString8`: only then does the temporary's destructor appear in the constructor. Store order for the five zero initialisations is easiest to match by writing them in the order `m_iStep`, `m_pUnk5C`, `m_iUnk60`, `m_iUnk64` (GCC emits them reversed).
  - `TUnk7F240314_C0` has a third word (`m_iUnk8`) at 0xC8; added it to `include/game/AApplication.h` so that `fn_7F1D73C0` can copy all three words with a struct copy.
  - The save/load base is declared as real classes in the new header: `SaveLoadSKU : TObject` overrides `GetClass` (so the vtable slot is `GetClass__C11SaveLoadSKU`, not an asm-labelled declaration), `Delete` comes from `TObject`, and `TUnk7F240BBC`'s destructor gives `_._12TUnk7F240BBC`. All three keep the code and vtables byte-equal.
  - ProDG cross-jumps the four `m_iStep = N; b end` case tails into one store block outside the function symbol, which neither fncmp nor the original's code has. Writing `return m_iStep = N;` prevents the cross-jump but adds a `li r3,N` before each store (the closest version, 155 instructions). No source form found with both properties.
  - The constructor must keep the assembler name `fn_7F1D72D8`: `game/AFrontEndPreLevelMovieState.cpp` calls it by that name, and a rename to `__17AGoddardSaveState` makes `tools/check_link.py` report a missing name.

## AGoddardSaveState: OnUpdate rewritten as a switch (NonMatching, 2 instructions long)

<!-- archive: L16222-L16222 -->
- `OnUpdate` (`fn_7F1D74D8`) always returns `TTRUE`. Steps 5 and 4 notify the slot-select owner (`Unk7F1D07F8(1)` / `(0)`) and finish before the base update. Step 0 starts the save list with slot 33 (`Unk32()`, vtable 0x108; the old code called slot 32). Step 7 reads the yes/no box's answer in `m_iUnk68` (the old code read `m_iUnk60`): 0 goes to step 2, 1 frees the memory card buffer and finishes like step 4. Step 3 returns to step 0 on answer 2, otherwise finishes. The old goto version also called `Unk7F1D07F8(1)` twice at step 5 and returned 0 from step 3.

<!-- archive: L16223-L16223 -->
- An empty `case 1:` gives the original's comparison tree (pivot 2, then 6, then 3/7): with 2, 3, 6, 7 being control characters GCC uses no cost table and splits by count.

<!-- archive: L16224-L16225 -->
- Still 2 instructions long: the original keeps the step-4 tail in place and step 7's answer-1 path jumps into it, while step 5 jumps into step 3's tail (cross-jumping). A clean shared inline helper is worse; only gotos into the step-4 block reproduce it.

## AFloatHudElement, ABarHudElement, AShieldBob, AGoddardSaveState: split by "bad_alloc"

<!-- archive: L20315-L20323 -->
- `AFloatHudElement.cpp` was six source files (six "bad_alloc" blocks,
  0x80046690-0x80046CA0): TUnk7F018898.cpp, TUnk7F019BD4.cpp,
  TUnk801959B8.cpp, TUnk7F01B184.cpp, TUnk7F01B398.cpp and
  AFloatHudElement.cpp. Each needs `toshi/TRenderName.h` right after `<new>`
  (`""` then the 8-aligned "[ERROR]"). All five helper files' `.rodata`
  matches; TUnk7F019BD4 links. Its `Update` writes `m_fUnkC4 =
  (TFLOAT)m_iUnkD8` before the two `0.0f` stores: the same code, but the
  int-to-float double then comes before `0.0f` in the pool, as in the
  original. `fn_7F019B70` (TUnk7F01C4FC) is in TUnk7F018898.cpp.

<!-- archive: L20324-L20328 -->
- `ABarHudElement.cpp`: TUnk7F015BD8.cpp and TUnk7F015E8C.cpp link. Their
  `.rodata` has constants of removed functions (`""`, -5.0f, 1.0f, 0.0f; and
  "Jimmy", "Timmy", "Bob", "Danny", 1.0f, 0.0f, 2.0f) supplied by TSTRIPPED
  stand-ins defined in each `.cpp`. In a header they come out after the
  vtable, the original has them before it.

<!-- archive: L20329-L20330 -->
- `AShieldBob.cpp`: TUnk7F1F0768.cpp and TUnk7F1F0CBC.cpp link; their zero
  word after "bad_alloc" is `AShieldDanny.h`'s stripped `""`.

<!-- archive: L20331-L20335 -->
- `AGoddardSaveState.cpp`: TUnk7F1D7108.cpp links. The zero word after
  "bad_alloc" in it, AGoddardSaveState.cpp and AGoddardSlotSelect.cpp is
  `TUnk7F20EFA4.h`'s `L""`; `AGoddardSlotSelect.h`'s `""` stand-in was
  removed (two zero words pushed the vtable 8 bytes down).

