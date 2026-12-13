# Unit notes: `game/Unk7F1E16F0.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L6801-L6807 -->
- The headers `TUnk7F1E16F0.h`, `AWeaponShrinkGunTargets.h` (which owns
  `TUnk80195D50` and the 10-argument `Unk7F1E0B30` declaration),
  `AModelInstance.h`/`TRef.h` and `AWeaponWaterSprayImpl.h` are main's. Only one
  member was split out of main's padding where this unit's code reads it:
  `TUnk7F22CF48Obj::m_fUnk68` at 0x68 (the previous `m_aUnk30[0xAC]` became 0x38
  + 4 + 0x70 bytes). `TUnk80195B1C.h` gained the object at +0x10 with the three
  floats read by `fn_7F1E0B30`.

<!-- archive: L6808-L6812 -->
- The helper's destructor is a real `~TUnk7F1E16F0()` from main's header;
  `fn_7F1E170C` is renamed in `symbols.txt` to its compiled name
  `_._12TUnk7F1E16F0` so the member destructor call targets the original code.
  `Unk08` returns `m_fUnk58` and has to be inline in the class body: its
  out-of-line copy is after the static initialiser in the original.

<!-- archive: L6813-L6818 -->
- The byte casts from a hit's `TObject *` to its entity and from the owner to
  its `TObject *` were replaced with `static_cast<ANTWorldEntity *>` and
  `static_cast<TObject *>`; no byte arithmetic on entities remains. Doing the
  entity cast once before the two `IsA` tests is 433 vs 425 instructions, the
  same count as before the cast change and two fewer differing lines than
  casting in each branch.

<!-- archive: L6819-L6826 -->
- Main's newer `TRef` releases through an assignment of null, which adds two
  stores to this unit's model release; `Unk03` is now 433 vs 425 instructions
  (was 425 vs 425 before that header update). `Unk05` still keeps its 0.0f
  literal in an FP register and saves one GPR fewer than the original, which
  reloads it from an address held in r24; this was also a dead end in
  `AProjectileFleabotBomb.cpp`. The stack frames differ too: `Unk05`'s is
  80 bytes against the original's 0x40 (the original saves r24-r31 and only
  f30/f31), and `Unk03`'s is 5312 bytes against the original's 0x14A0.

## Unk7F1E16F0 (a projectile's shadow, TUnk7F1E16F0)

<!-- archive: L12848-L12848 -->
- `game/Unk7F1E16F0.cpp` (NonMatching, 6 of 9 verify, the `_GLOBAL_.I` function only misses a name): `TUnk7F1E16F0` is a 0x10-byte helper (owner `AProjectile *`, packed colour, particle, scale) that takes one particle from a shared emitter (`lbl_80195D68`, found by the pooled name `lbl_8019706C`; `lbl_80195D6C` counts the users), keeps it 0.02 below the owner, casts a ray down (`fn_7F063540`, the same call as `TUnk7F1DF694::Unk7F1DF8B0`) to place and tilt it on the ground (±50 degrees, `s_fShadowMaxTilt`, set by the static initialiser) and fades it with the height (`fn_7F1E1CBC`).

<!-- archive: L12849-L12849 -->
- `fn_7F1E1CBC` dropped from 82 to 11 differing instructions once the colour was written as four float locals (`byte * (1/255)`, alpha `a * scale * (1/255) * A`) and then packed (`* 255`): one packing expression schedules all four conversions first, as the original does. The rest is register naming (`0x4330` in r3 instead of r4). The same form may fix `ACrystalFire::Unk7F082B5C`.

<!-- archive: L12850-L12851 -->
- `fn_7F1E194C` (225 vs 220): the original tests `m_pUnk8` and the iterator comparison as TBOOL values (`li 1; bne; li 0`), keeps -maxTilt and maxTilt in f30/f31 (local copies), and indexes the hits as `m_pUnk4 + i * 0x14 + 4` (the iterator points at the `TUnk7F063540Hits`, not at 0x18-byte nodes). What is left: the compiled code keeps `&oCur` in r27 (the original reloads the iterator from the stack) and the `vPosition + VEC_POSY * fDistance` copies differ.

