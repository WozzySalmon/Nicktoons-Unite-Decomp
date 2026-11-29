#ifndef GAME_TUNK7F1B4744_H
#define GAME_TUNK7F1B4744_H

#include "toshi/TVector4.h"

// An element of the nearby-object vector: a byte of flags at +0xC.
class TUnk7F15A3D4 {
public:
    TUINT8 m_aUnk00[0xC]; // 0x0..0xB
    TUINT8 m_uFlags0C;    // 0xC
};

// The vector of pointers held by a steering node at +0x20.
class TUnk7F0B4748Vector {
public:
    TUINT8 m_aUnk00[0x8];        // 0x0..0x7
    TINT m_iNumElements;         // 0x8
    TUINT8 m_aUnk0C[0x4];        // 0xC..0xF
    TUnk7F15A3D4 **m_pElements;  // 0x10
};

// The 0x40-byte node fn_7F1B4744 builds for the network/steering manager.
// Its own unit (game/Unk7F1B4744.cpp, AAISteer) is not decompiled here; only
// the fields APropSeesaw and APropAnemone use are declared.
class TUnk7F1B4744 {
public:
    TUINT8 m_aUnk00[0x10];        // 0x00..0x0F
    TVector4 m_vUnk10;            // 0x10: the node's position/speed
    TUnk7F0B4748Vector m_oVector20; // 0x20..0x33
    TUINT8 m_aUnk34[0x4];         // 0x34..0x37
    TUINT16 m_uFlags38;           // 0x38
    TUINT8 m_uc3A;                // 0x3A
    TUINT8 m_aUnk3B;              // 0x3B
    TUINT16 m_uFlags3C;           // 0x3C
    TUINT8 m_aUnk3E[0x2];         // 0x3E..0x3F
};

#endif
