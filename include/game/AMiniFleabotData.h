#ifndef GAME_AMINIFLEABOTDATA_H
#define GAME_AMINIFLEABOTDATA_H

#include "toshi/Defines.h"

class TTRB;

struct AMiniFleabotTuning {
    TINT m_iHealth;           // 0x00
    TFLOAT m_fJumpSpeed;      // 0x04: along the ground; also how far it looks for a place to jump to
    TFLOAT m_fJumpGravity;    // 0x08
    TFLOAT m_fMaxWait;      // 0x0C
    TFLOAT m_fMinWait;     // 0x10
    TFLOAT m_fExtraWait;     // 0x14
    TFLOAT m_fMaxWait2;     // 0x18
    TFLOAT m_fMinWait2;     // 0x1C
    TFLOAT m_fMissileTime;     // 0x20
};

struct AMiniFleabotRanges {
    TFLOAT m_fSightRange; // 0x0
    TFLOAT m_fMinRange;   // 0x4: it shoots from between these two
    TFLOAT m_fMaxRange;   // 0x8
};

struct AMiniFleabotData {
    AMiniFleabotTuning *m_pTuning; // 0x00
    AMiniFleabotRanges *m_pRanges; // 0x04: the table AMiniFleabotBehaviour reads
};

extern AMiniFleabotData *g_pMiniFleabotData;

// The file they come from and its name (game/AMiniFleabotData.cpp).
extern TTRB *g_pMiniFleabotDataTRB;
extern const TCHAR *g_szMiniFleabotDataFile;

#endif
