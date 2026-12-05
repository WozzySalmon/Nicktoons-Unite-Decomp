#ifndef GAME_TUNK7F16D5C4_H
#define GAME_TUNK7F16D5C4_H

#include "toshi/Defines.h"

// Placeholder for the object that owns a projectile handed out by the
// projectile manager (TUnk80195C20::Unk7F16D5C4). Only the members read by
// the projectiles are here.
class ANTWorldEntity;
class TUnk7F16D5C4 {
public:
    TUINT8 m_aUnk0[0x18];     // 0x0..0x17
    ANTWorldEntity *m_pUnk18; // 0x18: the owner entity AProjectileCrockerSeekerMissile passes to slot 33
    TUINT8 m_aUnk1C[0x4];     // 0x1C
    void *m_pUnk20;           // 0x20: passed to the entity search
};

#endif
