#ifndef GAME_TUNK7F021524_H
#define GAME_TUNK7F021524_H

#include "game/AModelInstance.h"
#include "toshi/TRef.h"

// The object fn_7F021524 and fn_7F02149C return for APropBall's 0xD0: the
// counted model at 0x3C is the only part its code reads.
class TUnk7F021524 {
public:
    void Unk7F021188(TINT a_iUnk) __asm__("fn_7F021188");

    TUINT8 m_aUnk00[0x3C];
    TRef<AModelInstance> m_oRef3C;
};

#endif
