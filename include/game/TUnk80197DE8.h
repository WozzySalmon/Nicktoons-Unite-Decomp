#ifndef GAME_TUNK80197DE8_H
#define GAME_TUNK80197DE8_H

#include "toshi/Defines.h"

// The two task ids in .sdata2 that AEnemySchedule::SetKnockbackInterrupts registers as
// interrupts of every schedule.
struct AKnockbackInterrupts {
    TINT m_aiUnk[2];
};

extern const AKnockbackInterrupts g_oKnockbackInterrupts __asm__("g_oKnockbackInterrupts");

#endif
