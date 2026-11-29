#ifndef GAME_TUNK80195DA0_H
#define GAME_TUNK80195DA0_H

#include "toshi/Defines.h"

class ANTWorldEntity;

// Placeholder for the object whose pointer is at lbl_80195DA0, still the
// original's code. The freeze-ray projectile passes each entity it finds to
// this function.
class TUnk80195DA0 {
public:
    void Unk7F1FD598(ANTWorldEntity *a_pEntity) __asm__("fn_7F1FD598");

    static TUnk80195DA0 *ms_pSingleton __asm__("lbl_80195DA0");
};

#endif
