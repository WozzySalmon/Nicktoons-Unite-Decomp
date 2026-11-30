#ifndef GAME_TUNK7F0873E0_H
#define GAME_TUNK7F0873E0_H

#include "toshi/Defines.h"

class ANTCharEntity;

// The 0x20-byte object allocated by AEnemyBoss (constructor fn_7F0873E0,
// vtable lbl_80055760). Its vtable pointer is at 0x1C, after the data the
// constructor writes, and it has a destructor and a float setter in slots
// 1 and 2. The other two functions are non-virtual. Only calls to them
// are needed here; their code stays in another unit.
class TUnk7F0873E0 {
public:
    TUnk7F0873E0(ANTCharEntity *a_pEntity) __asm__("fn_7F0873E0");
    virtual ~TUnk7F0873E0();

    virtual void Unk7F087464(TFLOAT a_fUnk) __asm__("fn_7F087464");

    // The second argument goes to TRandom::GetInt (r5).
    void Unk7F0874B4(TINT a_iUnk, TINT a_iRange) __asm__("fn_7F0874B4");
    void Unk7F087758(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F087758");

    ANTCharEntity *m_pUnk00; // 0x00: passed to the constructor
    TINT m_iUnk04;    // 0x04
    TINT m_iUnk08;    // 0x08
    TFLOAT m_fUnk0C;  // 0x0C
    TINT m_iUnk10;    // 0x10
    TFLOAT m_fUnk14;  // 0x14
    TFLOAT m_fUnk18;  // 0x18
};

#endif
