# Unit notes: `game/AProjectileFreezeRay.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L8966-L9035 -->
- `game/AProjectileFreezeRay.cpp` (was `game/Unk7F1820F8.cpp`) has its real
  source and every function VERIFIES, but it doesn't link yet: the
  original's `.rodata` has one more word, an unreferenced -1.0f at
  0x8008BA54 after `Unk7F182A04`'s constants (-1.0f, 0.0f) and before the
  vtables. Nothing found so far puts it there (two comparison forms tried); APlayerInputComponent has the same unreferenced -1.0f.
  The vtables come out in the original's order (TUnk7F182EBC first) since
  its class is defined after AProjectileFreezeRay's.
  The 0x480-byte, 16-aligned projectile derives from `AProjectile` (the
  `T2GenericDList::Node` at 0 puts its vtable pointer at +8). It overrides
  `Unk03` (trace the segment travelled and release on a hit), `Unk05`
  (pick a random lifetime, start the effect and aim its cross product),
  `Unk06` (release the effect) and the pure `Unk07` (call `Unk06` virtually).
  Its 16 trail matrices at 0x70 are indexed by the counter at 0x470; the
  trace helper uses 256 OPCODE hit records and two traces, the second one
  with a normal filter.
  - The callback derives from main's `TUnk7F1808E0Base`, so slots 1-4 and 6
    use main's declarations; it overrides slot 5 (`Unk5`) and slot 7
    (`fn_7F069940`) and supplies the out-of-line destructor in slot 8.
    `Unk5` takes its real argument, main's `TUnk7F063540Hit *`. Main's base
    and derived headers were changed to that virtual signature. Because
    AProjectileFlare.cpp's definition was changed to that signature and
    reads the entity from `a_pHit->m_pUnk34`; Flare's fncmp summary is
    unchanged. WaterSpray's `TUnk8008C780Obj::Unk5` was changed the same way
    and its symbol renamed; that unit is back to 13/17 VERIFIED.
    ProDG moves the vtable pointer to +0x14 for a polymorphic class that
    declares data; deriving keeps the inherited pointer at 0 and the owner
    at +4, as in main's `TUnk7F1808E0`. Main's `TUnk7F063540Hit` was split
    at 0x34/0x38 (a `TObject *` and a halfword) while keeping its 0x40 size;
    `TUnk7F180914` was left as main had it. The trace records use main's
    `TUnk7F0649HitArray`. The entity conversion is
    `static_cast<ANTWorldEntity &>`; no byte casts remain.
  - `Unk5` (slot 5) and the deleting destructor (slot 8) are written out of line
    after the static initialiser, in that order, as in the original. That is
    what makes ProDG emit both functions and the query vtable; keeping either
    inline leaves them out of the object. A `TSTRIPPED` stand-in is not needed.
    `lbl_8008BA58` is renamed to `_vt.12TUnk7F182EBC` in `symbols.txt`.
  - Main's `TUnk8019599CInner` now names the floats through 0x94 and
    `m_fUnkA8`; the four floats at 0x98..0xA4 were added by splitting its
    `m_aUnk98[0x10]`, keeping the class size. `TUnk80195C20.h` is main's
    unchanged `m_aUnkB8[0x8]`; reading bit 0x80 uses `m_aUnkB8[0]`.
    `Unk7F233D80` and `lbl_801984D0` come from main's
    `AWeaponWaterSprayImpl.h` and `AWeaponGhostFist.h`; the two result
    objects now use main's `TUnk80195DA0::ms_pSingleton->Unk7F1FD598` and
    `TUnk7F1FBFBC::ms_pSingleton->Unk7F1FBC1C`. The first trace uses
    main's `TUnk801958E8::Unk7F063D0C`, both traces in `Unk7F182A04` use
    main's `Unk7F063540` with its hit array, and the hit-to-entity step uses
    the one-argument `Unk7F069704(void *)`. The callback uses main's
    four-argument slot 32 `ANTWorldEntity::Unk7F0836B8`. The effect at +0x68
    is a typed `TUnk7F22CE88Obj *`. The value at +0x40's object +0x20 is a
    real `void *m_pUnk20` (as in AProjectileDebris and AAINavigator): it is
    passed uncast to `Unk7F063D0C`'s `void *a_pFilter`. Main's
    `Unk7F063540` now declares its filter and callback parameters as
    `void *`, matching the pointers the original passes in r7/r8; main's
    callers were updated to pass pointers or TNULL, and their fncmp summaries
    are unchanged (they are all NonMatching). `afDistance[2]` was replaced
    by the two original locals; both distances are loaded from m_fUnk9C as
    in the original (0x1470 and 0x1474 on its stack), and each trace
    initializes its 256 hit records in its own loop.
  - `Unk03` still differs: 341 vs 348 instructions (register allocation, stack
    offsets and the float-constant register). `Unk7F182A04` still differs: 247
    vs 264 instructions (register allocation and the trace vectors' stack
    layout). `Unk04` still differs: 56 vs 62 instructions; the original calls
    vtable slot 32 with four arguments (a pointer plus three zeroes); main's
    `ANTWorldEntity::Unk7F0836B8` now declares four. Grouping the hit list and
    its records in one local struct does give the original's 0x10 list / 0x14
    records layout and the seven saved GPRs.
  - `.rodata` would be 0x8008B9B0-0x8008BB20 (`bad_alloc`, TTextureFactory's
    three strings, the constants, the query vtable, the class vtable and the
    class name) and `.bss` the 0x30 `ms_oClass` at 0x8012B900. All eleven
    renames are in `symbols.txt`; the unit is linked NonMatching, so the
    original bytes are used.

