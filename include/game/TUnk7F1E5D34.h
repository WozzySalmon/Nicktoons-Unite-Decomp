#ifndef GAME_TUNK7F1E5D34_H
#define GAME_TUNK7F1E5D34_H

#include "game/ANTWorldEntity.h"
#include "toshi/Defines.h"

// The 0xE0-byte effect constructed by fn_7F1E5D34 for Jack's hands. Its
// unit (game/Unk7F1E4F50.cpp) is still the original's code; the functions
// here are the ones Jack calls, and keep their addresses' names.
class TUnk7F1E5D34 {
public:
    TUnk7F1E5D34(ANTWorldEntity *a_pEntity, TFLOAT a_fUnk) __asm__("fn_7F1E5D34");

    void Unk7F1E5FC0(TINT a_iUnk) __asm__("fn_7F1E5FC0");
    void Unk7F1E5FF8() __asm__("fn_7F1E5FF8");
    void Unk7F1E6144() __asm__("fn_7F1E6144");
    void Unk7F1E621C(TFLOAT a_fDelta) __asm__("fn_7F1E621C");

    TINT m_iUnk00;        // 0x0: the owner
    TUINT8 m_aUnk04[0x14]; // 0x04..0x17
    TINT m_iUnk18;        // 0x18: active when non-zero
    TUINT8 m_aUnk1C[0xC4]; // 0x1C..0xDF
};

#endif
