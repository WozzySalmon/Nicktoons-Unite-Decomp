#ifndef GAME_APLATFORMSTOPDATA_H
#define GAME_APLATFORMSTOPDATA_H

#include "game/APlatformPosition.h"
#include "toshi/Defines.h"

// The 0x34-byte header of an entry, copied into the by-value argument of
// APropPlatform::UpdateDelay and APropPlatform::UpdateRotation: the first word, a 0x10-byte
// position and five floats. Its implicit copy constructor copies exactly those members.
struct APlatformStopData {
    TINT m_iPathIndex;               // 0x00
    TUINT8 m_aUnk04[0xC];     // 0x04
    APlatformPosition m_oPosition;    // 0x10
    TFLOAT m_afValues[5];         // 0x20..0x30

    APlatformStopData() {}

    // The by-value argument only carries these members, in this order.
    APlatformStopData(const APlatformStopData &a_rOther)
    {
        m_iPathIndex = a_rOther.m_iPathIndex;
        m_oPosition = a_rOther.m_oPosition;
        m_afValues[0] = a_rOther.m_afValues[0];
        m_afValues[1] = a_rOther.m_afValues[1];
        m_afValues[2] = a_rOther.m_afValues[2];
        m_afValues[3] = a_rOther.m_afValues[3];
        m_afValues[4] = a_rOther.m_afValues[4];
    }
};

#endif
