#ifndef TOSHI_TPLANE_H
#define TOSHI_TPLANE_H

#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

// A plane: its normal and its distance from the origin (0x10 bytes), as in
// OpenToshi. The code is in src/toshi/TPlane.cpp.
class TPlane {
public:
    // Empty, but it makes arrays of planes run a constructor loop
    // (TRenderContext's constructor has four empty ones).
    TPlane() {}
    // OpenToshi's: the plane with a normal through a point.
    TPlane(const TVector3 &a_rcNormal, const TVector3 &a_rcPoint)
    {
        m_Normal = a_rcNormal;
        m_fDistance = TVector3::DotProduct(a_rcNormal, a_rcPoint);
    }

    // Sets the plane through three points (the normal is
    // counter-clockwise). The file has two copies of this code; neither
    // returns this, so neither is a constructor. Which one is the Set that
    // OpenToshi has, and what the other is, can't be seen.
    void Unk7F2948EC(const TVector3 &a_rcPoint1, const TVector3 &a_rcPoint2, const TVector3 &a_rcPoint3) __asm__("fn_7F2948EC");
    void Unk7F294944(const TVector3 &a_rcPoint1, const TVector3 &a_rcPoint2, const TVector3 &a_rcPoint3) __asm__("fn_7F294944");

    // The plane as a vector: the normal, then the distance (OpenToshi's).
    TVector4 &AsVector4() { return *(TVector4 *)this; }
    const TVector4 &AsVector4() const { return *(const TVector4 *)this; }

    TVector3 m_Normal;  // 0x0
    TFLOAT m_fDistance; // 0xC
};

#endif
