# Unit notes: `game/AEntityHash.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8854-L8857 -->
- `game/AEntityHash.cpp` (was `game/Unk7F075134.cpp`) has its real source but
  stays NonMatching: 21/34 functions verify. It is OpenToshi's spatial hash of
  world entities (`AEntityHash` from de Blob) with this engine's 4096 cells,
  1024 refs and 501 result pointers.

<!-- archive: L8858-L8863 -->
- The allocator at +0x40 is the real class `TUnk7F075044`, deriving from the
  data-free `TUnk7F0760B4` that declares the ten slots of the vtable at
  `0x80053CB0`. Its head is a pointer, its slots are defined on the class
  that owns the data, and the slot calls in `Unk7F0753E4` and `Unk7F075498`
  go through a base reference. `Unk7F075E88` is a member of `AEntityHashRef`
  (its flag-form destructor).

<!-- archive: L8864-L8870 -->
- `fn_7F076068` now comes from the AFleabotBoss job's
  `include/game/TUnk7F076068.h`; this unit only defines its callback function.
  The brute-force walk uses the list node of `TUnk7F080774`, which is a
  member of the entity at +0x1C (shown by `fn_7F080774`), converted in one
  documented place. Cell roots and refs have the same list-link layout, but
  a common C++ base changes the ref's field offsets, so they remain separate
  classes with the links declared at their real offsets.

<!-- archive: L8871-L8875 -->
- With main's headers, `ANTWorldEntity` keeps `m_iUnk84`, `m_pMotor` and
  `m_pUnk94`, which now shares its offset with the hash stamp in an anonymous
  union, and splits `m_aUnk98` for the ref list at 0x98. The manager-list
  node is main's `T2SList<ANTWorldEntity>::Node` base. `ANTEntityManager`
  supplies `Unk7F080774`, `Unk7F080B2C` and the entity list.

<!-- archive: L8876-L8881 -->
- Tried and rejected: walking the manager list with `T2SList<ANTWorldEntity>`
  iterators in `Unk7F07583C` (76 vs 76 instructions, more differences than
  the raw node walk). a common node base for refs and cells (moves the ref's
  cell pointer from +0 to +0xC), virtual/non-virtual variants of the
  allocator destructor (either the vtable store or the function body stops
  matching), and swapping the count/flag arguments of `Unk7F075704`.

<!-- archive: L8882-L8887 -->
- Remaining mismatches: the constructor's cell loop has a different outer
  counter/pointer allocation, the destructor lacks the pool's inline
  destructor store, `Unk7F075498` has a different saved-register allocation,
  the two cell-index functions branch with `bge` instead of `blt`, and the
  four query functions differ in register allocation, float order and loop
  structure.

<!-- archive: L8888-L8890 -->
- `fn_7F075B94` is called by already linked units through main's
  `TUnk801959A0` declaration; the real seven-argument search here keeps its
  own mangled name, so `fncmp --all` pairs the original address with it.

<!-- archive: L8891-L8895 -->
- Tool notes: `link_unit.py` refuses `fn_`/`lbl_` rename targets; use
  `tools/rename.py` for those. When a symbol is renamed away from its
  source-level `__asm__` label, `fncmp` stops pairing it until the label and
  `symbols.txt` agree.

<!-- archive: L8896-L8903 -->
- Main's `TUnk801959A0` placeholder was removed; its callback, result struct and
  singleton now live in `AEntityHash.h`. All sources and headers that used the
  placeholder were updated to `AEntityHash` (includes, type names,
  `ms_pSingleton`), and `fn_7F075B94`'s declaration now takes `const void *`, as
  the callers and the original asm do. `fncmp --all` on touched units still
  reports their previous counts (AEnemyBoss 36/38, AWeapon 20/23,
  ANTEntityManager 22/37, AFleabotBossBehaviour 9/13, AIceCube 21/32,
  AWalkerBehaviour 12/18, AVladBehaviour 10/14, APropBomb 16/34).

<!-- archive: L8904-L8910 -->
- The member at 0x94 is now the integer `m_uiUnk94`; main's
  `ANTEntityManager::Unk7F080B2C` casts the pointer it stores to that type.
  Cell roots and refs still need casts between their two classes: a shared
  C++ base changes the ref's cell pointer from +0 to +0xC, and merging the
  two classes would make the cell count and the entity pointer share +0xC
  without a union or a type-pun.

<!-- archive: L8911-L8913 -->
- The `TUnk801959A0` -> `AEntityHash` rename touched 20 `src/game/*.cpp` files.
  The `goto` and `TSTRIPPED` stand-in in `AWeapon.cpp` are older code (only the
  include and type names in that file were changed).

<!-- archive: L10089-L10090 -->
- `fn_7F0DA7B8` uses an entity-search callback whose vtable belongs to the earlier unit `game/AEntityHash.cpp` (`fn_7F076068`); that class and `fn_7F0DA7B8` probably belong in that earlier unit. The unit uses main's `TUnk7F076068` class from `include/game/AEntityHash.h` and main's `FindComponent<AGhostSchedule>()`, not a hand-written list walk.

