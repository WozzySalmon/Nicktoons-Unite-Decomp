#ifndef GAME_TUNK7F15000C_H
#define GAME_TUNK7F15000C_H

#include "toshi/TVector4.h"

// A 0x10-byte position passed to fn_7F14F90C and fn_7F15000C. The platform
// copies its translation into one of these positions, so the position holds
// a TVector4 rather than a second set of words.
struct TUnk7F15000C {
    TVector4 m_oPos;

    TUnk7F15000C &operator=(const TVector4 &a_rVec)
    {
        m_oPos = a_rVec;
        return *this;
    }
};

#endif
