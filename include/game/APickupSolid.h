#ifndef GAME_APICKUPSOLID_H
#define GAME_APICKUPSOLID_H

#include "game/APickup2.h"
class ARibbonParticlesEffectView;

class TString8;

// A solid pickup (0x1A0 bytes, 16-byte aligned). It is an APickup2 whose
// slots 11, 72-75 and 77 are replaced; the fields at 0x180..0x19B are a
// short-lived ribbon-particle effect and the timers that count it down. Its
// vtable is _vt.12APickupSolid.7TObject (the TObject at 0x18) and the secondary tables are
// _vt.12APickupSolid.12ATriggerUtil and _vt.12APickupSolid. The code is in
// src/game/APickupSolid.cpp.
class APickupSolid : public APickup2 {
    TDECLARE_CLASS();

public:
    // The non-default constructor calls APickup2's APickup2 with the two
    // forwarded arguments and a_iUnk = 0. The default one is inline: the
    // create functions call only AWorldPropStatic::AWorldPropStatic before setting this class's
    // three vtable pointers.
    APickupSolid(TINT a_iUnk160, const TString8 &a_rName, TFLOAT a_fUnk110);
    // TSTRIPPED keeps the out-of-line copy of this inline constructor out of
    // the unit: the original creates it inline in the two create functions,
    // with no separate function between the static initialiser and dtor.
    APickupSolid() TSTRIPPED;

    // Both are emitted after the static initialiser in the original unit.
    virtual ~APickupSolid() {}
    virtual TINT GetAmount() { return 0; } // slot 73 (APickup2 declares TINT)

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnCollected(); // slot 72
    virtual void Throw(class ANTWorldEntity *a_pThrower, const TVector4 &a_rOffset); // slot 74
    virtual void EndTrail(); // slot 75
    virtual void Activate(); // slot 77

    void StartBlink();
    void UpdateBlink(TFLOAT a_fDeltaTime);
    void UpdateTrail();
    void CreateTrail();
    void DestroyTrail();

    ARibbonParticlesEffectView *m_pRibbon;  // 0x180
    TINT m_iBlinking;           // 0x184
    TINT m_iBlinkVisible;           // 0x188
    TFLOAT m_fBlinkTime;         // 0x18C
    TFLOAT m_fBlinkTimeLeft;         // 0x190
    TFLOAT m_fBlinkDelay;         // 0x194
    TINT m_iBlinksLeft;           // 0x198
    TUINT8 m_aUnk19C[4];      // 0x19C..0x19F
};

inline APickupSolid::APickupSolid() {}

#endif
