#ifndef GAME_APOPPERDATA_H
#define GAME_APOPPERDATA_H

#include "toshi/Defines.h"

class TTRB;

// The object whose pointer is at APopperData::ms_pSingleton (a table of attack ranges, to
// judge by APopperBehaviour's slot 14 and AProjectilePopperMine). Only the
// fields read here are declared.
class APopperTuning {
public:
    union {
        TINT m_iUnk0;     // 0x0
        TFLOAT m_fUnk0;   // 0x0
    };
    TFLOAT m_fUnk4;       // 0x4
    TFLOAT m_fUnk8;       // 0x8
    TFLOAT m_fDroppedMineRange;       // 0xC: projectile speeds
    TFLOAT m_fMineRadius;      // 0x10: the mine's search radius
    TFLOAT m_fMineThrowSpeed;      // 0x14
    TFLOAT m_fMineDropScale;      // 0x18
    TFLOAT m_fMineSpeedScale;      // 0x1C
    TFLOAT m_fMineGravity;      // 0x20: the mine's roll speed
    TFLOAT m_fAttackCountdown;      // 0x24
};

class APopperData {
public:
    APopperTuning *m_pTuning; // 0x0
    APopperTuning *m_pRanges; // 0x4

    static APopperData *ms_pSingleton;
};

// The file they come from and its name (game/APopperData.cpp).
extern TTRB *g_pPopperDataTRB;
extern const TCHAR *g_szPopperDataFile;

#endif
