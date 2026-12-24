#ifndef GAME_ADOODLEBOBBEHAVIOUR_H
#define GAME_ADOODLEBOBBEHAVIOUR_H

#include "game/AAIBehaviour.h"

// The behaviour of DoodleBob (0xE0 bytes, aligned to 16, all of it in
// AAIBehaviour). Its vtable (0x8005AA88) overrides GetClass, the destructor,
// slot 14 and slot 33; the other slots are AAIBehaviour's. The declarations
// come from tools/vtdecl.py against lbl_800977B0. The code is in
// game/ADoodleBobBehaviour.cpp.
class ADoodleBobBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    ADoodleBobBehaviour();
    virtual ~ADoodleBobBehaviour();

    virtual void SelectSchedule(); // slot 14
    virtual TBOOL HandleTaskStart(TINT a_iArg1, TINT a_iArg2); // slot 33

    // A stripped member: its 0.0f constant stays in .rodata.
    TFLOAT UnkStripped() TSTRIPPED;
};

#endif
