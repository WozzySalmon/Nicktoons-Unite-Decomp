#ifndef GAME_TUNK7F233D80_H
#define GAME_TUNK7F233D80_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The object fn_7F233D80 returns. Its unit is still the original's code, so
// only the members game/Unk7F1FA3A8.cpp uses are declared here.
class TUnk7F233D80 {
public:
    TVector4 m_vUnk10;          // 0x10
    TUINT8 m_aUnk20[0x4C];      // 0x20
    TMatrix44 *m_pUnk6C;        // 0x6C
};

#endif