## AEntityHash (constructor, destructors)

<!-- archive: L15420-L15424 -->
- The root list cell at 0x5050 is an AEntityHash member (`m_oRoot`), declared
  between the free-list allocator and the cells, not part of the allocator:
  the original builds it after the allocator's Init call and destroys it after
  the cells. The allocator's refs are raw storage (no constructor loop) handed
  to Init by its inline constructor.

<!-- archive: L15425-L15428 -->
- AEntityHashCell has an inline constructor (links to itself, counters 0) and
  an inline destructor that unlinks and `delete`s every ref; fn_7F075E88 is
  AEntityHashRef's empty out-of-line destructor (`delete` = flag 3, the
  explicit `~AEntityHashRef()` in Unk7F0753E4 = flag 2).

<!-- archive: L15429-L15431 -->
- TUnk7F0760B4 (the allocator interface, vptr at 0) declares no destructor;
  TUnk7F075044's `virtual ~TUnk7F075044() {}` is inline. Both destructors and
  the ref destructor verify.

<!-- archive: L15432-L15435 -->
- The constructor (89.5%) is left with scheduling: the original stores the
  body's zeros in source order and keeps one more register move in the cell
  loop.

## Parameter order from the saved argument copies (scan of the NonMatching units)

<!-- archive: L16619-L16621 -->
- `AEntityHash::Unk7F075704(ANTWorldEntity *, const TVector3 &, TFLOAT, TINT, TUINT32 *, TINT)`.
The last four still differ in their bodies; their prologues now copy in the
original's order. Not changed:

<!-- archive: L16622-L16624 -->
- `AEntityHash::Unk7F075B94`: the original copies the float fourth (after the
  callback), i.e. `(const void *, TUINT32 *, AEntityHashCallback *, TFLOAT,
  TINT, TINT, TINT)`, but it has ~60 callers and its body is far off.

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L17202-L17204 -->
- `game/AEntityHash.cpp`: `Unk7F07550C` (a position's cell, rounding down)
  verifies with the test the other way round: `if (!(fValue < 0.0f)) fResult
  = fValue; else fResult = fValue - 1.0f;` (decomp-permuter's hint).

## game/AEntityHash pool

<!-- archive: L21535-L21541 -->
- A stripped 0.0 goes before `Unk7F07550C` (+328 counted). Still open: the
  original's vtables are AEntityHash, TUnk7F075044, TUnk7F076068, then a
  one-slot `__pure_virtual` vtable (most likely AEntityHashCallback's; the
  `lbl_80053D10` symbol, size 0x30, covers both of the last two). Here
  TUnk7F076068's comes first and the abstract one isn't emitted (no unit
  emits it; an explicit inline base constructor didn't change that).


## `.rodata`: the original's fourth vtable is AEntityHashCallback's

The original's `.rodata` has four vtables: AEntityHash (0x80053C88),
TUnk7F075044, TUnk7F076068 (0x80053D10, 0x18 bytes) and then a 0x18-byte
one at 0x80053D28 whose one slot is `__pure_virtual`: AEntityHashCallback's.
`symbols.txt` still has `_vt.12TUnk7F076068` as one 0x30-byte object over
both. Ours emits only the first three, in a different order (TUnk7F076068,
AEntityHash, TUnk7F075044), so the class-name string lands 0x18 early.
A toy test reproduces the base vtable: declare `AEntityHashCallback();` in
the class and define it `inline` only after the derived class's inline
constructor; GCC then writes a local out-of-line base constructor (the
original's linker dropped it, so it would be `TSTRIPPED`) and the base
vtable after the derived one. The units that construct TUnk7F076068 would
need checking for the same extra vtable. Not applied: the unit still has
three differing functions.

## Status of the queries (rewritten from the asm)

- `Unk7F07596C` takes no radius: the original never reads `f1` and its
  callers don't set it; the radius is the entity's `m_fUnk80` (0x80), and the
  entity's stamp is the value `Unk7F075EB0` returns. Its symbol lost the `f`.
- Both queries walk the lists with an in-memory iterator whose `++` checks for
  `TNULL` and whose `!=` returns a TBOOL (`li r9,1; cmpw; bne; li r9,0`), the
  form of de Blob's TNodeList iterator (OpenToshi). The engine's own
  TNodeList iterator can't have that `!=`: adding it changes the loops of
  eight matched engine units, so `AEntityHashCell::Iterator` is its own class.
- Both originals have 16 untouched bytes at the bottom of the frame
  (`FRAMEGAP` in the source); `Unk7F075B94` has 16 more after the iterator.
  A by-value inline getter for the position gives a 16-byte slot only with a
  copy through it (`vPos = Get()`), which the original doesn't have. With the
  gap, every stack offset and several registers differ (107 and 142 differ).
- `Unk7F075B94` also keeps the radius in f28 where ours has f31 (global
  allocation priority: the radius has more uses but a longer life).
