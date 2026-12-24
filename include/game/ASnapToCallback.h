#ifndef GAME_ASNAPTOCALLBACK_H
#define GAME_ASNAPTOCALLBACK_H

#pragma interface

#include "game/AEntityHash.h"

class APlayerEntity;

// The hash callback that accepts APropSnapTo props, except the player at 4.
// Its virtual function is in game/APlayerEntity.cpp (`inline`, written there
// as a global copy because of the pragmas); the props' searches build one
// without a player. Several units write a global copy of its vtable
// (APlayerEntity's 0x80058A38, then game/APropInteractable.cpp's 0x800883D0 via
// #pragma implementation); the linker sends every reference to the first,
// so symbols.txt names both _vt.15ASnapToCallback.
class ASnapToCallback : public AEntityHashCallback {
public:
    // TSTRIPPED: the implementation units write every inline member; the
    // original has no copy of the constructors.
    ASnapToCallback() TSTRIPPED;
    ASnapToCallback(APlayerEntity *a_pPlayer) TSTRIPPED;
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    APlayerEntity *m_pPlayer; // 0x4
};

inline ASnapToCallback::ASnapToCallback()
{
}

inline ASnapToCallback::ASnapToCallback(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer)
{
}

#endif
