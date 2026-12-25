#ifndef GAME_ADEBRISMODELNAMES_H
#define GAME_ADEBRISMODELNAMES_H

// The object at g_aDebrisModelNames is an array of two rows of four name pointers
// (the rats' debris models), defined in game/AExplosionEffect.cpp. The class is
// named after the array.
#include "toshi/Defines.h"

class ADebrisModelNames {
public:
    const TCHAR *m_apNames[4]; // 0x0..0xF: four name pointers per row
};

extern ADebrisModelNames g_aDebrisModelNames[2];

#endif
