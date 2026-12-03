#ifndef GAME_TUNK7F02496C_H
#define GAME_TUNK7F02496C_H

#include "toshi/Defines.h"

class TPooledString8;

// The object fn_7F02496C builds when an animation is played: its own unit
// (game/Unk7F024610.cpp) is still the original's code. Only the functions
// APropSeesaw calls are declared here. The four floats it writes at 0x4 are
// the values fn_7F0246C8/fn_7F024680 change.
class TUnk7F02496C {
public:
    TUINT8 m_aUnk00[0x8]; // 0x00..0x07
    TPooledString8 *m_pPooled8; // 0x8: the pooled animation name
    TUINT8 m_aUnk0C[0x18]; // 0xC..0x23
    class TSkeletonInstance *m_pSkeleton; // 0x24
    TFLOAT Unk7F024674() __asm__("fn_7F024674");
    // APropDoor uses the animation's current time for the open speed.
    TFLOAT Unk7F02470C() __asm__("fn_7F02470C");
    void Unk7F024680(TFLOAT a_fUnk) __asm__("fn_7F024680");
    void Unk7F0246C8(TFLOAT a_fUnk) __asm__("fn_7F0246C8");
    void Unk7F024750(TFLOAT a_fUnk) __asm__("fn_7F024750");
};

#endif
