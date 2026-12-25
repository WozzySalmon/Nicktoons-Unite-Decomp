#ifndef GAME_ACALAMITOUS_H
#define GAME_ACALAMITOUS_H

#include "game/AEnemyBoss.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "game/AVladFistAttack.h"
#include "game/AShrinkRayEffect.h"

class ASSeq;

class ACalamitousBehaviour;
class ACalamitousSchedule;
class APropDoor;
class APropDoorManual;
class AHarvesterWalkBar;
class ACalamitousTurret;
class AShield;
class ACalamitousCollisionEntity;
class ANTEntityManager;

// The final boss (0x890 bytes): a boss with four turrets (one per character),
// four shields and four spawn points. It keeps the current character index at
// 0x41C into most of its four-element arrays. Its vtables are
// _vt.11ACalamitous (0x80071738), _vt.11ACalamitous.7TObject (0x80071CE0) and
// _vt.11ACalamitous.12ATriggerUtil (0x80071718). The unit's code is in game/ACalamitous.cpp.
class ACalamitous : public AEnemyBoss {
    TDECLARE_CLASS();

public:
    ACalamitous();
    virtual ~ACalamitous(); // slot 1: fn_7F1147F4

    virtual TBOOL SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11: fn_7F114EA0
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14: fn_7F119610
    virtual void UpdateVisibility(void *a_pUnk, TINT a_iCount); // slot 20: fn_7F1180B4
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual TVector4 GetCentre(); // slot 29: fn_7F11A6E8
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33: fn_7F115408
    virtual void PostCreate(); // slot 35
    virtual void UpdateAttachments(); // slot 55: fn_7F1152B4
    virtual void PlayStateAnimation(TINT a_iUnk = 0); // slot 133: fn_7F115DCC
    virtual void *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140: fn_7F11561C
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141
    virtual void UpdateFacing(TFLOAT a_fDeltaTime); // slot 144
    virtual TINT GetEnemyType(); // slot 145: fn_7F11A6E0
    virtual TINT IsKnockedDown(); // slot 158: fn_7F11A71C
    virtual TFLOAT GetBossHealthFraction(); // slot 179: fn_7F11A714

    // Non-virtual functions, named after the address of their original code.
    void MoveToCurrentCharacter();
    static void UpdateAttachmentsCallback(void *a_pArg);
    class APlayerEntity *FindClosestFreePlayer();
    void FireTurretShot();
    void UpdateShields(TFLOAT a_fDeltaTime);
    void UpdateTurretFire(TFLOAT a_fDeltaTime);
    void FireArcShot();
    class APlayerEntity *PickTargetPlayer(TFLOAT a_fAngle, TFLOAT a_fMinRange, TFLOAT a_fRange);
    void FireStraightShot();
    void StartTurretLaser(TFLOAT a_fDeltaTime);
    void LobAirBlastGrenade();
    void FireTurretAtPlayer();
    void LobPulseGrenade();
    void PlayTurretDestroyed();
    TMatrix44 GetGunMatrix();
    // The generators' callbacks (the constructor gives them to the four
    // generator props, with the boss as their last argument): destroyed, and
    // switched on or off.
    static void OnGeneratorDestroyed(ANTWorldEntity *a_pGenerator, ACalamitous *a_pBoss);
    static void OnGeneratorToggled(ANTWorldEntity *a_pGenerator, TINT a_iOn, ACalamitous *a_pBoss);
    void UpdateMoveStates(TFLOAT a_fDeltaTime);
    TBOOL HasReachedMoveStart();
    TVector4 GetRandomSpawnPosition();
    void UpdateAimBlend(TFLOAT a_fDeltaTime);
    void AimAtPlayer(TFLOAT a_fMinRange, TFLOAT a_fMaxRange);

