#ifndef GAME_AWEAPONUPGRADESTATE_H
#define GAME_AWEAPONUPGRADESTATE_H

#include "game/ANTGameState.h"

// AWeaponUpgradeState (0x78 bytes): APropGoddard's state 4 allocates one and
// passes it to the state controller. Its constructor is fn_7F1D5E3C; the
// class's own code is in another unit.
class AWeaponUpgradeState : public ANTGameState {
public:
    AWeaponUpgradeState() __asm__("fn_7F1D5E3C");

    void Unk7F1D6B78(TINT a_iCommand) __asm__("fn_7F1D6B78");

    // fn_7F1D5E3C writes eight words here, through the end of the class.
    TUINT8 m_aUnk58[0x20]; // 0x58
};

#endif
