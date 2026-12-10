// Unit 0x7F292AE8-0x7F293CE8 (was game/Unk7F292AE8.cpp): TMatrix44
// (include/toshi/TMatrix44.h), as in OpenToshi (de Blob). NonMatching: 27 of
// 29 functions match. Unk7F2933F8 (LookAtDirection: the cross product's
// address is kept in a saved register) and Unk7F293890 (MatToQuat: the
// original has one copy of the z branch in the middle) differ.

#include <new>
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "toshi/TPlane.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

extern "C" TFLOAT fn_7F312088(TFLOAT a_fValue);

TMatrix44 TMatrix44::IDENTITY(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                              0.0f, 1.0f);
TMatrix44 TMatrix44::ZERO(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                          0.0f);

void TMatrix44::Identity()
{
    *this = IDENTITY;
}

void TMatrix44::InvertOrthogonal(const TMatrix44 &a_rcMatrix)
{
    TFLOAT f41 = -a_rcMatrix.m_f41;
    TFLOAT f42 = -a_rcMatrix.m_f42;
    TFLOAT f43 = -a_rcMatrix.m_f43;
    Set(a_rcMatrix.m_f11, a_rcMatrix.m_f21, a_rcMatrix.m_f31, a_rcMatrix.m_f14, a_rcMatrix.m_f12, a_rcMatrix.m_f22,
        a_rcMatrix.m_f32, a_rcMatrix.m_f24, a_rcMatrix.m_f13, a_rcMatrix.m_f23, a_rcMatrix.m_f33, a_rcMatrix.m_f34,
        f41, f42, f43, a_rcMatrix.m_f44);
    RotateVector(GetTranslation(), *this, GetTranslation());
}

void TMatrix44::Transpose(const TMatrix44 &a_rcMatrix)
{
    Set(a_rcMatrix.m_f11, a_rcMatrix.m_f21, a_rcMatrix.m_f31, a_rcMatrix.m_f41, a_rcMatrix.m_f12, a_rcMatrix.m_f22,
        a_rcMatrix.m_f32, a_rcMatrix.m_f42, a_rcMatrix.m_f13, a_rcMatrix.m_f23, a_rcMatrix.m_f33, a_rcMatrix.m_f43,
        a_rcMatrix.m_f14, a_rcMatrix.m_f24, a_rcMatrix.m_f34, a_rcMatrix.m_f44);
}

void TMatrix44::Unk7F292CC4(const TMatrix44 &a_rcMatrix1, const TMatrix44 &a_rcMatrix2)
{
    for (TINT i = 0; i < 4; i++)
        for (TINT j = 0; j < 4; j++)
            Get(i, j) = a_rcMatrix1.Get(i, j) + a_rcMatrix2.Get(i, j);
}

void TMatrix44::Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    const TFLOAT *pLeft0 = &a_rcLeft.m_f11;
    const TFLOAT *pRight0 = &a_rcRight.m_f11;
    const TFLOAT *pLeft1 = &a_rcLeft.m_f21;
    const TFLOAT *pRight1 = &a_rcRight.m_f12;
    const TFLOAT *pLeft2 = &a_rcLeft.m_f31;
    const TFLOAT *pRight2 = &a_rcRight.m_f13;
    const TFLOAT *pLeft3 = &a_rcLeft.m_f41;
    const TFLOAT *pRight3 = &a_rcRight.m_f14;
    for (TINT i = 0; i < 4; i++)
        for (TINT j = 0; j < 4; j++)
            Get(i, j) = pLeft0[j] * pRight0[i * 4] + pLeft1[j] * pRight1[i * 4] + pLeft2[j] * pRight2[i * 4] +
                        pLeft3[j] * pRight3[i * 4];
}

void TMatrix44::Unk7F292D94(const TMatrix44 &a_rcMatrix, TFLOAT a_fScalar)
{
    for (TINT i = 0; i < 4; i++)
        for (TINT j = 0; j < 4; j++)
            Get(i, j) = a_rcMatrix.Get(i, j) * a_fScalar;
}

void TMatrix44::InvertOrthogonal()
{
    // Transposes the rotation (each pair swapped through two copies).
    TFLOAT f12 = m_f12;
    TFLOAT f21 = m_f21;
    TFLOAT f13 = m_f13;
    TFLOAT f31 = m_f31;
    TFLOAT f23 = m_f23;
    TFLOAT f32 = m_f32;
    m_f12 = f21;
    m_f21 = f12;
    m_f13 = f31;
    m_f31 = f13;
    m_f23 = f32;
    m_f32 = f23;
    TVector4 &vTranslation = GetTranslation();
    vTranslation.x = -vTranslation.x;
    vTranslation.y = -vTranslation.y;
    vTranslation.z = -vTranslation.z;
    RotateVector(vTranslation, *this, vTranslation);
}

