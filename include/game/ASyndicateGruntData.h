#ifndef GAME_ASYNDICATEGRUNTDATA_H
#define GAME_ASYNDICATEGRUNTDATA_H

#include "toshi/Defines.h"

class TTRB;

// What the grunt units show of the object pointed to by g_pGruntData:
// the melee grunts read +4, the bombers +8.
struct ASyndicateGruntHealth {
    TINT m_iUnk0;    // 0x0: copied to the grunt's 0x190
    TINT m_iUnk4; // read by ASyndicateGruntMelee's constructor
    TINT m_iUnk8; // read by ASyndicateGruntBomber's constructor
    TINT m_iUnkC; // read by ASyndicateGruntW's constructor
};

struct ASyndicateGruntRanges {
    TFLOAT m_fUnk0; // read by ASyndicateGruntBehaviour's slot 60/41
    TFLOAT m_fUnk4; // read by ASyndicateGruntMelee::GetAttackMemoryTime
    TFLOAT m_fUnk8; // read by ASyndicateGruntBomber::GetAttackMemoryTime
    TUINT8 m_aUnkC[4];      // 0xC
    TFLOAT m_fUnk10;        // 0x10
    TFLOAT m_fUnk14;        // 0x14
    TFLOAT m_fUnk18;        // 0x18
    TFLOAT m_fUnk1C;        // 0x1C
    TFLOAT m_fUnk20;        // 0x20
    TUINT8 m_aUnk24[0x14];  // 0x24..0x37
    TFLOAT m_fUnk38;        // 0x38
    TUINT8 m_aUnk3C[0xC];   // 0x3C..0x47
    TFLOAT m_fUnk48;        // 0x48
    TUINT8 m_aUnk4C[0x14];  // 0x4C..0x5F
    TFLOAT m_fUnk60;        // 0x60
    TUINT8 m_aUnk64[0xC];   // 0x64..0x6F
    TFLOAT m_fUnk70;        // 0x70
};

// The grunt schedule's slot 19 reads four floats from the object at +8.
struct ASyndicateGruntTimes {
    TFLOAT m_fUnk0;
    TFLOAT m_fUnk4;
    TFLOAT m_fUnk8;
    TFLOAT m_fHitCooldown;  // 0xC: grunt slot 121
    TFLOAT m_fUnk10; // 0x10
    TFLOAT m_fUnk14; // 0x14
};

struct ASyndicateGruntData {
    ASyndicateGruntHealth *m_pUnk0;
    ASyndicateGruntRanges *m_pMemory;
    ASyndicateGruntTimes *m_pWaitTimes; // ASyndicateGruntSchedule::GetAttackWaitTime
    ASyndicateGruntRanges *m_pRanges; // ASyndicateGruntSchedule::UpdateTask
    ASyndicateGruntTimes *m_pAttack; // ASyndicateGruntSchedule::IsEnemyInMeleeRange
};

extern ASyndicateGruntData *g_pGruntData;

// The file they come from and its name (game/ASyndicateGruntData.cpp).
extern TTRB *g_pGruntDataTRB;
extern const TCHAR *g_szGruntDataFile;

#endif
