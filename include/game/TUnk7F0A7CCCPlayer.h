#ifndef GAME_TUNK7F0A7CCCPLAYER_H
#define GAME_TUNK7F0A7CCCPLAYER_H

#pragma interface

#include "game/AEntityHashCallback.h"

class APlayerEntity;

// The enemy filter of the player's search ability, as game/APlayerEntity.cpp
// has it: 8 bytes. game/AWeaponShrinkGun.cpp's class of the same name is 12
// (TUnk7F0A7CCC.h, with the holder's behaviour at 8), so the original seems to
// have defined it twice. A header of its own with #pragma interface, so that
// the function is written as a global copy: the shrink gun's vtable uses it.
class TUnk7F0A7CCC : public AEntityHashCallback {
public:
    TUnk7F0A7CCC(APlayerEntity *a_pPlayer) TSTRIPPED;
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity) __asm__("fn_7F0A7CCC");

    APlayerEntity *m_pPlayer; // 0x4
};

inline TUnk7F0A7CCC::TUnk7F0A7CCC(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer)
{
}

#endif
