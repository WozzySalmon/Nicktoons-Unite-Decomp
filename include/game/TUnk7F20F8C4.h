#ifndef GAME_TUNK7F20F8C4_H
#define GAME_TUNK7F20F8C4_H

#include "toshi/Defines.h"

// The 0x38-byte save data of one save slot (the layout of TUnk7F2402AC),
// copied out of the slot list by the slot screens (fn_7F1D7E78,
// TUnk7F00E674::Unk01) to fill a menu record for fn_7F20F8C4.
struct TUnk7F20F8C4Slot {
    TUINT16 m_uUnk00;
    TUINT16 m_uUnk02; // shown with text 0x5D
    TUINT16 m_uUnk04; // the level: its name and icon (Unk7F00F0B8, Unk7F00F0F0)
    TUINT16 m_uUnk06; // bit 0 suppresses the percentage
    TUINT8 m_aUnk08[0x30];
};

#endif
