#ifndef TOSHI_TBOUNDINGBOX_H
#define TOSHI_TBOUNDINGBOX_H

#include "toshi/TVector3.h"

class TPlane;
struct TSphere;

// An axis-aligned box (0x18 bytes): its centre and half extents. Not in the
// reference decomps; the code is in src/toshi/TBoundingBox.cpp.
class TBoundingBox {
public:
    TBoundingBox();
    // The box around a centre (APlayerEntity's slot 21 builds one inline).
    TBoundingBox(const TVector3 &a_rcCentre, const TVector3 &a_rcHalfExtents)
        : m_oCentre(a_rcCentre), m_oHalfExtents(a_rcHalfExtents)
    {
    }

    // -1 when the box is wholly behind the plane, 1 when wholly in front,
    // 0 when it crosses it.
    TINT ClassifyPlane(const TPlane &a_rcPlane) const;
    // Whether the box and the sphere touch.
    TBOOL IntersectsSphere(const TSphere &a_rcSphere) const;
    // Whether the point is in the box (the faces count as in).
    TBOOL ContainsPoint(const TVector3 &a_rcPoint) const;

    TSTRIPPED TFLOAT Unk1() const;

    TVector3 m_oCentre;      // 0x0
    TVector3 m_oHalfExtents; // 0xC
};

#endif
