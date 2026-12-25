#ifndef GAME_APROPBREAKABLE_H
#define GAME_APROPBREAKABLE_H

#include "game/APropPickupable.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemy.h"
#include "game/AAnimatableObjectView.h"
#include "game/ATimmyWeapon.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TPString8.h"

class AEntityParams;

// One 8-byte entry of the damage-timer vector at APropBreakable+0x270: an
// attack kind and its remaining lifetime.
struct ADamageTimer {
    ADamageTimer() : m_fTime(0.0f) {}
    ADamageTimer(TINT a_iKey, TFLOAT a_fTime)
        : m_iAttacker(a_iKey), m_fTime(a_fTime)
    {
    }

    TBOOL operator==(const ADamageTimer &a_rOther) const { return m_iAttacker == a_rOther.m_iAttacker; }

    TINT m_iAttacker;  // 0x0
    TFLOAT m_fTime; // 0x4
};

// Placeholder for the enemy-like object whose slot 179 the breaking and
// interactable props call (each keeps one, slots 93 and 94); named after
// Unk94's address (the function that stores it). Slot 179 gets the props'
// slot-33 arguments (APropInteractable passes them on unchanged).
class APropHitListener : public AEnemy {
public:
    APropHitListener();
    virtual void OnPropHit(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut);
};

// A prop that breaks after taking enough hits of particular kinds. It can
// drop a pickup, and spawns debris when it finally breaks. Its unit is
// game/APropBreakable.cpp. The overrides are the ones in lbl_80087978 that
// differ from APropPickupable's vtable (tools/vtdiff.py); the destructor is
// also in TObject's and ATriggerUtil's vtables.
class APropBreakable : public APropPickupable {
    TDECLARE_CLASS();

public:
    APropBreakable();
    virtual ~APropBreakable(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void PostCreate(); // slot 35
    virtual TINT IsDead(); // slot 45
    virtual TBOOL IsAttackableProp(); // slot 47
    virtual TBOOL CanBePickedUpBy(ANTWorldEntity *a_pOther); // slot 49
    virtual void ResetPickupState(); // slot 91
    virtual void CreateWithHealth(const TMatrix44 &a_rcMatrix, const TVector4 &a_rcVec, const TCHAR *a_szModel, TINT a_iUnk); // slot 92
    virtual APropHitListener *GetHitListener(); // slot 93
    virtual TBOOL SetHitListener(APropHitListener *a_pTarget); // slot 94
    virtual void RestoreHealth(); // slot 95
    virtual void Break(); // slot 96

    void DropPickup();
    void HitOwner(ANTWorldEntity *a_pEntity, TINT a_iUnk);

    // The "" after "bad_alloc" and the trailing zero float come from inline
    // members the original linker removed.
    const TCHAR *UnkStrippedString() TSTRIPPED;
    TFLOAT UnkStrippedZero2() TSTRIPPED;

    TFLOAT m_fMinThrowSpeed; // 0x250
    TFLOAT m_fMaxThrowSpeed; // 0x254
    TPString8 m_str258; // 0x258
    TINT m_iMaterialKind; // 0x25C
    TINT m_iPickup; // 0x260
    TINT m_iHitPoints; // 0x264
    TINT m_iHitPointsLeft; // 0x268
    APropHitListener *m_pHitListener; // 0x26C
    T2DynamicVector<ADamageTimer> m_oVec270; // 0x270
    ANamedAnimation *m_pBreakAnimation; // 0x288
    TINT m_iBreakRequested; // 0x28C
    TINT m_iPreviousBreakRequested; // 0x290
    TBOOL m_bPickupable; // 0x294
    TINT m_iBreakSound; // 0x298
    TUINT8 m_aPad29C[4]; // 0x29C
};

inline const TCHAR *APropBreakable::UnkStrippedString() { return ""; }
inline TINT APropBreakable::IsAttackableProp() { return 1; }
inline APropHitListener *APropBreakable::GetHitListener() { return m_pHitListener; }
inline void APropBreakable::RestoreHealth() { m_iHitPointsLeft = m_iHitPoints; }
inline TINT APropBreakable::IsDead() { return m_iHitPointsLeft <= 0 ? 1 : 0; }

#endif
