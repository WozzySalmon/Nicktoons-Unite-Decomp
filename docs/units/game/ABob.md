# Unit notes: `game/ABob.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10993-L11001 -->
- `game/ABob.cpp` (was `game/Unk7F08B5CC.cpp`) is linked as NonMatching (every
  function written; 56 of 58
  functions VERIFIED). It is
  Bob's 0x5C0-byte `APlayerEntity`, with the wand, water spray, foam gloves,
  spatula and karate state, the soak timer/driplestones, and the 37 pooled
  animation names in its static initialiser. What matches: the TClass
  registration, the static initialiser's instruction stream, the component and
  schedule factories, the small slot overrides (soak tests, weapon selection,
  sound calls) and the destructor's weapon-release order.

<!-- archive: L11002-L11005 -->
- The unit's vtable is `lbl_80056260` and the TObject-side one is
  `lbl_800568A8`; both were renamed in `symbols.txt`. ABob's own data starts at
  0x540; the fields at 0x158..0x4E0 live in `ANTCharEntity.h` and
  `APlayerEntity.h`, so those headers gained the fields ABob reads.

<!-- archive: L11006-L11010 -->
- The constructor's first call passes the player id 2 and one of the two
  pooled locator names at `lbl_80196E84`/`lbl_80196E8C`, selected by
  `lbl_80195920`. The first float pair at 0x590/0x59C comes from
  `lbl_80056168`/`lbl_8005616C`, not a literal 0.0f; several other tuning
  floats are likewise loaded from this unit's `.rodata`.

<!-- archive: L11011-L11013 -->
- The `TPString8Static` objects must be constructed after the `TClass` in the
  static initialiser; GCC emits static initialisers in source order, so the
  `TDEFINE_CLASS` line precedes the string definitions.

<!-- archive: L11014-L11024 -->
- Still differing: `Unk7F08E154` (151 vs 157 instructions: the original
  assigns the pooled name through registers holding the source and
  destination addresses; if/else assignment, `?:`, copy construction and an
  inline helper all failed) and `Unk7F0A76E4` (below). The constructor
  verifies since `AWeaponWaterSpray::Unk7F19C988` takes its `TRef` by value
  (the callee destroys it). Slot 140 (`Unk7F07BB8C`) verifies: the frame
  names are compared global first, and in the `Swappose` case `bHandled` is
  set after `m_iUnk564 = 1` (set before, the store reuses its register).
  Slot 6, `Unk7F0803DC`, `Unk7F07C2F0`, `Unk7F08E640` (it
  takes a TINT "soaked" flag, not a pointer), `Unk7F082B5C`, `Unk7F084708` and
  `Unk7F080534` verify.

<!-- archive: L11025-L11035 -->
- `Unk7F0A76E4` (the weapon fire, 12 of 353 instructions differ): only the
  0.15f constant's `lis` is scheduled differently (the original keeps its high
  half in r30 across the `fn_7F0A58D0` call). What made the rest match:
  - `m_oComponents.GetMoveProbe()` (an inline getter) instead of the member:
    the original hoists `this + 0x9C` into a saved register.
  - `TVector4 vTarget = Unk7F0847A8() + vDirection * fDistance;` as one
    expression, with `TFLOAT fDistance = 0.15f;` declared just before it.
  - The karate animation is picked with
    `iAnim = GetInt(3); while (iAnim == m_iUnk5A0) iAnim = GetInt(3);`.
  - In the wand case, `m_pUnk320 = TNULL;` comes before `m_iUnk344 = 0;` in
    the source; the original stores them in the other order.

<!-- archive: L11036-L11041 -->
- Shared-slot signatures in the parent headers were left at main's values:
  changing slot 138/140 to `(TINT, void *)` broke the matching units
  `AGiantClam.cpp` and `APhaseSoldier.cpp`, and adding virtual declarations to
  `APlayerEntity.h` shifted the vtable slot used by `AFlyThroughState.cpp`
  (two bytes in `vmtext.bin`). The extra parent functions this unit calls are
  declared as non-virtual members with their original `__asm__` names.

<!-- archive: L11042-L11043 -->
- The two `.rodata` constants at `0x800561E4`/`0x80056AE0` belong to this unit
  but cannot be placed correctly while the long functions above differ.

## game/Unk7F1D9410.cpp (0x7F1D9410-0x7F1DFF10, NonMatching, first round)

<!-- archive: L12385-L12385 -->
- The list at +4 of the first manager is `T2DynamicVector<TUnk7F1D8D04>` (0x30-byte elements, the TVector4 at 0x20 must be `aligned(16)` so the copy skips 0x18-0x1F). Its Begin and End are explicit instantiations (`template X::Iterator X::Begin();`). Its Clear is fn_7F08FDEC from another unit: declare `template <> void T2DynamicVector<T>::Clear() __asm__("fn_7F08FDEC");`. PushBack's element copy still differs (the original loads the first three words before the stores).

## game/AFXShader.cpp and game/ASkinShader.cpp linked (2026-12-06)

<!-- archive: L17419-L17431 -->
- `game/Unk7F1D9410.cpp`: fn_7F1D9658 is `~T2DynamicVector<TUnk7F1D8D04>`
  (it stores lbl_8009AB18, now `_vt.t15T2DynamicVector1Z12TUnk7F1D8D04`,
  calls the list's Clear and reallocates with 0x30-byte items) and verifies
  as the template's own destructor. Its Clear is fn_7F08FDEC in
  game/ABob.cpp's range (renamed `Clear__t15T2DynamicVector1Z12TUnk7F1D8D04`;
  the old asm-label declaration of it is gone). The list's push
  (fn_7F1D9580) is still 11 off: the original loads all of an entry's first
  words before storing them, and the address form doesn't change that.
  Later verified: the first three words of `TUnk7F1D8D04` are one
  12-byte struct member (`m_oLink`), which the implicit copy constructor
  copies as a block (three loads, then three stores); the push is renamed
  `PushBack__t15T2DynamicVector1Z12TUnk7F1D8D04RC12TUnk7F1D8D04`.

## game/ABob (.rodata counted)

<!-- archive: L20923-L20924 -->
- Original order through a one-piece `tools/splitunit.py` spec; `TRenderName.h`
  and `TTextureFactory.h` right after `<new>`; a trailing -1.0f stand-in.

<!-- archive: L20925-L20929 -->
- The removed-function strings (HAL and ribbon names) that
  `AWeaponFoamGloves.h` defined inline now live in AWeaponFoamGloves.cpp, so
  they no longer land in ABob; ADoomsdayTrooper gets its own ribbon stand-ins
  (as AGhost has).

