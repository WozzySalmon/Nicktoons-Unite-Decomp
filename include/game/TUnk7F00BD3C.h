#ifndef GAME_TUNK7F00BD3C_H
#define GAME_TUNK7F00BD3C_H

#include "game/AFrontEndState.h"

// The main menu's question dialog (0x8C bytes, game/Unk7F00BD3C.cpp): shows
// text a_iText and writes the answer to a_pAnswer (1: no, as the save screen reads it). Until its file
// is written, only the constructor is declared, with the original's name.
class TUnk7F00BD3C : public AFrontEndState {
public:
    TUnk7F00BD3C(TINT a_iText, TINT *a_pAnswer, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F00BD3C");

    TUINT8 m_aUnk58[0x8C - 0x58];
};

#endif
