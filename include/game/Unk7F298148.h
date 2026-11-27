#ifndef GAME_UNK7F298148_H
#define GAME_UNK7F298148_H

#include "toshi/Defines.h"

// A global object of 0xCC bytes (lbl_8012EF50), cleared by its constructor.
// Nothing in this unit reads it. Not identified yet. The code is in
// src/game/Unk7F298148.cpp.
class TUnk8012EF50 {
public:
    TUnk8012EF50();
    ~TUnk8012EF50();

    TINT m_iUnk00;               // 0x0
    TUINT8 m_aUnk04[0xC8];       // 0x4
};

extern TUnk8012EF50 lbl_8012EF50;

#endif
