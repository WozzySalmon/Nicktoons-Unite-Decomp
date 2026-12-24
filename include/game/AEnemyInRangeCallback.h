#ifndef GAME_AENEMYINRANGECALLBACK_H
#define GAME_AENEMYINRANGECALLBACK_H

#pragma interface

#include "game/AEntityHash.h"

class APlayerBehaviour;

// The enemy filter of the player's search ability (AEnemyInRangeCallback::Accept, in
// game/APlayerEntity.cpp, which reads only the entity at 0x4). The shrink
// gun builds one too, with the holder's behaviour at 0x8. Units that use it
// write a global copy of its vtable (APlayerEntity's 0x80058A20 comes first
// and gets every reference; game/AWeaponShrinkGun.cpp's copy is 0x8008E198,
// via #pragma implementation), so symbols.txt names both _vt.21AEnemyInRangeCallback.
class AEnemyInRangeCallback : public AEntityHashCallback {
public:
    // TSTRIPPED: the implementation units write every inline member; the
    // original has no copy of the constructor.
    AEnemyInRangeCallback(ANTWorldEntity *a_pEntity, APlayerBehaviour *a_pBehaviour) TSTRIPPED;
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    ANTWorldEntity *m_pEntity;       // 0x4
    APlayerBehaviour *m_pBehaviour;  // 0x8
};

inline AEnemyInRangeCallback::AEnemyInRangeCallback(ANTWorldEntity *a_pEntity, APlayerBehaviour *a_pBehaviour)
    : m_pEntity(a_pEntity), m_pBehaviour(a_pBehaviour)
{
}

#endif
