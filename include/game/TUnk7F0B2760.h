#ifndef GAME_TUNK7F0B2760_H
#define GAME_TUNK7F0B2760_H

#include "game/ANTWorldEntity.h"
#include "game/ATeleportBlocker.h"

// The inline predicate emitted after this unit's static initialiser. It is
// called with a search state (the flags at 0x8/0xC) and an entity, and tests
// whether a teleport blocker prevents the search. Its name is its address.
class TUnk7F0B2760 {
public:
    TBOOL Unk7F0B2760(ANTWorldEntity *a_pEntity);

    TINT m_iUnk00;  // 0x0
    TBOOL m_bUnk04; // 0x4
    TINT m_iUnk08;  // 0x8
    TINT m_iUnk0C;  // 0xC
};


#endif
