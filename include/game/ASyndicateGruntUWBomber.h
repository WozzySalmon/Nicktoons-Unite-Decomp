#ifndef GAME_ASYNDICATEGRUNTUWBOMBER_H
#define GAME_ASYNDICATEGRUNTUWBOMBER_H

#include "game/ASyndicateGruntW.h"

// The "bomber" grunt. Its class object is 0x440 bytes, like its parent's.
// The vtable at 0x24 has the entity chain's slots; the one at 0x28 is
// TObject's. This class overrides slot 1 in all three, slot 145 (which
// returns 5) and slot 179 (which reads a float through the shared global).
// The inline definitions are after the destructor, in the original's
// emission order after the static initialiser.
class ASyndicateGruntUWBomber : public ASyndicateGruntW {
public:

    TDECLARE_CLASS();

public:
    ASyndicateGruntUWBomber();
    virtual ~ASyndicateGruntUWBomber();
    virtual TINT GetEnemyType();
    virtual TFLOAT GetAttackMemoryTime();
};

inline ASyndicateGruntUWBomber::~ASyndicateGruntUWBomber() {}

inline TINT ASyndicateGruntUWBomber::GetEnemyType() { return 5; }

inline TFLOAT ASyndicateGruntUWBomber::GetAttackMemoryTime()
{
    return g_pGruntData->m_pSightRanges->m_fBomber;
}

#endif
