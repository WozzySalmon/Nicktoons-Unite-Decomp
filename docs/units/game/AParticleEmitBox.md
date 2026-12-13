# Unit notes: `game/AParticleEmitBox.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L1690-L1715 -->
- `game/AParticleEmitBox.cpp` (was `game/Unk7F22EFC8.cpp`) has its real source
  but stays NonMatching: only `Unk5` (fn_7F22F164) differs, with the same logic
  in another register allocation (472 vs 478 instructions; the original saves
  r24-r31, keeps the random pointer in r31 and leaves 8 bytes unused between
  the two quaternions, ours saves r21-r31 with a 0x110-byte frame). The other
  9 functions are VERIFIED, and the `.rodata` (0x800A6B90-0x800A6C80) and
  `.bss` (0x8012D784-0x8012D7B4) bytes match; the linked unit is
  `Object(NonMatching, ...)`.
  - The 0x1c-byte box emitter halves the required "Width", "Length" and
    "Height" floats into 0x4/0x8/0xC, reads "EmitFromCenter" into 0x18, and
    converts the first two integers of the "HalfAngle" array from degrees to
    radians into 0x10/0x14. Unk5 starts from a random point on the box, then
    either points away from the emitter (EmitFromCenter) or rotates the
    velocity by two random quaternions. The third offset is scaled along the
    velocity vector at +8, not along the matrix axis used by the first two
    (read from the three `Multiply__8TVector4RC8TVector4f` calls at
    0x7F22F32C/0x7F22F400/0x7F22F4D4).
  - The pooled string names come from the `TPString8Initialiser` table at
    0x800B7098 (lbl_80196DE8 "Width", lbl_80196CB8 "Length",
    lbl_80196C84 "Height", lbl_80196C34 "EmitFromCenter",
    lbl_80196C80 "HalfAngle"). `PPropertyValue::GetFloat` (OpenBarnyard's
    name, fn_7F28B638) was added to `include/toshi/PPropertyReader.h`: the
    original uses it for the two HalfAngle values, not `GetInteger` plus a
    conversion.
  - The original's degree-to-radian constant is 0x3C8EFA36, so the literal
    here is `0.017453294f`; `0.017453292f` compiles to 0x3C8EFA35.

