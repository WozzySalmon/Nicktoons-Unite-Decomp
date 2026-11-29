#ifndef GAME_TUNK80195C50_H
#define GAME_TUNK80195C50_H

#include "toshi/Defines.h"

// Placeholder for the object whose pointer is at lbl_80195C50; its own unit is
// still the original's code. AFlyThroughState::OnUpdate passes it TUnk80195670::GetUnk4().
class TUnk80195C50 {
public:
    void Unk7F1AC0D4(void *a_pUnk) __asm__("fn_7F1AC0D4");

    static TUnk80195C50 *ms_pSingleton __asm__("lbl_80195C50");
};

#endif
