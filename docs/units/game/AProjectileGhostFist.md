# Unit notes: `game/AProjectileGhostFist.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L5042-L5078 -->
- `game/AProjectileGhostFist.cpp` (was `game/Unk7F1841C4.cpp`) has its real
  source but stays NonMatching: `Unk7F1842F0` (208 differing instructions)
  and `Unk03` (240) still differ in float register allocation, local vector
  layout and instruction order. The other 15 functions and all of
  `.rodata`/`.bss` match (the two `_GLOBAL_.I/.D` functions stay UNVERIFIED
  until the unit is fully linked).
  The class is a 0xF0-byte `AProjectile` (constructor id 13) named by the
  unit's `AProjectileGhostFist` string. It keeps a ribbon effect at +0xD0
  (`TUnk800A6170Effect`, created from "ribbon_particles"), a particle effect
  at +0xD4, a copied world matrix at +0x60 and a start vector at +0xB0.
  `Unk7F1842F0` (called by AWeaponGhostFist through
  `TUnk80195C20::Unk7F16D5C4`) has three explicit arguments, not four: the
  third is both stored at +0x4C and used as the flag selecting the speed and
  the pooled effect name. `Unk03` walks six quaternion-rotated sample points
  per iteration, interpolates a ribbon width from the effect's float table,
  and releases both effects when its 1.0-second fuse expires. No Toshi
  decomp has this class, so only the parent's slots `Unk03`/`Unk06`/`Unk07`
  have inherited names.
  Matching notes:
  - The constructor matches with a full member initializer list (including
    the pointer members) and `lbl_801984D0` declared `const TFLOAT`; body
    assignments left four loads in the wrong order.
  - `Unk7F1842F0` needs a local copy of `m_vUnk10` for the effect's start
    vector and the later Y adjustment: that gives the original's 0x60 stack
    frame. Its two 1.0f literals (0x8008BD2C and 0x8008BD30) are still CSE'd
    into one constant by ProDG, and the else branch reuses that register
    instead of loading the second constant.
  - `Unk03` matches best with a local `TFLOAT fAngle` for the quaternion's
    rotation angle; the remaining differences are mostly callee-saved float
    allocation (the original saves f27-f31 and r20-r31, ProDG f28-f31 and
    r15-r31) and the ring-loop's float scheduling.
  - `AWeaponWaterSprayImpl.h` only gained the
    fields it lacked, at their offsets (`m_uUnkDC` at 0xDC on
    `TUnk7F22CF48Obj`, `m_pUnk4` at 0x4 and `m_iUnk88` at 0x88 on its
    holder). The ribbon helper functions were added to `TUnk800A6170.h` and
    `m_fUnk154` to `TUnk8019599CInner`; other units using those headers
    still build.

## Wrong float constants found by comparing each function's loaded values

<!-- archive: L21595-L21595 -->
  - game/AProjectileGhostFist: `Unk7F1842F0` resets `m_fUnk40` to 0.0f (not 1.0f), builds the direction with w = 0.0f, and sets `m_fUnkA0 = pi * 0.25f` before `m_fUnkE0 = pi * 1.75f` (not 0.4375f); `Unk03` ends the shot at `m_fUnk40 >= 0.4f` (not 1.0f) and steps by pi/60 (not pi * 0.025). The pool also needs a stand-in returning `"ribbon_particles"` before the constructor (GCC shares one literal per file, so the first user decides where it sits) and a -1.0f stand-in before the vtable (+252).

## operator*= / operator/= sweep (+2520)

<!-- archive: L21690-L21696 -->
- `tools/trysub.py` rewrote `v.Multiply(f);` as `v *= f;` and `v.Divide(f);`
  as `v /= f;` in the 59 units with differing functions; 9 places kept.
  Matched: Unk7F0B6614 fn_7F0B856C (+1620), TUnk7F053E80::Unk7F054054
  (+900). Closer: TMath fn_7F290F14 (267 -> 19), AAIMoveProbe fn_7F1BC054
  (102 -> 45), AProjectileGhostFist Unk03, Unk7F0B6614 fn_7F0B7290,
  AFleabotBoss, Unk7F1DB3D8 fn_7F1DC20C, TUnk7F1DC898Beam::Unk7F1DD090.

