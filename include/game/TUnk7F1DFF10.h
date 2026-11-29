#ifndef GAME_TUNK7F1DFF10_H
#define GAME_TUNK7F1DFF10_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"

// The base of the missile's 0xC0-byte helper at +0x80. Its constructor is
// fn_7F1DFF10; its virtual destructor is fn_7F1DFFAC, which stores the vtable
// lbl_8009C0A8 at +0x70, releases the pooled string at +0x20 and frees the
// object when bit 0 of the destructor flag is set. ProDG puts its vptr after
// its data. The destructor's code in game/Unk7F1DFF10.cpp shows what it is;
// the symbol is renamed to its mangled name in symbols.txt.
class TUnk7F1DFF10 {
public:
    TUINT8 m_aUnk00[0x20];  // 0x00..0x1F
    TPString8 m_strUnk20;   // 0x20
    TUINT8 m_aUnk24[0x4C];  // 0x24..0x6F

    virtual ~TUnk7F1DFF10();
};

#endif
