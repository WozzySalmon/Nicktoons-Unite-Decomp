# Unit notes: `game/Unk7F1E8EDC.cpp`

Extracted verbatim from [`docs/archive/unit_notes.md`](../../archive/unit_notes.md) (active `NonMatching` unit; remove this file once `Matching`).

<!-- archive: L10178-L10182 -->
- `fn_7F1E8EDC` is a second `TUnk7F1E8F14` constructor (it zeroes the first
  word, then calls `fn_7F1E8F20` with its arguments): the original builds
  the member with it in the initialiser list and never calls the default
  constructor `fn_7F1E8F14`. AWeaponRemedy's `m_oUnk10` is built the same
  way (its unit still calls it as a member function).

<!-- archive: L10183-L10186 -->
- The constructor's model reference is a function-scope `TRef` (released at
  the end), and the effect name is a temporary `TString8`. What still
  differs: ours keeps the reference's address in a register, so the two
  stores of 0 in its destructor are not merged.

## Unk7F1E8A5C split (invulnerability ripples, the question-mark effect, Vlad's fist attack)

<!-- archive: L12874-L12876 -->
- `game/Unk7F1E8EDC.cpp` (NonMatching, 8 of 10 verify): `TUnk7F1E8F14` (0x70 bytes) lays a particle flat on the ground under a point: a ray down (`fn_7F063540`, `m_fRange` long) places it, its matrix at 0x10 is turned to the ground's normal (unless the normal is within 0.9 of +Z) and spun by `m_fAngle`, and the alpha fades with the distance. `m_iUnk00` became `AParticle *m_pParticle` (callers renamed), `m_fUnk6C` is the colour's alpha `m_vColour.w`, and `fn_7F1E9390` returns the particle's position (not this+0x10). AWeaponRemedy now constructs it in its initialiser list (the header's old method alias of the constructor is gone).
  - `fn_7F1E9014` (the spin; 11 differ): the first wrap loop matches as `TFLOAT fTwoPi = g_fTwoPi; if (!(fTwoPi > m_fAngle)) do ... while (fTwoPi <= m_fAngle);`. The second has the original's compare forms as `if (!(m_fAngle >= 0.0f)) do ... while (m_fAngle < 0.0f);`, but the original's loop keeps the angle in f13 and 0.0 in f11 (the register shape of a plain `while (m_fAngle < 0.0f)`, whose entry test compiles as `bge` instead).
  - `fn_7F1E90B8` (the ray; 180 vs 180, 89 differ): `fn_7F0649E0`/`fn_7F0649F4` are the hit list's `Begin`/`End` (as `T2Vector<T, N>::Begin`/`End`: they return an iterator `{index, list}` in memory, `mr r9,r3` then the stores). Declared as `TUnk7F063540Hits::Begin()`/`End()` returning `TUnk7F063540HitsIterator`, which now has an inline copy constructor (without one ProDG puts `crclr 4*cr1+eq` before each call), the iterators get the original's stack slots and are read from the stack. This also took `Unk7F1E16F0`'s `fn_7F1E194C` from 170 to 136 differing instructions. Left: the original keeps `&oHits` in r30 for both calls, and the `a_rcPosition + VEC_POSY * fDistance` copies differ.

