#ifndef GAME_AGODDARDISDDATA_H
#define GAME_AGODDARDISDDATA_H

#include "toshi/Defines.h"
#include "game/AAttackRange.h"

class TTRB;

struct AGoddardISDTuning {
    TINT m_iHealth;           // 0x0
    TFLOAT m_fSightRange;     // 0x4
    TFLOAT m_fSpeed;          // 0x8
    TFLOAT m_fMoveSpeed;      // 0xC
    TFLOAT m_fSweepAngle;     // 0x10: the laser's (radians)
    TFLOAT m_fKnockback;      // 0x14: how far a hit moves its target
    TFLOAT m_fHitCooldown;    // 0x18
};

struct AGoddardISDTimes {
    TFLOAT m_fWaitTime25;   // 0x0: GetAttackWaitTime, for weapons 0x19, 0x17 and 0x18
    TFLOAT m_fWaitTime23;   // 0x4
    TFLOAT m_fWaitTime24;   // 0x8
    TFLOAT m_fBeamStartTime; // 0xC
    TFLOAT m_fBeamSweepTime; // 0x10
};

struct AGoddardISDRanges {
    AAttackRange m_oWeapon25; // 0x0
    AAttackRange m_oWeapon23; // 0x14
    AAttackRange m_oWeapon24; // 0x28: the laser
};

struct AGoddardISDTables {
    AGoddardISDTuning *m_pTuning;  // 0x0
    AGoddardISDTimes *m_pTimes;    // 0x4
    AGoddardISDRanges *m_pRanges;  // 0x8
};

extern AGoddardISDTables *g_pGoddardISDData;

// The file they come from and its name (game/AGoddardISDData.cpp).
extern TTRB *g_pGoddardISDDataTRB;
extern const TCHAR *g_szGoddardISDDataFile;

#endif
