#ifndef GAME_APROPSNAPTO_H
#define GAME_APROPSNAPTO_H

#include "game/ANTWorldEntity.h"

// A world entity (0xE0 bytes) that reads the "AABBDimensions", "ActiveOnce"
// and "Active" properties; slot 70 returns its translation plus a fixed
// offset. The code is in src/game/APropSnapTo.cpp.
class APropSnapTo : public ANTWorldEntity {
    TDECLARE_CLASS();

public:
    APropSnapTo();
    virtual ~APropSnapTo(); // inline

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual TINT Unk7F084614(); // slot 17, inline
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual TVector4 Unk7F083A18(); // slot 70, inline

    // TTRUE when a prop may snap to it: its 0xD0 is set or its 0xD4 isn't
    // (APropInteractable::Unk7F167B6C, APropPickupable::Unk7F169D44).
    // (Not in the original's APropSnapTo unit: TSTRIPPED keeps this file's
    // out-of-line copy out of the link.)
    TBOOL CanSnap() const TSTRIPPED;

    TINT m_iUnkD0;           // 0xD0: the "ActiveOnce" property
    TINT m_iUnkD4;           // 0xD4: the "Active" property
    TUINT8 m_aUnkD8[0x8];    // 0xD8
};

inline TBOOL APropSnapTo::CanSnap() const
{
    TBOOL bCan = TFALSE;
    if (m_iUnkD0 != 0 || m_iUnkD4 == 0)
        bCan = TTRUE;
    return bCan;
}

#endif
