#ifndef GAME_APROPPORTAL_H
#define GAME_APROPPORTAL_H

#include "game/AWorldPropAnimated.h"
#include "game/AModelInstance.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"

class AEntityParams;
class TUnk7F1337D8;

// A portal that opens and closes (0x1A0 bytes, 16-aligned). The "fx_portal"
// model instance at 0x18C is scaled by a five-state animation driven by
// Tick; the "Type" property selects the ghost variant, which passes
// its animation time to another model. Its code is in
// src/game/APropPortal.cpp.
class APropPortal : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropPortal();
    virtual ~APropPortal(); // slot 1

    virtual TBOOL StartInstruction(TINT a_iUnk, void *a_pUnk); // slot 5
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iUnk); // slot 18
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 2 of ATriggerUtil's table
    virtual void PostCreate(); // slot 35

    void SetPortalScale(TFLOAT a_fScale);
    void Open();
    void Close();
    // Stand-in for a stripped inline whose -1.0f stays at the end of the
    // unit's float constants.
    static TFLOAT UnkStripped() TSTRIPPED;

    TFLOAT m_fSpinTime;            // 0x170: accumulated animation time
    TINT m_iGhostPortal;              // 0x174: the ghost variant (1)
    ALinearPair m_oScroll;      // 0x178..0x18B: the portal's effect state
    TRef<AModelInstance> m_pPortalModel; // 0x18C: counted "fx_portal_02" model
    TFLOAT m_fPortalStateTime;            // 0x190: the current state's time
    TINT m_iPortalState;              // 0x194: the animation state
    TUINT8 m_aUnk198[0x8];       // 0x198..0x19F
};

#endif
