#ifndef GAME_APROPINTERACTABLE_H
#define GAME_APROPINTERACTABLE_H

#include "game/AWorldPropAnimated.h"

// Its own unit is still the original's code; its TClass parent is
// AWorldPropAnimated. Only the class object is needed here: the projectiles
// test search results against it with IsA.
class APropInteractable : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    TUINT8 m_aUnk170[0x370 - 0x170]; // 0x170..0x36F
};

#endif
