#ifndef GAME_AWEAPONSHRINKGUNTARGETS_H
#define GAME_AWEAPONSHRINKGUNTARGETS_H

#include "toshi/Defines.h"
#include "toshi/TClass.h"
#include "toshi/TVector4.h"
#include "game/ANTCharEntity.h"
#include "game/AWeaponManager.h"
#include "game/AGameplayData.h"
#include "game/AEntityHash.h"
#include "game/AWeaponFlareGunImpl.h"
#include "game/AEnemyBoss.h"
#include "game/AModelInstance.h"
#include "game/AJellyFishHarvesterBottom.h"
#include "game/APopperVacuum.h"
#include "game/AShockwaveManager.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TRef.h"


// The objects the gun aims at are ANTWorldEntity's: its first vptr is at
// +0x14 (slot 28 gives the aiming radius, slot 33 the target notification,
// slot 41 the boolean test) and TObject's vptr is at +0x18 for GetClass.


// Static data of the aiming code.
extern const TFLOAT g_fMaxFloat;
extern TPString8 g_strLaserFlash;

class AAnimatableObject;
class AAnimationEvent;
class AJellyFishHarvesterBehaviour;
class AJellyFishHarvesterSchedule;
class APropWaterCrater;
class AAnimationBreakpoint;
class TMatrix44;

class AJellyFishHarvester : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    AJellyFishHarvester();
    virtual ~AJellyFishHarvester(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual TINT CanBeShrunk(); // slot 40
    virtual bool IsResizing(); // slot 41
    virtual TINT IsResized(); // slot 42
    virtual void OnDeath(); // slot 46
    virtual TINT CanBeFrozen(); // slot 56
    virtual TFLOAT GetAcceleration(); // slot 86
    virtual TFLOAT GetDeceleration(); // slot 87
    virtual void StartKnockback(TINT a_iKind, const TVector4 *a_pDirection); // slot 98
    virtual void GetTurnSettings(TINT a_iState, TVector4 &a_rOut); // slot 126
    virtual void UpdateScale(TFLOAT a_fDeltaTime); // slot 132
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual void *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual TINT GetEnemyType(); // slot 145
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual TBOOL IsSpawned(); // slot 148
    virtual void ApplyDamage(TINT a_iLifeChange, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition); // slot 150
    virtual TINT IsKnockedDown(); // slot 158
    virtual TFLOAT GetBossHealthFraction(); // slot 179

    // Non-virtual helpers.
    void SetSuckSound(TINT a_iUnk);
    void UpdateBubble(TFLOAT a_fDeltaTime);
    TBOOL ShouldReleaseHeld();
    void SetSuckEffect(TINT a_iUnk);
    void FireCannon();
    void HoldCharacter(ANTCharEntity *a_pEntity);
    TBOOL IsHolding(ANTWorldEntity *a_pEntity);
    void AimCannon();
    void ReleaseAll();
    void ReleaseLast();
    void SetHarvesterState(TINT a_iHarvesterState);
    static void AimCannonCallback(void *a_pArg);

    TINT m_iHarvesterState;             // 0x410: the harvester's state
    TINT m_iGunBone;             // 0x414: the base's nozzle bone
    TINT m_iGunBaseBone;             // 0x418: the base's bubble bone
    TUINT8 m_aUnk41C[4];        // 0x41C..0x41F
    TINT m_iBarrelBone;             // 0x420: the barrel's bone
    TINT m_iNozzleBone;             // 0x424: the nozzle bone
    TUINT8 m_aUnk428[4];        // 0x428..0x42B
    TINT m_iCannonNozzleBone;             // 0x42C
    TFLOAT m_fHealthFraction;           // 0x430
    TFLOAT m_fRechargeTime;           // 0x434
    TFLOAT m_fBubbleTime;           // 0x438
    TFLOAT m_fCannonTime;           // 0x43C
    TFLOAT m_fHoldTime;           // 0x440
    TFLOAT m_fReleaseTime;           // 0x444
    TFLOAT m_fNetScale;           // 0x448
    TUINT8 m_aUnk44C[0x14];     // 0x44C..0x45F
    TVector4 m_vec460;          // 0x460: the direction aimed at
    TVector4 m_vec470;          // 0x470: the last water-crater position
    T2DynamicVector<ANTCharEntity *> m_vec480; // 0x480: the sucked characters
    TFLOAT m_afSuckTimes[4];       // 0x498..0x4A7: their timers
    APropWaterCrater *m_pCrater; // 0x4A8
    TINT m_iUnk4AC;             // 0x4AC
    APopperVacuum m_oVacuum;     // 0x4B0
    TRef<AModelInstance> m_pModel550; // 0x550: the cannon base
    TRef<AModelInstance> m_pModel554; // 0x554: the cannon barrel
    TRef<AModelInstance> m_pModel558; // 0x558: the bubble
    AJellyFishHarvesterBottom *m_pBottom; // 0x55C
    TINT m_iSound;             // 0x560: the sound id, -1 when none
    TUINT8 m_aUnk564[0xC];      // 0x564..0x56F
};

#endif
