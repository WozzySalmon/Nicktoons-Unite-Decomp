#ifndef GAME_TUNK7F1E50DC_H
#define GAME_TUNK7F1E50DC_H

#include "toshi/Defines.h"

// fn_7F1E50DC writes only 0x18..0x34 of its object (the keyframe table,
// count and current value); its two copies in fn_7F1E8A5C are 0x34 apart.
class TUnk7F1E50DC {
public:
    TUnk7F1E50DC(TFLOAT a_fUnk0, TFLOAT a_fUnk4) __asm__("fn_7F1E50DC");
    void Unk7F1E5128(TFLOAT a_fUnk0, TFLOAT a_fUnk4) __asm__("fn_7F1E5128");
    void Unk7F1E51A8() __asm__("fn_7F1E51A8");
    void Unk7F1E51C4(TFLOAT a_fDelta) __asm__("fn_7F1E51C4");

    TUINT8 m_aUnk00[0x18];  // 0x00..0x17
    TINT m_iUnk18;          // 0x18: keyframe count (fn_7F1E51C4)
    TFLOAT m_fUnk1C;        // 0x1C
    TFLOAT m_fUnk20;        // 0x20
    TFLOAT m_fUnk24;        // 0x24: the colour's first two components
    TFLOAT m_fUnk28;        // 0x28
    TINT m_iUnk2C;          // 0x2C: current keyframe (fn_7F1E51C4)
    void *m_pUnk30;         // 0x30: a table reset to lbl_8009BD48
}; // 0x34

#endif
