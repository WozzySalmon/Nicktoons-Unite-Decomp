#ifndef GAME_TUNK7F15000C_H
#define GAME_TUNK7F15000C_H

#include "toshi/Defines.h"

// A 0x10-byte position (the first word, then three more words) passed to
// fn_7F15000C and fn_7F150928.
struct TUnk7F15000C {
    TINT m_i00;
    TINT m_ai04[3];
};

#endif
