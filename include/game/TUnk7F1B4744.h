#ifndef GAME_TUNK7F1B4744_H
#define GAME_TUNK7F1B4744_H

#include "toshi/TVector4.h"

// The 0x40-byte node fn_7F1B4744 builds for the network/steering manager.
// Its own unit (game/Unk7F1B4744.cpp, AAISteer) is not decompiled here; only
// the fields APropSeesaw's nodes use are declared.
class TUnk7F1B4744 {
public:
    TUINT8 m_aUnk00[0x10];   // 0x00..0x0F
    TVector4 m_vUnk10;       // 0x10: the node's position/speed
    TUINT8 m_aUnk20[0x18];   // 0x20..0x37
    TUINT16 m_uFlags38;      // 0x38
    TUINT8 m_uc3A;           // 0x3A
    TUINT8 m_aUnk3B;         // 0x3B
    TUINT16 m_uFlags3C;      // 0x3C
    TUINT8 m_aUnk3E[0x2];    // 0x3E..0x3F
};

#endif
