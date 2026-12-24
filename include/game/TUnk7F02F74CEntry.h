#ifndef GAME_TUNK7F02F74CENTRY_H
#define GAME_TUNK7F02F74CENTRY_H

#include "game/TUnk800B7048.h"

#include "toshi/Defines.h"

struct TUnk7F02F74CEntry {
    // Member by member (the floats are copied as floats).
    TUnk7F02F74CEntry &operator=(const TUnk7F02F74CEntry &a_rOther)
    {
        m_i00 = a_rOther.m_i00;
        m_f04 = a_rOther.m_f04;
        m_f08 = a_rOther.m_f08;
        m_i0C = a_rOther.m_i0C;
        m_i10 = a_rOther.m_i10;
        m_i14 = a_rOther.m_i14;
        m_pSounds = a_rOther.m_pSounds;
        m_iNumSounds = a_rOther.m_iNumSounds;
        return *this;
    }

    void Reset()
    {
        m_i00 = 5;
        m_f04 = -1.0f;
        m_f08 = 0.0f;
        m_i0C = 0;
        m_i10 = 0;
        m_i14 = -1;
        m_pSounds = TNULL;
        m_iNumSounds = 0;
    }
    TINT m_i00;
    TFLOAT m_f04;
    TFLOAT m_f08;
    TINT m_i0C;
    TINT m_i10;
    TINT m_i14;
    // Filled in by AVibrationManager::Unk7F02FA48 (the records the motor
    // commands are read from, and their number).
    const TUnk800B7048Float *m_pSounds; // 0x18
    TINT m_iNumSounds;                  // 0x1C
};

#endif
