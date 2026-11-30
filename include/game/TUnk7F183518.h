#ifndef GAME_TUNK7F183518_H
#define GAME_TUNK7F183518_H

#include "toshi/Defines.h"

// The object the freeze-ray projectile receives through its setter
// fn_7F183518 and hands to the projectile it fires. Only the word at 0x20,
// passed to the collision trace, is read here.
class TUnk7F183518 {
public:
    TUINT8 m_aUnk00[0x20]; // 0x0..0x1F
    void *m_pUnk20;         // 0x20
};

#endif
