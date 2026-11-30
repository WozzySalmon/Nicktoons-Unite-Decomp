#ifndef GAME_TUNK7F15000C_H
#define GAME_TUNK7F15000C_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// A 0x10-byte position passed to fn_7F14F90C and fn_7F15000C. The platform
// copies its translation into one of these positions, and APropCurvePlatform's
// slot 11 holds the same words as a TVector4, so the position holds a
// TVector4 and converts to and from one.
struct TUnk7F15000C {
    TUnk7F15000C() {}
    TUnk7F15000C(const TVector4 &a_rVec) : m_oPos(a_rVec) {}
    operator TVector4() const { return m_oPos; }

    TUnk7F15000C &operator=(const TVector4 &a_rVec)
    {
        m_oPos = a_rVec;
        return *this;
    }

    TVector4 m_oPos; // 0x00
};

#endif
