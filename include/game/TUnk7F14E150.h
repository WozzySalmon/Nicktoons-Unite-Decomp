#ifndef GAME_TUNK7F14E150_H
#define GAME_TUNK7F14E150_H

#include "game/TUnk7F14FDE4.h"
#include "toshi/Defines.h"

// A 0x40-byte entry in the array at APropPlatform's 0x230. Its header is the
// copy passed to fn_7F14FDE4/fn_7F14FC98; the trailing 0xC bytes are unused
// by fn_7F14E150.
struct TUnk7F14E150 : public TUnk7F14FDE4 {
    TUINT8 m_aUnk34[0xC];  // 0x34

    TUnk7F14E150() {}

    // Only the 0x34-byte header is copied into the by-value argument.
    TUnk7F14E150(const TUnk7F14E150 &a_rOther) : TUnk7F14FDE4(a_rOther) {}
};

#endif
