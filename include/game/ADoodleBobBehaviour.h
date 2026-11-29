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

    virtual void Unk7F1B7760() __asm__("fn_7F0AEF40"); // slot 14
    virtual TBOOL Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F0AEF94"); // slot 33

    // A stripped member: its 0.0f constant stays in .rodata.
    TFLOAT UnkStripped() TSTRIPPED;
};

#endif
