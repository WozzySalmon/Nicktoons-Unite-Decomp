#ifndef GAME_TUNK7F0A0CE8_H
#define GAME_TUNK7F0A0CE8_H

#include "toshi/Defines.h"

class ANTWorldEntity;

// Placeholder for the search list at ANTCharEntity+0x2B8. Its own unit is
// still the original's code; APopper asks it for a nearby enemy.
class TUnk7F0A0CE8 {
public:
    ANTWorldEntity *FindTarget(TINT a_iType, TINT a_iUnk) __asm__("FindTarget__13APlayerEntityii");
};

#endif
