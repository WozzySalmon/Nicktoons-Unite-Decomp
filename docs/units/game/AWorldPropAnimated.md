# Unit notes: `game/AWorldPropAnimated.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## game/AWorldPropAnimated.cpp (was Unk7F13CFA8, 0x7F13CFA8-0x7F13E5B4)

<!-- archive: L13321-L13324 -->
- AWorldPropAnimated (0x170): ANTWorldEntityAnimated + TUnk7F13ED24 at 0x150;
  the glow time at 0x160, "Phaseable" at 0x164. Three vtables: the
  TUnk7F13ED24 one (`lbl_8007A188`), the main one (`lbl_8007A1A8`, 0x2A8)
  and the TObject one (`lbl_8007A450`), all renamed.

<!-- archive: L13325-L13327 -->
- 14 of 17 functions match. Slot 81 (`Unk7F13D4A4`) builds the name with
  `TPString8 s; s = TPString8::Create(...)` (assignment, not init) and each
  found/not-found branch has its own `TRef<AModelInstance>` and `Connect`.

<!-- archive: L13328-L13328 -->
- Slot 83's empty-name test needs `((const TString8 *)pstr)->Length()`.

<!-- archive: L13329-L13330 -->
- Slot 81's real signature is `(const TMatrix44 *, const TVector4 *, const
  TCHAR *, void *)`; APropTramp's override was renamed to match.

<!-- archive: L13331-L13337 -->
- Not matched: slots 12 and 14 (`fn_7F13D90C`/`fn_7F13DAB8`, the old
  position and argument registers are swapped; tried a shared inline helper
  and a copy-then-base order) and slot 11 (`fn_7F13DE64`, the original puts
  the glow-colour multiply setup inside the near branch and jumps into the
  shared `bl`, with the zero-colour store after; goto, nested-else and
  direct-assignment shapes all miss by 4 instructions).

