// Unit 0x7F28DF4C-0x7F28E1AC (was toshi/TBoundingBox.cpp): an axis-aligned box
// (include/toshi/TBoundingBox.h).

#include <new>
#include "toshi/TBoundingBox.h"
#include "toshi/TPlane.h"
#include "toshi/TRenderContext.h"

TBoundingBox::TBoundingBox()
{
}

TINT TBoundingBox::ClassifyPlane(const TPlane &a_rcPlane) const
{
    TVector3 vAbsNormal;
    vAbsNormal.Abs(a_rcPlane.m_Normal);

    TFLOAT fDistance = TVector3::DotProduct(m_oCentre, a_rcPlane.m_Normal) - a_rcPlane.m_fDistance;
    TFLOAT fRadius = TVector3::DotProduct(m_oHalfExtents, vAbsNormal);

    if (fDistance + fRadius < 0.0f)
        return -1;

    return fDistance - fRadius > 0.0f;
}

TBOOL TBoundingBox::IntersectsSphere(const TSphere &a_rcSphere) const
{
    TVector3 vMin = m_oCentre - m_oHalfExtents;
    TVector3 vMax = m_oCentre + m_oHalfExtents;
    TVector3 vOffset = TVector3::VEC_ZERO;

    for (TINT i = 0; i < 3; i++) {
        TFLOAT fValue = a_rcSphere.m_Origin[i];
        if (fValue <= vMin[i])
            vOffset[i] = fValue - vMin[i];
        else if (fValue >= vMax[i])
            vOffset[i] = fValue - vMax[i];
    }

    return vOffset.MagnitudeSq() <= a_rcSphere.m_fRadius * a_rcSphere.m_fRadius;
}

TBOOL TBoundingBox::ContainsPoint(const TVector3 &a_rcPoint) const
{
    TVector3 vMin = m_oCentre - m_oHalfExtents;
    TVector3 vMax = m_oCentre + m_oHalfExtents;
    TBOOL bInside = TFALSE;

    if (a_rcPoint.x >= vMin.x && a_rcPoint.y >= vMin.y && a_rcPoint.z >= vMin.z &&
        a_rcPoint.x <= vMax.x && a_rcPoint.y <= vMax.y)
        bInside = a_rcPoint.z <= vMax.z;

    return bInside;
}

// Only the constants of the file's stripped functions are left in .rodata
// after 0.0f: 0.5f and 1.0f.
TFLOAT TBoundingBox::Unk1() const
{
    return m_oCentre.x * 0.5f + 1.0f;
}
