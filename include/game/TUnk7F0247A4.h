#ifndef GAME_TUNK7F0247A4_H
#define GAME_TUNK7F0247A4_H

#include "toshi/Defines.h"
#include "toshi/T2SList.h"

// The object AAnimatableObject builds at +0x18; its constructor is
// fn_7F0247A4. It starts as a list root whose first word points at itself.
// Only the method game/APropDoorToggle.cpp calls is declared here.
class ANamedAnimationSet;
class TUnk7F02496C;
class TPString8;

class TUnk7F0247A4 {
public:
    // Returns the playing animation (APropSeesaw uses its Unk7F024680).
    TUnk7F02496C *Unk7F024BC8() __asm__("fn_7F024BC8");
    // Finds the animation of the given name in this or the other set
    // (the walker's slot 76 and slot 141 call it with the set at +0x18
    // and +0x20 of the animatable object).
    TUnk7F02496C *Unk7F024B3C(void *a_pRoot, const TPString8 *a_pName)
        __asm__("fn_7F024B3C");

    TUINT8 m_aUnk00[0x8];                     // 0x00..0x07
    T2GenericSList::Node m_oList08;          // 0x08: the next node Unk7F024B3C walks
    TUINT8 m_aUnk0C[0x4];                     // 0x0C..0x0F
    ANamedAnimationSet *m_pNamedAnimationSet; // 0x10 (AAnimatableObject's 0x28)
    TUINT8 m_aUnk14[0x10];                    // 0x14..0x23: fn_7F0247A4 writes through 0x20
};

#endif
