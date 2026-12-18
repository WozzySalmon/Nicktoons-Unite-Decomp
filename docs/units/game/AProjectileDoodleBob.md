# Unit notes: `game/AProjectileDoodleBob.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8542-L8548 -->
- `game/AProjectileDoodleBob.cpp` (was `game/Unk7F17BA28.cpp`) has its real source but stays NonMatching: every function matches except `Unk7F17D584` (see "The one function left" below); `Unk7F17D104` (it reaches the first copy of the vector vtable, 0x80078F38) and the two `_GLOBAL_` copies are UNVERIFIED in fncmp.
  - The class is an `AProjectile` (0xC0 bytes) that homes in on DoodleBob, sweeps OPCODE for a pressure switch (`APropSwitchPressure`) or a character (`ANTCharEntity`), and bounces off the hit. Its TClass parent is `TObject`, not `AProjectile`, as the static initialiser shows; slot 11 is an inline setter for +0x50. `m_pAnim40` is main's `AAnimatableObject *`.
  - `fn_7F020D04` and `fn_7F075B94` are one function each: main's declarations are used with only the arguments their own asm reads. `fn_7F12ACFC`/`fn_7F12AD24` are members of main's `TUnk7F12AB84` (called on `ms_pSingleton`), `fn_7F12A0D4` is a member of `TUnk7F12ACFC`, and `fn_7F1B713C` is a member of `ANTWorldEntity`.
  - The result array is a plain `T2DynamicVector<ANTWorldEntity *>` with explicit specialisations for `Clear`, `PushBack`, `Begin` and `End` and the template's nested `Iterator` (as in `TUnk7F1F6A24.h`); the hand-written malloc'd array, pointer-pun vector class and repeated clear/reallocate were dropped.
  - `fn_7F17D9FC` uses an inline indexed bit-set helper over the two words at +0xB4; direct `m_aiFlagsB4[0]` access is not used there. The constructor's one-pass zeroing loops were replaced by a single statement. These changes kept the source compliant but cost the two functions that had verified with the previous index trick.
  - `fn_7F17D104` and its helper `fn_7F17D584` belong to the earlier source file that owns `lbl_80078F38` in the original. To avoid reaching that other unit's `.rodata` through an extern label, this draft lets the template write its own vtable; owning the original vtable needs a unit split of those two functions.
  - Main's `TUnk8019599C.h` was kept: `TUnk8019599CEntry` gained the named floats this unit reads at +0x28..+0x40 and `TUnk8019599CInner` gained the float at +0x98. `ACameraCollisionEdge.h` supplies both `lbl_801984C8` and `lbl_801984CC`.

## ACamera (unit 0x7F01CAE0-0x7F01FB44)

<!-- archive: L15364-L15366 -->
- AProjectileDoodleBob::Unk7F17D768 reads the camera's translation (0x40), not
  its forward row.

## AProjectileDoodleBob flags are a TBitField<32> (four functions matched)

<!-- archive: L15898-L15900 -->
- The word at 0xB4 is `TBitField<32> m_oFlagsB4` (0xB8 is a separate word): its
  `Set(n, b)` explains the zero-index `lwzx/stwx` accesses. Unk06, Unk05,
  Unk7F17CFA4 and Unk7F17D9FC now match.

<!-- archive: L15901-L15902 -->
- Unk05 passes Unk7F17D104's result straight to `Set(3, ...)` (set: `ori` on the word;
  clear: `lwzx` indexed by the zero result), then clears bits 4-6 (one `rlwinm`).

<!-- archive: L15903-L15906 -->
- The constructor sets the fields before 0xB4 in its initializer list (the flags'
  own constructor loop comes after them), then calls `m_oFlagsB4.Clear()`. Still 2
  off: in the body's loop the original loads the stored zero before the counter.

## game/AProjectileDoodleBob (.rodata counted)

<!-- archive: L21210-L21217 -->
- `TSkeleton.h` before `TTextureFactory.h` (the original has "[ERROR]..."
  before `""`), original function order (Unk03 after Unk07), an unread
  -1.0f at the end, and the second copy of
  `_vt.t15T2DynamicVector1ZP14ANTWorldEntity` at 0x8008B2B0 (named in
  `symbols.txt` so `prodg_cc` emits it; the first copy is APropStamper's at
  0x80078F38). The `{0, dtor, 0, 0}` words before a unit's vtable that look
  like a cleanup record are such a copy.

- (From APropStamper's notes, now that it links.) APropStamper's
  `m_oUnk1A0` and `Unk7F17D104`'s local vector call the same copies at
  0x7F139A3C (Clear), 0x7F139C14 (End), 0x7F139C28 (Begin), 0x7F139C3C
  (Find), 0x7F139D1C (PushBack) and 0x7F139E18 (destructor), vtable
  0x80078F38. The `ANTWorldEntity *` copies are in AJellyFishHarvester and
  APropTramp, later than 0x7F139..., so under `-frepo` these two units'
  vector may hold another type at the same address (DoodleBob only pushes
  entities passing `IsA(APropSwitchPressure)`); nothing proves it yet.


## The one function left: `Unk7F17D584`

- 122 vs 121 instructions: one extra `mr r27,r29` at the loop entry; the
  rest is the register numbering that follows from it (original: the
  `&vDirection` pointer in r29 from the start, the `End()` result slot
  address in r28, `a_pVector` in r27).
- Cause (RTL dumps): GCSE PRE moves the loop's three stack addresses
  (`&vTo`, `&vDirection`, the `End()` slot) to the end of block 0 in that
  order; CSE2 then turns `&vDirection` into a copy of the pre-loop pseudo
  (local, r29), which dies at the copy, so the `End()` slot (higher
  priority: 4 refs over 71 insns against 4 over 144) takes r29 first and
  `&vDirection` lands in r27. The original's numbering fits the `End()`
  slot being set while the pre-loop pseudo is still live (as when
  loop.c, which scans from the loop test, hoists them instead of PRE).
- Tried with no change: `for` with the iterator declared outside, `while`,
  `vTo = a - b` without `vDiff`, `TFLOAT fAngle;` split, `pBest` declared
  first, `vDirection` built by `=` or by constructor, `vTo` assigned after
  declaration. A `TVector4 &rDirection = vDirection;` reference removes the
  `mr` (121 vs 121) but leaves 26 differing (the reference gets r27).
  The permuter can't read the function (template iterator, reference).
