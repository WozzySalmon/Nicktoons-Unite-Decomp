#ifndef GAME_TUNK7F08FDEC_H
#define GAME_TUNK7F08FDEC_H

#include "toshi/Defines.h"

// Placeholder for the small object the projectile unit at 0x7F1D9410
// passes to fn_7F08FDEC (it is at +4 in that unit's object). Only the
// counter this function clears is named.
class TUnk7F08FDEC {
public:
    TUINT8 m_aUnk00[0x8]; // 0x0..0x7
    TINT m_iUnk8;         // 0x8
};

#endif
