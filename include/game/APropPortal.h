#ifndef GAME_APROPPORTAL_H
#define GAME_APROPPORTAL_H

#include "game/AWorldPropAnimated.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1F6E64.h"
#include "toshi/TRef.h"

class AEntityParams;
class TUnk7F1337D8;

// A portal that opens and closes (0x1A0 bytes, 16-aligned). The "fx_portal"
// model instance at 0x18C is scaled by a five-state animation driven by
// Unk7F082B5C; the "Type" property selects the ghost variant, which passes
// its animation time to another model. Its code is in
// src/game/APropPortal.cpp.
class APropPortal : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropPortal();
    virtual ~APropPortal(); // slot 1

    virtual TBOOL Unk5(TINT a_iUnk, void *a_pUnk); // slot 5
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F08461C(TINT a_iUnk); // slot 18
    virtual void Unk7F0828CC(AEntityParams *a_pProperties); // slot 2 of ATriggerUtil's table
    virtual void Unk7F084654(); // slot 35

    void Unk7F1336C4(TFLOAT a_fScale);
    void Unk7F133878();
    void Unk7F1338C4();
    // Stand-in for a stripped inline whose -1.0f stays at the end of the
    // unit's float constants.
    static TFLOAT UnkStripped() TSTRIPPED;

    TFLOAT m_fUnk170;            // 0x170: accumulated animation time
    TINT m_iUnk174;              // 0x174: the ghost variant (1)
    TUnk7F1F6E64 m_oUnk178;      // 0x178..0x18B: the portal's effect state
    TRef<AModelInstance> m_refUnk18C; // 0x18C: counted "fx_portal_02" model
    TFLOAT m_fUnk190;            // 0x190: the current state's time
    TINT m_iUnk194;              // 0x194: the animation state
    TUINT8 m_aUnk198[0x8];       // 0x198..0x19F
};

#endif
