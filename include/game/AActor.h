#ifndef GAME_AACTOR_H
#define GAME_AACTOR_H

#include "game/ANTWorldEntityAnimated.h"

// Placeholder for AActor (0x170 bytes, align 16), whose unit
// game/Unk7F19D478.cpp is still a stub. Its constructor calls
// ANTWorldEntityAnimated's (fn_7F084BA4) and constructs a TGenericListener
// at 0x150; the vtable entries it changes are given here.
class AActor : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    AActor() __asm__("fn_7F19D510");
    virtual ~AActor(); // slot 1: fn_7F19D568

    virtual void Unk6(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F19D5C4");  // slot 6
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F19DC48"); // slot 11

    TUINT8 m_aUnk150[0x20]; // 0x150: TGenericListener
};

#endif
