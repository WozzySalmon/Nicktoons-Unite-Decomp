#ifndef GAME_AWEAPONBUBBLEWAND_H
#define GAME_AWEAPONBUBBLEWAND_H

#include "game/AWeapon.h"

// The wand Bob throws bubbles with (0x20 bytes). Its unit is still the
// original's code (game/Unk7F18CDDC.cpp); only the slot ABob calls is
// declared, after AWeapon's twelve slots.
class AWeaponBubbleWand : public AWeapon {
public:
    AWeaponBubbleWand() __asm__("fn_7F18CE4C");
    virtual void Unk7F18D078(TINT) __asm__("fn_7F18D078"); // slot 13: ABob passes 0
    void Unk7F18D39C() __asm__("fn_7F18D39C"); // ABob calls it when the charge is cancelled

    TUINT8 m_aUnk10[0x4]; // 0x10..0x13
    TINT m_iUnk14;        // 0x14: ABob sets it to 1 when it charges the wand
    TUINT8 m_aUnk18[0x4]; // 0x18..0x1B
    TINT m_iUnk1C;        // 0x1C: the bubble being charged (ABob copies it to 0x320)
};

#endif
