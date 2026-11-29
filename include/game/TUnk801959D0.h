#ifndef GAME_TUNK801959D0_H
#define GAME_TUNK801959D0_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_801959D0; its own unit is
// still the original's code. AFlyThroughState::OnUpdate calls it with the frame time.
class TUnk801959D0 {
public:
    void Unk7F0809E4(TFLOAT a_fDeltaTime) __asm__("fn_7F0809E4");

    static TUnk801959D0 *ms_pSingleton __asm__("lbl_801959D0");
};

#endif
