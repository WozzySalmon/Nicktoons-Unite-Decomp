#ifndef GAME_TUNK7F2034D0_H
#define GAME_TUNK7F2034D0_H

#include "game/TUnkGUIElement.h"

struct TUnk7F2103A4;

// A GUI element showing a text record (0x68 bytes, code in
// game/Unk7F202744.cpp); the concept-art gallery puts its caption in one.
class TUnk7F2034D0 : public TUnkGUIElement {
public:
    TUnk7F2034D0(TUnk7F2103A4 a_oText, TFLOAT a_fUnk) __asm__("fn_7F2034D0");

    TUINT8 m_aUnk4C[0x68 - 0x4C];
};

#endif
