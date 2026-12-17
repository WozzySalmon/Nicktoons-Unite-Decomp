# Unit notes: `game/Unk7F1D08E0.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/Unk7F06FAC0.cpp (0x7F06FAC0-0x7F07496C): TUnk80195960, the camera controller (NonMatching)

<!-- archive: L12101-L12144 -->
- `game/Unk7F1D0750.cpp` (new, NonMatching): the weapon-upgrade menu's list
  widgets and the save prompt. 33 of 42 functions VERIFY, 1 is UNVERIFIED
  (`_GLOBAL_.I`, whose callee has no name), 8 still differ (two of them,
  the item constructor and destructor, only through the item vtable's
  `Render` slot).
  - `TUnk7F1D0750` (0xA4 bytes, in `AWeaponUpgradeInfoState.h`): the prompt over
    the upgrade screen; it holds a copy of the save data (`TUnk7F2402AC` at
    0x58) and an `AGoddardSaveState` it pushes. Constructor, destructor, Tick,
    `Unk7F1D07F8`, `Unk7F1D0874`, Unk11 and Unk13 verify. The members must be
    initialised in the initialiser list (declaration order).
  - `TUnk7F1D08E0` (include/game/TUnk7F1D08E0.h, 0xCC bytes, vtable
    `lbl_80099BC8`, key function the destructor): the abstract list base, with
    four pure virtuals (player index, slot 5, picture name, title). It owns an
    array of `TUnk7F1D2778` items (0x0/0x4), a fixed stack of 20 GUI elements
    at 0x8 (`TUnk7F1D0668`: Push/GetCount/At are in game/Unk7F1CAEC0's range,
    `Clear` is `fn_7F1D39FC` here) and the picture, title and arrows. The
    constructor needs *every* field in the initialiser list (the original
    stores args before the `TString16` call); the `m_apUnk90` loop is the
    only body statement. Verified: constructor, destructor, Tick (switch order
    0, 2, 5, 3, 1 and `case 4`), ProcessCommand, IsOwner and most helpers
    (`SetTitle`/`SetHint`/`SetCaption` use two locals for the element pointer,
    `Unk7F1D2654` is `if (x != 0) return ...; return 4;`).
  - `TUnk7F1D2778` (0xBC bytes, vtable `lbl_80099C18`): one list entry (name,
    picture, three progress segments, highlight bar). Constructor, destructor,
    Tick, `Unk7F1D3588`, `Unk7F1D39B8` verify.
  - Colours: the five globals `lbl_801974B8`..`lbl_801974C8` and the two
    function-local statics of `Unk7F1D1D40` come from `MakeColour(...)`
    (see prodg_notes.md); `fn_7F1D3A08` (static init) VERIFIES.
  - `Unk7F1D0D3C` (builds the GUI, 0x88C) matches: its two yellows are
    `Unk7F211480Colour(1.0f, 1.0f, 0.0f, 1.0f)` (see
    `docs/prodg/regs_loads_stores.md`), `lbl_80198208` is declared with its
    size, and the controller read uses a second local pointer.
  - `Render` (`fn_7F1D366C`) matches: the children loop packs through
    `const TINT &` (byte loads through the saved addresses), the segment
    loop through `PackColourBytes` (bytes by value, read before the alpha's
    `TMath::Min` branch).
  - Still differing: `Create` (`fn_7F1D2A68`, 0x62C, 3 of 395: the loop's
    `lis` for 2.0f gets r14 where the original gives it r16 (44.0f and
    16.0f take r14/r15). loop.c inserts these high halves in the preheader
    in body order, so the 2.0f one lives longest and gets the lowest
    priority; const locals for 2.0f/46.0f, `2.0f + fX`, the loop index
    declared early and moving `fX += 46.0f` don't change it) and
    `Unk7F1D3094`
    (4 instructions: the first `TMath::Min` result and `&b` registers
    swapped, a global-alloc tie).
  - Names: TUnkGUIElement's destructor, Tick and Render (`fn_7F2AC2C0`,
    `fn_7F2AC424`, `fn_7F2AC85C`) are now `_._14TUnkGUIElement`,
    `Tick__14TUnkGUIElementf` and `Render__14TUnkGUIElement`; the verified
    virtuals of the three classes are named after their classes, and the
    vtables of `TUnk7F1D0750` and `TUnk7F1D08E0` are `_vt.12...` (the item
    class's vtable keeps its label until `Render` matches).

## game/Unk7F1D0750 split into game/TUnk7F1D0750 (linked) and game/Unk7F1D08E0

<!-- archive: L21406-L21409 -->
- Two `"bad_alloc"` blocks: 588 (0x80099968, only the upgrade prompt
  `TUnk7F1D0750`'s vtable) and 589 (0x800999F8, the list widgets). Split with
  `splitunit` (the colour globals and their static initialiser stay with the
  lists); `TUnk7F1D0750` (0x7F1D0750-0x7F1D08E0) links.

<!-- archive: L21413-L21415 -->
- game/Unk7F1D08E0: `toshi/TRenderName.h` after `<new>` (`""` then
  `[ERROR]`); `.rodata` 0x800999F8-0x80099C88; static initialiser named
  `_GLOBAL_.I.__12TUnk7F1D08E0iiiiff`.

<!-- archive: L21416-L21420 -->
- `Tick`'s and `ProcessCommand`'s constants are in the original's order
  through `const TFLOAT` locals declared before their first use
  (`fPulseBase = 0.9f` at the top of `Tick`, `fZero = 0.0f` before the
  selection test, `fDelay = 0.5f` at the top of case 0xA): the local's
  initialisation pools the constant there and the code doesn't change.

<!-- archive: L21421-L21425 -->
- Left in game/Unk7F1D08E0's pool: `fn_7F1D1D40` (differs) has 50, 48 where
  the original has 48, 50; after `TUnk7F1D2778`'s constructor the original
  has an unreferenced `L"Maximum weapon name width"` and `fn_7F1D3274`'s
  `L"??"` before `fn_7F1D2A68`'s strings.

