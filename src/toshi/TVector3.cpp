// Unit 0x7F29890C-0x7F298D20: TVector3 (include/toshi/TVector3.h), as in
// OpenBarnyard's TVector3.

#include <new>
#include "toshi/TVector3.h"

// sqrtf, acosf and TMath::SinCos, by the names of newlib\'s internal functions.
extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue);
extern "C" TFLOAT __ieee754_acosf(TFLOAT a_fValue);
void SinCos(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos) __asm__("SinCos__5TMathfRfT2");

// TMath::ONEOVER_SQRT_TWO (0.70710677f), with the other math constants in
// .sdata2.
extern const TFLOAT g_fSqrtHalf;

const TVector3 TVector3::VEC_ZERO(0, 0, 0);
const TVector3 TVector3::VEC_POSX(1, 0, 0);
const TVector3 TVector3::VEC_POSY(0, 1, 0);
const TVector3 TVector3::VEC_POSZ(0, 0, 1);
const TVector3 TVector3::VEC_NEGX(-1, 0, 0);
const TVector3 TVector3::VEC_NEGY(0, -1, 0);
const TVector3 TVector3::VEC_NEGZ(0, 0, -1);
const TVector3 TVector3::VEC_POSXPOSZ(g_fSqrtHalf, 0, g_fSqrtHalf);
const TVector3 TVector3::VEC_POSXNEGZ(g_fSqrtHalf, 0, -g_fSqrtHalf);
const TVector3 TVector3::VEC_NEGXPOSZ(-g_fSqrtHalf, 0, g_fSqrtHalf);
const TVector3 TVector3::VEC_NEGXNEGZ(-g_fSqrtHalf, 0, -g_fSqrtHalf);

void TVector3::Abs(const TVector3 &a_rcVec)
{
    x = __builtin_fabsf(a_rcVec.x);
    y = __builtin_fabsf(a_rcVec.y);
    z = __builtin_fabsf(a_rcVec.z);
}

TFLOAT TVector3::Magnitude() const
{
    return __ieee754_sqrtf(x * x + y * y + z * z);
}

TFLOAT TVector3::Distance(const TVector3 &a_rcVec1, const TVector3 &a_rcVec2)
{
    TFLOAT fX = a_rcVec2.x - a_rcVec1.x;
    TFLOAT fY = a_rcVec2.y - a_rcVec1.y;
    TFLOAT fZ = a_rcVec2.z - a_rcVec1.z;
    return __ieee754_sqrtf(fX * fX + fY * fY + fZ * fZ);
}

void TVector3::Divide(TFLOAT a_fScalar)
{
    TFLOAT fRatio = 1.0f / a_fScalar;
    x *= fRatio;
    y *= fRatio;
    z *= fRatio;
}

void TVector3::Normalize()
{
    if (MagnitudeSq() != 0.0f) {
        TFLOAT fMagnitude = 1.0f / __ieee754_sqrtf(MagnitudeSq());
        Set(x * fMagnitude, y * fMagnitude, z * fMagnitude);
    } else {
        Set(0.0f, 0.0f, 1.0f);
    }
}

TFLOAT TVector3::NormalizeMag()
{
    TFLOAT fMagSq = MagnitudeSq();
    if (fMagSq == 0.0f) {
        Set(0.0f, 0.0f, 1.0f);
        return 0.0f;
    }
    TFLOAT fOneOverMag = 1.0f / __ieee754_sqrtf(fMagSq);
    Set(x * fOneOverMag, y * fOneOverMag, z * fOneOverMag);
    return 1.0f / fOneOverMag;
}

TBOOL TVector3::IsNormalised() const
{
    return MagnitudeSq() == 1.0f;
}

void TVector3::Lerp(const TVector3 &a_rcStart, const TVector3 &a_rcFinish, TFLOAT a_fT)
{
    x = (a_rcFinish.x - a_rcStart.x) * a_fT + a_rcStart.x;
    y = (a_rcFinish.y - a_rcStart.y) * a_fT + a_rcStart.y;
    z = (a_rcFinish.z - a_rcStart.z) * a_fT + a_rcStart.z;
}

void TVector3::Lerp(const TVector3 &a_rcFinish, TFLOAT a_fT)
{
    TFLOAT fX = x;
    TFLOAT fY = y;
    TFLOAT fZ = z;
    x = (a_rcFinish.x - fX) * a_fT + fX;
    y = (a_rcFinish.y - fY) * a_fT + fY;
    z = (a_rcFinish.z - fZ) * a_fT + fZ;
}

void TVector3::RotateZ(TFLOAT a_fRotation)
{
    TFLOAT fSin, fCos;
    SinCos(a_fRotation, fSin, fCos);
    TFLOAT fNewX = x * fCos - y * fSin;
    y = x * fSin + y * fCos;
    x = fNewX;
}

TFLOAT TVector3::GetAngleBetweenVector(const TVector3 &a_rcVec) const
{
    TFLOAT fDot = x * a_rcVec.x + y * a_rcVec.y + z * a_rcVec.z;
    TFLOAT fCos = fDot / (Magnitude() * a_rcVec.Magnitude());
    if (1.0f < fCos)
        return 0.0f;
    return __ieee754_acosf(fCos);
}

TBOOL TVector3::IsZero() const
{
    return x == 0.0f && y == 0.0f && z == 0.0f;
}
