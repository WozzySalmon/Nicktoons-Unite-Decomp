#ifndef GAME_TUNK7F1FD720_H
#define GAME_TUNK7F1FD720_H

// Placeholder for the 0x98-byte object in the ten-slot array of
// TUnk7F1FE320. Its unit (game/Unk7F1FD52C.cpp) is still the original's
// code, so the functions keep their addresses' names.
#include "toshi/Defines.h"

class TUnk7F1FD720 {
public:
    TUnk7F1FD720() __asm__("fn_7F1FD720");

    // Called with 0 when the owning array is torn down.
    void Unk7F1FD8F8(TINT a_iUnk) __asm__("fn_7F1FD8F8");
    void Unk7F1FD9D0(void *a_pTarget, TINT a_iType) __asm__("fn_7F1FD9D0");
    void Unk7F1FDC24(TFLOAT a_fUnk) __asm__("fn_7F1FDC24");
    void Unk7F1FDEA4(TINT a_iUnk) __asm__("fn_7F1FDEA4");

    TUINT8 m_aUnk00[0x10]; // 0x0
    TINT m_iUnk10;         // 0x10: 0 while the slot is free
    TUINT8 m_aUnk14[0x80]; // 0x14..0x93
    TINT m_iUnk94;         // 0x94: 1 or 2 while the slot is in use
};

#endif
