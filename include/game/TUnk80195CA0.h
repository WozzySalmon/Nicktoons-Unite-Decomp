#ifndef GAME_TUNK80195CA0_H
#define GAME_TUNK80195CA0_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1B4744.h"

// Placeholder for the object whose pointer is at lbl_80195CA0; its unit is
// still the original's code. APropSeesaw registers each steering node's
// position in its grid.
class TUnk80195CA0 {
public:
    void Unk7F1B4F58(const TVector4 &a_rcPos) __asm__("fn_7F1B4F58");

    static TUnk80195CA0 *ms_pSingleton __asm__("lbl_80195CA0");
};

#endif
