// Unit 0x7F29499C-0x7F295128: TQuaternion (include/toshi/TQuaternion.h), as
// in OpenToshi (de Blob).

#include <new>
#include "toshi/TQuaternion.h"

// The original linker left out the functions nothing calls (TSTRIPPED in
// include/toshi/Defines.h), but their float constants are still in the
// file's .rodata: 0.0f after SetRotation's; 0.0f and 1.0f after Slerp's;
// and fifteen after RotateVector's (OpenToshi's SetVectorDirection has some
// of them: 0.95f, the degrees to radians, 0.001f). The TQuaternion_Stripped
// functions only give those constants, in the original's order.

// acosf, sinf and TMath::SinCos (not identified yet).
extern "C" TFLOAT fn_7F311134(TFLOAT a_fValue);
extern "C" TFLOAT fn_7F312518(TFLOAT a_fValue);
void SinCos(TFLOAT a_fAngle, TFLOAT &a_rfSin, TFLOAT &a_rfCos) __asm__("SinCos__5TMathfRfT2");

// Three globals built in the file's static initialiser. The first is
// (0, 0, 0, 1), the identity, which the game uses as a quaternion; the
// second is (0, 0, 1) and the third (0, 0, 1, 1), which the game passes to
// RotateVector as a TVector4. Their names are unknown.
extern TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");
extern TVector3 lbl_8012EED0 __asm__("lbl_8012EED0");
// The original's TVector4 is 16-byte aligned; ours isn't yet (headers with
// padding made by hand need it), so it is said here.
typedef TVector4 TVector4Aligned __attribute__((aligned(16)));
extern TVector4Aligned g_vQuatForward __asm__("g_vQuatForward");
TQuaternion g_oIdentityQuat(0.0f, 0.0f, 0.0f, 1.0f);
TVector3 lbl_8012EED0(0.0f, 0.0f, 1.0f);
TVector4Aligned g_vQuatForward(0.0f, 0.0f, 1.0f, 1.0f);

TQuaternion &TQuaternion::operator*=(const TQuaternion &a_rcQuat)
{
    // All sixteen products first, in order: the original's instruction order
    // needs that.
    TFLOAT fXX = x * a_rcQuat.x;
    TFLOAT fXY = x * a_rcQuat.y;
    TFLOAT fXZ = x * a_rcQuat.z;
    TFLOAT fXW = x * a_rcQuat.w;
    TFLOAT fYX = y * a_rcQuat.x;
    TFLOAT fYY = y * a_rcQuat.y;
    TFLOAT fYZ = y * a_rcQuat.z;
    TFLOAT fYW = y * a_rcQuat.w;
    TFLOAT fZX = z * a_rcQuat.x;
    TFLOAT fZY = z * a_rcQuat.y;
    TFLOAT fZZ = z * a_rcQuat.z;
    TFLOAT fZW = z * a_rcQuat.w;
    TFLOAT fWX = w * a_rcQuat.x;
    TFLOAT fWY = w * a_rcQuat.y;
    TFLOAT fWZ = w * a_rcQuat.z;
    TFLOAT fWW = w * a_rcQuat.w;
    Set(fXW + fWX + fYZ - fZY,
        fYW + fWY + fZX - fXZ,
        fZW + fWZ + fXY - fYX,
        fWW - fXX - fYY - fZZ);
    return *this;
}

TQuaternion &TQuaternion::operator*=(TFLOAT a_fScalar)
{
    x *= a_fScalar;
    y *= a_fScalar;
    z *= a_fScalar;
    w *= a_fScalar;
    return *this;
}

TQuaternion &TQuaternion::operator/=(TFLOAT a_fScalar)
{
    if (a_fScalar != 0.0f)
        *this *= 1.0f / a_fScalar;
    return *this;
}

TQuaternion TQuaternion::operator*(const TQuaternion &a_rcQuat) const
{
    TQuaternion qResult = *this;
    qResult *= a_rcQuat;
    return qResult;
}

void TQuaternion::RotateAroundAxis(const TVector3 &a_rcAxis, TFLOAT a_fAngle)
{
    TFLOAT fSin;
    TFLOAT fCos;
    SinCos(a_fAngle * 0.5f, fSin, fCos);
    TQuaternion qRotation;
    qRotation.x = a_rcAxis.x * fSin;
    qRotation.y = a_rcAxis.y * fSin;
    qRotation.z = a_rcAxis.z * fSin;
    qRotation.w = fCos;
    *this *= qRotation;
}

void TQuaternion::RotateAroundAxis(const TVector4 &a_rcAxis, TFLOAT a_fAngle)
{
    TFLOAT fSin;
    TFLOAT fCos;
    SinCos(a_fAngle * 0.5f, fSin, fCos);
    TQuaternion qRotation;
    qRotation.x = a_rcAxis.x * fSin;
    qRotation.y = a_rcAxis.y * fSin;
    qRotation.z = a_rcAxis.z * fSin;
    qRotation.w = fCos;
    *this *= qRotation;
}

