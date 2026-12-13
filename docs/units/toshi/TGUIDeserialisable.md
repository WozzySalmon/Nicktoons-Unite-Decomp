# Unit notes: `toshi/TGUIDeserialisable.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6016-L6016 -->
- `toshi/TGUIDeserialisable.cpp` (was `game/Unk7F25FC98.cpp`) has its real source but stays NonMatching: 20/26 functions are VERIFIED and the two `_GLOBAL_` stubs are UNVERIFIED only for their shared local static-init call. `FindPropertyInfo`, `Deserialise`, `Serialise` and `CreatePropertySets` still differ in iterator/stack scheduling. The class is OpenBarnyard's abstract base for GUI objects created from a `type` property: it installs and serialises property specs, finds specs by name, validates required/optional properties, creates the requested runtime class and builds the declaration-order/name-ordered spec sets.

<!-- archive: L6017-L6017 -->
- The original `.rodata` is 0x800AA870-0x800AAAB0, `.bss` is 0x8012DD7C-0x8012DDB8 (the TClass and `ms_strType`), and the two Create guards are at 0x80197520/24. `link_unit.py` cut the auto `.sbss` hunk at 0x80197520 without preserving its preceding `lbl_8019751C`, leaving the linker with an undefined symbol and exit 99; giving this unit 0x8019751C-0x80197528 keeps that original word with the guards and restores both OKs.

## AWalker `Unk7F0F370C` (state change) verified

<!-- archive: L19515-L19524 -->
- TGUIDeserialisable `Serialise` verifies with the TArray index loop
  (`Iterator end = set->End(); for (; it.Index() != end.Index(); ++it)`,
  both sets read through the virtual getter twice). `Deserialise` is now
  264 vs 265 (register choice): its loop uses the same form, the type
  names in the error messages are `TString8` temporaries, and the
  enumerated test is `pSpec->GetEnumCount() > 0` (a new stripped inline on
  TGUIPropertySpec: the kind test gives 0 for other kinds, then the count is
  compared, which IsEnumerated's `&&` does not reproduce here).
  `CreatePropertySets` is closer with the const `Begin()`/`End()` written
  like the non-const ones.

<!-- archive: L19688-L19693 -->
- `TGUIDeserialisable::Deserialise` is still 1 word short: the original
  keeps a second copy of `&pSpec->GetName()` (`mr r28, r30` before
  `GetProperty`) for the enumerated branch's `SetProperty`, and has an
  8-byte larger frame. A `const TPString8 &rName` local in any combination
  of the three uses changes nothing. The permuter cannot parse the unit
  (nested `PropertySet::Iterator`).

