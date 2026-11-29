#ifndef GAME_TUNK7F0DE3C8_H
#define GAME_TUNK7F0DE3C8_H

#include "game/ANTCharEntity.h"

// The entity this behaviour drives. Its own header is not written yet;
// this placeholder keeps the shared character entity's layout and adds the
// fields this unit reads beyond it. It has no vtable of its own.
class TUnk7F0DE3C8 : public ANTCharEntity {
public:
    TUnk7F0DE3C8();

    TUINT8 m_aUnk2E0[0x420 - 0x2E0]; // 0x2E0..0x41F
    TINT m_iUnk420;                  // 0x420
};

#endif
