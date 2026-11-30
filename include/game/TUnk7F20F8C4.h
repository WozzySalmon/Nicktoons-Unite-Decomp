#ifndef GAME_TUNK7F20F8C4_H
#define GAME_TUNK7F20F8C4_H

#include "toshi/Defines.h"

// The 0x50-byte record of one save slot, copied out of the slot list by the
// state at fn_7F1D7E78 and passed to fn_7F20F8C4.
struct TUnk7F20F8C4Slot {
    TINT m_iUnk00;
    TUINT16 m_uUnk04; // the slot number
    TUINT16 m_uUnk06; // bit 0 suppresses the percentage
    TUINT8 m_aUnk08[0x30];
};

#endif
