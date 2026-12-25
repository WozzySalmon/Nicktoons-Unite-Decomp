#ifndef GAME_ADANNYBEHAVIOUR_H
#define GAME_ADANNYBEHAVIOUR_H

#include "game/APlayerBehaviour.h"

// Danny's behaviour (0x1110 bytes, alignment 16). Its vtable is
// _vt.15ADannyBehaviour; tools/vtdiff.py against APlayerBehaviour
// (_vt.16APlayerBehaviour) gives the three overrides below. The slot names come from
// APlayerBehaviour.h; the code is in src/game/ADannyBehaviour.cpp.
class ADannyBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    ADannyBehaviour();
    virtual ~ADannyBehaviour();

    virtual void OnScheduleFinished(TINT a_iSchedule, void *a_pFailed); // slot 12
    virtual T2GenericDList::Node *FindBestEnemy(); // slot 22
    virtual TBOOL GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2); // slot 25
};

#endif
