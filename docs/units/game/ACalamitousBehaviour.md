# Unit notes: `game/ACalamitousBehaviour.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L7494-L7494 -->
- `game/ACalamitousBehaviour.cpp` (was `game/Unk7F11A790.cpp`) has its real source but stays NonMatching: 10/14 functions verify, including the class registration, constructor, destructor, slot 14, `Unk7F11B004` and the static initialiser. Slot 35 (`Unk7F1B88AC`) and the attack-index chooser (`Unk7F11AECC`) compile to the right operations with different ProDG register allocation (e.g. the original keeps `m_iUnk128` in r10 and the owner in r11 in slot 35, and keeps `&m_uiUnk124` in r28 and a live mask pointer in `Unk7F11AECC`); several source formulations were tried without changing those choices. The unit is linked as NonMatching so the OK check still passes.

<!-- archive: L7495-L7495 -->
- The class is Calamitous' 0x130-byte, 16-aligned `AEnemyBehaviour` (66 slots). `tools/vtdiff.py lbl_80071EB8 _vt.15AEnemyBehaviour` shows only three overrides: the compiler-written destructor, slot 14 and slot 35. Slot 14 picks a Calamitous schedule from the owner's component list, using the four attack bits at 0x124 and a round-robin at 0x120; slot 35 reacts to a shield event by looking up `barrier%.2d` / `generator_%.2d` entities and clearing the bits.

<!-- archive: L7496-L7496 -->
- The constructor's one-iteration `do { mask = 0; } while (--i >= 0);` is a stand-in for the original's (unrolled-looking) one-word clearing loop; its explicit zero value and counter are what make ProDG emit `li r10,0; li r11,0; ... subic. r11,r11,1`, which fncmp verifies. A plain `for (i = 0; i < 1; i++)` strength-reduces to a pointer comparison instead.

<!-- archive: L7497-L7497 -->
- Slot 14 only verified once the bit test was written through a named `TINT iMask` and a `TBOOL`: that keeps `li r8,1; li r9,1; lwz r11,0x124; slw r9,r9,r0; and. r0,r11,r9` in the original order. `Unk7F11B004` needed the same named mask and a `TBOOL bUsed` that is compared with `TFALSE`, plus `for (i = 0, iUnused = 0; ...)` to get the two initial `li`s in the original order.

<!-- archive: L7498-L7498 -->
- The virtual call at behaviour-vtable offset 0x120 is slot 36 (`Unk7F1B8028`), not slot 11: `vtdecl` lists the shared slots with 1-based numbers, but the vtable entries are 8-byte (adjustor, function) pairs, so 0x120/8 is index 36.

<!-- archive: L7499-L7499 -->
- `.rodata` is the same layout as AJackFentonBehaviour's: `bad_alloc`, TRenderName.h's "[ERROR] %s is to long...", slot 14's -1.0f/0.0f, the two format strings, 1.0f and the unused -1.0f (from a `TSTRIPPED` stand-in), then the vtable and class name. `include/game/TUnk80195958.h` gained `m_fUnk9C` (slot 35 stores 1.0f there), `include/game/ANTCharEntity.h` gained `m_iUnk294`, and `include/game/TUnk7F11BAB0.h` gained the attack index, shield counters and 0x858 float read by this unit.

## ACalamitousBehaviour (partial: logic fixed, both functions still differ)

<!-- archive: L18417-L18424 -->
- `Unk7F11AECC` (pick the next attack): the old source's fallback scan never
  stored the candidate. The original keeps picking random attacks while the
  pick is the current attack, or is used and fewer than 10 tries were made;
  if the result is still the current or a used one it scans 0..3
  (`iCandidate = i` each pass, stopping at the first unused one other than the
  current); if the result is used after that, it keeps the current attack.
  Codegen still differs: the original reloads the used-attack word at each
  test (`lwzx` through a zero index register in the scan loop).

<!-- archive: L18425-L18433 -->
- `Unk7F1B88AC` (slot 54): reads the owner (`ACalamitous`, real class now
  instead of the `TUnk7F11BAB0` placeholder) before the `m_iUnk128` test, sums
  `m_iUnk180 + m_iUnk294`, uses `IsBitSet`/`SetBit`, passes each pooled name
  as a temporary to `Unk7F0835F0`, and finds the schedule through the
  ACalamitous pointer. Only the bit-field word access differs (1
  instruction): the original indexes it with registers known to be 0 (the
  `m_iUnk128` value, then the IsBitSet result); every IsSet/IsBitSet/pointer
  form tried folds the index into the displacement.