// Stand-ins for the stripped functions (see TMatrix44.h): only their
// constants are left.
TBOOL TMatrix44::Invert(const TMatrix44 &a_rcMatrix)
{
    TFLOAT fCof11 = a_rcMatrix.m_f22 * a_rcMatrix.m_f33 - a_rcMatrix.m_f23 * a_rcMatrix.m_f32;
    TFLOAT fCof12 = a_rcMatrix.m_f13 * a_rcMatrix.m_f32 - a_rcMatrix.m_f12 * a_rcMatrix.m_f33;
    TFLOAT fCof13 = a_rcMatrix.m_f12 * a_rcMatrix.m_f23 - a_rcMatrix.m_f13 * a_rcMatrix.m_f22;
    TFLOAT fDet = a_rcMatrix.m_f11 * fCof11 + a_rcMatrix.m_f21 * fCof12 + a_rcMatrix.m_f31 * fCof13;
    if (fDet == 0.0f)
        return TFALSE;
    fDet = 1.0f / fDet;
    m_f11 = fCof11 * fDet;
    m_f12 = fCof12 * fDet;
    m_f13 = fCof13 * fDet;
    return TTRUE;
}

TBOOL TMatrix44::Invert2(const TMatrix44 &a_rcMatrix)
{
    TFLOAT fDet = a_rcMatrix.m_f11 * a_rcMatrix.m_f22 - a_rcMatrix.m_f12 * a_rcMatrix.m_f21;
    if (fDet == 0.0f)
        return TFALSE;
    m_f11 = 1.0f / fDet;
    return TTRUE;
}

TBOOL TMatrix44::IsZero() const
{
    return m_f11 == 0.0f;
}

TFLOAT TMatrix44::InverseDeterminant() const
{
    TFLOAT fDet = m_f11 * m_f22 - m_f12 * m_f21;
    if (fDet == 0.0f)
        return fDet;
    return 1.0 / fDet;
}

TBOOL TMatrix44::IsOrthonormal() const
{
    TFLOAT fDot12 = m_f22 * m_f12 + m_f11 * m_f21 + m_f23 * m_f13;
    TFLOAT fDot13 = m_f32 * m_f12 + m_f11 * m_f31 + m_f33 * m_f13;
    TFLOAT fMag1 = (m_f11 * m_f11 + m_f12 * m_f12 + m_f13 * m_f13) - 1.0f;
    TFLOAT fDot23 = m_f22 * m_f32 + m_f21 * m_f31 + m_f23 * m_f33;
    TFLOAT fMag2 = (m_f22 * m_f22 + m_f21 * m_f21 + m_f23 * m_f23) - 1.0f;
    TFLOAT fMag3 = (m_f32 * m_f32 + m_f31 * m_f31 + m_f33 * m_f33) - 1.0f;
    return fMag2 * fMag2 + fMag1 * fMag1 + fMag3 * fMag3 + fDot13 * fDot13 + fDot12 * fDot12 + fDot23 * fDot23 <
               0.01f &&
           m_f14 == 0.0f && m_f24 == 0.0f && m_f34 == 0.0f && m_f44 == 1.0f;
}

TBOOL TMatrix44::IsOrthogonal() const
{
    TFLOAT fDot12 = m_f11 * m_f21 + m_f12 * m_f22 + m_f13 * m_f23;
    TFLOAT fDot13 = m_f11 * m_f31 + m_f12 * m_f32 + m_f13 * m_f33;
    TFLOAT fDot23 = m_f21 * m_f31 + m_f22 * m_f32 + m_f23 * m_f33;
    return fDot13 * fDot13 + fDot12 * fDot12 + fDot23 * fDot23 < 0.01f;
}

TBOOL TMatrix44::Unk7F292E54() const
{
    const TVector3 &vRight = AsBasisVector3(BASISVECTOR_RIGHT);
    const TVector3 &vUp = AsBasisVector3(BASISVECTOR_UP);
    const TVector3 &vForward = AsBasisVector3(BASISVECTOR_FORWARD);
    TVector3 vCross(vRight.y * vUp.z - vRight.z * vUp.y, vRight.z * vUp.x - vRight.x * vUp.z,
                    vRight.x * vUp.y - vRight.y * vUp.x);
    return TVector3::DotProduct(vCross, vForward) < 0.0f;

}

