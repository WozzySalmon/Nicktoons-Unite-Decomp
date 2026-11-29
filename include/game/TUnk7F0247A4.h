#ifndef GAME_TUNK7F0247A4_H
#define GAME_TUNK7F0247A4_H

#include "toshi/Defines.h"

// The object AAnimatableObject builds at +0x18; its constructor is
// fn_7F0247A4. It starts as a list root whose first word points at itself.
// Only the method game/APropDoorToggle.cpp calls is declared here.
class TUnk7F0247A4 {
public:
    TBOOL Unk7F024BC8() __asm__("fn_7F024BC8");

    TUINT8 m_aUnk00[0x24]; // 0x00..0x23: fn_7F0247A4 writes through 0x20
};

#endif
