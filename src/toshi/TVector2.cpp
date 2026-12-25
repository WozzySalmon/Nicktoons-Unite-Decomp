// Unit 0x7F29869C-0x7F29890C: TVector2 (include/toshi/TVector2.h), as in
// OpenBarnyard's TVector2.

#include <new>
#include "toshi/TVector2.h"

// sqrtf and TMath::SinCos, by the names of newlib\'s internal functions.
extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue);
void SinCos(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos) __asm__("SinCos__5TMathfRfT2");

const TVector2 TVector2::VEC_ZERO(0, 0);
const TVector2 TVector2::VEC_POSX(1, 0);
const TVector2 TVector2::VEC_POSY(0, 1);
const TVector2 TVector2::VEC_NEGX(-1, 0);
const TVector2 TVector2::VEC_NEGY(0, -1);

TFLOAT TVector2::Magnitude() const
{
    return __ieee754_sqrtf(x * x + y * y);
}

void TVector2::Divide(TFLOAT a_fScalar)
{
    TFLOAT fRatio = 1.0f / a_fScalar;
    x *= fRatio;
    y *= fRatio;
}

void TVector2::Normalize()
{
    if (MagnitudeSq() != 0.0f) {
        TFLOAT fMagnitude = 1.0f / __ieee754_sqrtf(MagnitudeSq());
        Set(x * fMagnitude, y * fMagnitude);
    } else {
        Set(1.0f, 0.0f);
    }
}

TFLOAT TVector2::NormalizeMag()
{
    TFLOAT fMagSq = x * x + y * y;
    if (fMagSq == 0.0f) {
        Set(1.0f, 0.0f);
        return 0.0f;
    }
    TFLOAT fOneOverMag = 1.0f / __ieee754_sqrtf(fMagSq);
    Set(x * fOneOverMag, y * fOneOverMag);
    return 1.0f / fOneOverMag;
}

void TVector2::SetUnitX()
{
    Set(1.0f, 0.0f);
}

TBOOL TVector2::IsZero() const
{
    return x == 0.0f && y == 0.0f;
}

void TVector2::Lerp(const TVector2 &a_rcStart, const TVector2 &a_rcEnd, TFLOAT a_fT)
{
    x = (a_rcEnd.x - a_rcStart.x) * a_fT + a_rcStart.x;
    y = (a_rcEnd.y - a_rcStart.y) * a_fT + a_rcStart.y;
}

void TVector2::Rotate(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    SinCos(a_fAngle, fSin, fCos);
    TFLOAT fNewX = x * fCos + y * fSin;
    y = y * fCos - x * fSin;
    x = fNewX;
}

void TVector2::ClampMagnitude(TFLOAT a_fMaxMagnitude)
{
    TFLOAT fMagSq = x * x + y * y;
    if (fMagSq <= a_fMaxMagnitude * a_fMaxMagnitude)
        return;
    TFLOAT fScale = a_fMaxMagnitude / __ieee754_sqrtf(fMagSq);
    x *= fScale;
    y *= fScale;
}
