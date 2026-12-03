#ifndef GAME_TUNK7F19428C_H
#define GAME_TUNK7F19428C_H

#include "game/AWeapon.h"

// The 0x28-byte ghost projectile at ADanny+0x55C. Its constructor is
// fn_7F19428C; the three functions below belong to the same class (their
// code is in game/Unk7F19421C.cpp, still the original's code).
class TUnk7F19428C : public AWeapon {
public:
    TUnk7F19428C() __asm__("fn_7F19428C");

    TUINT8 m_aUnk10[0x10]; // 0x10..0x1F
    TINT m_iUnk20;         // 0x20: the ghost-wail state
    TUINT8 m_aUnk24[0x4];  // 0x24..0x27

    void Unk7F19431C() __asm__("fn_7F19431C");
    void Unk7F194364() __asm__("fn_7F194364");
    void Unk7F194370() __asm__("fn_7F194370");
    void Unk7F1947B4(TINT a_iUnk) __asm__("fn_7F1947B4");

};

#endif
