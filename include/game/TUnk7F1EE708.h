#ifndef GAME_TUNK7F1EE708_H
#define GAME_TUNK7F1EE708_H

#include "toshi/TVector4.h"

// One of the three 0x10-byte objects a shield keeps at 0x180. The class is
// named after its constructor, fn_7F1EE708; the unit that owns these
// functions is game/Unk7F1EE4F8.cpp (no class registration). The constructor
// does not read its vector argument, but all three callers pass one.
class TUnk7F1EE708 {
public:
    TUnk7F1EE708(const TVector4 &a_rcVec) __asm__("fn_7F1EE708");
    void Unk7F1EE794() __asm__("fn_7F1EE794");
    void Unk7F1EE938(const TVector4 &a_rcVec) __asm__("fn_7F1EE938");

    TUINT8 m_aUnk00[0x10];
};

#endif
