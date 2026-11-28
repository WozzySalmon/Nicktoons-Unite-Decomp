#ifndef GAME_AANIMATABLEOBJECT_H
#define GAME_AANIMATABLEOBJECT_H

#include "toshi/TObject.h"
#include "toshi/TPString8.h"

// An object that plays animations (0x54 bytes), as in OpenBarnyard's
// Animation/AAnimatableObject.h. Only declared as far as other units need:
// its unit (game/Unk7F0204C4.cpp) is still the original's code.
class AAnimatableObject : public TObject {
    TDECLARE_CLASS();

public:
    void PlayAnimation(const TPString8 &a_rcName) __asm__("fn_7F020D04");
};

#endif
