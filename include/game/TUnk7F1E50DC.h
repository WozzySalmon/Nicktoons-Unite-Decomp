#ifndef GAME_TUNK7F1E50DC_H
#define GAME_TUNK7F1E50DC_H

#include "toshi/Defines.h"

// The object constructed by fn_7F1E50DC (its unit is still the original's
// code), 0x44 bytes. It sits after the two keyframed values in
// AProjectileAirBlastVortex. Only the functions projectiles call are named
// here, so they keep their addresses' names.
class TUnk7F1E50DC {
public:
    TUnk7F1E50DC(TFLOAT a_fUnk0, TFLOAT a_fUnk4) __asm__("fn_7F1E50DC");
    void Unk7F1E5128(TFLOAT a_fUnk0, TFLOAT a_fUnk4) __asm__("fn_7F1E5128");
    void Unk7F1E51A8() __asm__("fn_7F1E51A8");
    void Unk7F1E51C4(TFLOAT a_fDelta) __asm__("fn_7F1E51C4");

    TUINT8 m_aUnk00[0x24];  // 0x00
    TFLOAT m_fUnk24;        // 0x24: the colour's first two components
    TUINT8 m_aUnk28[0x8];   // 0x28
    void *m_pUnk30;         // 0x30: a table reset to lbl_8009BD48
    TINT m_iUnk34;          // 0x34: the class's active stage
    TUINT8 m_aUnk38[0xC];   // 0x38
};

#endif
