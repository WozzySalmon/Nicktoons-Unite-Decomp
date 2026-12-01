#ifndef GAME_TUNK7F1E34B0_H
#define GAME_TUNK7F1E34B0_H

#include "toshi/Defines.h"

// Placeholder for the 0x28-byte dash/aim helper the Doomsday trooper embeds
// at +0x400. The original's unit is not decompiled yet; the four entry points
// its enemy calls keep their addresses.
class TUnk7F1E34B0 {
public:
    TUnk7F1E34B0() __asm__("fn_7F1E34B0");
    ~TUnk7F1E34B0();
    void Unk7F1E363C() __asm__("fn_7F1E363C");
    void Unk7F1E36CC(void *a_pUnk, TFLOAT a_fDeltaTime) __asm__("fn_7F1E36CC");

    TUINT8 m_aUnk00[0x18]; // 0x00..0x17
    TINT m_iUnk18;         // 0x18 (enemy +0x418)
    TINT m_iUnk1C;         // 0x1C
    TINT m_iUnk20;         // 0x20
    void *m_pUnk24;        // 0x24: the missile effect
};

#endif
