# Unit notes: `game/APropPrism.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6286-L6287 -->
- `game/APropPrism.cpp` (was `game/Unk7F1339CC.cpp`) has its real source but stays NonMatching: the constructor, destructor and class registration verify, but the property setter (slot 34), slot 35 and slot 11 still differ. The unit is linked from the original bytes. fncmp: 12/18 VERIFIED, 3 UNVERIFIED (the destructor is code-identical but its base vtable reloc is still named `lbl_800A06E0`), 3 differ.
  `APropPrism` is a static prism prop (0x180 bytes, `AWorldPropStatic`). The "PrismType" property names eleven prism models (`<type>prism`) and a beam model (`tt_<type>beam`, `tt_<type>on`). Slot 43 activates the prisms, slot 34 builds/releases their model references, slot 35 follows the player, and slot 11 keeps a looping sound alive while the player is close.

<!-- archive: L6288-L6288 -->
- Main's shared headers now supply almost everything: `TRef<AModelInstance>` (with its null-assignment increment test), `AModelInstance` as one class with its vtable at 0xB8 and inline `Delete()`, `TUnk7F1F6E64` with its inline base destructor, `ASoundManager::Unk7F03CE84` returning `TINT`, `lbl_801958A0` from `AWeaponGhostPhaseableImpl.h`, and `TMatrix44::IDENTITY`. The source no longer has a free `Unk7F05BBDC`, a null-pointer local or its own `lbl_8012EE10`/singleton declarations. `AModelInstance` gained only `Unk7F05D584(const TVector4 &)` (fn_7F05D584), which main lacked and this unit calls.

<!-- archive: L6289-L6289 -->
- The constructor's second controller is built with `(0.6f, 0.6f)`, not `(0.1f, 0.1f)`: main's newer rodata/notes made the constant at 0x800773C4 visible as 0.6. This was the last difference in the constructor.

<!-- archive: L6290-L6290 -->
- The destructor releases each reference only inside the non-null branch, with the pointer loaded twice (test, then use). That reproduces the original's register allocation exactly; only the unresolved `_vt.12TUnk7F1F69B8` vtable reloc keeps fncmp at UNVERIFIED.

<!-- archive: L6291-L6291 -->
- Remaining differences: GCC still saves an extra float register and allocates a larger frame in slot 34 (0xC0 vs 0xA8), slot 35 (0xC8 vs 0xC0) and slot 11 (0x80 vs 0x70). Slot 11 also emits `cror so,eq,lt` where the original uses `cror un,eq,lt` for the distance test. The two `0.0f` constants near `m_fUnk144` are emitted in a different order (original: 54.106f at 0x80077418, 0.0f at 0x8007741C). `GetUnk4__12TUnk7F01FCE8` and the template singleton reloc still pair only by consistency, as in main's `APropPrismMain`.

