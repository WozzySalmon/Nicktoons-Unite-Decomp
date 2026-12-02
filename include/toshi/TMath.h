#ifndef TOSHI_TMATH_H
#define TOSHI_TMATH_H

#include "toshi/Defines.h"

class TVector4;

// Toshi's maths helpers, as in OpenBarnyard's TMathInline.h, with only what
// the decompiled code uses so far.
namespace TMath {

const TFLOAT PI = 3.1415927f;

// Returns a when both are equal. OpenBarnyard has (b < a) ? b : a; the
// compare and the branches in AParticleDrag::Apply (a <= b jumps to a)
// need this form.
template <class T>
inline const T &Min(const T &a, const T &b)
{
    if (!(a <= b))
        return b;
    return a;
}

// The other clamp, used with the bounds first (ASBL1SandyEscortState).
template <class T>
inline const T &Max(const T &a, const T &b)
{
    if (!(a >= b))
        return b;
    return a;
}

// a_fA + (a_fB - a_fA) * a_fT (out of line, in game/Unk7F28F5D8.cpp).
TFLOAT Lerp(TFLOAT a_fA, TFLOAT a_fB, TFLOAT a_fT) __asm__("fn_7F28FBDC");

// Clamps a_fValue into [a_fMin, a_fMax] in place (the emit strategies call
// it on the cosine of an angle). OpenBarnyard has no copy.
void Unk7F28FC74(TFLOAT &a_rfValue, TFLOAT a_fMin, TFLOAT a_fMax) __asm__("fn_7F28FC74");

// The integer form of the clamp (OpenBarnyard's TMath::Clip), in place.
void Unk7F28FCA0(TINT &a_rValue, TINT a_iMin, TINT a_iMax) __asm__("fn_7F28FCA0");

inline TFLOAT Abs(TFLOAT a_fValue) { return __builtin_fabsf(a_fValue); }

// Rounds to the nearest integer (adds 0.5 or -0.5, then truncates); the
// game's math unit is Unk7F28F5D8.cpp.
TINT Unk7F28FD48(TFLOAT a_fValue) __asm__("fn_7F28FD48");

// Writes the sine and the cosine of a_fAngle (AParticleEmitRing's call
// passes them in this order; the function itself isn't decompiled yet).
void Unk7F28FE58(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos) __asm__("fn_7F28FE58");

// Signed angle in the XZ plane between two vectors (the components at 0
// and 8); the game's math unit is Unk7F28F5D8.cpp.
TFLOAT Unk7F28FEA4(const TVector4 &a_rcFirst, const TVector4 &a_rcSecond) __asm__("fn_7F28FEA4");

// Casts the ray from a_rcStart along a_rcDirection against the box of half
// size a_rcHalfSize around a_rcCentre: TTRUE if it hits it within
// a_rfDistance (the AI network editor picks its nodes with it). The game's
// math unit is Unk7F28F5D8.cpp.
TBOOL Unk7F290258(const TVector4 &a_rcStart, const TVector4 &a_rcDirection, const TVector4 &a_rcCentre,
                  const TVector4 &a_rcHalfSize, TFLOAT &a_rfDistance) __asm__("fn_7F290258");

} // namespace TMath

#endif
