# Unit notes: `game/ALetterBoxHudElement.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1716-L1721 -->
- `game/ALetterBoxHudElement.cpp` (was `game/Unk7F01C4FC.cpp`) has its real
  source but stays NonMatching: the JellyFishHarvester walk-bar constructor
  (`fn_7F01C4FC`, 5 instructions of scheduling) and `OnAttach`
  (`fn_7F01C7B4`, 47 vs 49 instructions) do not match. All the other 16
  functions and the static initialiser are VERIFIED. The unit owns its
  `.rodata` (0x80046E10-0x80046EF0) and `.bss` (0x800E89F4-0x800E8A24) ranges.

<!-- archive: L1722-L1731 -->
- The class is the black-bar HUD element of OpenBarnyard's
  `HUD/ALetterBoxHudElement.{h,cpp}`: mask 0x20, a `TGenericListener` member at
  0x18, two integer rectangles at 0x30/0x40 (top and bottom bars), and two
  0.5625f aspect ratios at 0x50/0x54. `OnAttach` computes the bar heights from
  the screen size at `TUnk801956D8+4+0x6C/0x6E`; `Show`/`Hide` connect and
  disconnect an event listener; the callback draws the two filled rectangles
  in black through `TGUIDisplayContext::Imp_DrawFilledRectangle` (the wrapper
  in OpenBarnyard's `TGUIDisplayContext.cpp`, written as an inline member of
  ALetterBoxHudElement here). The constructor's two default float arguments
  create the two separate 0.5625f constants at 0x80046E5C/0x80046E60.

<!-- archive: L1732-L1740 -->
- The first two functions of the unit are a constructor/destructor of a
  separate, unregistered 0xC4-byte class whose vtable is `lbl_80046D98` and
  whose record has the pooled string "JellyFishHarvester"; they are named by
  address. `fn_7F01C4FC` still differs in the first ten instructions: this
  ProDG schedules the vtable address after the `lbl_8019565C` load and the
  `0xEB`/`lbl_80196100` setup before the vtable store, while the original does
  the opposite (5 differing instruction words, including two relocation
  kinds). No source order of the statements changed it, nor any of the five
  ProDG versions.

<!-- archive: L1741-L1745 -->
- `fn_7F01C7B4` reads an incoming register r10 twice (`mr r30,r10`, `mr r9,r10`)
  and saves r30/r31, while keeping the screen height in r11 and the bar heights
  in r0/r9. No formulation of the arithmetic reproduced those dead copies or
  that register allocation (tried separate and inline products, named and
  unnamed float conversions, and four orders of the rectangle stores).

<!-- archive: L1746-L1751 -->
- Adding the OpenBarnyard `DrawFilledRectangle` inline wrapper to
  `include/toshi/TGUIDisplayContext.h` broke the `OK` check: that header's
  inline members are emitted out of line in another linked unit (it rebuilt
  `toshi/TGUIDisplayContext.o` and shifted `.vmtext` by 0x60). Keeping the
  wrapper inline in this unit's own header gives identical code for the caller
  and leaves the other unit untouched.

<!-- archive: L2833-L2839 -->
- The walk-bar `TUnk7F01C4FC` (include/game/ALetterBoxHudElement.h) now
  derives from `TUnk7F017890` (constructor fn_7F017890, destructor
  `_._12TUnk7F017890`), an AHudElement with slot 12. Its constructor in
  src/game/ALetterBoxHudElement.cpp calls the parent's as a base instead of
  as a member function and lets GCC store the vtable; its second function
  is its destructor. Both now differ from the original only in the
  vtable's contents (that unit stays NonMatching).

<!-- archive: L8526-L8526 -->
- The MemClear target is the real `m_pUnk60` member (not a byte cast), the text argument is a `const_cast` to the GUI element's `void *` field, and the HUD root is read from main's `TUnk801956D8::ms_pUnkCC` as a `TUnkGUIElement *` (main's header still types that field as `TGUIDisplayContext *`, so this one pointer conversion remains until that header is corrected). Both `Unk7F2AE9D0` calls pass the element in r3, the font in r4 and the width in f1 (the original's two call sites agree). `tools/fncmp.py src/game/ALoadingScreenState.cpp --all -q` reports the same 12/17 VERIFIED, 2 UNVERIFIED, 3 differ before and after the `m_aUnk4C` padding changes in `ALoadingScreenState.h` (the original stores at 0x4C/0x58/0x5C). The wide `"%s\n%s"` format is a `TWCHAR` array of character constants; ProDG's `wchar_t` is 4 bytes, so `TS16_LITERAL`'s narrow literal was replaced to avoid writing data as escaped bytes. The six floats this unit uses are float literals (0.7f, 0.0f, 15.0f, 0.85f, 116.0f, 48.0f), not references to this unit's rodata labels. `TUnk7F2AE940`, `TUnk7F2AE5C0` and the GUI functions come from main's `ALoadingScreenState.h` (with the 0x4-byte padding removed from `TUnk7F2AE940`, which the original's 0x4C/0x5C field offsets prove wrong; the text bar elements are built with `new TUnk7F2AE940()` and `new TUnk7F2AE5C0()`, their real constructors); the allocation helpers are inlined into `Create` and `OnInsertion`, as in the original; the command receiver is named after its constructor `TUnk7F1D5E3C` so `Unk7F1D6B78` stays a normal member. `TUnk80195C40` and `TUnk801956D8` come from their headers' `ms_pSingleton` (no address-name externs); `ALetterBoxHudElement.h` is back to main's version and `TUnk7F2AC23C.h` was deleted; `OnInsertion` uses main's `TUnkGUIElement` for the root pointer. `tools/fncmp.py src/game/ALetterBoxHudElement.cpp --all -q` reports 15/18 VERIFIED, 2 UNVERIFIED, 1 differ, unchanged from main's header alone. `TUnk801956C0` now comes from main's `TUnk801956C0.h` (the width call is `GetWidth`); `TUnk801956AC` and `TUnk80196100` come from `AGoddardSaveState.h` and `TUnk80196100.h`; `Unk7F196500` is the free function in `AWeaponFlareGunImpl.h`. Every function defined in this unit now has its real C++ name: the former `fn_7F1D...` symbols were renamed to the mangled names ProDG emits, so no address label is left on a function of this unit. The static initialisers are named after the first global, the constructor `__12TUnk7F1D517CPvPCUsii`, and the two `_GLOBAL_.I/D` symbols were renamed to match; their code now has no differing instructions (only the local call target stays UNVERIFIED).

## Mid-size pass (one or two functions 20-100 instructions off)

<!-- archive: L20649-L20652 -->
- `game/ALetterBoxHudElement.cpp` `fn_7F01C7B4` (47 vs 49): the original
  saves r30, which holds a dead copy of an uninitialised value. Orders of
  the bottom-bar arithmetic don't change it; the permuter got to 6 off
  only by reusing a variable for two values.

