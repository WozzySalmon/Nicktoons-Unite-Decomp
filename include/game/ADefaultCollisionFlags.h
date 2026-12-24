#ifndef GAME_ADEFAULTCOLLISIONFLAGS_H
#define GAME_ADEFAULTCOLLISIONFLAGS_H

#include "toshi/Defines.h"

// The flags word in .sdata2 at lbl_80197CFC, read by the bomb's collision
// filter and its helpers. The object's unit is still the original's code.
class ADefaultCollisionFlags {
public:
    static const TINT ms_iFlags __asm__("lbl_80197CFC");
};

#endif
