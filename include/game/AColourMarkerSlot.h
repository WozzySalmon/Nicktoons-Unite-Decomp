#ifndef GAME_ACOLOURMARKERSLOT_H
#define GAME_ACOLOURMARKERSLOT_H

// Kept out of AColourMarkers.h: that header has #pragma interface, which
// would write this inline constructor out of line in game/AColourMarkers.cpp.

#include "toshi/Defines.h"

class AParticle;
class ANTWorldEntity;

// One of AColourMarkers's four slots.
struct AColourMarkerSlot {
    ANTWorldEntity *m_pEntity; // 0x0: the entity the particle follows (TNULL when free)
    AParticle *m_pParticle;    // 0x4

    AColourMarkerSlot() {}
};

#endif
