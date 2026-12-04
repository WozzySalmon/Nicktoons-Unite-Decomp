#ifndef GAME_AJIMMYBEHAVIOUR_H
#define GAME_AJIMMYBEHAVIOUR_H

#include "game/APlayerBehaviour.h"

// Jimmy's behaviour (0x1110 bytes, aligned to 16), in
// src/game/AJimmyBehaviour.cpp. Its vtable is _vt.15AJimmyBehaviour;
// tools/vtdecl.py against APlayerBehaviour (lbl_8005B150) gives the four
// overrides below. The names are those of the parent's slots (AAIBehaviour.h
// and APlayerBehaviour.h); the new members are named by offset.
class AJimmyBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    AJimmyBehaviour();
    virtual ~AJimmyBehaviour();

    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk); // slot 12
    virtual TBOOL Unk7F1B7F64(TFLOAT *a_pf1, TFLOAT *a_pf2); // slot 25
    virtual TBOOL Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2); // slot 33
    virtual TBOOL Unk7F1B9C28(TINT a_iSchedule, TINT a_iTask, TBOOL a_bFailed); // slot 34
};

#endif
