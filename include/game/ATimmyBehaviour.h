#ifndef GAME_ATIMMYBEHAVIOUR_H
#define GAME_ATIMMYBEHAVIOUR_H

#include "game/APlayerBehaviour.h"
#include "game/ANTCharEntity.h"

// Timmy's behaviour (0x1110 bytes). Its vtable is _vt.15ATimmyBehaviour;
// tools/vtdecl.py against APlayerBehaviour (lbl_8005B150) gives the two
// overrides below. The code is in src/game/ATimmyBehaviour.cpp.
class ATimmyBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    ATimmyBehaviour();
    virtual ~ATimmyBehaviour();

    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F0B5E60"); // slot 12
    virtual TBOOL Unk7F1B7F64(TFLOAT *a_pf1, TFLOAT *a_pf2) __asm__("fn_7F0B5F60"); // slot 25
};

#endif