## AProjectileFreezeRay trace helper and query callback

<!-- archive: L20094-L20094 -->
- `Unk7F182A04` is two sibling blocks, each with its own distance, hit list and query object; ProDG gives both blocks' hit list and query the same stack slots, and the query's inline destructor (a vtable store) runs at each block's end and on the early return. The hit records are cleared with a pointer and a down-counter (`for (i = 256; i != 0; --i, ++p)`); the second block reads `Begin()`/`End()` through a `TUnk7F063540Hits *` local, which keeps the list address in a saved register as the original does. The entity test is `TestUnkB8(0x80)`, and both sums are single expressions (`a_rUnk10 + VEC_POSY * fDistance`). Now 264/264 with one difference: the original's last `lis r9, 0x8009` has no relocation in the dtk asm.

<!-- archive: L20095-L20095 -->
- `TUnk7F182EBC` has only inline virtual functions (slot 5 and the destructor), and the `Unk7` redeclaration was removed. ProDG then writes the vtable, the destructor and slot 5 as local copies after the static initialiser, in the original's order.

<!-- archive: L20096-L20096 -->
- Slot 5 sets the owner's 0x478 (not 0x474), tests the class on the hit object itself, and casts to the entity through named references (no null tests); the trigger branch reads the hit object again. VERIFIED.

<!-- archive: L20097-L20097 -->
- `Unk03` rewritten from the asm (348/348, 23 register differences): the expired timer only calls `Unk06`; the hit test runs only while `m_iUnk474` is clear, and a hit (or the callback's 0x478 flag) plays the effect at `m_vUnk10` (not 0x20), calls `Unk06`, clears 0x478 and returns. The direction (`TVector4(m_vUnk10) -= old`, scaled by `1 / length`) lives only in that block; its stack slot is reused by the hit position that `Unk7F182A04` writes, and the particle sits at that hit position with y lowered by 0.02 (the old draft used the direction and x). Both randoms are `GetFloatMinMax` (`[A0, A4)` and `[-A8, A8)`); the spread is `vSpread *= ...` (an explicit `Multiply(...)` call keeps the vector's address in a saved register) and the angle is `fTwoPi * GetFloat()` with `fTwoPi` a named copy of `lbl_801984D0`. Left: the hit position and normal swap r29/r30, and the particle's matrix pointer is built as `(i * 64 + this) + 0x70`.

