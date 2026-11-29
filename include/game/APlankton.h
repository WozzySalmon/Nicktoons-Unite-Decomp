#ifndef GAME_APLANKTON_H
#define GAME_APLANKTON_H

#include "game/AEnemyBoss.h"

// Placeholder for the plankton boss (0x770 bytes), whose unit is
// game/Unk7F106104.cpp and whose TClass parent is AEnemyBoss. Only the
// members APlanktonSchedule's overrides read are declared here.
class APlankton : public AEnemyBoss {
public:
    static TClass ms_oClass;

    APlankton(const TPString8 &a_rName) __asm__("fn_7F10619C");

    TUINT8 m_aUnk410[0x8]; // 0x410..0x417
    TINT m_iUnk418;        // 0x418: 1 in slot 19's first case
    TUINT8 m_aUnk41C[0x8]; // 0x41C..0x423
    TINT m_iUnk424;        // 0x424: 1 in schedule 0xB5
};

#endif