void TMatrix44::SetTranslationOnly(const TVector3 &a_rcTranslation)
{
    Set(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, a_rcTranslation.x, a_rcTranslation.y,
        a_rcTranslation.z, 1.0f);
}

void TMatrix44::Scale(TFLOAT a_fScalar1, TFLOAT a_fScalar2, TFLOAT a_fScalar3)
{
    m_f11 *= a_fScalar1;
    m_f12 *= a_fScalar1;
    m_f13 *= a_fScalar1;
    m_f21 *= a_fScalar2;
    m_f22 *= a_fScalar2;
    m_f23 *= a_fScalar2;
    m_f31 *= a_fScalar3;
    m_f32 *= a_fScalar3;
    m_f33 *= a_fScalar3;
}

void TMatrix44::Scale(const TVector4 &a_rcScalars)
{
    m_f11 *= a_rcScalars.x;
    m_f12 *= a_rcScalars.x;
    m_f13 *= a_rcScalars.x;
    m_f21 *= a_rcScalars.y;
    m_f22 *= a_rcScalars.y;
    m_f23 *= a_rcScalars.y;
    m_f31 *= a_rcScalars.z;
    m_f32 *= a_rcScalars.z;
    m_f33 *= a_rcScalars.z;
}

void TMatrix44::Rotate(TFLOAT a_fAngleX, TFLOAT a_fAngleY, TFLOAT a_fAngleZ)
{
    RotateX(a_fAngleX);
    RotateY(a_fAngleY);
    RotateZ(a_fAngleZ);
}

void TMatrix44::RotateX(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);
    TFLOAT f21 = m_f21, f22 = m_f22, f23 = m_f23;
    TFLOAT f31 = m_f31, f32 = m_f32, f33 = m_f33;
    m_f21 = f21 * fCos + f31 * fSin;
    m_f31 = f21 * -fSin + f31 * fCos;
    m_f22 = f22 * fCos + f32 * fSin;
    m_f32 = f22 * -fSin + f32 * fCos;
    m_f23 = f23 * fCos + f33 * fSin;
    m_f33 = f23 * -fSin + f33 * fCos;
}

void TMatrix44::RotateY(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);
    TFLOAT f11 = m_f11, f12 = m_f12, f13 = m_f13;
    TFLOAT f31 = m_f31, f32 = m_f32, f33 = m_f33;
    m_f11 = f11 * fCos + f31 * -fSin;
    m_f31 = f11 * fSin + f31 * fCos;
    m_f12 = f12 * fCos + f32 * -fSin;
    m_f32 = f12 * fSin + f32 * fCos;
    m_f13 = f13 * fCos + f33 * -fSin;
    m_f33 = f13 * fSin + f33 * fCos;
}

void TMatrix44::RotateZ(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);
    TFLOAT f11 = m_f11, f12 = m_f12, f13 = m_f13;
    TFLOAT f21 = m_f21, f22 = m_f22, f23 = m_f23;
    m_f11 = f11 * fCos + f21 * fSin;
    m_f21 = f11 * -fSin + f21 * fCos;
    m_f12 = f12 * fCos + f22 * fSin;
    m_f22 = f12 * -fSin + f22 * fCos;
    m_f13 = f13 * fCos + f23 * fSin;
    m_f23 = f13 * -fSin + f23 * fCos;
}

void TMatrix44::Unk7F293218(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);
    TFLOAT f21 = m_f21, f22 = m_f22, f23 = m_f23;
    TFLOAT f31 = m_f31, f32 = m_f32, f33 = m_f33;
    m_f21 = f21 * fCos + f31 * fSin;
    m_f31 = f21 * -fSin + f31 * fCos;
    m_f22 = f22 * fCos + f32 * fSin;
    m_f32 = f22 * -fSin + f32 * fCos;
    m_f23 = f23 * fCos + f33 * fSin;
    m_f33 = f23 * -fSin + f33 * fCos;
}

void TMatrix44::Unk7F2932B8(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);
    TFLOAT f11 = m_f11, f12 = m_f12, f13 = m_f13;
    TFLOAT f31 = m_f31, f32 = m_f32, f33 = m_f33;
    m_f11 = f11 * fCos + f31 * -fSin;
    m_f31 = f11 * fSin + f31 * fCos;
    m_f12 = f12 * fCos + f32 * -fSin;
    m_f32 = f12 * fSin + f32 * fCos;
    m_f13 = f13 * fCos + f33 * -fSin;
    m_f33 = f13 * fSin + f33 * fCos;
}

