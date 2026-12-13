# Unit notes: `game/Unk7F1F53C4.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L9106-L9112 -->
- `AWeapon::Unk7F18B644`'s first parameter is now `const TVector4 &` in
  main's shared header; its definition and the three callers were updated.
  `s_fFoamGlovesAimCache` and `s_iFoamGlovesAimInitialised` are this unit's
  `.sbss` data (renamed in `symbols.txt`); `lbl_80197234` belongs to
  `game/Unk7F1F53C4.cpp` and is declared in a header named for it.
  The five remaining `.rodata` strings come from TSTRIPPED members declared
  in the class and defined inline after it.

## The soak-slam shockwave: game/Unk7F1F53C4.cpp, Unk7F1F5F20.cpp, Unk7F1F6318.cpp, Unk7F1F6434.cpp (0x7F1F53C4-0x7F1F69B8)

<!-- archive: L14208-L14210 -->
- The old single range is four source files: its `.rodata` has four
  `"bad_alloc"` starts (0x800A0448, 0x800A0578, 0x800A0590, 0x800A0608).
  The `.ctors` entry (fn_7F1F698C) belongs to the last.

<!-- archive: L14231-L14243 -->
- `game/Unk7F1F53C4.cpp` (NonMatching, 2/4): `TUnk7F1F53C4`, the shockwave
  (0xE0 bytes) that ABob starts on its bomb hit. The constructor and the
  destructor VERIFY. The particle loops need the list in a local
  (`TNodeList<AParticle> *pList = &m_pRingEmitter->m_oParticleList;`) and
  `it != pList->End()`: with the list read through the member each time,
  GCC reloads it after every store. The matrix loop writes
  `it->m_iUnk6C = iOffset + (TINT)m_pMatrices` and adds 0x40 after `it++`.
  `Start` and `Update` differ in register allocation (the original gives a
  stack vector's address no callee-saved register). The `.rodata`
  (0x800A0448-0x800A0578) is assigned and byte-identical: it needs
  `toshi/TTextureFactory.h` first (the empty string, the `[ERROR]` message
  and the two HAL names) and ends with a stripped `Stop()`'s -1.0f and 0.0f
  (a guess at what used them).

<!-- archive: L14244-L14247 -->
- Store order rules used here: `SetTimes`/`SetScales` and the constructor
  zero stores follow the "last store first" rule (see
  `docs/prodg_notes.md`).

