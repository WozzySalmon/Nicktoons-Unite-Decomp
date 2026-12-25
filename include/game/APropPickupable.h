#ifndef GAME_APROPPICKUPABLE_H
#define GAME_APROPPICKUPABLE_H

#include "game/ACarryableProp.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

// The base of the pickupable props. Its unit, game/APropPickupable.cpp, is being
// decompiled as game/APropPickupable.cpp; the constructor is APropPickupable::APropPickupable and
// the destructor APropPickupable::~APropPickupable. The main vtable is _vt.15APropPickupable;
// tools/vtdiff.py against AWorldPropAnimated's gives the overrides below and
// the eight new slots, 84-91 (84-87 are ACarryableProp's pure virtuals).
class APropPickupable : public ACarryableProp {
    TDECLARE_CLASS();

public:
    APropPickupable(TINT a_i188 = 0, TINT a_i18C = 0);
    APropPickupable(TFLOAT a_f190, TINT a_i188, TINT a_i18C, TFLOAT a_f1F8, TFLOAT a_f200);
    virtual ~APropPickupable(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void PostCreate(); // slot 35
    virtual TBOOL CanInteract(); // slot 48
    virtual TBOOL CanBePickedUpBy(ANTWorldEntity *a_pOther); // slot 49

    virtual void SetHeldLook(TINT a_iHeld); // slot 84: the carrier passes 1 on pickup, 0 on release; APropPickupable stores it at 0x1A0
    virtual TBOOL CanBeThrown(); // slot 85: returns m_iCanBeThrown ("CanBeThrown")
    virtual TBOOL IsHeld(); // slot 86: APropBomb's slot 49 tests it
    virtual void OnReleased(); // slot 87
    virtual void CreateAt(TVector4 *a_pVectors, TVector4 *a_pVector, const TCHAR *a_szName, TINT a_iBreakOnThrow, TINT a_iCanBeThrown); // slot 88
    virtual TINT IsThrown(); // slot 89
    virtual TBOOL IsBomb(); // slot 90: APropBomb's override returns 1
    virtual void ResetPickupState(); // slot 91

    void SetHolder(TObject &a_rObject);
    void PickUpBy(TObject &a_rObject);
    void NotifyNearby();
    ANTWorldEntity *FindSnapTo();
    TBOOL IsInsideBox(TVector4 *a_pA, TVector4 *a_pB, TVector4 *a_pC);

    TVector4 m_vPropVelocity; // 0x170: zero in the parent's constructor
    TINT m_iThrown;     // 0x180: APropBomb's helper searches only when it is set
    TFLOAT m_fObjectWeight;   // 0x184: "ObjectWeight"
    TINT m_iDamageEnemies;     // 0x188
    TINT m_iBreakOnThrow;     // 0x18C
    TFLOAT m_fWeight;   // 0x190
    ANTWorldEntity *m_pThrower; // 0x194: the player that threw an APropBomb
    TINT m_iPickupState;     // 0x198: the bomb's pickup state
    TINT m_iIgnoresThrower;     // 0x19C
    TINT m_iHeldLook;     // 0x1A0
    TINT m_iRespawns;     // 0x1A4: APropBomb's helper reports this count
    TINT m_iRespawnOnBreak;     // 0x1A8: "RespawnOnBreak"
    TUINT8 m_aUnk1AC[0x4]; // 0x1AC..0x1AF
    TMatrix44 m_oMat1B0; // 0x1B0: the identity matrix
    TINT m_iRespawnState;      // 0x1F0
    TFLOAT m_fRespawnTime;    // 0x1F4
    TFLOAT m_fDamping;    // 0x1F8
    TINT m_iCanBeThrown;      // 0x1FC: "CanBeThrown"
    TFLOAT m_fGroundFriction;    // 0x200
    TINT m_iOnGround;      // 0x204
    ANTWorldEntity *m_pHitEntity; // 0x208: the entity the bomb hit
    TINT m_iPullingTarget;      // 0x20C: 1 while a target is being pulled in
    ANTWorldEntity *m_pPulledTarget; // 0x210: the target entity
    TUINT8 m_aUnk214[0xC]; // 0x214..0x21F
    TQuaternion m_qTargetRotation; // 0x220: the identity quaternion
    TQuaternion m_qStartRotation; // 0x230: the identity quaternion
    TFLOAT m_fPullRate;      // 0x240
    TFLOAT m_fPullTime;      // 0x244
    TINT m_iBroken;        // 0x248
    TUINT8 m_aUnk24C[0x4]; // 0x24C..0x24F
};

#endif
