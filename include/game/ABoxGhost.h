#ifndef GAME_ABOXGHOST_H
#define GAME_ABOXGHOST_H

#include "game/AActorTokenMiniGame.h"

// A mini-game actor (0x4d0 bytes): the main vtable _vt.9ABoxGhost overrides
// AActorTokenMiniGame's destructor, slots 11, 61, 69 and 96. Its own data are
// the two words at 0x4c0 (a registered/unregistered flag) and 0x4c4 (the bone
// index of "c__spine" in its model). The pooled entity name is
// "actor_boxghost"; its 0xB8 bit 4 adds and removes an effect from the object
// at AFollowerEffectManager::ms_pSingleton. The code is in src/game/ABoxGhost.cpp.
class ABoxGhost : public AActorTokenMiniGame {
    TDECLARE_CLASS();

public:
    ABoxGhost();
    virtual ~ABoxGhost();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void GetTargetPosition(TVector4 &a_rOut); // slot 61
    virtual TFLOAT GetMarkerHeight();                                          // slot 69
    virtual TINT GetPortrait();                                            // slot 96

    TINT m_iHasFollowerEffect;            // 0x4C0
    TINT m_iSpineBone;            // 0x4C4: -1, or the model's "c__spine" bone
    TUINT8 m_aUnk4C8[8];       // 0x4C8..0x4CF
};

// Inline: the original emits these after the static initialiser, in this order.
inline ABoxGhost::~ABoxGhost() {}
inline TFLOAT ABoxGhost::GetMarkerHeight() { return -0.7f; }
inline TINT ABoxGhost::GetPortrait() { return 0x1e; }

#endif
