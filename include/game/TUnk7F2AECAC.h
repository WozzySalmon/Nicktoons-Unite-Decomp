#ifndef GAME_TUNK7F2AECAC_H
#define GAME_TUNK7F2AECAC_H

#include "toshi/Defines.h"
#include "game/TUnkGUIElement.h"

// The objects returned by fn_7F2AECAC (a record of the string table).
class TUnk7F2AECAC {
public:
    TUINT8 m_aUnk00[0x8];
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TUnkGUIElement *m_pUnk18; // 0x18: GUI element with its vtable at 0
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
};

#endif
