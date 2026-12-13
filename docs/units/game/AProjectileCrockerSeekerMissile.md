# Unit notes: `game/AProjectileCrockerSeekerMissile.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6292-L6307 -->
- `game/AProjectileCrockerSeekerMissile.cpp` (was `game/Unk7F16F954.cpp`) has its
  real source but stays NonMatching: `Unk03__31AProjectileCrockerSeekerMissilef`
  (slot 3, was fn_7F16FBB8) is 170 instructions from a match. Everything else in
  the unit verifies. No byte-offset casts remain: the owner is a
  `TUnk7F16D5C4 *` with `m_pUnk18`/`m_pUnk20`, the search result is main's
  `TUnk7F063540Result` (its TObject base is at 0x34), the helper base converts
  to the derived class with `static_cast`, and the hit entity is a
  `static_cast<ANTCharEntity &>` from a `TObject &`. All seven other functions written here, plus the
  constructor, destructor, helper constructor and vtable, are named by their
  compiled mangled names in `symbols.txt`; only calls into other units keep
  `__asm__("fn_...")` labels. The class is a 0x70-byte
  AProjectile with a second, 0x10-byte base (`TUnk7F1700B4`) at 0x40 that caches
  two intercept distances; slot 3 steers at the entity in the projectile's +0x54
  slot, searches for a hit along the flight direction and damages a player with
  ANTCharEntity's slot 33. Its .rodata starts with TTextureFactory's strings,
  then the constants (0, 1, 0.5, 0.25, 450, DEG2RAD, 10, 8, -1) and the vtable.

<!-- archive: L6308-L6313 -->
- The two helpers (now in game/Unk7F16D8D4.cpp, declared in
  include/game/TUnk7F16DD94.h) take five or nine arguments; the
  first one ignores its last two, but the caller still passes them. Their
  declarations' parameter order is interleaved because GCC 2.95's float
  register allocation in `fn_7F170134` depends on it: a plain
  `(vectors, floats)` order swaps f1 and f2 in the saved registers.

<!-- archive: L6314-L6318 -->
- The search is main's `TUnk801958E8::ms_pSingleton->Unk7F063540(start,
  direction, distance, hits, ...)` (include/game/TUnk801958E8.h); the hit array
  is main's `TUnk7F0649Hit[256]`. The last two arguments are the mask -0x294 and
  lbl_80198068. This replaced a local free-function declaration and raw
  byte-array loop when the shared header appeared.

<!-- archive: L6319-L6321 -->
- Unk03's float literals are loaded from .rodata; the source has to keep the
  products in locals (`TFLOAT fAngle = 450.0f; fAngle * DEG2RAD`) because GCC
  folds two literal operands into one constant.

<!-- archive: L6322-L6326 -->
- The original copies `m_vUnk10` into a local with word (lwz/stw) loads while
  keeping `this` in r29; a word-wise copy did that but used casts, so the source
  now uses `TVector4 oPrevious(x, y, z, w)`. It still differs in those four
  loads (float instead of word), the delta vector's float registers and eight
  bytes of stack frame (0x1490 instead of 0x1498) around the hit vectors.

<!-- archive: L6327-L6333 -->
- Updated to main's shared headers: `AProjectile`'s constructor takes a TINT,
  and `TUnk80195B1C.h` now owns `g_pUnk80195B1C` and the object at +0xC. Only
  `m_fUnkE4` (the seeker missile's lifetime limit) was added to that object,
  splitting main's `m_aUnk20` so `m_fUnk18`, `m_fUnk1C`, `m_fUnkF8` and
  `m_fUnk128` keep their offsets. The empty string
  after "bad_alloc" is a TSTRIPPED `UnkStripped()` on the class, as in
  AActorGary.h.

