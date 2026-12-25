#ifndef GAME_TUNK80197DE8_H
#define GAME_TUNK80197DE8_H

#include "toshi/Defines.h"

// The two task ids in .sdata2 that AEnemySchedule::SetKnockbackInterrupts registers as
// interrupts of every schedule.
struct AKnockbackInterrupts {
    TINT m_aiUnk[2];
};

extern const AKnockbackInterrupts lbl_80197DE8 __asm__("lbl_80197DE8");

#endif
