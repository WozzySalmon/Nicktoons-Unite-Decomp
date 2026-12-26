#ifndef GAME_ASYNDICATEGRUNTDATA_H
#define GAME_ASYNDICATEGRUNTDATA_H

#include "toshi/Defines.h"
#include "game/AAttackRange.h"

class TTRB;

// The health of each kind of grunt.
struct ASyndicateGruntHealth {
    TINT m_iGrunt;  // 0x0
    TINT m_iMelee;  // 0x4
    TINT m_iBomber; // 0x8
    TINT m_iW;      // 0xC: ASyndicateGruntW
};

// How far each kind sees (GetSightRange).
struct ASyndicateGruntSightRanges {
    TFLOAT m_fGrunt;  // 0x0
    TFLOAT m_fMelee;  // 0x4
    TFLOAT m_fBomber; // 0x8
};

// The time between two attacks, for each kind with weapon 7 (close) and 6 (far).
struct ASyndicateGruntWaitTimes {
    TFLOAT m_fGruntClose;  // 0x0
    TFLOAT m_fGruntFar;    // 0x4
    TFLOAT m_fMeleeClose;  // 0x8
    TFLOAT m_fMeleeFar;    // 0xC: 1.5, not read (the code takes m_fGruntFar)
    TFLOAT m_fBomberClose; // 0x10: 2.0, not read (the code takes m_fGruntClose)
    TFLOAT m_fBomberFar;   // 0x14
};

// The ranges of the same two weapons. Of the melee grunt's and the bomber's, the code only reads
// the longest distance for the close weapon and the shortest for the far one.
struct ASyndicateGruntRanges {
    AAttackRange m_oGruntClose;  // 0x0
    AAttackRange m_oGruntFar;    // 0x14
    AAttackRange m_oMeleeClose;  // 0x28
    AAttackRange m_oMeleeFar;    // 0x3C
    AAttackRange m_oBomberClose; // 0x50
    AAttackRange m_oBomberFar;   // 0x64
};

struct ASyndicateGruntTuning {
    TFLOAT m_fSpeed;             // 0x0
    TFLOAT m_fMoveSpeed;         // 0x4
    TFLOAT m_fMeleeRange;        // 0x8: also how far it steps back
    TFLOAT m_fHitCooldownGrunt;  // 0xC: StartHitCooldown
    TFLOAT m_fHitCooldownMelee;  // 0x10
    TFLOAT m_fHitCooldownBomber; // 0x14
};

struct ASyndicateGruntData {
    ASyndicateGruntHealth *m_pHealth;           // 0x0
    ASyndicateGruntSightRanges *m_pSightRanges; // 0x4
    ASyndicateGruntWaitTimes *m_pWaitTimes;     // 0x8: ASyndicateGruntSchedule::GetAttackWaitTime
    ASyndicateGruntRanges *m_pRanges;           // 0xC
    ASyndicateGruntTuning *m_pTuning;           // 0x10
};

extern ASyndicateGruntData *g_pGruntData;

// The file they come from and its name (game/ASyndicateGruntData.cpp).
extern TTRB *g_pGruntDataTRB;
extern const TCHAR *g_szGruntDataFile;

#endif
