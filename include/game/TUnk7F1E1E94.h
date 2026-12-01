#ifndef GAME_TUNK7F1E1E94_H
#define GAME_TUNK7F1E1E94_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"

// A small effect state (0x28 bytes) built by fn_7F1E1E94: a counted effect at
// 0, a matrix at 0x10, an integer at 0x20 and a float at 0x24. Its unit,
// game/Unk7F1E0AA8.cpp, is still the original's code. Only the members and
// functions AAbilityPod's unit uses are declared here.
class TUnk7F1E1E94 {
public:
    TUnk7F1E1E94() __asm__("fn_7F1E1E94");

    void Unk7F1E1FB8() __asm__("fn_7F1E1FB8");
    void Unk7F1E1EE8(TINT a_iMode) __asm__("fn_7F1E1EE8");
    void Unk7F1E1F28(TFLOAT a_fUnk) __asm__("fn_7F1E1F28");
    void Unk7F1E1F4C(TINT a_iUnk) __asm__("fn_7F1E1F4C");
    void Unk7F1E1F70(TVector4 &a_rVec) __asm__("fn_7F1E1F70");
    void Unk7F1E201C() __asm__("fn_7F1E201C");

    void *m_pUnk00;    // 0x0: the effect object
    TINT m_iUnk04;     // 0x4: the effect's id
    TUINT8 m_aUnk08[0x8]; // 0x8..0xF
    TUINT8 m_aUnk10[0x10]; // 0x10..0x1F: the first four words of a matrix
    TINT m_iUnk20;     // 0x20
    TFLOAT m_fUnk24;   // 0x24
};

#endif
