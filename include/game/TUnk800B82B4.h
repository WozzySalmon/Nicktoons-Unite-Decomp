#ifndef GAME_TUNK800B82B4_H
#define GAME_TUNK800B82B4_H

// The object at lbl_800B82B4 is an array of two rows of four name pointers
// (the rats' debris models), defined in game/AExplosionEffect.cpp. The class is
// named after the array.
#include "toshi/Defines.h"

class TUnk800B82B4 {
public:
    const TCHAR *m_apNames[4]; // 0x0..0xF: four name pointers per row
};

extern TUnk800B82B4 lbl_800B82B4[2];

#endif
