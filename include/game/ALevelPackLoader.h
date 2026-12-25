#ifndef GAME_ALEVELPACKLOADER_H
#define GAME_ALEVELPACKLOADER_H

#include "toshi/Defines.h"

struct ALevelPackLoader {
    TUINT32 m_uiUnk0;
    TUINT32 m_uiUnk4;
    TUINT32 m_uiUnk8;
    TUINT32 m_uiUnkC;
    TUINT32 m_uiUnk10; // the world allocates 0x14 bytes

    ALevelPackLoader();
    // Declared: the loading world's delete tests the pointer first.
    ~ALevelPackLoader() {}
};

#endif
