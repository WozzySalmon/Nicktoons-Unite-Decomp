#ifndef GAME_AFLYTROUGHSTATE_H
#define GAME_AFLYTROUGHSTATE_H

#include "toshi/Defines.h"

class TPString8;

// Placeholder for AFlyThroughState (its unit is game/Unk7F1C7E78.cpp, stubbed).
// APropFlyThroughTrigger creates one with TMalloc(0xc8) when its "CameraAnim"
// string is set and pushes it on the state stack. The code of fn_7F1C7E9C
// reads the second argument as a TPString8 pointer (the pooled string pointer
// at offset 0), stores the first argument at 0xbc and the float at 0x5c.
class AFlyThroughState {
public:
    AFlyThroughState(void *a_pUnk, const TPString8 &a_rCameraAnim, TFLOAT a_fDuration)
        __asm__("fn_7F1C7E9C");

    TUINT8 m_aUnk[0xC8];
};

#endif
