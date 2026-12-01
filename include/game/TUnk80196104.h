#ifndef GAME_TUNK80196104_H
#define GAME_TUNK80196104_H

#include "toshi/Defines.h"

// 0xC bytes; its constructor (fn_7F2AF70C) sets lbl_80196104. The class body
// is copied unchanged from src/game/AApplication.cpp.
class TUnk80196104 {
public:
    TUnk80196104(void (*a_fnExit)()) __asm__("fn_7F2AF70C");
    void Unk7F2AF7D0(TINT a_iUnk) __asm__("fn_7F2AF7D0"); // fn_7F2AF7D0
    ~TUnk80196104();
    TINT m_unk00[0xC / 4];
};

#endif
