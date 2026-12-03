// Unit 0x7F2AF1E8-0x7F2AF4A0: T2GUITransform (include/toshi/T2GUITransform.h),
// as in OpenBarnyard's T2GUITransform.

#include <new>
#include "toshi/T2GUITransform.h"
#include "toshi/TMath.h"

T2GUITransform::T2GUITransform()
{
    SetIdentity();
}

void T2GUITransform::PreMultiply(const T2GUITransform &a_rTransform)
{
    TVector2 vecRow0;
    TVector2 vecRow1;
    vecRow0.x = m_aVectors[0].x * a_rTransform.m_aVectors[0].x + m_aVectors[1].x * a_rTransform.m_aVectors[0].y;
    vecRow0.y = m_aVectors[0].y * a_rTransform.m_aVectors[0].x + m_aVectors[1].y * a_rTransform.m_aVectors[0].y;
    vecRow1.x = m_aVectors[0].x * a_rTransform.m_aVectors[1].x + m_aVectors[1].x * a_rTransform.m_aVectors[1].y;
    vecRow1.y = m_aVectors[0].y * a_rTransform.m_aVectors[1].x + m_aVectors[1].y * a_rTransform.m_aVectors[1].y;
    m_aVectors[0] = vecRow0;
    m_aVectors[1] = vecRow1;
}

void T2GUITransform::Rotate(TFLOAT a_fAngle)
{
    TFLOAT fSin, fCos;
    TMath::SinCos(a_fAngle, fSin, fCos);

    TFLOAT fX0 = m_aVectors[0].x;
    TFLOAT fY0 = m_aVectors[0].y;
    TFLOAT fX1 = m_aVectors[1].x;
    TFLOAT fY1 = m_aVectors[1].y;
    m_aVectors[0].x = fX0 * fCos + fX1 * fSin;
    m_aVectors[0].y = fY0 * fCos + fY1 * fSin;
    m_aVectors[1].x = fX0 * -fSin + fX1 * fCos;
    m_aVectors[1].y = fY0 * -fSin + fY1 * fCos;
}

void T2GUITransform::Transform(TVector2 &a_rOutVec, const TVector2 &a_rVec) const
{
    a_rOutVec.x = m_aVectors[0].x * a_rVec.x + m_aVectors[1].x * a_rVec.y + m_aVectors[2].x;
    a_rOutVec.y = m_aVectors[0].y * a_rVec.x + m_aVectors[1].y * a_rVec.y + m_aVectors[2].y;
}

void T2GUITransform::Multiply(T2GUITransform &a_rOut, const T2GUITransform &a_rA, const T2GUITransform &a_rB)
{
    a_rOut.m_aVectors[0].x = a_rA.m_aVectors[0].x * a_rB.m_aVectors[0].x + a_rA.m_aVectors[1].x * a_rB.m_aVectors[0].y;
    a_rOut.m_aVectors[0].y = a_rA.m_aVectors[0].y * a_rB.m_aVectors[0].x + a_rA.m_aVectors[1].y * a_rB.m_aVectors[0].y;
    a_rOut.m_aVectors[1].x = a_rA.m_aVectors[0].x * a_rB.m_aVectors[1].x + a_rA.m_aVectors[1].x * a_rB.m_aVectors[1].y;
    a_rOut.m_aVectors[1].y = a_rA.m_aVectors[0].y * a_rB.m_aVectors[1].x + a_rA.m_aVectors[1].y * a_rB.m_aVectors[1].y;
    a_rA.Transform(a_rOut.m_aVectors[2], a_rB.m_aVectors[2]);
}

void T2GUITransform::GetInverse(T2GUITransform &a_rInverse) const
{
    a_rInverse.m_aVectors[0].Set(m_aVectors[0].x, m_aVectors[1].x);
    a_rInverse.m_aVectors[1].Set(m_aVectors[0].y, m_aVectors[1].y);
    a_rInverse.m_aVectors[2].Set(0.0f, 0.0f);
    a_rInverse.Transform(a_rInverse.m_aVectors[2], m_aVectors[2]);
    a_rInverse.m_aVectors[2].Negate();
}