    // The boss's schedule component (inline in ACalamitous.cpp; no null
    // check, because the base conversion is of this).
    ACalamitousSchedule *GetSchedule() TSTRIPPED;
    void UpdateShrinkRayGrenades(TFLOAT a_fDeltaTime);
    void DropAirBlastGrenade();
    void MoveShrinkRay(TVector4 &a_rPosition);
    static TFLOAT GetDirectionAndDistance(TVector4 &a_rOut, const TVector4 &a_rFrom, const TVector4 &a_rTo);
    static void ClampDirection(TVector4 &a_rOut, const TVector4 &a_rDir, TFLOAT a_fAngle);
    static TFLOAT GetDistanceAlong(const TVector4 &a_rDir, const TVector4 &a_rFrom, const TVector4 &a_rTo);
    static void TiltDirection(TVector4 &a_rDir, TFLOAT a_fAngle);
    void PlayCharacterSound(TINT a_iUnk, const TVector3 *a_pPosition);
    ACalamitousTurret *GetTurret(TINT a_iUnk);
    void SetMarkersFlag(TINT a_iUnk);

    TFLOAT m_fGrenadeTime; // 0x410
    TFLOAT m_fNextGrenadeTime; // 0x414
    TFLOAT m_fHitDelay; // 0x418
    TINT m_iCharacter;   // 0x41C: the current character (0..3)
    TINT m_aiTurretBones[4]; // 0x420..0x42F: model bone indices
    TINT m_aiMuzzleBones[4]; // 0x430..0x43F: second set of bone indices
    TVector4 m_vecCharacterPosition; // 0x440..0x44F
    TINT m_aiShotAt[3];  // 0x450..0x45B: players already shot at by the homing gun
    TINT m_iShotsFired;      // 0x45C
    TINT m_iTurretShots;      // 0x460
    TFLOAT m_fShotTime;    // 0x464
    TINT m_iLastTarget;      // 0x468: the player PickTargetPlayer picked last time
    TFLOAT m_afShieldTimes[4]; // 0x46C..0x47B: per-shield time before it can come back
    TINT m_aiGeneratorsOn[4]; // 0x47C..0x48B
    TFLOAT m_afTurretTimes[4]; // 0x48C..0x49B: turret activation timers
    TFLOAT m_fSpawnTime; // 0x49C: the time to the next enemy spawn
    TFLOAT m_fMoveTime; // 0x4A0: the time in the current move state
    TFLOAT m_fMoveBackDelay; // 0x4A4: the delay before the move back
    TINT m_iSpawnRow;   // 0x4A8: the row of the spawn table
    TINT m_iSpawnEntry;   // 0x4AC: the next entry of that row
    TVector4 m_vLowPosition; // 0x4B0..0x4BF: where it was when it went up
    TVector4 m_vHighPosition; // 0x4C0..0x4CF: 10 above that
    ACalamitousTurret *m_apTurret[4]; // 0x4D0..0x4DF
    AShield *m_apShield[4]; // 0x4E0..0x4EF: one shield per character
    TINT m_aiCharacterHealth[4]; // 0x4F0..0x4FF: each character's health
    AVladFistAttack m_oFistAttack; // 0x500..0x557: the Vlad fists attack
    TUINT8 m_aUnk558[0x8]; // 0x558..0x55F
    AShrinkRayEffect m_oShrinkRay; // 0x560..0x847: the shrink ray
    TUINT8 m_aUnk848[0x8]; // 0x848..0x84F
    APropDoorManual *m_pArenaDoor; // 0x850: the arena door
    ACalamitousCollisionEntity *m_pCollision854; // 0x854
    TFLOAT m_fHealthFraction; // 0x858
    TFLOAT m_fShownHealthFraction; // 0x85C
    TINT m_iStateFinished; // 0x860
    TFLOAT m_fShotAngle; // 0x864
    TFLOAT m_fTargetDistance; // 0x868: the distance to the target
    TINT m_iCharacterChanges; // 0x86C
    TFLOAT m_fRandomFacing; // 0x870
    TINT m_iOutAnimationDone; // 0x874
    TUINT8 m_aUnk878[0x8]; // 0x878..0x87F
    TVector4 m_vBasePosition; // 0x880..0x88F: its own position
};

#endif
