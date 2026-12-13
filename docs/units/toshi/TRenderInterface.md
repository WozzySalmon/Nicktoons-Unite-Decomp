# Unit notes: `toshi/TRenderInterface.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L2179-L2181 -->
- `TRenderInterface`'s slots 0xB0 and 0xD8 return a render context and take
  a viewport pointer; the placeholders `Unk21`/`Unk26` were changed to
  OpenBarnyard's `CreateRenderContext`/`ConnectDefaultViewportHandlers`.

## TRenderInterface (was Unk7F2B086C, NonMatching: 44 of 45 functions match)

<!-- archive: L13213-L13216 -->
- `src/toshi/TRenderInterface.cpp`, OpenBarnyard's TRenderInterface with the
  same 37 vtable slots. Bases `TObject, TRefCounted` (the destructor stores -1
  at 0x4). The destructor is pure virtual with a body (vtable slot holds
  `__pure_virtual`), as are slots 4-10.

<!-- archive: L13217-L13220 -->
- Inline virtuals (aspect ratios, light matrices, empty failure handlers)
  are in-class bodies under `TRENDERINTERFACE_DEFINE_INLINES`, so
  TRenderGCInterface doesn't emit copies. `GetSingleton` is hidden from the
  unit for the same reason (GCC would write it out of line).

<!-- archive: L13221-L13223 -->
- `.rodata`: `TRenderName.h` gives `""`/`[ERROR]` after `"bad_alloc"`; two
  TSTRIPPED functions give the strings of OpenBarnyard's FindDevice and of a
  resource-tree printer (`"[Dying]"`, `"\\/"`).

<!-- archive: L13224-L13226 -->
- The resource tree is `TUnk7F046A64` (now in `toshi/TResource.h`): Insert
  adds the node through OpenToshi's InsertBefore; `m_Prev->m_Next` must read
  the field just written (`a_pNode->m_Prev->m_Next = a_pNode`).

<!-- archive: L13227-L13228 -->
- `Create`: `if (m_pCreatedContext == TNULL) return TFALSE;` first (the
  if/else form shares `li r3, 0`).

<!-- archive: L13229-L13229 -->
- `DeleteResourceAtomic`: `if (!(state & EXTERNAL)) delete p; else p->~TResource();`.

<!-- archive: L13230-L13234 -->
- **CreateResource (fn_7F2B0F0C) doesn't match:** the original compares
  `a_pParent` with 0 into `cr4` before calling GetResources (saving CR with
  `mfcr`); ours compares after the Remove call (4 instructions short). Tried:
  ReInsert with the test first/second, a TBOOL local, a ternary, a TNode*
  parameter, OpenJPOG's `this != TNULL` test, two whole branches.

<!-- archive: L13235-L13239 -->
- `fn_7F2B13F8` (DestroyResourceRecurse of the root's children, then
  FlushDyingResources) and `fn_7F2B0E04` (deletes CreateUnknown's object)
  keep address names. `fn_7F2B14A8` is `TMatrixStack::IsEmpty`, written in
  this file in the original's order.

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20713-L20718 -->
- `toshi/TRenderInterface.cpp` `CreateResource` (71 vs 75): the original
  compares `a_pParent` with 0 before calling `GetResources()` and keeps
  the result in cr4 (hence the `mfcr`/`mtcrf`). OpenJPOG's `ReInsert`
  (`if (!parent) { if (this) { InsertAtRoot(node); return; } }
  Insert(parent, node);`) gets 73 vs 75 (25 off) but adds a `this` test
  the original doesn't have; not committed.