void TMatrix44::Unk7F293358(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);
    TFLOAT f11 = m_f11, f12 = m_f12, f13 = m_f13;
    TFLOAT f21 = m_f21, f22 = m_f22, f23 = m_f23;
    m_f11 = f11 * fCos + f21 * fSin;
    m_f21 = f11 * -fSin + f21 * fCos;
    m_f12 = f12 * fCos + f22 * fSin;
    m_f22 = f12 * -fSin + f22 * fCos;
    m_f13 = f13 * fCos + f23 * fSin;
    m_f23 = f13 * -fSin + f23 * fCos;
}

void TMatrix44::Unk7F2933F8(const TVector4 &a_rcDirection, const TVector4 &a_rcUp)
{
    TVector4 vProjection;
    vProjection.ProjectNormalToPlane(a_rcUp, a_rcDirection);
    vProjection.Multiply(-1.0f);
    TVector4 vCrossProduct;
    vCrossProduct.CrossProduct(vProjection, a_rcDirection);
    AsBasisVector4(BASISVECTOR_RIGHT) = vCrossProduct;
    AsBasisVector4(BASISVECTOR_RIGHT).w = 0.0f;
    AsBasisVector4(BASISVECTOR_UP) = vProjection;
    AsBasisVector4(BASISVECTOR_UP).w = 0.0f;
    AsBasisVector4(BASISVECTOR_FORWARD) = a_rcDirection;
    AsBasisVector4(BASISVECTOR_FORWARD).w = 0.0f;

}

void TMatrix44::TransformVector(TVector3 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector3 &a_rcVector)
{
    TFLOAT fX = a_rcMatrix.m_f11 * a_rcVector.x + a_rcMatrix.m_f21 * a_rcVector.y + a_rcMatrix.m_f31 * a_rcVector.z +
                a_rcMatrix.m_f41;
    TFLOAT fY = a_rcMatrix.m_f12 * a_rcVector.x + a_rcMatrix.m_f22 * a_rcVector.y + a_rcMatrix.m_f32 * a_rcVector.z +
                a_rcMatrix.m_f42;
    TFLOAT fZ = a_rcMatrix.m_f13 * a_rcVector.x + a_rcMatrix.m_f23 * a_rcVector.y + a_rcMatrix.m_f33 * a_rcVector.z +
                a_rcMatrix.m_f43;
    a_rOut.x = fX;
    a_rOut.y = fY;
    a_rOut.z = fZ;
}

void TMatrix44::TransformVector(TVector4 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVector)
{
    TFLOAT fX = a_rcMatrix.m_f11 * a_rcVector.x + a_rcMatrix.m_f21 * a_rcVector.y + a_rcMatrix.m_f31 * a_rcVector.z +
                a_rcMatrix.m_f41 * a_rcVector.w;
    TFLOAT fY = a_rcMatrix.m_f12 * a_rcVector.x + a_rcMatrix.m_f22 * a_rcVector.y + a_rcMatrix.m_f32 * a_rcVector.z +
                a_rcMatrix.m_f42 * a_rcVector.w;
    TFLOAT fZ = a_rcMatrix.m_f13 * a_rcVector.x + a_rcMatrix.m_f23 * a_rcVector.y + a_rcMatrix.m_f33 * a_rcVector.z +
                a_rcMatrix.m_f43 * a_rcVector.w;
    TFLOAT fW = a_rcMatrix.m_f14 * a_rcVector.x + a_rcMatrix.m_f24 * a_rcVector.y + a_rcMatrix.m_f34 * a_rcVector.z +
                a_rcMatrix.m_f44 * a_rcVector.w;
    a_rOut.x = fX;
    a_rOut.y = fY;
    a_rOut.z = fZ;
    a_rOut.w = fW;
}

void TMatrix44::RotateVector(TVector3 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector3 &a_rcVector)
{
    TFLOAT fX = a_rcMatrix.m_f11 * a_rcVector.x + a_rcMatrix.m_f21 * a_rcVector.y + a_rcMatrix.m_f31 * a_rcVector.z;
    TFLOAT fY = a_rcMatrix.m_f12 * a_rcVector.x + a_rcMatrix.m_f22 * a_rcVector.y + a_rcMatrix.m_f32 * a_rcVector.z;
    TFLOAT fZ = a_rcMatrix.m_f13 * a_rcVector.x + a_rcMatrix.m_f23 * a_rcVector.y + a_rcMatrix.m_f33 * a_rcVector.z;
    a_rOut.x = fX;
    a_rOut.y = fY;
    a_rOut.z = fZ;
}

