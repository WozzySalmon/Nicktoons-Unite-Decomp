#ifndef GAME_ABOBBEHAVIOUR_H
#define GAME_ABOBBEHAVIOUR_H

#include "game/APlayerBehaviour.h"
#include "game/ANTCharEntity.h"

// Bob's behaviour (0x1110 bytes). Its vtable is _vt.13ABobBehaviour;
// tools/vtdiff.py against APlayerBehaviour (_vt.16APlayerBehaviour) gives the two
// overrides below. The code is in src/game/ABobBehaviour.cpp.
class ABobBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    ABobBehaviour();
    virtual ~ABobBehaviour();

    virtual void OnScheduleFinished(TINT a_iSchedule, void *a_pFailed); // slot 12
    virtual TBOOL GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2); // slot 25
};

#endif
