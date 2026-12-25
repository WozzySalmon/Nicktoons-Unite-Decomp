#ifndef GAME_APLATFORMSTOPDATA_H
#define GAME_APLATFORMSTOPDATA_H

#include "game/APlatformPosition.h"
#include "toshi/Defines.h"

// The 0x34-byte header of an entry, copied into the by-value argument of
// fn_7F14FDE4 and fn_7F14FC98: the first word, a 0x10-byte position and five
// floats. Its implicit copy constructor copies exactly those members.
struct APlatformStopData {
    TINT m_i00;               // 0x00
    TUINT8 m_aUnk04[0xC];     // 0x04
    APlatformPosition m_oUnk10;    // 0x10
    TFLOAT m_af20[5];         // 0x20..0x30

    APlatformStopData() {}

    // The by-value argument only carries these members, in this order.
    APlatformStopData(const APlatformStopData &a_rOther)
    {
        m_i00 = a_rOther.m_i00;
        m_oUnk10 = a_rOther.m_oUnk10;
        m_af20[0] = a_rOther.m_af20[0];
        m_af20[1] = a_rOther.m_af20[1];
        m_af20[2] = a_rOther.m_af20[2];
        m_af20[3] = a_rOther.m_af20[3];
        m_af20[4] = a_rOther.m_af20[4];
    }
};

#endif
