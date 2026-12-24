#ifndef GAME_TUNK80197DE8_H
#define GAME_TUNK80197DE8_H

#include "toshi/Defines.h"

// The two task ids in .sdata2 that AEnemySchedule::SetKnockbackInterrupts registers as
// interrupts of every schedule.
struct TUnk7F0C591CInterrupts {
    TINT m_aiUnk[2];
};

extern const TUnk7F0C591CInterrupts lbl_80197DE8 __asm__("lbl_80197DE8");

#endif
