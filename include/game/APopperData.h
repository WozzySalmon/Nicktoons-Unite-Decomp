#ifndef GAME_APOPPERDATA_H
#define GAME_APOPPERDATA_H

#include "toshi/Defines.h"

class TTRB;

class APopperTuning {
public:
    TINT m_iHealth;             // 0x0
    TFLOAT m_fMineTime;         // 0x4: a mine falls after it
    TFLOAT m_fMineRange;        // 0x8: how close a target sets a mine off
    TFLOAT m_fDroppedMineRange; // 0xC: the same for a dropped one
    TFLOAT m_fMineRadius;       // 0x10: the mine's search radius
    TFLOAT m_fMineThrowSpeed;   // 0x14
    TFLOAT m_fMineDropScale;    // 0x18
    TFLOAT m_fMineSpeedScale;   // 0x1C
    TFLOAT m_fMineGravity;      // 0x20: the mine's roll speed
    TFLOAT m_fAttackCountdown;  // 0x24
};

class APopperRanges {
public:
    TFLOAT m_fSightRange; // 0x0
    TFLOAT m_fMaxRange;   // 0x4: farther away it follows its target
    TFLOAT m_fMinRange;   // 0x8
};

class APopperData {
public:
    APopperTuning *m_pTuning; // 0x0
    APopperRanges *m_pRanges; // 0x4

    static APopperData *ms_pSingleton;
};

// The file they come from and its name (game/APopperData.cpp).
extern TTRB *g_pPopperDataTRB;
extern const TCHAR *g_szPopperDataFile;

#endif
