#ifndef GAME_TUNK80195D30_H
#define GAME_TUNK80195D30_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195D30; its own unit is
// still the original's code. AFlyThroughState::OnUpdate calls it with the frame time.
class TUnk80195D30 {
public:
    void Unk7F1D8C40(TFLOAT a_fDeltaTime) __asm__("fn_7F1D8C40");

    static TUnk80195D30 *ms_pSingleton __asm__("lbl_80195D30");
};

#endif
