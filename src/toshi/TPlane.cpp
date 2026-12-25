// Unit 0x7F2948EC-0x7F29499C: TPlane (include/toshi/TPlane.h), as in
// OpenToshi.

#include <new>
#include "toshi/TPlane.h"
#include "toshi/TMath.h"


void TPlane::SetFromPoints(const TVector3 &a_rcPoint1, const TVector3 &a_rcPoint2, const TVector3 &a_rcPoint3)
{
    TMath::TriangleNormalCounterClockwise(m_Normal, a_rcPoint1, a_rcPoint2, a_rcPoint3);
    m_fDistance = a_rcPoint1.x * m_Normal.x + a_rcPoint1.y * m_Normal.y + a_rcPoint1.z * m_Normal.z;
}

void TPlane::Set(const TVector3 &a_rcPoint1, const TVector3 &a_rcPoint2, const TVector3 &a_rcPoint3)
{
    TMath::TriangleNormalCounterClockwise(m_Normal, a_rcPoint1, a_rcPoint2, a_rcPoint3);
    m_fDistance = a_rcPoint1.x * m_Normal.x + a_rcPoint1.y * m_Normal.y + a_rcPoint1.z * m_Normal.z;
}
