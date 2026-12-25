#ifndef GAME_ADEFAULTCOLLISIONFLAGS_H
#define GAME_ADEFAULTCOLLISIONFLAGS_H

#include "toshi/Defines.h"

// The flags word in .sdata2 at g_uiCharacterCollisionFlags, read by the bomb's collision
// filter and its helpers. The object's unit is still the original's code.
class ADefaultCollisionFlags {
public:
    static const TINT ms_iFlags __asm__("_22ADefaultCollisionFlags.ms_iFlags");
};

#endif
