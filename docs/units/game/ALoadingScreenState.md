# Unit notes: `game/ALoadingScreenState.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L2050-L2057 -->
- `game/ALoadingScreenState.cpp` (was `game/Unk7F0091A0.cpp`) has its real source
  but stays NonMatching: three functions differ (`fn_7F009388`, `fn_7F009B24`,
  `fn_7F009CF8`), so the unit cannot be linked as Matching. The other 12
  functions and the static initialiser verify. `.bss` is the 0x30-byte TClass at
  0x800E8814; the source writes the strings and floats used by this unit as
  literals in the code and defines only the loading-name table under its real
  name, so the table is in `.data` rather than the original's `.rodata` while
  the unit is NonMatching.

<!-- archive: L2058-L2062 -->
- The state builds the background picture, three loading icons and two text
  elements on insertion, chooses one of four locale/character groups from the
  word at +0x5C (DP/SB/TT/JN background names and texture-name table), and on
  update replaces its 0x568-byte world with a new state pushed through the
  game-state controller.

<!-- archive: L2063-L2068 -->
- `fn_7F009258` is a second constructor: its 0x50-byte member copy is GCC's
  inline struct copy, which emits the `addic. r10,r10,-24` unrolled loop; the
  source needs a 20-word struct assignment and the zero stores written after
  the pointer stores to get the original store order. The no-argument
  constructor must be `inline` in the header or the two create functions emit
  an out-of-line constructor call.

<!-- archive: L2069-L2070 -->
- `TUnkGUIElement.h`'s `m_aUnk34` was split to expose the colour word at 0x3C:
  the loading screen's text elements store the switch's colour there.

<!-- archive: L2071-L2075 -->
- The three failing functions differ in register allocation and in the
  compiler's int-to-float conversion constants: `fn_7F009388` keeps the root
  element in r25 and the colour in r19; `fn_7F009B24` uses only f28-f31 as
  saved float registers; `fn_7F009CF8` needs the conversion double at
  0x80043AB8 named at the point where GCC emits the cast.

<!-- archive: L2076-L2081 -->
- The header includes `ALetterBoxHudElement.h`, `TUnk801956B4.h` and
  `TUnk80196100.h` instead of redeclaring `TUnk801956D8`, `TUnk801956B4` and
  `TUnk80196100`; the last two headers gained the members this unit reads
  (`TUnk801956B4::m_iUnkEC` at 0xEC), and `TUnk80196100::GetString` is used
  for fn_7F2AF660. The loading-name table is defined under its real name near
  the top of the source file.

<!-- archive: L8526-L8526 -->
- The MemClear target is the real `m_pUnk60` member (not a byte cast), the text argument is a `const_cast` to the GUI element's `void *` field, and the HUD root is read from main's `TUnk801956D8::ms_pUnkCC` as a `TUnkGUIElement *` (main's header still types that field as `TGUIDisplayContext *`, so this one pointer conversion remains until that header is corrected). Both `Unk7F2AE9D0` calls pass the element in r3, the font in r4 and the width in f1 (the original's two call sites agree). `tools/fncmp.py src/game/ALoadingScreenState.cpp --all -q` reports the same 12/17 VERIFIED, 2 UNVERIFIED, 3 differ before and after the `m_aUnk4C` padding changes in `ALoadingScreenState.h` (the original stores at 0x4C/0x58/0x5C). The wide `"%s\n%s"` format is a `TWCHAR` array of character constants; ProDG's `wchar_t` is 4 bytes, so `TS16_LITERAL`'s narrow literal was replaced to avoid writing data as escaped bytes. The six floats this unit uses are float literals (0.7f, 0.0f, 15.0f, 0.85f, 116.0f, 48.0f), not references to this unit's rodata labels. `TUnk7F2AE940`, `TUnk7F2AE5C0` and the GUI functions come from main's `ALoadingScreenState.h` (with the 0x4-byte padding removed from `TUnk7F2AE940`, which the original's 0x4C/0x5C field offsets prove wrong; the text bar elements are built with `new TUnk7F2AE940()` and `new TUnk7F2AE5C0()`, their real constructors); the allocation helpers are inlined into `Create` and `OnInsertion`, as in the original; the command receiver is named after its constructor `TUnk7F1D5E3C` so `Unk7F1D6B78` stays a normal member. `TUnk80195C40` and `TUnk801956D8` come from their headers' `ms_pSingleton` (no address-name externs); `ALetterBoxHudElement.h` is back to main's version and `TUnk7F2AC23C.h` was deleted; `OnInsertion` uses main's `TUnkGUIElement` for the root pointer. `tools/fncmp.py src/game/ALetterBoxHudElement.cpp --all -q` reports 15/18 VERIFIED, 2 UNVERIFIED, 1 differ, unchanged from main's header alone. `TUnk801956C0` now comes from main's `TUnk801956C0.h` (the width call is `GetWidth`); `TUnk801956AC` and `TUnk80196100` come from `AGoddardSaveState.h` and `TUnk80196100.h`; `Unk7F196500` is the free function in `AWeaponFlareGunImpl.h`. Every function defined in this unit now has its real C++ name: the former `fn_7F1D...` symbols were renamed to the mangled names ProDG emits, so no address label is left on a function of this unit. The static initialisers are named after the first global, the constructor `__12TUnk7F1D517CPvPCUsii`, and the two `_GLOBAL_.I/D` symbols were renamed to match; their code now has no differing instructions (only the local call target stays UNVERIFIED).

