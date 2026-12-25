#ifndef GAME_ATIMMYBEHAVIOUR_H
#define GAME_ATIMMYBEHAVIOUR_H

#include "game/APlayerBehaviour.h"
#include "game/ANTCharEntity.h"

// Timmy's behaviour (0x1110 bytes). Its vtable is _vt.15ATimmyBehaviour;
// tools/vtdecl.py against APlayerBehaviour (_vt.16APlayerBehaviour) gives the two
// overrides below. The code is in src/game/ATimmyBehaviour.cpp.
class ATimmyBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    ATimmyBehaviour();
    virtual ~ATimmyBehaviour();

    virtual void OnScheduleFinished(TINT a_iSchedule, void *a_pFailed); // slot 12
    virtual TBOOL GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2); // slot 25
};

#endif
