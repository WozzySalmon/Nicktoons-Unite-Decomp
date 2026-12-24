#ifndef TOSHI_TSPHERE_H
#define TOSHI_TSPHERE_H

#include "toshi/TVector3.h"

// A bounding sphere (OpenBarnyard's TSphere: the origin and the radius).
struct TSphere {
    TSphere() {}
    // A whole-object copy: memberwise (OpenBarnyard's) copies the radius
    // through a float register, and game/ALevelPieceManager.cpp copies it as a word.
    TSphere(const TSphere &a_rOther) { *this = a_rOther; }
    TSphere(const TVector3 &a_rOrigin, TFLOAT a_fRadius) : m_Origin(a_rOrigin), m_fRadius(a_fRadius) {}
    TSphere(TFLOAT a_fOriginX, TFLOAT a_fOriginY, TFLOAT a_fOriginZ, TFLOAT a_fRadius)
        : m_Origin(a_fOriginX, a_fOriginY, a_fOriginZ), m_fRadius(a_fRadius)
    {}

    void Set(TFLOAT a_fOriginX, TFLOAT a_fOriginY, TFLOAT a_fOriginZ, TFLOAT a_fRadius)
    {
        m_Origin.Set(a_fOriginX, a_fOriginY, a_fOriginZ);
        m_fRadius = a_fRadius;
    }

    TVector3 m_Origin; // 0x0
    TFLOAT m_fRadius;  // 0xC
};

#endif
