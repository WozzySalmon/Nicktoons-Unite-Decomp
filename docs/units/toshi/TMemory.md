# Unit notes: `toshi/TMemory.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L26-L33 -->
- `toshi/TMemory.cpp` (0x7F29C358-0x7F29D968, split from
  `game/Unk7F29ACF0.cpp`) is OpenBarnyard's TMemory without dlmalloc; 41 of
  44 functions match (`Alloc`, `CreateMemBlockInPlace` and
  `fn_7F29D2EC`, OpenBarnyard's TestMemIntegrity, don't yet). `TMemory`
  derives from `TSingleton<TMemory>`: the destructor clears the pointer after
  the members are destroyed. `TMutexLock`'s constructor and destructor are
  inline and call the out-of-line `Create` (returns `Lock()`'s result, not
  `this`) and `Destroy` (no in-charge flag).

