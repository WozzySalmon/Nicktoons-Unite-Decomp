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

    // Plays sound a_iUnk at the entity's position, unless one of its
    // sounds is still playing (fn_7F08750C).
    void Unk7F08750C(TINT a_iUnk) __asm__("fn_7F08750C");
    // The timer ran out: maybe play the sound, then pick the next wait
    // (fn_7F0875C8).
    void Unk7F0875C8() __asm__("fn_7F0875C8");
    // A random check, false while a sequence runs (fn_7F087614).
    TBOOL Unk7F087614() __asm__("fn_7F087614");
    // A random wait between m_fUnk14 and m_fUnk18 (fn_7F087680).
    TFLOAT Unk7F087680() __asm__("fn_7F087680");
    // The sound-ended callback (fn_7F087738): forgets the playing sound.
    static void Unk7F087738(void *a_pUnk, TINT a_iUnk, void *a_pData) __asm__("fn_7F087738");

    ANTCharEntity *m_pUnk00; // 0x00: passed to the constructor
    TINT m_iUnk04;    // 0x04
    TINT m_iUnk08;    // 0x08
    TFLOAT m_fUnk0C;  // 0x0C
    TINT m_iUnk10;    // 0x10
    TFLOAT m_fUnk14;  // 0x14
    TFLOAT m_fUnk18;  // 0x18
};

#endif
