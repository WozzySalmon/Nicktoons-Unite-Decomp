#ifndef GAME_ADOOMSDAYTROOPER_H
#define GAME_ADOOMSDAYTROOPER_H
class AAIBehaviour;
class AParticleSystemGeneric;
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;

#include "game/AEnemy.h"
#include "game/AShieldDoomsday.h"
#include "game/ADashEffect.h"
#include "toshi/TRef.h"

class AAnimationBreakpoint;
class TPString8;
class TVector4;

// ADoomsdayTrooper (0x610 bytes, align 16; TClass parent AEnemy). Its main
// vtable is lbl_800613A0 (stored at 0x24 by its constructor), its TObject
// vtable lbl_80061948 (0x28) and its ATriggerUtil vtable lbl_80061380
// (0x2F4). vtdecl against AEnemy names the overrides below. The code is in
// src/game/ADoomsdayTrooper.cpp.
class ADoomsdayTrooper : public AEnemy {
public:

    TDECLARE_CLASS();

public:
    ADoomsdayTrooper(TINT a_iUnk = 0);
    virtual ~ADoomsdayTrooper(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void PreRenderUpdate(); // slot 22
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TFLOAT GetGroundCheckRadius(); // slot 27
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void OnDeath(); // slot 46
    virtual TINT CanBeFrozen(); // slot 56
    virtual void OnFrozen(TINT a_iFrozen); // slot 58
    virtual void OnIceCubeBroken(); // slot 59
    virtual void GetShieldOffset(TVector4 &a_rOut); // slot 77
    virtual TFLOAT GetDeceleration(); // slot 87
    virtual void StartKnockback1(); // slot 99
    virtual TBOOL CanBeKnockedDown(); // slot 104
    virtual TBOOL CanBeLaunched(); // slot 105
    virtual void PossessedAttack(); // slot 113
    virtual void PossessedChargeAttack(TINT a_iPressed); // slot 114
    virtual TFLOAT GetChargeTime(); // slot 115
    virtual void PlayStateAnimation(TINT a_iState); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual TINT GetEnemyType(); // slot 145 (pure in AEnemy)
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual void UpdateGetUp(); // slot 149
    virtual TBOOL TakesDamageFrom(TINT a_iKind); // slot 154
    virtual void OnPlayerAttack(ANTWorldEntity *a_pEntity, TINT a_iAttack); // slot 155
    virtual void Die(); // slot 166
    virtual void PutInPoofer(); // slot 167
    virtual void KnockDown(); // slot 170
    virtual void OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iAttack); // slot 174
    virtual TINT IsShieldedType(); // slot 179 (new): ADoomsdayTrooper::IsShieldedType returns 0 in r3

    // Stand-ins for inline members removed by the original linker; their
    // strings and constant stay in this unit's .rodata.
    static TSTRIPPED const TCHAR *UnkStrippedEmpty();
    static TSTRIPPED TFLOAT UnkStrippedMinusOne();

    // Non-virtual helpers, all emitted before the static initialiser.
    void SetDashing(TINT a_iDashing);
    TBOOL HasShield();
    TINT TakeKnockbackFlag();
    TINT IsTrooperShieldUp();

    void AttackFrontOrBack(TINT a_iUnk);
    void AttackFront();
    void FireMissile();
    void Unk7F0D0548();
    void Unk7F0D054C();
    void StartMissileEffect();
    void UpdateMissileEffect(TFLOAT a_fDeltaTime);
    void StopMissileEffect();
    void Unk7F0D0A9C();
    void UpdateCharge(TFLOAT a_fDeltaTime);
    TINT GetStartHealth();
    void SetShieldUp(TINT a_iUnk);

    ADashEffect m_oDashEffect;     // 0x400..0x417: the dash effect
    TINT m_iDashing;             // 0x418
    TINT m_iImpacting;             // 0x41C: 1 between ImpactStart and ImpactEnd
    TINT m_iUnk420;             // 0x420
    AParticleSystemGeneric *m_pMissileEffect;            // 0x424: the missile effect (AParticleSystemGeneric)
    TRef<AModelInstance> m_pModel428; // 0x428
    TFLOAT m_fGlowTurnTime;           // 0x42C
    TINT m_iWeaponTipBone;             // 0x430: "ch_weapon_tip_locator" bone
    TINT m_iWeaponButtBone;             // 0x434: "ch_weapon_butt_locator" bone
    TINT m_iForearmBone;             // 0x438: "c_r_forearm" bone
    // 0x43C: the behaviour's timed stun value and its counter (owner
    // pointer +0x430). The original clears both through the pair's address
    // (`addi rN,this,0x43C; ...; stw 0,4(rN)`), as an inline on the pair.
    struct ADoomsdayStunTimer {
        // Reset is defined first: GCC 2.95 does not inline a member into an
        // inline defined before it in the class.
        void Reset()
        {
            m_fTime = 0.0f;
            m_iCount = 0;
        }
        ADoomsdayStunTimer() { Reset(); }
        // Counts a running time down; true once it drops below 0.
        TBOOL Tick(TFLOAT a_fDeltaTime)
        {
            if (m_fTime > 0.0f) {
                m_fTime -= a_fDeltaTime;
                return m_fTime < 0.0f;
            }
            return TFALSE;
        }
        // The constant is loaded after the count's store, as in the original.
        void Restart()
        {
            m_iCount++;
            m_fTime = 1.5f;
        }
        TFLOAT m_fTime;         // 0x43C
        TINT m_iCount;          // 0x440
    } m_oStunTimer;
    TFLOAT m_fShieldUpDelay;           // 0x444
    TFLOAT m_fUnk448;           // 0x448
    TFLOAT m_fRecoil2;           // 0x44C
    TINT m_iDashStep;             // 0x450
    TUINT8 m_aUnk454[0xC];      // 0x454..0x45F
    AShieldDoomsday m_oShield;  // 0x460..0x5DF
    TUINT8 m_aUnk5E0[0x10];     // 0x5E0..0x5EF
    TFLOAT m_fRecoil;           // 0x5F0: the recoil distance
    TINT m_iKnockback;             // 0x5F4
    TINT m_iUnk5F8;             // 0x5F8
    TINT m_iSpineBone;             // 0x5FC: "c_spine" bone
    TINT m_iFrozenInIce;             // 0x600
    TUINT8 m_aUnk604[0xC];      // 0x604..0x60F
};

#endif
