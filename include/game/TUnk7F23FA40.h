#ifndef GAME_TUNK7F23FA40_H
#define GAME_TUNK7F23FA40_H

#include "toshi/Defines.h"

struct TUnk7F23FA40 {
    TUINT32 m_uiUnk0;
    TUINT32 m_uiUnk4;
    TUINT32 m_uiUnk8;
    TUINT32 m_uiUnkC;
    TUINT32 m_uiUnk10; // the world allocates 0x14 bytes

    TUnk7F23FA40();
    // Declared: the loading world's delete tests the pointer first.
    ~TUnk7F23FA40() {}
};

#endif
