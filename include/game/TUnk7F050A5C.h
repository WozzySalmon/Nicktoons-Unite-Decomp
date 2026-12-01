#ifndef GAME_TUNK7F050A5C_H
#define GAME_TUNK7F050A5C_H

#include "game/TUnk7F050818.h"

struct TUnk7F050A5C {
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TUnk7F050818 *m_pNodes; // 0x10
    TINT m_iCount;          // 0x14
    TUINT8 m_aPad18[4];     // 0x18
    TUINT8 m_iUnk1C;        // 0x1C
    TUINT8 m_iUnk1D;        // 0x1D
    TUINT8 m_iUnk1E;        // 0x1E
    TUINT8 m_iUnk1F;        // 0x1F
    TUINT8 m_iUnk20;        // 0x20
};

#endif
