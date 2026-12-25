#ifndef GAME_APROPBOMB_H
#define GAME_APROPBOMB_H

#include "game/APropPickupable.h"
#include "game/AModelInstance.h"
#include "game/ANTWorldEntity.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class TPString8;
class ACollisionObject;
class ACollisionModelInstance;
class APlankton;

// A bubble bomb (0x290 bytes), created for APropCalamitousBarrier and thrown
// by AWeaponBubbleWand. Its unit is game/APropBomb.cpp (was
// game/APropBomb.cpp). The overrides are the ones in _vt.9APropBomb that
// differ from APropPickupable's vtable (tools/vtdiff.py); slots 92 and 93
// are new, and are the two the bomb manager calls.
class APropBomb : public APropPickupable {
    TDECLARE_CLASS();

public:
    APropBomb();
    virtual ~APropBomb(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void PreRenderUpdate(); // slot 22
    virtual TVector4 GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor); // slot 31
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual TBOOL CanBePickedUpBy(ANTWorldEntity *a_pOther); // slot 49
    virtual void SetHeldLook(TINT a_iHeld); // slot 84
    virtual TBOOL IsBomb(); // slot 90
    // AWeaponBubbleWand passes its state (unused here).
    virtual void StartFuse(TINT a_iFuseKind); // slot 92
    virtual void Deactivate(); // slot 93: called by the bomb manager

    void PickUp();
    void HitEntitiesInFlight();
    void CreateCollision();
    void CreateModel(TPString8 &a_rName);
    void UpdateFuseSpark();
    void HitEntitiesInBlast();
    void SetCollisionEnabled(TINT a_iEnabled);
    TBOOL IsExplodedBy(ANTWorldEntity *a_pEntity) const;
    TBOOL IsExploding() const;
    void Hide();
    void StartExplosion();

    TINT m_iBombIndex;      // 0x250: the bomb's index, read by the manager
    TINT m_iBombState;      // 0x254: the bomb's state
    TFLOAT m_fFuseTime;    // 0x258: the countdown
    TINT m_iUnk25C;      // 0x25C: passed to the animation's constructor
    TRef<AModelInstance> m_oRef260;    // 0x260
    TRef<AModelInstance> m_oRef264;    // 0x264
    TRef<AModelInstance> m_aRefs268[2]; // 0x268..0x26F
    TFLOAT m_fBombScale;    // 0x270
    TFLOAT m_fSplashOpacity;    // 0x274
    TINT m_iFuseKind;      // 0x278
    TUINT8 m_aUnk27C[4]; // 0x27C..0x27F: keeps the vector 0x10-aligned
    TVector4 m_vBombHalfSize;  // 0x280..0x28F
};

#endif
