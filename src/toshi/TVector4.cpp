// Unit 0x7F298D20-0x7F29999C: TVector4 (include/toshi/TVector4.h), as in
// OpenToshi's TVector4. All functions but TVector4::RotateAround match, so the unit
// isn't linked: the original has one more stack slot that also gets the
// result, which no form tried gives.

#include <new>
#include "toshi/TVector4.h"

// sqrtf, acosf, cosf, sinf and TMath::SinCos, by the names of newlib\'s internal functions.
extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue);
extern "C" TFLOAT __ieee754_acosf(TFLOAT a_fValue);
extern "C" TFLOAT cosf(TFLOAT a_fValue);
extern "C" TFLOAT sinf(TFLOAT a_fValue);
void SinCos(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos) __asm__("SinCos__5TMathfRfT2");

// TMath::PI, with the other math constants in .sdata2.
extern const TFLOAT g_fPi;

const TVector4 TVector4::VEC_ZERO(0, 0, 0, 1);
const TVector4 TVector4::VEC_POSX(1, 0, 0, 1);
const TVector4 TVector4::VEC_POSY(0, 1, 0, 1);
const TVector4 TVector4::VEC_POSZ(0, 0, 1, 1);
const TVector4 TVector4::VEC_NEGX(-1, 0, 0, 1);
const TVector4 TVector4::VEC_NEGY(0, -1, 0, 1);
const TVector4 TVector4::VEC_NEGZ(0, 0, -1, 1);

void TVector4::Copy(const TVector4 &a_rcVec)
{
    x = a_rcVec.x;
    y = a_rcVec.y;
    z = a_rcVec.z;
    w = a_rcVec.w;
}

void TVector4::Abs4(const TVector4 &a_rcVec)
{
    x = __builtin_fabsf(a_rcVec.x);
    y = __builtin_fabsf(a_rcVec.y);
    z = __builtin_fabsf(a_rcVec.z);
    w = __builtin_fabsf(a_rcVec.w);
}

