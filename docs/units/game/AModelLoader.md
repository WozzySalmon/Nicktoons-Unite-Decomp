# Unit notes: `game/AModelLoader.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10407-L10414 -->
- `game/AModelLoader.cpp` (was `game/Unk7F05DBBC.cpp`) is real source,
  NonMatching (most of its 29 functions match; the constructor,
  `GetMaterial`, `DestroyMaterial`, the two Begin helpers and the static
  initialiser differ in register allocation). It is OpenToshi's
  `AModelLoader`: a `TObject` + `TSingleton<AModelLoader>` whose constructor
  installs the two TModel loading callbacks, allocates 512 material records
  and the reference-node pool, and creates a default `ASkinMaterial`.
  `GetMaterial` builds a shader-prefixed name and looks it up under a mutex.

<!-- archive: L10415-L10418 -->
- Its `.rodata` (0x8004F478-0x8004F588) holds two strings of stripped inline
  members, `"SB_VolLight"` and `"SB_Caustics"` (`include/game/TUnk7F05DBBC.h`,
  TSTRIPPED). The 100-iteration delay in the static initialiser is a
  TSTRIPPED inline constructor of a 4-byte static at 0x80197338.

<!-- archive: L10419-L10424 -->
- The unit holds its own copies of `T2DList` members (PushBack, IsEmpty,
  PopFront, Begin, End, PopBack, InsertAfter) for its two node types
  (`AModelLoader::TUnk7F05EBC4`, `AModelLoader::TUnk7F05EBF0`); the two
  Begin copies lack the original's `mr r9,r3`. The counted sprite material
  `TUnk7F05A510` derives from `TRefCounted` (count at 0x18) and is held in
  `TRef`s.

