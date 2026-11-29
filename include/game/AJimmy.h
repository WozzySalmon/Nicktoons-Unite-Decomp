#ifndef GAME_AJIMMY_H
#define GAME_AJIMMY_H

#include "game/APlayerEntity.h"

// Jimmy's player entity (0x570 bytes), in game/Unk7F0958F0.cpp. Only the
// function used by AWeaponQuarterBackGear is declared here.
class AJimmy : public APlayerEntity {
public:
    AJimmy(void *a_pUnk318, const TPString8 &a_rName) __asm__("fn_7F0958F0");
    void Unk7F099AB4(TINT a_iUnk) __asm__("fn_7F099AB4");
};

#endif