void TQuaternion::SetRotation(const TVector3 &a_rcAxis, TFLOAT a_fAngle)
{
    TFLOAT fSin;
    TFLOAT fCos;
    SinCos(a_fAngle * 0.5f, fSin, fCos);
    x = a_rcAxis.x * fSin;
    y = a_rcAxis.y * fSin;
    z = a_rcAxis.z * fSin;
    w = fCos;
}

TSTRIPPED void TQuaternion_Stripped1(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.0f;
}

void TQuaternion::Slerp(TQuaternion &a_rOut, const TQuaternion &a_rStart, const TQuaternion &a_rEnd, TFLOAT a_fProgress)
{
    if (a_fProgress == 0.0f) {
        a_rOut.x = a_rStart.x;
        a_rOut.y = a_rStart.y;
        a_rOut.z = a_rStart.z;
        a_rOut.w = a_rStart.w;
        return;
    }
    if (a_fProgress == 1.0f) {
        a_rOut.x = a_rEnd.x;
        a_rOut.y = a_rEnd.y;
        a_rOut.z = a_rEnd.z;
        a_rOut.w = a_rEnd.w;
        return;
    }

    TFLOAT fDot = a_rStart.x * a_rEnd.x + a_rStart.y * a_rEnd.y + a_rStart.z * a_rEnd.z + a_rStart.w * a_rEnd.w;
    TVector4 vEnd;
    if (fDot < 0.0f) {
        vEnd.Set(-a_rEnd.x, -a_rEnd.y, -a_rEnd.z, -a_rEnd.w);
        fDot = -fDot;
    } else {
        vEnd = a_rEnd.AsVector4();
    }

    TFLOAT fScale0;
    TFLOAT fScale1;
    if (1.0f - fDot > 0.001f) {
        TFLOAT fOmega = fn_7F311134(fDot);
        TFLOAT fOneOverSin = 1.0f / fn_7F312518(fOmega);
        fScale0 = fn_7F312518((1.0f - a_fProgress) * fOmega) * fOneOverSin;
        fScale1 = fn_7F312518(a_fProgress * fOmega) * fOneOverSin;
    } else {
        fScale0 = 1.0f - a_fProgress;
        fScale1 = a_fProgress;
    }

    a_rOut.x = fScale0 * a_rStart.x + fScale1 * vEnd.x;
    a_rOut.y = fScale0 * a_rStart.y + fScale1 * vEnd.y;
    a_rOut.z = fScale0 * a_rStart.z + fScale1 * vEnd.z;
    a_rOut.w = fScale0 * a_rStart.w + fScale1 * vEnd.w;
}

TSTRIPPED void TQuaternion_Stripped2(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.0f;
    a_pfOut[1] = 1.0f;
}

void TQuaternion::RotateVector(TVector3 &a_rOut, const TQuaternion &a_rcQuat, const TVector3 &a_rcVec)
{
    TQuaternion qConj = a_rcQuat;
    qConj.SetConjugate();
    TQuaternion qVec(a_rcVec.x, a_rcVec.y, a_rcVec.z, 0.0f);
    TQuaternion qResult;
    qResult = a_rcQuat * qVec * qConj;
    a_rOut.Set(qResult.x, qResult.y, qResult.z);
}

void TQuaternion::RotateVector(TVector4 &a_rOut, const TQuaternion &a_rcQuat, const TVector4 &a_rcVec)
{
    TQuaternion qConj = a_rcQuat;
    qConj.SetConjugate();
    TQuaternion qVec(a_rcVec.x, a_rcVec.y, a_rcVec.z, 0.0f);
    TQuaternion qResult;
    qResult = a_rcQuat * qVec * qConj;
    a_rOut.Set(qResult.x, qResult.y, qResult.z, 1.0f);
}

TSTRIPPED void TQuaternion_Stripped3(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 1.0f;
    a_pfOut[1] = 0.0f;
    a_pfOut[2] = 0.95f;
    a_pfOut[3] = 90.0f;
    a_pfOut[4] = 0.017453294f;
    a_pfOut[5] = 180.0f;
    a_pfOut[6] = -1.0f;
}

TSTRIPPED void TQuaternion_Stripped4(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 1.0f;
    a_pfOut[1] = 0.0f;
    a_pfOut[2] = 0.001f;
    a_pfOut[3] = -0.001f;
    a_pfOut[4] = 0.5f;
}

TSTRIPPED void TQuaternion_Stripped5(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 0.0f;
    a_pfOut[1] = 0.5f;
    a_pfOut[2] = 1.0f;
}
