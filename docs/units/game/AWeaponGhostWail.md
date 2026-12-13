# Unit notes: `game/AWeaponGhostWail.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## AWeaponGhostWail (was Unk7F19421C, NonMatching)

<!-- archive: L13201-L13201 -->
- `game/AWeaponGhostWail.cpp` (0x7F19421C-0x7F1948BC): Danny's ghostly wail, the 0x28-byte `AWeapon` at ADanny+0x55C (was `TUnk7F19428C`, whose header is gone). TClass parent `TObject`, alignment 4. Fields: active flag 0x10, the holder's `"c_head"` bone 0x14, two timers 0x18, ADanny's state word 0x20, a drain timer 0x24. Overrides: destructor, slot 4 (returns 3, the weapon index for `TUnk80195C40`), slot 5 (update, `fn_7F1944C0`), slot 7 (attach: finds the bone) and slot 9 (returns 0).

<!-- archive: L13202-L13202 -->
- The update fires one `AProjectileGhostWail` (pool 0xE) per timer from the head bone's matrix (turned by `-lbl_801984CC` with `fn_7F293218`), with per-timer parameters in six `static const TFLOAT[2]` arrays (`.sdata2` 0x80198158-0x80198188) and a 4-float struct array (`.rodata` 0x8008DA74). The struct array is walked with its own pointer (`pKeys++` before `i++` in the `for`), which gives the original's count-down loop. The direction is `AsBasisVector4(FORWARD) * speed`, a temporary (the original's 0x60 and 0x50 slots).

<!-- archive: L13203-L13203 -->
- `fn_7F1944C0` still differs in 13 instructions: the original keeps the upgrade flag in r28 and the translation address in r27 (swapped here), and selects the speed array into r9 for an `lfsx` (here `r0` plus an `add`). Pointer locals, `if`, `== 0`, separate speed local and file-scope arrays were tried. The constructor's empty 2-iteration loop is in the source as an empty `for` (as in ACrockerBehaviour).

<!-- archive: L13204-L13205 -->
- `TUnk8019599CInner` gets `m_afUnk15C[2]` (the timers' starting values) and `m_afUnk164[2]` (the intervals).

