#ifndef GAME_AMINIFLEABOT_H
#define GAME_AMINIFLEABOT_H

#include "game/AEnemy.h"

// Placeholder for the mini fleabot enemy (0x510 bytes, TClass parent AEnemy;
// its unit, game/Unk7F0FAB60.cpp, is still the original's code). Only what
// AMiniFleabotSchedule uses is declared; its functions keep their addresses'
// names.
class AMiniFleabot : public AEnemy {
public:
    static TClass ms_oClass;

    // Declared only, as in AGoddardISD.h (the schedule never constructs one).
    AMiniFleabot();

    // Clears the word at 0x478 when it is set (AMiniFleabotSchedule's slot 14,
    // for id 0x63).
    void Unk7F0FBA10() __asm__("fn_7F0FBA10");

    TINT m_iUnk400; // 0x400
    TINT m_iUnk404; // 0x404: set to 1 by AMiniFleabotBehaviour's slot 57
};

#endif
