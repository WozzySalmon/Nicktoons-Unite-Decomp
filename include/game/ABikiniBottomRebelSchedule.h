#ifndef GAME_ABIKINIBOTTOMREBELSCHEDULE_H
#define GAME_ABIKINIBOTTOMREBELSCHEDULE_H

#include "game/AAISchedule.h"

// The original's task table starts at an 8-byte boundary. GCC only aligns
// a pair of (int, float) to 4, so the table's element is a union that keeps
// the same eight bytes and the observed alignment.
union TUnk7F1C2378PairAligned {
    TUnk7F1C2378Pair m_oPair;
    double m_dAlignment;
};

// A Bikini Bottom rebel's schedule (0x40 bytes, no data of its own). It
// registers the "BikiniBottomRebel_Salute" schedule (id 0x7B) with two tasks
// and allows schedules 0 and 1 (id 0x7B) to interrupt it. Slots 11, 16 and 17
// change the parent's handling of the salute schedule. The code is in
// src/game/ABikiniBottomRebelSchedule.cpp.

class ABikiniBottomRebelSchedule : public AAISchedule {
    TDECLARE_CLASS();

public:
    virtual ~ABikiniBottomRebelSchedule();

    ABikiniBottomRebelSchedule();

    virtual void *GetScheduleData(TINT a_iUnk); // slot 11
    virtual TBOOL StartTask(TINT a_iUnk); // slot 16
    virtual void UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime); // slot 17
};

#endif
