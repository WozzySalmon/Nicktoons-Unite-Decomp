#ifndef GAME_AVIBRATIONEFFECT_H
#define GAME_AVIBRATIONEFFECT_H

#include "game/AVibrationPattern.h"

#include "toshi/Defines.h"

struct AVibrationEffect {
    // Member by member (the floats are copied as floats).
    AVibrationEffect &operator=(const AVibrationEffect &a_rOther)
    {
        m_iPlayer = a_rOther.m_iPlayer;
        m_fTimeLeft = a_rOther.m_fTimeLeft;
        m_fDuration = a_rOther.m_fDuration;
        m_iPriority = a_rOther.m_iPriority;
        m_iRepeats = a_rOther.m_iRepeats;
        m_iEffect = a_rOther.m_iEffect;
        m_pSounds = a_rOther.m_pSounds;
        m_iNumSounds = a_rOther.m_iNumSounds;
        return *this;
    }

    void Reset()
    {
        m_iPlayer = 5;
        m_fTimeLeft = -1.0f;
        m_fDuration = 0.0f;
        m_iPriority = 0;
        m_iRepeats = 0;
        m_iEffect = -1;
        m_pSounds = TNULL;
        m_iNumSounds = 0;
    }
    TINT m_iPlayer;
    TFLOAT m_fTimeLeft;
    TFLOAT m_fDuration;
    TINT m_iPriority;
    TINT m_iRepeats;
    TINT m_iEffect;
    // Filled in by AVibrationManager::GetEffect (the records the motor
    // commands are read from, and their number).
    const AVibrationStep *m_pSounds; // 0x18
    TINT m_iNumSounds;                  // 0x1C
};

#endif
