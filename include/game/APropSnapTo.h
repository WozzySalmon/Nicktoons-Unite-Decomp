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

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual TINT IsVisible(); // slot 17, inline
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43
    virtual TVector4 GetMarkerPosition(); // slot 70, inline

    // TTRUE when a prop may snap to it: its 0xD0 is set or its 0xD4 isn't
    // (APropInteractable::FindSnapTo, APropPickupable::FindSnapTo).
    // (Not in the original's APropSnapTo unit: TSTRIPPED keeps this file's
    // out-of-line copy out of the link.)
    TBOOL CanSnap() const TSTRIPPED;

    TINT m_iActive;           // 0xD0: the "ActiveOnce" property
    TINT m_iActiveOnce;           // 0xD4: the "Active" property
    TUINT8 m_aUnkD8[0x8];    // 0xD8
};

inline TBOOL APropSnapTo::CanSnap() const
{
    TBOOL bCan = TFALSE;
    if (m_iActive != 0 || m_iActiveOnce == 0)
        bCan = TTRUE;
    return bCan;
}

#endif
