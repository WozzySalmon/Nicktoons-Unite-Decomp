#ifndef GAME_AENEMYINRANGECALLBACKPLAYER_H
#define GAME_AENEMYINRANGECALLBACKPLAYER_H

#pragma interface

#include "game/AEntityHashCallback.h"

class APlayerEntity;

// The enemy filter of the player's search ability, as game/APlayerEntity.cpp
// has it: 8 bytes. game/AWeaponShrinkGun.cpp's class of the same name is 12
// (AEnemyInRangeCallback.h, with the holder's behaviour at 8), so the original seems to
// have defined it twice. A header of its own with #pragma interface, so that
// the function is written as a global copy: the shrink gun's vtable uses it.
class AEnemyInRangeCallback : public AEntityHashCallback {
public:
    AEnemyInRangeCallback(APlayerEntity *a_pPlayer) TSTRIPPED;
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    APlayerEntity *m_pPlayer; // 0x4
};

inline AEnemyInRangeCallback::AEnemyInRangeCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer)
{
}

#endif
