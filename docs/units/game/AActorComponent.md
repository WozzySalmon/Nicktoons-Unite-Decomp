# Unit notes: `game/AActorComponent.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1862-L1867 -->
- `game/AActorComponent.cpp` (was `game/Unk7F0B6108.cpp`) has its real source
  but stays NonMatching: `fn_7F0B6204` (the 0x2D4-byte virtual override) still
  differs (151 vs 181 instructions, 172 differ; GCC's register allocation and
  stack layout of the virtual-call/vector code do not match). The other twelve
  functions are VERIFIED, including the static initialiser; the unit's
  `.rodata`/`.bss` ranges are linked.

<!-- archive: L1868-L1875 -->
- The class is 0x50 bytes, runtime, parent `ANTEntityComponent`, version
  0x10000, alignment 16. Its constructor zeroes the timer and duration; the
  slot-8 virtual advances the timer, rotates the owner's transform and asks a
  ground motor component from the owner's component list to apply a vector;
  two new inline virtuals set a movement vector/timer and re-enable it. The
  source order is the original's: TDEFINE_CLASS, constructor, destructor,
  fn_7F0B6204. That also restores the stub's
  `_GLOBAL_.I/.D.GetClass__C15AActorComponent` names.

