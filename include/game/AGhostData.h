#ifndef GAME_AGHOSTDATA_H
#define GAME_AGHOSTDATA_H

#include "toshi/Defines.h"
#include "game/AAttackRange.h"

class TTRB;

class AGhostTuning {
public:
    TINT m_iHealth;       // 0x0
    TFLOAT m_fSpeed;      // 0x4
    TFLOAT m_fMoveSpeed;  // 0x8
    TFLOAT m_fSightRange; // 0xC: the ghost pirates' too
    TFLOAT m_fDashDistance; // 0x10: AGhostBehaviour::FindDashPosition
    TFLOAT m_fChargeTime;   // 0x14
    TFLOAT m_fHitCooldown;  // 0x18
};

// Weapon 0xD hits close by, 0xC is the charge and 0xE possesses a character.
class AGhostAttackTuning {
public:
    TFLOAT m_fMeleeAngle;    // 0x0: radians
    TFLOAT m_fMeleeRange;    // 0x4
    TFLOAT m_fChargeAngle;   // 0x8
    TFLOAT m_fChargeRange;   // 0xC
    TINT m_iMeleePoints;     // 0x10: GetNumPointsAroundTarget, for weapon 0xD
    TINT m_iChargePoints;    // 0x14: 0xC
    TINT m_iPossessPoints;   // 0x18: 0xE
    TINT m_iTries;           // 0x1C: GetFreeDistanceAhead
    TFLOAT m_fTryStep;       // 0x20: GetFreeDistanceAhead
    TFLOAT m_fTryStart;      // 0x24
    TFLOAT m_fMaxChargeSpeed; // 0x28
    TFLOAT m_fMeleeWaitTime;  // 0x2C: AGhostSchedule::GetAttackWaitTime
    TFLOAT m_fChargeWaitTime; // 0x30
};

class AGhostAttackRanges {
public:
    AAttackRange m_oMelee;  // 0x0: weapon 0xD
    AAttackRange m_oCharge; // 0x14: weapon 0xC
};

// The ghosts' settings (the "Main" symbol of data/Enemies/GhostData.trb).
class AGhostData {
public:
    AGhostTuning *m_pTuning;       // 0x0
    AGhostAttackTuning *m_pAttack; // 0x4
    AGhostAttackRanges *m_pAttackRanges; // 0x8

    static AGhostData *ms_pSingleton;
};

// The file they come from and its name (game/AGhostData.cpp).
extern TTRB *g_pGhostDataTRB;
extern const TCHAR *g_szGhostDataFile;

#endif
