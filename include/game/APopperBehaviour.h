#ifndef GAME_APOPPERBEHAVIOUR_H
#define GAME_APOPPERBEHAVIOUR_H

class TClass;

#include "game/AEnemyBehaviour.h"

// The popper enemy's AI behaviour (0x130 bytes). Slot 14 compares the target's
// direction and distance with the tables at lbl_80195B70, then starts one of
// APopperSchedule's schedules 0x6C-0x6E. The code is in
// src/game/APopperBehaviour.cpp.
class APopper {
public:
    static TClass ms_oClass; // registered in that enemy's stub
};

class APopperBehaviour : public AEnemyBehaviour {
    TDECLARE_CLASS();

public:
    APopperBehaviour();
    virtual ~APopperBehaviour();

    virtual void Unk9(TFLOAT a_fDeltaTime); // slot 9
    virtual void Unk7F1B7740(TINT a_iUnk, void *a_pUnk); // slot 12
    virtual void Unk7F1B7760(); // slot 14
    virtual TFLOAT Unk7F1B9C14(); // slot 29
    virtual TBOOL Unk7F0C227C(TFLOAT *a_pf1, TFLOAT *a_pf2, TFLOAT *a_pf3, TINT a_iUnk); // slot 60

    // Stand-in for a function the original linker removed: its -1.0f is in
    // this unit's .rodata after the slot-60 constants.
    TFLOAT UnkStripped() TSTRIPPED;

    TFLOAT m_fUnk120; // 0x120
    TUINT8 m_aUnk124[0xC]; // 0x124..0x12F
};

#endif
