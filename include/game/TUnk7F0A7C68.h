#ifndef GAME_TUNK7F0A7C68_H
#define GAME_TUNK7F0A7C68_H

#pragma interface

#include "game/AEntityHash.h"

class APlayerEntity;

// The hash callback that accepts APropSnapTo props, except the player at 4.
// Its virtual function is in game/APlayerEntity.cpp (`inline`, written there
// as a global copy because of the pragmas); the props' searches build one
// without a player. Several units write a global copy of its vtable
// (APlayerEntity's 0x80058A38, then game/Unk7F1617F0.cpp's 0x800883D0 via
// #pragma implementation); the linker sends every reference to the first,
// so symbols.txt names both _vt.12TUnk7F0A7C68.
class TUnk7F0A7C68 : public AEntityHashCallback {
public:
    // TSTRIPPED: the implementation units write every inline member; the
    // original has no copy of the constructors.
    TUnk7F0A7C68() TSTRIPPED;
    TUnk7F0A7C68(APlayerEntity *a_pPlayer) TSTRIPPED;
    virtual TBOOL Accept(ANTWorldEntity *a_pEntity);

    APlayerEntity *m_pPlayer; // 0x4
};

inline TUnk7F0A7C68::TUnk7F0A7C68()
{
}

inline TUnk7F0A7C68::TUnk7F0A7C68(APlayerEntity *a_pPlayer) : m_pPlayer(a_pPlayer)
{
}

#endif