void TVector4::Multiply(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
{
    x = a_rcVec1.x * a_rcVec2.x;
    y = a_rcVec1.y * a_rcVec2.y;
    z = a_rcVec1.z * a_rcVec2.z;
    w = a_rcVec1.w;
}

void TVector4::Multiply(const TVector4 &a_rcVec, TFLOAT a_fScalar)
{
    x = a_rcVec.x * a_fScalar;
    y = a_rcVec.y * a_fScalar;
    z = a_rcVec.z * a_fScalar;
    w = a_rcVec.w;
}

void TVector4::Divide(const TVector4 &a_rcVec, TFLOAT a_fScalar)
{
    TFLOAT fInv = 1.0f / a_fScalar;
    x = a_rcVec.x * fInv;
    y = a_rcVec.y * fInv;
    z = a_rcVec.z * fInv;
    w = a_rcVec.w;
}

void TVector4::Abs4()
{
    Set(__builtin_fabsf(x), __builtin_fabsf(y), __builtin_fabsf(z), __builtin_fabsf(w));
}

void TVector4::Multiply(const TVector4 &a_rcVec)
{
    x *= a_rcVec.x;
    y *= a_rcVec.y;
    z *= a_rcVec.z;
}

void TVector4::Multiply(TFLOAT a_fScalar)
{
    x *= a_fScalar;
    y *= a_fScalar;
    z *= a_fScalar;
}

void TVector4::Divide(TFLOAT a_fScalar)
{
    TFLOAT fRatio = 1.0f / a_fScalar;
    x *= fRatio;
    y *= fRatio;
    z *= fRatio;
}

void TVector4::Divide4(TFLOAT a_fScalar)
{
    TFLOAT fRatio = 1.0f / a_fScalar;
    x *= fRatio;
    y *= fRatio;
    z *= fRatio;
    w *= fRatio;
}

bool TVector4::IsEqual(const TVector4 &a_rcVec) const
{
    if (x == a_rcVec.x && y == a_rcVec.y && z == a_rcVec.z && w == a_rcVec.w)
        return TTRUE;
    return TFALSE;
}

TFLOAT TVector4::MagnitudeSqXZ() const
{
    return x * x + z * z;
}

TFLOAT TVector4::MagnitudeSq() const
{
    return x * x + y * y + z * z;
}

TFLOAT TVector4::Magnitude() const
{
    return __ieee754_sqrtf(x * x + y * y + z * z);
}

TFLOAT TVector4::MagnitudeXZ() const
{
    return __ieee754_sqrtf(x * x + z * z);
}

TFLOAT TVector4::NormaliseXZ()
{
    TFLOAT fMag = MagnitudeSqXZ();
    if (fMag != 0.0f) {
        fMag = __ieee754_sqrtf(fMag);
        y = 0.0f;
        x = x / fMag;
        z = z / fMag;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 1.0f;
    }
    return fMag;
}

void TVector4::Normalise()
{
    TFLOAT fMagnitudeSq = MagnitudeSq();
    if (fMagnitudeSq != 0.0f) {
        TFLOAT fMultiplier = 1.0f / __ieee754_sqrtf(fMagnitudeSq);
        x *= fMultiplier;
        y *= fMultiplier;
        z *= fMultiplier;
        return;
    }
    x = 0.0f;
    y = 0.0f;
    z = 1.0f;
}

TFLOAT TVector4::NormaliseMag()
{
    TFLOAT fMagnitudeSq = MagnitudeSq();
    if (fMagnitudeSq != 0.0f) {
        TFLOAT fMultiplier = 1.0f / __ieee754_sqrtf(fMagnitudeSq);
        x *= fMultiplier;
        y *= fMultiplier;
        z *= fMultiplier;
        fMagnitudeSq = 1.0f / fMultiplier;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 1.0f;
    }
    return fMagnitudeSq;
}

TFLOAT TVector4::DotProduct3(const TVector4 &a_rcVec) const
{
    return x * a_rcVec.x + y * a_rcVec.y + z * a_rcVec.z;
}

TFLOAT TVector4::DistanceSq(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
{
    TFLOAT fX = a_rcVec2.x - a_rcVec1.x;
    TFLOAT fY = a_rcVec2.y - a_rcVec1.y;
    TFLOAT fZ = a_rcVec2.z - a_rcVec1.z;
    return fX * fX + fY * fY + fZ * fZ;
}

TFLOAT TVector4::Distance(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
{
    TFLOAT fX = a_rcVec2.x - a_rcVec1.x;
    TFLOAT fY = a_rcVec2.y - a_rcVec1.y;
    TFLOAT fZ = a_rcVec2.z - a_rcVec1.z;
    return __ieee754_sqrtf(fX * fX + fY * fY + fZ * fZ);
}

TFLOAT TVector4::DistanceXZ(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
{
    TFLOAT fX = a_rcVec2.x - a_rcVec1.x;
    TFLOAT fZ = a_rcVec2.z - a_rcVec1.z;
    return __ieee754_sqrtf(fX * fX + fZ * fZ);
}

void TVector4::CrossProduct(const TVector4 &a_rcVec1, const TVector4 &a_rcVec2)
{
    Set(a_rcVec1.y * a_rcVec2.z - a_rcVec1.z * a_rcVec2.y, a_rcVec1.z * a_rcVec2.x - a_rcVec1.x * a_rcVec2.z, a_rcVec1.x * a_rcVec2.y - a_rcVec1.y * a_rcVec2.x, a_rcVec1.w);
}

void TVector4::Lerp4(const TVector4 &a_rcStart, const TVector4 &a_rcFinish, TFLOAT a_fT)
{
    x = (a_rcFinish.x - a_rcStart.x) * a_fT + a_rcStart.x;
    y = (a_rcFinish.y - a_rcStart.y) * a_fT + a_rcStart.y;
    z = (a_rcFinish.z - a_rcStart.z) * a_fT + a_rcStart.z;
    w = (a_rcFinish.w - a_rcStart.w) * a_fT + a_rcStart.w;
}

void TVector4::Lerp3(const TVector4 &a_rcStart, const TVector4 &a_rcFinish, TFLOAT a_fT)
{
    x = (a_rcFinish.x - a_rcStart.x) * a_fT + a_rcStart.x;
    y = (a_rcFinish.y - a_rcStart.y) * a_fT + a_rcStart.y;
    z = (a_rcFinish.z - a_rcStart.z) * a_fT + a_rcStart.z;
    w = a_rcStart.w;
}

void TVector4::RotateX(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    SinCos(a_fAngle, fSin, fCos);
    TFLOAT fNewY = y * fCos - z * fSin;
    z = z * fCos + y * fSin;
    y = fNewY;
}

void TVector4::RotateY(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    SinCos(a_fAngle, fSin, fCos);
    TFLOAT fX = x;
    x = fX * fCos + z * fSin;
    z = z * fCos - fX * fSin;
}

TFLOAT TVector4::GetAngleBetweenVector(const TVector4 &a_rcVec) const
{
    TFLOAT fCos = DotProduct3(a_rcVec) / (Magnitude() * a_rcVec.Magnitude());
    if (fCos > 1.0f)
        return 0.0f;
    if (fCos < -1.0f)
        return g_fPi;
    return __ieee754_acosf(fCos);
}

void TVector4::ClampLength(TFLOAT a_fMaxLength)
{
    TFLOAT fMagSq = MagnitudeSq();
    if (fMagSq > a_fMaxLength * a_fMaxLength) {
        TFLOAT fScale = a_fMaxLength / __ieee754_sqrtf(fMagSq);
        x *= fScale;
        y *= fScale;
        z *= fScale;
    }
}

void TVector4::ClampLengthXZ(TFLOAT a_fMaxLength)
{
    TFLOAT fMagSq = MagnitudeSqXZ();
    if (fMagSq > a_fMaxLength * a_fMaxLength) {
        TFLOAT fScale = a_fMaxLength / __ieee754_sqrtf(fMagSq);
        x *= fScale;
        z *= fScale;
    }
}

TBOOL TVector4::IsNormalised(TFLOAT a_fVal) const
{
    TFLOAT fMagSq = MagnitudeSq();
    return ((1.0f - a_fVal) * (1.0f - a_fVal)) < fMagSq && fMagSq < ((a_fVal + 1.0f) * (a_fVal + 1.0f));
}

void TVector4::ProjectNormalToPlane(const TVector4 &a_rcVec, const TVector4 &a_rcVec2)
{
    TVector4 oCrossProduct;
    oCrossProduct.CrossProduct(a_rcVec2, a_rcVec);
    CrossProduct(oCrossProduct, a_rcVec2);
    Normalise();
}

TVector4 TVector4::GetPerpendicular(const TVector4 &a_rcVec)
{
    if (__builtin_fabsf(a_rcVec.x) > __builtin_fabsf(a_rcVec.y)) {
        TFLOAT fMag = __ieee754_sqrtf(a_rcVec.x * a_rcVec.x + a_rcVec.z * a_rcVec.z);
        return TVector4(a_rcVec.z / fMag, 0.0f, -a_rcVec.x / fMag, 1.0f);
    } else {
        TFLOAT fMag = __ieee754_sqrtf(a_rcVec.y * a_rcVec.y + a_rcVec.z * a_rcVec.z);
        return TVector4(0.0f, a_rcVec.z / fMag, -a_rcVec.y / fMag, 1.0f);
    }
}

TVector4 TVector4::RotateAround(const TVector4 &a_rcVec, const TVector4 &a_rcAxis, TFLOAT a_fAngle)
{
    TVector4 oCross;
    oCross.CrossProduct(a_rcAxis, a_rcVec);
    TFLOAT fDot = a_rcVec.DotProduct3(a_rcAxis);
    TVector4 vResult(a_rcVec * cosf(a_fAngle) + oCross * sinf(a_fAngle) +
                     a_rcAxis * fDot * (1.0f - cosf(a_fAngle)));
    return vResult;
}
