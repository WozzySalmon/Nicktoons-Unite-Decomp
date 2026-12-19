#ifndef GAME_TUNK7F1DF694SLOT_H
#define GAME_TUNK7F1DF694SLOT_H

// Kept out of TUnk7F1DF694.h: that header has #pragma interface, which
// would write this inline constructor out of line in game/Unk7F1DF694.cpp.

#include "toshi/Defines.h"

class AParticle;
class ANTWorldEntity;

// One of TUnk7F1DF694's four slots.
struct TUnk7F1DF694Slot {
    ANTWorldEntity *m_pEntity; // 0x0: the entity the particle follows (TNULL when free)
    AParticle *m_pParticle;    // 0x4

    TUnk7F1DF694Slot() {}
};

#endif
