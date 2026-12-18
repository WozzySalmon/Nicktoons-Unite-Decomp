# Unit notes: `game/ATerrainInterface.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9129-L9137 -->
- `game/ATerrainInterface.cpp` (was `game/Unk7F045BDC.cpp`) has its real source
  but stays NonMatching. 14/27 functions verify exactly; 11 still differ.
  `ATerrainInterface` is the singleton terrain manager (singleton pointer in
  `.sdata`, `TResource` at +4, two `T2GenericSList` rings at +0x3C/+0x50),
  `ATerrainSection` is a 0x2960-byte list node with a `TObject` at +4,
  a `TUnk7F2A7E70` at +0xC, a collision set/list/filter at +0x28E0..+0x2944
  and its list node at +0x2950. The class names, parent classes, sizes,
  alignments and virtual slots come from `class_units.py`/`vtdiff.py`; every
  other name is an address name (or an existing header's name).

<!-- archive: L9138-L9143 -->
- Main's `T2DynamicVector<T>` is used as it stands
  (`Size()` and `operator[]`, no `GetElements()`), and the placement
  `operator new` previously added to `T2SList.h` was removed. The two list
  roots are now initialised by storing each root's address in its own `m_pNext`
  field, which avoids placement new. `TRenderInterface.h` still needs the
  added `GetResourceRoot()` declaration (`fn_7F2B0F04`).

<!-- archive: L9144-L9148 -->
- `fn_7F046A64` is now `TUnk7F046A64::Remove`, a non-static member of the
  renderer's resource-tree class (the object the caller passes as `this`).
  Its body is `TNodeTree<TResource>::Remove` with the "move children to the
  parent" flag (a `ReInsert` for each child). It matches with the node as a
  reference (no null check on its base), the new parent worked out before
  the child is read (otherwise a copy of the base is hoisted between the
  loop's copied test and its body, and the last jump pass cannot turn that
  copy into the original's `b` to the bottom test), the root compared first,
  and the generic `TNodeTree<T>::Remove` tail (`m_Parent` read directly,
  `m_Next` stored through a `TNode *`).

<!-- archive: L9149-L9155 -->
- Both loops over `m_llSections3C` use
  `T2SList<ATerrainSection>::Iterator` (no casts); the entity's `m_pUnk00`
  is `TUnk7F0674F8 **`, and the no-op `(TResource *)pRoot` and `(T2Allocator
  *)0` casts were removed. The section's collision-list member is a
  `TUnk7F0468D0` wrapper whose destructor calls fn_7F067DFC with mode 2:
  GCC then emits the destructor calls in the original's order, and
  `fn_7F0468E0` matches exactly.

<!-- archive: L9156-L9160 -->
- `fn_7F045D98` (`Unk7F045D98`) is a free function (`r3` is its entity
  argument) and `TUnk7F2A2D4C::m_pfnUnk08` is a plain 4-byte function pointer,
  so `m_pfnUnk0C` and `m_pUnk10` sit at 0xC/0x10 as in the original; this
  restores `fn_7F045F84`'s exact match. The two stripped string functions are
  `ATerrainInterface::UnkStripped1()`/`UnkStripped2()`.

<!-- archive: L9161-L9172 -->
- The dummy virtual-only mesh class was removed; the array
  at the entity's +0xC is `TResource **` and the callback calls
  `TResource::DestroyResource` (vtable slot 7). The mesh entity is
  `TUnk7F0674F8` from `ACameraCollisionEdge.h`, with its skeleton pointer,
  mesh count/array and skin fields declared there; `Unk7F045D98` is a member
  of that class. The filter's list node is a real
  `T2DList<TUnk7F068444>::Node` at +0, so the original's
  `filter->m_pNext == filter` test and `Remove()` are written with real
  members. The allocator vtable is declared as a `TUnk800AEA30` object and
  the lookup result as `TUnk7F05F25C`; no casts between unrelated types
  remain.

<!-- archive: L9173-L9182 -->
- ProDG's member-function pointers are 8 bytes while the original's callback
  slot is 4 bytes, so the callback field stays a plain function pointer and
  `Unk7F045D98` stays a free function (a member-function pointer shifts
  `fn_7F045F84`'s stores and it stops matching). `m_llSections3C`/`m_llModels50` are
  real `T2GenericSList` members; the transform is a real `TTransformObject`
  member; the renderer's `GetResourceRoot()` now returns the tree class, so
  no `(TUnk7F046A64 *)pRoot` cast is needed. The skin colour is copied as a
  whole `TVector4`, and the two leftover strings are `TSTRIPPED` inline
  members of `ATerrainInterface`. The explicit `Size()` instantiation was
  removed: main's out-of-line definition still emits `fn_7F046964` here.

<!-- archive: L9183-L9195 -->
- Every `(TUINT8 *)p + 0xN` cast was replaced by a real member
  (added to the placeholders at their offsets) or a `static_cast` to a base
  (`static_cast<TObject *>(this)`, `static_cast<TResource *>(this)`, the
  T2SList node to its section). The transform cast uses `static_cast` through
  a member's address, not `reinterpret_cast`. Placeholder classes now have
  address names only, and their padding arrays are too small to be a view
  onto another object. The `T *pNull` local in the destructor was removed;
  the singleton's null store comes from `TSingleton`'s destructor. No
  `operator new` overloads or placement-new member calls remain. The
  `Sections()`/`Models()` macros are now ordinary member functions of
  `ATerrainInterface`; `fn_7F064D54`, `fn_7F064710` and `fn_7F00FCC8` are
  declared as members of the objects passed in r3, not as free functions with
  an explicit object pointer.

<!-- archive: L9196-L9198 -->
- `fn_7F046124` is the name-list loader (`"Terrain_%d"`, either
  `T2DynamicVector<TString8>` or a name array) and adds the resource to the
  renderer's tree; `fn_7F046484` is `DestroyResource`.

<!-- archive: L9199-L9207 -->
- Findings worth keeping: `T2SList<T>::Iterator` with its empty destructor
  keeps the loop head/end in stack slots and reproduces the original's
  `li r9,1` / compare / `cmpwi r9,0` loops (`fn_7F046804` matches this way).
  Loops that end in `delete`/`TFree` still get an extra saved register slot.
  `T2DynamicVector<TString8>::Size()` must be an explicit template
  instantiation in this file (`fn_7F046964` matches). The two
  `"TTextureFactoryHAL"`/`"TTextureResourceHAL"` strings come from
  `toshi/TTextureFactory.h`; `"Database"` and `"POOL_ATerrainInterface"` are
  TSTRIPPED stand-ins for inline members whose code the linker removed.

<!-- archive: L9208-L9209 -->
- The file owns `.rodata` 0x8004C160-0x8004C2D8, `.bss` 0x800E8F80-0x800E8FE0
  and 4 bytes of `.sdata` at 0x80195798.

