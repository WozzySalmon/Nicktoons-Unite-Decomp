#ifndef GAME_AGHOSTDATA_H
#define GAME_AGHOSTDATA_H

#include "toshi/Defines.h"

class TTRB;

// The object whose pointer is at AGhostData::ms_pSingleton (a pooled table of movement
// offsets, to judge by the neighbouring unit AGhostBehaviour::GetPreferredRange). Only the fields
// read here are declared.
class AGhostTuning {
public:
    union {
        TFLOAT m_fUnk0;   // 0x0
        TINT m_iHealth;     // 0x0: AGhost's 0x17C and 0x180 (m_pTuning's)
    };
    TFLOAT m_fUnk4;       // 0x4
    TFLOAT m_fUnk8;       // 0x8
    // AGoddardISDBehaviour's slot 14 reads the float at 0xC here.
    TFLOAT m_fUnkC;       // 0xC
    TFLOAT m_fUnk10;       // 0x10
    TFLOAT m_fUnk14;       // 0x14
    TFLOAT m_fUnk18;       // 0x18
    union {
        TFLOAT m_fUnk1C;   // 0x1C
        TINT m_iTries;     // 0x1C: AGhost's number of tries (m_pAttack's)
    };
    TFLOAT m_fUnk20;       // 0x20
    TFLOAT m_fUnk24;       // 0x24
    TFLOAT m_fMaxChargeSpeed;      // 0x28: AGhost's top charge speed
    TFLOAT m_fUnk2C;      // 0x2C
    TFLOAT m_fUnk30;      // 0x30
};

class AGhostData {
public:
    AGhostTuning *m_pTuning; // 0x0
    AGhostTuning *m_pAttack; // 0x4
    AGhostTuning *m_pAttackRanges; // 0x8: AGhostBehaviour's attack ranges
    TFLOAT m_fUnkC;             // 0xC

    static AGhostData *ms_pSingleton;
};

// The file they come from and its name (game/AGhostData.cpp).
extern TTRB *g_pGhostDataTRB;
extern const TCHAR *g_szGhostDataFile;

#endif
