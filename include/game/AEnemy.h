#ifndef GAME_AENEMY_H
#define GAME_AENEMY_H
class AAnimatableObject;
class AAnimationEvent;
class AAnimationBreakpoint;

#include "game/ANTCharEntity.h"
#include "game/ATriggerUtil.h"
#include "toshi/TDList.h"
#include "toshi/TBitField.h"
#include "game/AAttackSlots.h"

class TPString8;
class AEnemyTrigger;
class TVector4;

class AAnimationBreakpointFrame;

// AEnemy's first base (0x10 bytes): a list node whose links point at itself,
// then 8 bytes the constructor leaves alone. Its real type is unknown.
class TStubBaseNode10 : public TGenericDList::TNode {
public:
    TUINT8 m_aUnk08[0x8]; // 0x8
};

// The base of the enemies (0x400 bytes). Its code is in
// src/game/AEnemy.cpp. The ANTCharEntity part is at 0x10 (vtable pointer at
// 0x24, TObject at 0x28) and ATriggerUtil at 0x2F0. The first slots below
// are the ones whose function differs from ANTCharEntity's, then its new
// slots, 145-178. Slot 34's override is also ATriggerUtil's slot 2 (its
// table for that base is _vt.6AEnemy.12ATriggerUtil).
class AEnemy : public TStubBaseNode10, public ANTCharEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    AEnemy(const TPString8 &a_rName);
    virtual ~AEnemy(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual TBOOL OnFellOutOfWorld(); // slot 15
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    // Slot 33: a hit. a_pUnk is the attacker (its position at 0x48 is the
    // knock-back origin), a_iUnk the kind of attack and a_pOut its position.
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(class AEntityParams *a_pProperties); // slot 34
    virtual TINT CanBeShrunk(); // slot 40
    virtual void OnDeath(); // slot 46
    virtual TBOOL IsHostile(); // slot 52
    virtual TINT CanBeFrozen(); // slot 56: the original returns 0 or 1
    virtual void OnFrozen(TINT a_iFrozen); // slot 58
    virtual void OnIceCubeBroken(); // slot 59
    virtual TBOOL IsPlayerControlled(); // slot 81
    virtual void StartKnockback(TINT a_iKind, const TVector4 *a_pDirection); // slot 98
    virtual void StartKnockback1(); // slot 99
    virtual void StartKnockback2(const TVector4 &a_rcDirection); // slot 100
    virtual void StartKnockback3(const TVector4 &a_rcDirection); // slot 101
    virtual void StartKnockbackFall(TINT a_iState, const TVector4 &a_rcTarget); // slot 102
    virtual TBOOL CanBeKnockedDown(); // slot 104
    virtual TBOOL CanBeLaunched(); // slot 105
    virtual TINT CanBeControlled(); // slot 111
    virtual void SetControlled(TINT a_iOn, TObject *a_pOther); // slot 112: AGhost reads r4 and passes both on
    virtual void *GetLifeStep(); // slot 123
    virtual TVector4 GetHitFlashColour(); // slot 128
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140

    // Plays a reachable animation on the object at 0xE0.
    TBOOL PlayLoopingAnimation(const TPString8 &a_rName);
    // Plays sound a_iSound (and the hit sound) at the enemy.
    void PlayHitSound(TINT a_iSound);
    void StopHitAnimation();
    // Asks the object at 0x3F4 (AHitAnimations::IsDone) for a flag.
    TBOOL IsHitAnimationDone();
    TBOOL GetLurePosition(TVector4 *a_pOut);

    virtual TINT GetEnemyType() = 0; // slot 145: pure (ASyndicateGrunt returns 0, its grunts 1/2/5)
    virtual void NotifyRemoved(); // slot 146
    virtual void Reset(TINT a_iOpaque); // slot 147
    virtual TBOOL IsSpawned(); // slot 148: the phase soldier tests it
    virtual void UpdateGetUp(); // slot 149
    virtual void ApplyDamage(TINT a_iLifeChange, void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition); // slot 150
    virtual void TurnTowardsSelectedEnemy(); // slot 151
    virtual void UpdateDeathFade(TFLOAT a_fTime, TFLOAT a_fDuration); // slot 152
    virtual TBOOL CanAttackTarget(ANTCharEntity *a_pTarget); // slot 153
    virtual TBOOL TakesDamageFrom(TINT a_iKind); // slot 154
    virtual void OnPlayerAttack(ANTWorldEntity *a_pEntity, TINT a_iAttack); // slot 155: AGhost reads an entity in r4; APlayerEntity slot 153 passes itself and its weapon state (0x174)
    virtual void SetFrozen(TINT a_iFrozen); // slot 156
    // Slots 40, 52, 81, 104, 105, 111, 123, 128, 146, 148, 149, 155, 158,
    // 161-164, 174 and 175 are inline: src/game/AEnemy.cpp defines them in
    // the original's order.
    // Slot 157 takes four values in r4-r7 (r5, r6 and r7 are read; AShieldPopper passes the
    // arguments of its slot 33 and a 0): the original returns 0 or 1.
    virtual TINT Stun(void *a_pSender, TINT a_iAttack, const TVector4 *a_pPosition, TINT a_iForce); // slot 157
    virtual TINT IsKnockedDown(); // slot 158: the schedules test its result
    virtual void JumpAwayFrom(const TVector4 &a_rcFrom); // slot 159
    virtual void SetLure(class ADoodleLure *a_pLure); // slot 160
    virtual TBOOL HasLureStarted(); // slot 161
    virtual void SetLureStarted(TBOOL a_bOn); // slot 162
    virtual TBOOL HasLureEnded(); // slot 163
    virtual void SetLureEnded(TBOOL a_bOn); // slot 164
    virtual void ClearLure(); // slot 165
    virtual void Die(); // slot 166
    virtual void PutInPoofer(); // slot 167
    virtual void ReleaseFromPoofer(); // slot 168
    virtual TBOOL IsInHitCooldown(TINT a_iUnk); // slot 169: returns a flag; AGhostRat passes r4
    virtual void KnockDown(); // slot 170
    virtual void EndStun(); // slot 171
    // AEnemy::SetStunEffect tests r4; AGhostPirate's SetStunned passes a flag.
    virtual void SetStunEffect(TINT a_iUnk); // slot 172
    // AEnemy::MeleeAttack reads r4-r7 and f1-f2: every caller passes the facing
    // direction (GetFacing's result) in r4 and a copy of a vector in r7.
    // The parameter order is the one that schedules all five callers'
    // argument set-up like the original (ADoomsdayTrooper, APhaseSoldier,
    // AGhost).
    virtual TBOOL MeleeAttack(const TVector4 &a_rDirection, TFLOAT a_fRadius, TFLOAT a_fUnk2,
                             TINT a_iMessage, TINT a_iUnk2, TVector4 a_vVector); // slot 173
    // AGhost::OnHitBy reads r4 and r5; ADoomsdayTrooper compares r5 with 0x40.
    virtual void OnHitBy(ANTWorldEntity *a_pEntity, TINT a_iAttack); // slot 174
    virtual void SetEnemyOpacity(TFLOAT a_fOpacity); // slot 175
    virtual TINT CanBePossessed(); // slot 176: AGhost's override returns 0/1
    virtual void GoToSleep(); // slot 177
    virtual void MarkForSleep(); // slot 178

    void KnockBackFrom(void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition);
    void TakeDamage(void *a_pAttacker, TINT a_iKind, TVector4 *a_pPosition);
    void DropPickups();

    TUINT8 m_aUnk2F8[8];      // 0x2F8..0x2FF
    // 0x300: bit 0 "Persistant" (slot 148), bits 1 and 2 select the stun
    // times of slot 157.
    TBitField<32> m_oEnemyFlags;
    TUINT8 m_aUnk304[0xC];    // 0x304..0x30F
    AAttackSlots m_oAttackSlots;   // 0x310..0x39F (0x90 bytes with its alignment)
    TINT m_iKnockedDown;           // 0x3A0: slot 158 returns it
    TFLOAT m_fStunTimeLeft;         // 0x3A4
    TFLOAT m_fStunTime;         // 0x3A8: the stun time (slot 157)
    TFLOAT m_fHideTime;         // 0x3AC
    TFLOAT m_fGasHitDelay;         // 0x3B0
    class ADizzyStars *m_pDizzyStars; // 0x3B4: Jack's hand effect; the grunt's destructor releases it
    class APropBreakable *m_pToy; // 0x3B8: the toy the enemy carries, from AToyPool's pool (slots 167/168)
    TINT m_iLastAttack;           // 0x3BC: the last attack kind; cleared by Unk7F0C70A8
    // 0x3C0: slot 46 (AEnemy's and APlankton's) stores the model's forward
    // axis here, scaled. (ADeathZone and AGiantClamBehaviour reach 0x3C4 from
    // the ANTCharEntity part at 0x10, so that is m_oEnemyFlags2.)
    TVector4 m_vKnockDirection;
    TINT m_iFrozen;           // 0x3D0: Jack checks it in slot 11
    // 0x3D4: bit 3 disables AGiantClamBehaviour's target checks; ADeathZone
    // sets bit 2; AZombieBase sets bit 7 on its ghosts with Set (`lwzx`).
    TBitField<32> m_oEnemyFlags2;
    TINT m_iMinPickups;           // 0x3D8: the fewest pickups dropped; cleared by AGhostRat's slot 46
    TINT m_iMaxPickups;           // 0x3DC: the most pickups dropped; cleared by AGhostRat's slot 46
    TUINT m_uiPickupKind;         // 0x3E0: the kind of pickup dropped (the enemy pool's spawn function sets it)
    class ADoodleLure *m_pDoodleLure; // 0x3E4 (slot 160)
    TFLOAT m_fLureTime;         // 0x3E8
    TFLOAT m_fSleepDelay;         // 0x3EC
    // The trigger that spawned this enemy (AEnemyTrigger's slot 11).
    AEnemyTrigger *m_pTrigger; // 0x3F0
    class AHitAnimations *m_pHitAnimations; // 0x3F4: the hit animations
    TFLOAT m_fDamageFlashTime;         // 0x3F8
    TINT m_iAsleep;           // 0x3FC
};

#endif
