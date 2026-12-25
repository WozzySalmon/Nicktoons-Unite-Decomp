#ifndef GAME_AWALKERVIEW_H
#define GAME_AWALKERVIEW_H

#include "game/ANTWorldEntity.h"
#include "game/AAIBehaviour.h"

// The walking boss entity as its behaviour sees it: an ANTWorldEntity with
// the behaviour pointer at 0xB0 and the fields the behaviour reads at
// 0x864, 0xA5C and 0xAB8. The class name is the address of the behaviour's
// slot-14 override, which reads all four; the entity's own unit is still
// the original's code.
class AWalkerView : public ANTWorldEntity {
public:
    TUINT8 m_aUnkD0[0x864 - 0xD0];   // 0xD0..0x863
    TINT m_iChainState;                  // 0x864
    TUINT8 m_aUnk868[0xA5C - 0x868]; // 0x868..0xA5B
    TINT m_iHitCount;                  // 0xA5C: compared as an integer
    TUINT8 m_aUnkA60[0xAB8 - 0xA60]; // 0xA60..0xAB7
    TINT m_iPhase;                  // 0xAB8: the task selector

    // The behaviour's slot 21 tests 0x864 as a bool (a materialised 1/0).
    TBOOL HasChains() const { return m_iChainState != 0; }
};

#endif
