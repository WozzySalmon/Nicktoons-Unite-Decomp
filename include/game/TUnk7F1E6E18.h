#ifndef GAME_TUNK7F1E6E18_H
#define GAME_TUNK7F1E6E18_H

// Placeholder for the small effect object whose constructor is fn_7F1E6E18
// (in game/Unk7F1E69A4.cpp, still the original's code). It has a pooled name,
// an integer, two floats and a vtable pointer at 0x50. Only the members and
// functions the air-blast grenade's unit uses are declared here.
#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The effect's vtable (six words), so that taking its address emits lis/addi.
struct TUnk7F1E6E18VTable { void *m_apSlots[6]; };

class TUnk7F1E6E18 {
public:
    TUnk7F1E6E18(const TPString8 &a_rName, TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F1E6E18");
    // Copies 0x30 bytes of the matrix into +0x10 and updates the timer.
    void Unk7F1E6E70(const TMatrix44 &a_rMatrix) __asm__("fn_7F1E6E70");
    void Unk7F1E7084(TFLOAT a_fUnk) __asm__("fn_7F1E7084");
    void Unk7F1E70D4() __asm__("fn_7F1E70D4");

    // The constructor stores a TPString8's pooled pointer here; this unit
    // only needs to release it, so it is a pointer and not an owning member.
    TPooledString8 *m_pUnk00; // 0x0: the pooled name of the effect
    TINT m_iUnk4;             // 0x4: passed by the owner
    TFLOAT m_fUnk8;           // 0x8
    TFLOAT m_fUnkC;           // 0xC: the effect's timer
    TUINT8 m_aUnk10[0x40];    // 0x10..0x4F
    void *m_pUnk50;        // 0x50: its vtable, lbl_8009C0A8
    TUINT8 m_aUnk54[0x4];  // 0x54..0x57
};

#endif
