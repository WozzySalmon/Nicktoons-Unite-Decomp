// Unit 0x7F2948EC-0x7F29499C: TPlane (include/toshi/TPlane.h), as in
// OpenToshi.

#include <new>
#include "toshi/TPlane.h"

// TMath::TriangleNormalCounterClockwise (in game/Unk7F28F5D8.cpp, not
// identified yet): the normalised cross product of the two edges from
// a_rcVertex1.
void fn_7F291778(TVector3 &a_rNormal, const TVector3 &a_rcVertex1, const TVector3 &a_rcVertex2, const TVector3 &a_rcVertex3) __asm__("fn_7F291778");

void TPlane::Unk7F2948EC(const TVector3 &a_rcPoint1, const TVector3 &a_rcPoint2, const TVector3 &a_rcPoint3)
{
    fn_7F291778(m_Normal, a_rcPoint1, a_rcPoint2, a_rcPoint3);
    m_fDistance = a_rcPoint1.x * m_Normal.x + a_rcPoint1.y * m_Normal.y + a_rcPoint1.z * m_Normal.z;
}

void TPlane::Unk7F294944(const TVector3 &a_rcPoint1, const TVector3 &a_rcPoint2, const TVector3 &a_rcPoint3)
{
    fn_7F291778(m_Normal, a_rcPoint1, a_rcPoint2, a_rcPoint3);
    m_fDistance = a_rcPoint1.x * m_Normal.x + a_rcPoint1.y * m_Normal.y + a_rcPoint1.z * m_Normal.z;
}