void TMatrix44::RotateVector(TVector4 &a_rOut, const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVector)
{
    TFLOAT fX = a_rcMatrix.m_f11 * a_rcVector.x + a_rcMatrix.m_f21 * a_rcVector.y + a_rcMatrix.m_f31 * a_rcVector.z;
    TFLOAT fY = a_rcMatrix.m_f12 * a_rcVector.x + a_rcMatrix.m_f22 * a_rcVector.y + a_rcMatrix.m_f32 * a_rcVector.z;
    TFLOAT fZ = a_rcMatrix.m_f13 * a_rcVector.x + a_rcMatrix.m_f23 * a_rcVector.y + a_rcMatrix.m_f33 * a_rcVector.z;
    TFLOAT fW = a_rcVector.w;
    a_rOut.x = fX;
    a_rOut.y = fY;
    a_rOut.z = fZ;
    a_rOut.w = fW;
}

void TMatrix44::TransformPlane(TPlane &a_rOut, const TMatrix44 &a_rcMatrix, const TPlane &a_rcPlane)
{
    const TVector4 &vPlane = a_rcPlane.AsVector4();
    TVector4 &vOut = a_rOut.AsVector4();

    // Two vectors on the plane and a point on it.
    TVector4 v1;
    if (!(TMath::Abs(vPlane.x) >= TMath::Abs(vPlane.y)))
        v1.Set(0.0f, vPlane.z, -vPlane.y, 1.0f);
    else
        v1.Set(-vPlane.z, 0.0f, vPlane.x, 1.0f);

    TVector4 v2;
    v2.CrossProduct(vPlane, v1);
    v2.w = 1.0f;

    TVector4 vPoint;
    vPoint.Multiply(vPlane, vPlane.w);
    vPoint.w = 1.0f;

    RotateVector(v1, a_rcMatrix, v1);
    RotateVector(v2, a_rcMatrix, v2);
    vOut.CrossProduct(v1, v2);
    vOut.Normalise();
    TransformVector(vPoint, a_rcMatrix, vPoint);
    vOut.w = vOut.Unk7F299154(vPoint);

    // A mirroring matrix flips the plane.
    if (a_rcMatrix.Unk7F292E54()) {
        vOut.x = -vOut.x;
        vOut.y = -vOut.y;
        vOut.z = -vOut.z;
        vOut.w = -vOut.w;
    }
}

void TMatrix44::TransformPlaneOrthogonal(TPlane &a_rOut, const TMatrix44 &a_rcMatrix, const TPlane &a_rcPlane)
{
    RotateVector(a_rOut.AsVector4(), a_rcMatrix, a_rcPlane.AsVector4());
    a_rOut.m_fDistance = a_rcPlane.m_fDistance + a_rOut.AsVector4().Unk7F299154(a_rcMatrix.GetTranslation());
}

