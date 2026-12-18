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


## `fn_7F29D2EC` (TestMemIntegrity): what the original's shape says

Found in a scratch version (noreg diff 72 -> 30, not kept because the
first loop's entry still differs, so registers stay off):

- One exit: `bResult` (r31) is set to 1 before the walk, every failure is
  `{ bResult = TFALSE; goto end; }` written at each site (late
  cross-jumping merges the `li r31,0; b end` copies, which is why the
  original has `beq next; b fail` pairs), and the end is `return bResult;`
  after the lock's destructor. `return TFALSE` instead gives two
  `Destroy` calls and `li r3,0` after the call.
- `uiSize = pNode->uiSize & ~3` comes before
  `oInfo.m_uiLogicTotalUsed += 0x74` (the stack store forces the second
  `lwz 4(r7)` for `IsProcess`); `bFoundProcess`/`bResult` are declared
  after the `oInfo` stores (else the zero stores share `bFoundProcess`'s
  register); the next node is `GetDataRegionStart()` + size (as in
  `GetMemInfo`).
- The iIndex test is an `if/else`, not a `?:` (two separate branches).
- Unexplained: the original repeats `if (--uiMaxNodes == 0)` at the end
  of both the process and the hole branch (`bdnz; b fail` / `bdz fail`),
  sets `bResult = TTRUE` only when a free list is empty (`li r31,1; b`),
  and enters the first loop with `b` to its bottom size test. ProDG copies
  a `while` test to the loop top unless the test still has a label, call
  or more than 20 insns after the first jump pass (`jump.c`
  `duplicate_loop_exit_test`); `GetNodeSize()`, `?:` helpers,
  `&& bResult` and `break` failures did not stop the copy.
