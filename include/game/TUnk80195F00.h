#ifndef GAME_TUNK80195F00_H
#define GAME_TUNK80195F00_H

#include "toshi/Defines.h"

// Placeholder for the object at lbl_80195F00, named after the singleton
// pointer. Only the helper below, used by AMusicTrigger's slot 32, is known.
class TUnk80195F00 {
public:
    TBOOL Unk7F23AC40() __asm__("fn_7F23AC40");

    static TUnk80195F00 *ms_pSingleton __asm__("lbl_80195F00");
};

#endif
