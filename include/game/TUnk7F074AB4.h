#ifndef GAME_TUNK7F074AB4_H
#define GAME_TUNK7F074AB4_H

#include "game/AMotorComponent.h"

// The motor component constructed by fn_7F074AB4 and stored in world
// entities at 0x9C. Its own unit is still the original's code; the word at
// 0x24 receives a collision mask from APropPlayerTeleport.
class TUnk7F074AB4 : public AMotorComponent {
public:
    TUINT8 m_aUnk18[0xC]; // 0x18..0x23
    TINT m_iUnk24;        // 0x24
};

#endif
