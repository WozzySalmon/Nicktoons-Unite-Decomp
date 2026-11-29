#ifndef GAME_AICECUBE_H
#define GAME_AICECUBE_H

#include "game/ANTWorldEntityStaticMesh.h"

// Its own unit is still the original's code. Only the class object is needed
// here: AProjectileAirBlastGrenade tests search results against it with IsA.
class AIceCube : public ANTWorldEntityStaticMesh {
    TDECLARE_CLASS();

public:
    TUINT8 m_aUnk100[0x250 - 0x100]; // 0x100..0x24F
};

#endif
