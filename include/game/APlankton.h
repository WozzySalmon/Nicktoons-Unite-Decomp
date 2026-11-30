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

    // APlanktonBehaviour's slot 14 calls these two state helpers; their
    // code is in game/Unk7F106104.cpp and reads the state at 0x428.
    TINT Unk7F107A98() __asm__("fn_7F107A98");
    TINT Unk7F1072A0() __asm__("fn_7F1072A0");

    TUINT8 m_aUnk410[0x18]; // 0x410..0x427
    TINT m_iUnk428;         // 0x428: 1 in slot 19's first case
    TUINT8 m_aUnk42C[0x8];  // 0x42C..0x433
    TINT m_iUnk434;         // 0x434: 1 in schedule 0xB5
    TUINT8 m_aUnk438[0x470 - 0x438]; // 0x438..0x46F
    // The behaviour's m_pUnk0C points 0x10 into APlankton: its reads at
    // m_pUnk0C+0x460/470/490/4B0 are these members at +0x470/480/4A0/4C0.
    TVector4 m_v470;      // 0x470
    TVector4 m_v480;      // 0x480
    TUINT8 m_aUnk490[0x4A0 - 0x490]; // 0x490..0x49F
    TVector4 m_v4A0;      // 0x4A0
    TUINT8 m_aUnk4B0[0x4C0 - 0x4B0]; // 0x4B0..0x4BF
    TVector4 m_v4C0;      // 0x4C0
};

#endif
