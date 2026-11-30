#ifndef GAME_APHASESOLDIER_H
#define GAME_APHASESOLDIER_H

#include "game/AEnemy.h"

// Placeholder for the phase soldier itself (its unit is
// game/Unk7F0EB920.cpp, not decompiled yet). AEnemySchedule points at the
// enemy's AEnemy subobject plus 0x10; the code here only reads its state word
// at 0x408 and sets it through fn_7F0EC950.
class APhaseSoldier : public AEnemy {
public:
    APhaseSoldier() __asm__("fn_7F0EB920");
    void Unk7F0EC950(TINT a_iState) __asm__("fn_7F0EC950");

    TUINT8 m_aUnk400[0x8]; // 0x400..0x407
    TINT m_iUnk408;        // 0x408: the phase soldier's movement state
    TUINT8 m_aUnk40C[0x560 - 0x40C]; // 0x40C..0x55F
    TINT m_iUnk560;        // 0x560: tested by the behaviour's slot 14
};

#endif