void TMatrix44::Unk7F293890(TQuaternion &a_rOut, const TMatrix44 &a_rcMatrix)
{
    TFLOAT fTrace = a_rcMatrix.m_f11 + a_rcMatrix.m_f22 + a_rcMatrix.m_f33;
    if (!(fTrace <= 0.0f)) {
        TFLOAT fRoot = fn_7F312088(fTrace + 1.0f) * 0.5f;
        a_rOut.w = fRoot;
        TFLOAT fScale = 0.25f / fRoot;
        a_rOut.x = (a_rcMatrix.m_f23 - a_rcMatrix.m_f32) * fScale;
        a_rOut.y = (a_rcMatrix.m_f31 - a_rcMatrix.m_f13) * fScale;
        a_rOut.z = (a_rcMatrix.m_f12 - a_rcMatrix.m_f21) * fScale;
        return;
    }
    if (!(a_rcMatrix.m_f22 <= a_rcMatrix.m_f11)) {
        if (!(a_rcMatrix.m_f33 <= a_rcMatrix.m_f22)) {
            TFLOAT fRoot = fn_7F312088(a_rcMatrix.m_f33 - a_rcMatrix.m_f11 - a_rcMatrix.m_f22 + 1.0f) * 0.5f;
            a_rOut.z = fRoot;
            TFLOAT fScale = 0.25f / fRoot;
            a_rOut.w = (a_rcMatrix.m_f12 - a_rcMatrix.m_f21) * fScale;
            a_rOut.x = (a_rcMatrix.m_f31 + a_rcMatrix.m_f13) * fScale;
            a_rOut.y = (a_rcMatrix.m_f32 + a_rcMatrix.m_f23) * fScale;
            return;
        }
        TFLOAT fRoot = fn_7F312088(a_rcMatrix.m_f22 - a_rcMatrix.m_f33 - a_rcMatrix.m_f11 + 1.0f) * 0.5f;
        a_rOut.y = fRoot;
        TFLOAT fScale = 0.25f / fRoot;
        a_rOut.w = (a_rcMatrix.m_f31 - a_rcMatrix.m_f13) * fScale;
        a_rOut.z = (a_rcMatrix.m_f23 + a_rcMatrix.m_f32) * fScale;
        a_rOut.x = (a_rcMatrix.m_f21 + a_rcMatrix.m_f12) * fScale;
        return;
    }
    if (!(a_rcMatrix.m_f33 >= a_rcMatrix.m_f11)) {
        TFLOAT fRoot = fn_7F312088(a_rcMatrix.m_f11 - a_rcMatrix.m_f22 - a_rcMatrix.m_f33 + 1.0f) * 0.5f;
        a_rOut.x = fRoot;
        TFLOAT fScale = 0.25f / fRoot;
        a_rOut.w = (a_rcMatrix.m_f23 - a_rcMatrix.m_f32) * fScale;
        a_rOut.y = (a_rcMatrix.m_f12 + a_rcMatrix.m_f21) * fScale;
        a_rOut.z = (a_rcMatrix.m_f13 + a_rcMatrix.m_f31) * fScale;
        return;
    }
    TFLOAT fRoot = fn_7F312088(a_rcMatrix.m_f33 - a_rcMatrix.m_f11 - a_rcMatrix.m_f22 + 1.0f) * 0.5f;
    a_rOut.z = fRoot;
    TFLOAT fScale = 0.25f / fRoot;
    a_rOut.w = (a_rcMatrix.m_f12 - a_rcMatrix.m_f21) * fScale;
    a_rOut.x = (a_rcMatrix.m_f31 + a_rcMatrix.m_f13) * fScale;
    a_rOut.y = (a_rcMatrix.m_f32 + a_rcMatrix.m_f23) * fScale;
}

TMatrix44 &TMatrix44::SetFromQuaternion(const TQuaternion &a_rcQuat)
{
    TFLOAT fX2 = a_rcQuat.x + a_rcQuat.x;
    TFLOAT fY2 = a_rcQuat.y + a_rcQuat.y;
    TFLOAT fZ2 = a_rcQuat.z + a_rcQuat.z;
    TFLOAT fWX = a_rcQuat.w * fX2;
    TFLOAT fWY = a_rcQuat.w * fY2;
    TFLOAT fWZ = a_rcQuat.w * fZ2;
    TFLOAT fXX = a_rcQuat.x * fX2;
    TFLOAT fXY = a_rcQuat.x * fY2;
    TFLOAT fXZ = a_rcQuat.x * fZ2;
    TFLOAT fYY = a_rcQuat.y * fY2;
    TFLOAT fYZ = a_rcQuat.y * fZ2;
    TFLOAT fZZ = a_rcQuat.z * fZ2;

    m_f11 = 1.0f - (fYY + fZZ);
    m_f21 = fXY - fWZ;
    m_f12 = fXY + fWZ;
    m_f31 = fXZ + fWY;
    m_f13 = fXZ - fWY;
    m_f22 = 1.0f - (fXX + fZZ);
    m_f32 = fYZ - fWX;
    m_f23 = fYZ + fWX;
    m_f33 = 1.0f - (fXX + fYY);
    m_f14 = 0.0f;
    m_f24 = 0.0f;
    m_f34 = 0.0f;
    m_f41 = 0.0f;
    m_f42 = 0.0f;
    m_f43 = 0.0f;
    m_f44 = 1.0f;
    return *this;
}

TMatrix44 &TMatrix44::PushQuaternion(const TQuaternion &a_rcQuat, const TMatrix44 &a_rcParent,
                                     const TVector3 &a_rcTranslation)
{
    TMatrix44 oMatrix;
    oMatrix.SetFromQuaternion(a_rcQuat);
    oMatrix.AsBasisVector3(BASISVECTOR_TRANSLATION) = a_rcTranslation;
    Multiply(a_rcParent, oMatrix);
    return *this;
}
