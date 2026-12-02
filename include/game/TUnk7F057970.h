#ifndef GAME_TUNK7F057970_H
#define GAME_TUNK7F057970_H

#include "toshi/Defines.h"

// The 0x1B0-byte object the render manager (TUnk7F055728) owns at 0x4C;
// vtable at 0x1A8. Its constructor is fn_7F057970 (game/Unk7F055728.cpp).
class TUnk7F057970 {
public:
    TUnk7F057970() __asm__("fn_7F057970");
    void Unk7F0592D4(TFLOAT a_fDeltaTime) __asm__("fn_7F0592D4");
    void Init(TINT a_iUnk) __asm__("fn_7F057E34");

    TUINT8 m_aUnk00[0x1A0];
    double m_dUnk1A0; // 0x1A0 (makes the object 8-aligned: 0x1B0 bytes)
    virtual ~TUnk7F057970();
};

#endif
