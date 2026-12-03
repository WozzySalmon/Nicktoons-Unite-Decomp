#ifndef GAME_TUNK7F18D708_H
#define GAME_TUNK7F18D708_H

#include "game/ATimmyWeapon.h"

// The chin-trail weapon (0x48 bytes) constructed by fn_7F18D708. It derives
// from AWeapon; the functions this unit calls keep their addresses' names.
class TUnk7F18D708 : public ATimmyWeapon {
public:
    TUnk7F18D708() __asm__("fn_7F18D708");
    virtual ~TUnk7F18D708();

    void Unk7F18E018(TINT a_iUnk) __asm__("fn_7F18E018");
    void Unk7F18E538() __asm__("fn_7F18E538");

    TUINT8 m_aUnk10[0x48 - 0x10]; // 0x10..0x47: not mapped yet
};

#endif
