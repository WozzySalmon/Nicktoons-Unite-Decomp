# Unit notes: `game/Unk7F1FD720.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

## Unk7F1FD52C (the freeze ray's ice cubes) and Unk7F1FD720

<!-- archive: L12796-L12796 -->
- The old range 0x7F1FD52C-0x7F1FE320 was two files ("bad_alloc" at 0x800A2278 and 0x800A22A0): `game/Unk7F1FD52C.cpp` (linked, 0x7F1FD52C-0x7F1FD720, rodata 0x800A2278-0x800A22A0) is `TUnk80195DA0`, four AIceCube entities handed out to frozen entities; `game/Unk7F1FD720.cpp` (NonMatching, 5 of 10 verify and the three static-initialiser functions only miss names) is the spawn ring effect slot (`TUnk7F1FD720`, "fx_spawnring", "fx_pickupvolumelightpower", the `TPString8Static` "anim_up", and the [ERROR]/TTextureFactoryHAL/TTextureResourceHAL header strings).

<!-- archive: L12797-L12797 -->
- The ice cube file must not include `ANTEntityManager.h` (its stripped inline members add "[ERROR]..." and ""); it calls `Unk7F080774` through an address-named declaration. `AIceCube::IsInUse()` (`m_iUnk230 != -1`) is a TSTRIPPED inline in `AIceCube.h`. The freeze call to a frozen entity is ANTWorldEntity slot 58 (`Unk7F084714(1)`, vtable offset 0x1D0).

<!-- archive: L12798-L12799 -->
- Unk7F1FD720 details: the class derives from `TNodeList<TUnk7F1FD720>::TNode` (list pointer at 0, next/prev at 4/8 pointing at the object). Every float `>`/`<` test in it is written negated (`!(a <= b)`, `!(a >= 0.0f)`): the original's `cror un, eq, lt|gt; bso`. The ring update functions take `(TFLOAT, TINT)` (the callers load f1 before r4). The effect array is cleared in a downward loop (`for (j = 4; j >= 0; j--)`), which the constructor's code shows. `switch` with `case 0: break;` gives the `cmpwi 1; beq; ble; cmpwi 2` tree. Left: `fn_7F1FD9D0` (149 instructions, register numbers only: the original keeps the translation's address in two registers, r23 and r30) and `fn_7F1FE190` (the 0.0f constant is loaded before the 1.0f).

## game/Unk7F0C3DA8, game/Unk7F1FD720 (.rodata counted)

<!-- archive: L21168-L21168 -->
- Unk7F1FD720: range, header strings, order (its last 4 bytes are padding).

<!-- archive: L21169-L21173 -->
- Tried and left: TUnk7F053798 (six unread constants before Unk7F053968,
  which differs anyway), TUnk7F240314 (the original has only `""` where a
  header gives TRenderName's message), TUnk80195D14 (here
  `TUnk7F1DF694`'s inline destructor gives a local vtable; the original uses
  the global one at 0x8009B488), Unk7F0A8010.

