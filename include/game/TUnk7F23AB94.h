#ifndef GAME_TUNK7F23AB94_H
#define GAME_TUNK7F23AB94_H

#include "game/TUnkGUIElement.h"

// An object returned by TUnk80195F00::Unk7F23AB94, named after that
// function. Its unit is still the original's code.
class TUnk7F23AB94 {
public:
    // Sets the character's animation from the sequence flag.
    void Unk7F238F78(TINT a_iUnk) __asm__("fn_7F238F78");
    void Unk7F2AC218() __asm__("fn_7F2AC218");

    TUINT8 m_aUnk00[0x8];
    TUnkGUIElement *m_pParent; // 0x8
    TUINT8 m_aUnk0C[0xC];
    TINT m_iUnk18;  // 0x18
    TUINT8 m_aUnk1C[0x24]; // 0x1C..0x3F
    TUINT32 m_uiFlags;     // 0x40
    TUINT8 m_aUnk44[0x4];
    TINT m_iUnk48; // 0x48
};

#endif
