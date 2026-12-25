#ifndef GAME_APLATFORMPOSITION_H
#define GAME_APLATFORMPOSITION_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// A 0x10-byte position passed to APropPlatform::MoveTowards and APropPlatform::StepTowards. The
// platform copies its translation into one of these positions, and APropCurvePlatform's
// slot 11 holds the same words as a TVector4, so the position holds a
// TVector4 and converts to and from one.
struct APlatformPosition {
    APlatformPosition() {}
    APlatformPosition(const TVector4 &a_rVec) : m_oPos(a_rVec) {}
    operator TVector4() const { return m_oPos; }

    APlatformPosition &operator=(const TVector4 &a_rVec)
    {
        m_oPos = a_rVec;
        return *this;
    }

    TVector4 m_oPos; // 0x00
};

#endif
