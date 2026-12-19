// Unit 0x7F28DF4C-0x7F28E1AC (was game/Unk7F28DF4C.cpp): an axis-aligned box
// (include/toshi/TUnk7F28DF4C.h).

#include <new>
#include "toshi/TUnk7F28DF4C.h"
#include "toshi/TPlane.h"
#include "toshi/TRenderContext.h"

TUnk7F28DF4C::TUnk7F28DF4C()
{
}

TINT TUnk7F28DF4C::ClassifyPlane(const TPlane &a_rcPlane) const
{
    TVector3 vAbsNormal;
    vAbsNormal.Abs(a_rcPlane.m_Normal);

    TFLOAT fDistance = TVector3::DotProduct(m_oCentre, a_rcPlane.m_Normal) - a_rcPlane.m_fDistance;
    TFLOAT fRadius = TVector3::DotProduct(m_oHalfExtents, vAbsNormal);

    if (fDistance + fRadius < 0.0f)
        return -1;

    return fDistance - fRadius > 0.0f;
}

static inline const TFLOAT &Component(const TVector3 &v, TINT i) { return (&v.x)[i]; }
static inline TFLOAT &Component(TVector3 &v, TINT i) { return (&v.x)[i]; }

TBOOL TUnk7F28DF4C::IntersectsSphere(const TSphere &a_rcSphere) const
{
    TVector3 vMin = m_oCentre - m_oHalfExtents;
    TVector3 vMax = m_oCentre + m_oHalfExtents;
    TVector3 vOffset = TVector3::VEC_ZERO;

    for (TINT i = 0; i < 3; i++) {
        TFLOAT fValue = Component(a_rcSphere.m_Origin, i);
        if (fValue <= Component(vMin, i))
            Component(vOffset, i) = fValue - Component(vMin, i);
        else if (!(fValue < Component(vMax, i)))
            Component(vOffset, i) = fValue - Component(vMax, i);
    }

    return vOffset.MagnitudeSq() <= a_rcSphere.m_fRadius * a_rcSphere.m_fRadius;
}

TBOOL TUnk7F28DF4C::ContainsPoint(const TVector3 &a_rcPoint) const
{
    TVector3 vMin = m_oCentre - m_oHalfExtents;
    TVector3 vMax = m_oCentre + m_oHalfExtents;
    TBOOL bInside = TFALSE;

    if (!(a_rcPoint.x < vMin.x) && !(a_rcPoint.y < vMin.y) && !(a_rcPoint.z < vMin.z) &&
        !(a_rcPoint.x > vMax.x) && !(a_rcPoint.y > vMax.y))
        bInside = a_rcPoint.z <= vMax.z;

    return bInside;
}

// Only the constants of the file's stripped functions are left in .rodata
// after 0.0f: 0.5f and 1.0f.
TFLOAT TUnk7F28DF4C::Unk1() const
{
    return m_oCentre.x * 0.5f + 1.0f;
}
