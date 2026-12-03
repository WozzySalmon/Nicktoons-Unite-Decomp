#ifndef GAME_TUNK7F1E6E18_H
#define GAME_TUNK7F1E6E18_H

// A small burst effect with a pooled name, a particle count, a delay and a
// transform (0x54 bytes; its code is in game/Unk7F1E6E18.cpp). Its virtual
// destructor is inline, yet the original has one copy of it and the vtable
// (lbl_8009C0A8) in that unit: #pragma interface, as in T2GlobalAllocator.h.
#pragma interface

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class TUnk7F1E6E18 {
public:
    TUnk7F1E6E18(const TPString8 &a_rName, TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F1E6E18");
    virtual ~TUnk7F1E6E18() {}

    // Copies the matrix to +0x10 and starts the delay (or bursts at once
    // when the delay is 0).
    void Unk7F1E6E70(const TMatrix44 &a_rMatrix) __asm__("fn_7F1E6E70");
    // Starts the burst: a particle effect at the matrix's position.
    void Unk7F1E6F14() __asm__("fn_7F1E6F14");
    void Unk7F1E7084(TFLOAT a_fDeltaTime) __asm__("fn_7F1E7084");
    void Unk7F1E70D4() __asm__("fn_7F1E70D4");

    TPString8 m_strUnk00;     // 0x0: the pooled name of the effect
    TINT m_iUnk4;             // 0x4: the number of particles
    TFLOAT m_fUnk8;           // 0x8: the delay
    TFLOAT m_fUnkC;           // 0xC: the time left (-1: not started)
    TMatrix44 m_oUnk10;       // 0x10..0x4F
};

#endif
