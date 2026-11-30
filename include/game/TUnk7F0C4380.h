#ifndef GAME_TUNK7F0C4380_H
#define GAME_TUNK7F0C4380_H

#include "game/ANTCharEntity.h"
#include "game/TUnk7F13ED24.h"

class APropShakable;

#include "toshi/TPString8.h"

// The entity fn_7F0C4380 spawns, and the one fn_7F14AA28 picks from the
// players. Its virtual slots are the real ones of ANTCharEntity (main's
// headers); this class only adds the fields APropShakable reads after 0x2E0.
class TUnk7F0C4380 : public ANTCharEntity {
public:
    TUnk7F0C4380(const TPString8 &a_rName) : ANTCharEntity(a_rName) {}
    TUINT8 m_aUnk2E0[0x2F0 - 0x2E0]; // 0x2E0..0x2EF
    TUnk7F13ED24 m_oUnk2F0;          // 0x2F0
    TUINT8 m_aUnk2F8[0x3D4 - 0x2F8]; // 0x2F8..0x3D3
    TINT m_iUnk3D4;                  // 0x3D4
    TUINT8 m_aUnk3D8[0x400 - 0x3D8]; // 0x3D8..0x3FF
    APropShakable *m_pUnk400;        // 0x400
};

#endif
