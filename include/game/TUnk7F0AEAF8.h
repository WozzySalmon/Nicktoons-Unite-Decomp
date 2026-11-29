#ifndef GAME_TUNK7F0AEAF8_H
#define GAME_TUNK7F0AEAF8_H

#include "game/AAIBehaviour.h"
#include "toshi/Defines.h"

// The object at APlayerEntity+0x44C. fn_7F0AEAF8 forwards its slot-25 call
// to the behaviour at 0xA0 when this pointer is non-null.
class TUnk7F0AEAF8 {
public:
    AAIBehaviour *m_pUnkA0; // 0xA0
};

#endif
