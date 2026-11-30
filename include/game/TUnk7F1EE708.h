#ifndef GAME_TUNK7F1EE708_H
#define GAME_TUNK7F1EE708_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// One of the three 0x10-byte objects a shield keeps at 0x180. The class is
// named after fn_7F1EE708, a member function (it reads the object's fields
// before it writes any, so it is not a constructor); the unit that owns these
// functions is game/Unk7F1EE4F8.cpp (no class registration). fn_7F1EE708
// does not read its vector argument, but all three callers pass one.
class TUnk7F1EE708 {
public:
    TUnk7F1EE708() __asm__("fn_7F1EE4F8");
    void Unk7F1EE708(const TVector4 &a_rcVec) __asm__("fn_7F1EE708");
    void Unk7F1EE794() __asm__("fn_7F1EE794");
    void Unk7F1EE938(const TVector4 &a_rcVec) __asm__("fn_7F1EE938");
    void Unk7F1EE5F0(TINT a_iUnk) __asm__("fn_7F1EE5F0");
    void Unk7F1EE700(TINT a_iUnk) __asm__("fn_7F1EE700");
    void Unk7F1EE7BC(TFLOAT a_fUnk) __asm__("fn_7F1EE7BC");

    TUINT8 m_aUnk00[0x10];
};

#endif
