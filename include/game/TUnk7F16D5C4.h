#ifndef GAME_TUNK7F16D5C4_H
#define GAME_TUNK7F16D5C4_H

#include "toshi/Defines.h"

// Placeholder for the object that owns the projectile allocated by
// fn_7F16D5C4 (its unit is still the original's code). Only the member read
// by AProjectilePocketPoofer is here; its function keeps its address's name.
class TUnk7F16D5C4 {
public:
    TUINT8 m_aUnk0[0x20];  // 0x0..0x1F
    void *m_pUnk20;        // 0x20: passed to the entity search
};

#endif
