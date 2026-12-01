#ifndef GAME_AFLEABOTBOSS_H
#define GAME_AFLEABOTBOSS_H

#include "game/AEnemyBoss.h"

// Placeholder for AFleabotBoss (0x5B0 bytes, parent AEnemyBoss) for the
// schedule unit, which only reads the flag at 0x418. The rest of the class
// is in game/Unk7F0FEC20.cpp (still a stub).
class AFleabotBoss : public AEnemyBoss {
public:
    static TClass ms_oClass; // registered in the stub for AFleabotBoss

public:
    AFleabotBoss(const TPString8 &a_rName) __asm__("fn_7F0FECB8");

    // The behaviour reads the boss's action at 0x410 (1, 2, 3, 4 or 6).
    TINT m_iUnk410;      // 0x410
    TUINT8 m_aUnk414[4]; // 0x414..0x417
    TINT m_iUnk418;      // 0x418
    TUINT8 m_aUnk41C[0x5B0 - 0x41C]; // 0x41C..0x5AF
};

#endif
