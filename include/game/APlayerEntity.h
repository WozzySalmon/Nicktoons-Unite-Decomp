#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ANTCharEntity.h"
#include "toshi/T2DynamicVector.h"

class ANTWorldEntity;
class AWalkerChains;
class AAnimatableObject;
class AAnimationEvent;
class TVector2;
#include "game/ATaggedText.h"
class AMissileEffect;
class AShield;
class ADizzyStars;
class APropBomb;
class AAbilityPod;
struct ATargetQuery;
class AAnimationBreakpoint;
class APlayerMarkerHudElement;
class ACharacterHudElement;
class AFollowPositions;
class ATargetMarkers;
class ALocationIcon;

// A player entity (0x540 bytes; its unit is game/APlayerEntity.cpp, its
// constructor __13APlayerEntityiRC9TPString8). Its own virtual functions, after
// ANTCharEntity's 144, are declared in the order of its main vtable
// (lbl_80058B28, slots 145-198), each under the name of the function in that
// slot; its overrides of earlier slots are not declared. The types are
// guesses (void, no arguments) unless a comment gives the code that shows
// them: fix a slot's type here when your code calls it.
class AWeapon;
class APlayerEntity : public ANTCharEntity {
    TDECLARE_CLASS();

public:

    // The first argument is stored at 0x318, the name goes to ANTCharEntity.
    APlayerEntity(TINT a_iPlayer, const TPString8 &a_rName);
    virtual ~APlayerEntity(); // slot 1 (symbols.txt: _._13APlayerEntity)

    // APlayerEntity's overrides of ANTCharEntity's slots (the argument lists
    // are the parent's). Its unit is game/APlayerEntity.cpp; without these, a
    // player class's vtable would hold the parent's functions in these slots.
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void UpdateVisibility(void *a_pPlanes, TINT a_iCount); // slot 20
    virtual TBOOL IsInFrustum(const TVector4 *a_pPlanes, TINT a_iCount); // slot 21
    virtual TVector4 *GetHalfSize(); // slot 28
    virtual TVector4 GetCentre(); // slot 29
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void PostCreate(); // slot 35
    virtual TINT IsPlayer(); // slot 50
    virtual TINT IsInvulnerable(); // slot 82
    virtual TBOOL SetInvulnerable(TINT a_iInvulnerable); // slot 83
    virtual TBOOL IsGuarded(); // slot 84
    virtual TINT IsAttacking(); // slot 94
    virtual TINT IsShielding(); // slot 97
    virtual void StartKnockback(TINT a_iKind, const TVector4 *a_pDirection); // slot 98
    virtual TBOOL CanBeKnockedDown(); // slot 104
    virtual TBOOL CanBeLaunched(); // slot 105
    virtual void ShowPhased(TINT a_iState); // slot 109
    virtual void AddLife(TINT a_iLife); // slot 122
    virtual TFLOAT Unk7F0804E0(); // slot 124
    virtual TFLOAT Unk7F0804EC(); // slot 125
    virtual void *CreateMotor(); // slot 135

    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void SetState(TINT a_iState, TFLOAT a_fTime); // slot 25
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual void StopActions(void *, TINT, const TVector4 *); // slot 68
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95
    virtual void PlayStateAnimation(TINT a_iState = 0); // slot 133
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime); // slot 141: the movement animation

    // Other functions of this unit that subclasses call.
    TBOOL SetPossessedState(TINT a_iState, TFLOAT a_fTime);
    void UpdateCarryBox(TINT a_iUnk);
    void ClearQueuedVoice();
    // Takes control of a_pTarget (its slot 33 with 0x8B); 1 when it did.
    TINT StartPossession(ANTCharEntity *a_pTarget);
    TINT GetPossessionCost();

    void CreateHUD(TVector2 a_oPos, TVector2 a_oSize, TFLOAT a_f0, TFLOAT a_f1,
                     TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6);
    void AddEnergy(TINT a_iEnergy);
    void ClearVoice();
    // The steps of using the ability pod at 0x410 (slot 11 calls it).
    void UpdatePodUse();
    TBOOL SetInfiniteEnergy(TINT a_iOn);
    TBOOL SetDamageBoost(TINT a_iOn);
    void ClearCarried();
    void Rumble(TINT a_i1, TINT a_i2, TINT a_i3);
    static void VoiceEndedCallback(void *a_pUnk, TINT a_iSound, void *a_pPlayer);
    void CommandFollow();
    void ResetCommandButton();
    void SetChargeRumble(TINT a_iOn);
    void CreateMessageBox();
    void UpdatePendingEnergy(TFLOAT a_fDeltaTime);
    void MoveCarriedBomb();
    // AWeaponPhaseShift reads the weapon state and clears the collision mask.
    TINT IsInsideObstacle();
    void ResetHeldPropLook();
    // ACharacterHudElement's functions (game/ACamera.cpp), called on this object.
    void ShowWeaponPictureHeld();
    void ReleaseWeaponPicture();
    // Called by APlayerInputComponent when a controller event stops its repeats.
    void StruggleAgainstChains();
    void SetShielding(TINT a_iShielding);
    // Called by AGiantClam when it grabs and releases a player.
    void ReleaseBomb(TINT a_iUnk);
    TINT IsShieldUp();
    // The shield in this player's 0x3A8 slot.
    AShield *GetShield();
    ANTWorldEntity *FindTarget(TINT a_iUnk1, TINT a_iUnk2);
    // Helpers of this unit that its slot 33 (APlayerEntity::HandleMessage) calls.
    void Respawn(ANTWorldEntity *a_pSender);
    void DropTokens(ANTWorldEntity *a_pSender);
    // Holds the walker's chains that caught this player (TNULL: freed).
    void SetChains(class AWalkerChains *a_pChains);
    void SpawnAndPossess();
    void CommandAttackTarget();
    void CommandUseSeesaw(class APropSeesaw *a_pSeesaw);
    void SetCharacterId(TINT a_iId);
    void Shrink(TINT a_iShrink);
    // Room in front for the carried bomb.
    TINT CanPlaceBomb(TVector4 *a_pDirection);
    // Slot 149's action-button handling while Danny possesses a character.
    void UpdatePossessedAttackButton(TINT a_iReleased);
    // Slot 11's update while Danny possesses a character.
    void UpdatePossession(TFLOAT a_fDeltaTime);
    // Where an AI-controlled player regroups near the visible leader.
    TINT FindRegroupPosition(TVector4 &a_rPosition);
    // Hands the player to its AI (a_iOn 1) or takes it back.
    void SetAIControlled(TINT a_iOn);
    // True when m_iEnergy and m_iPendingEnergy add up to nothing left (ABob's
    // "FireBubbles" then does nothing).
    TBOOL IsEmpty() const TSTRIPPED;
    // The word at 0x2E4 (the energy that HasEnergy and GetPossessionCost pay from).
    TINT GetEnergy() const TSTRIPPED;
    // ANTCharEntity's slot 33 tests it as a TBOOL before scaling a hit.
    TBOOL HasPendingEnergy() const TSTRIPPED;
    // APlayerBehaviour's ChooseSchedule tests it as a TBOOL (built in a
    // register).
    TBOOL HasChains() const TSTRIPPED;
    // The name is a guess. The unit asks for the vector's Clear before its
    // Begin and End, so something before the destructor's loop calls it.
    void ClearComponents() TSTRIPPED;
    // True when the player has at least a_iCost of m_iEnergy and isn't busy.
    TBOOL HasEnergy(TINT a_iCost);
    // Both clear the player's teleport/harvest state (APlayerEntity::ResetPlayerState,
    // APlayerEntity::EndPossession), called by APropPlayerTeleport.
    void ResetPlayerState();
    void RemoveFollower(ANTWorldEntity *a_pOwner);
    TINT GetNumFollowers();
    void AddFollower(ANTCharEntity *a_pTarget);
    void *GetFollowerPosition(ANTCharEntity *a_pTarget);
    void EndPossession();

    // Adds a component to the list at 0x510.
    void AddComponent(ATargetMarkers *a_pComponent);

    // The aiming direction (see APlayerEntity.cpp).
    static TVector4 GetAimDirection(APlayerEntity *a_pPlayer, const TVector4 &a_rcFrom);

    virtual void SetHumanControlled(TINT a_iControlled); // slot 145: ABob's constructor passes 0
    virtual TBOOL CanJumpAttack(); // slot 146
    virtual TBOOL CanUseWeapon(); // slot 147
    // The button handlers get 0 when the button goes down and 1 when it is let go.
    virtual void OnActionButton(TINT a_iReleased); // slot 148
    virtual void UpdateAttackButton(TINT a_iReleased); // slot 149
    virtual TINT OnShieldButton(TINT a_iOn, TINT a_iRetry); // slot 150: a_iOn 1 = on, else off (a_iRetry: remember the request when the player can't do it yet)
    virtual void OnCommandButton(TINT a_iReleased); // slot 151
    virtual void SwitchToPlayer(TINT a_iPlayer); // slot 152: 5 = none
    virtual TBOOL TryAttack(TINT a_iCharged, ANTWorldEntity *a_pOther); // slot 153
    virtual TINT IsStunEffectOn(); // slot 154
    virtual TBOOL CanSwitchWeapon(); // slot 155
    virtual void OnJumpPressed(); // slot 156
    virtual void OnJumpButton(TINT a_iReleased); // slot 157
    virtual TFLOAT GetEffectHeight() = 0; // slot 158: pure, returns a float (AJimmy's GetEffectHeight loads f1)
    virtual void OnKilledEnemy(); // slot 159
    virtual TBOOL CanSwapPlayer(); // slot 160
    virtual void DropBomb(); // slot 161
    virtual void Attack(TINT); // slot 162
    virtual TBOOL CanAttack(TINT); // slot 163
    virtual TINT UseTarget(ANTWorldEntity *a_pTarget); // slot 164: the player tries to use a_pTarget (1 when it did)
    virtual void PickTarget(TINT a_iCharged); // slot 165: picks the target
    virtual void CommandTeam(); // slot 166
    virtual void PlayChargeAnimation(); // slot 167
    virtual void SetWeaponVisible(TINT); // slot 168
    virtual TBOOL IsIgnored(ANTWorldEntity *a_pEntity); // slot 169
    virtual TINT IsFiringShrinker(); // slot 170
    virtual void UpdateAttackState(); // slot 171
    virtual TINT IgnoresTarget(ANTWorldEntity *a_pOther); // slot 172: AJimmy calls the entity's slots 40 and 42
    // slot 173: scores a_pEntity against the target-finder query (the 16-byte
    // record in game/APlayerEntity.cpp); APlayerEntity::FindTarget passes the entity, the
    // query, its mode and a flag. No other unit overrides or calls it.
    virtual void ConsiderTarget(ANTWorldEntity *a_pEntity, ATargetQuery *a_pQuery, TINT a_iMode, TINT a_iFlag); // slot 173
    virtual void ResetCharge(); // slot 174
    virtual TBOOL CanCharge(); // slot 175
    virtual void StopAttack(); // slot 176: AFlyThroughState::OnInsertion calls it
    virtual TBOOL CanAirAttack(); // slot 177
    virtual void StartJumpAttack(); // slot 178
    virtual TBOOL ShouldPlayIdleAnimation(); // slot 179
    virtual TFLOAT GetIdleDelay(); // slot 180
    virtual void OnIdleAnimation(); // slot 181
    virtual TBOOL ShouldSayOutOfEnergy(); // slot 182
    virtual TBOOL RollVoiceChance(); // slot 183
    virtual TBOOL RollQueuedVoiceChance(); // slot 184
    virtual void SayOutOfEnergy(); // slot 185
    virtual void PlayVoiceCue(); // slot 186
    virtual void QueueVoice(TINT a_iQueuedVoice, TFLOAT a_fQueuedVoiceTime); // slot 187: reads r4 and f1
    virtual void PlaySpecialSound(); // slot 188
    virtual void WalkTo(const TVector4 *a_pPosition, const TVector4 *a_pDirection); // slot 189: walk to a position
    virtual void UpdateWalkTo(TFLOAT a_fDeltaTime); // slot 190
    virtual void EndWalkTo(); // slot 191: ends the walk
    virtual TBOOL CanUseSpecial(); // slot 192
    virtual void UseSpecial(TINT); // slot 193
    virtual AWeapon *GetCurrentWeapon(); // slot 194: returns m_pWeaponInUse
    virtual const TCHAR *GetCharacterName() = 0; // slot 195: pure; returns the character's name ("Bob")
    virtual TINT GetNumIdleAnimations(); // slot 196
    virtual TINT PlayIdleAnimation(TINT); // slot 197
    virtual TINT PlaysPhaseSound(); // slot 198 (returns an int)

    TINT m_iMaxEnergy;                // 0x2E0: starts at 100
    TINT m_iEnergy;               // 0x2E4: AWeaponQuarterBackGear's state test
    TINT m_iFreeEnergy;                // 0x2E8
    TFLOAT m_fRechargeTimer;              // 0x2EC
    TFLOAT m_fPendingEnergyTimer;              // 0x2F0
    TINT m_iPendingEnergy;               // 0x2F4: AWeaponQuarterBackGear's state test
    TINT m_iInfiniteEnergy;                // 0x2F8
    TFLOAT m_fInfiniteEnergyDuration;              // 0x2FC
    TFLOAT m_fInfiniteEnergyTime;              // 0x300
    TINT m_iDamageBoost;                // 0x304
    TFLOAT m_fDamageBoostDuration;              // 0x308
    TFLOAT m_fDamageBoostTime;              // 0x30C
    ACharacterHudElement *m_pHudElement; // 0x310
    TINT m_iCharacterId;                // 0x314: player id copied by APickup2
    TINT m_iPlayerIndex;                // 0x318: the player index used for respawns
    TINT m_iAttackState;                // 0x31C: animation state (ATimmy's weapon/attack state)
    APropBomb *m_pHeldProp;         // 0x320: the bomb a player is carrying
    TUINT8 m_aUnk324[0xC];           // 0x324..0x32F
    TVector4 m_vHeldOffset;              // 0x330: carried prop transform
    TINT m_iHoldingProp;                  // 0x340: the player's held prop flag
    TINT m_iCarryingBox;                  // 0x344
    TUINT8 m_aUnk348[0x350 - 0x348]; // 0x348..0x34F
    TVector4 m_vCarryBoxOffset;              // 0x350
    TVector4 m_vHalfSize;              // 0x360
    TVector4 m_vCollisionCentre;              // 0x370
    TINT m_iCharging;                  // 0x380
    TFLOAT m_fChargeTime;                // 0x384
    TINT m_iFiringShrinker;                  // 0x388
    TFLOAT m_fTimeSinceAttackButton;                // 0x38C
    TINT m_iAttackOnRelease;                  // 0x390
    TINT m_iCommandHeld;                  // 0x394
    TFLOAT m_fCommandHoldTime;                // 0x398
    TINT m_iUnk39C;                  // 0x39C
    TINT m_iChosenPlayer;                  // 0x3A0: compared with a controller slot (APlayerManager::HasChosen)
    TINT m_iShielding;                  // 0x3A4
    AShield *m_pShield;              // 0x3A8: the player's shield
    AShield *m_pInvulnerability;              // 0x3AC: the invulnerability shield
    AMissileEffect *m_pRibbonEffect;         // 0x3B0: a ribbon effect
    ADizzyStars *m_pPlayerDizzyStars;         // 0x3B4: the hand effect
    TINT m_iChargeAnimation;                  // 0x3B8
    TINT m_iIdleCue;                  // 0x3BC
    TUINT8 m_aUnk3C0[0x4];           // 0x3C0..0x3C3
    TFLOAT m_fIdleVoiceDelay;                // 0x3C4
    TINT m_iVoice;                  // 0x3C8: sound handle (AJimmy's slot 159 stops it)
    TINT m_iOutOfEnergyCue;                  // 0x3CC
    TINT m_iVoiceCue;                  // 0x3D0
    TINT m_iQueuedVoice;                  // 0x3D4
    TFLOAT m_fQueuedVoiceTime;                // 0x3D8
    TINT m_iLowHealthVoiceReady;                  // 0x3DC
    TFLOAT m_fLowHealthRumbleTime;                // 0x3E0
    TINT m_iVibration;                  // 0x3E4
    TFLOAT m_fChargeRumbleTime;                // 0x3E8
    TINT m_iUnk3EC;                  // 0x3EC
    TVector4 m_vTurnDirection;              // 0x3F0: the direction slot 190 turns to (w -1: none)
    TINT m_iWalkFinished;                  // 0x400
    TINT m_iWalkReached;                  // 0x404
    TFLOAT m_fWalkTime;                // 0x408
    TINT m_iPodUseStep;                  // 0x40C
    AAbilityPod *m_pAbilityPod;          // 0x410: the ability pod being used (0x40C its step)
    TUINT8 m_aUnk414[0x420 - 0x414]; // 0x414..0x41F
    TVector4 m_vPodPosition;              // 0x420: where the player stands to use a pod
    TINT m_iPullingLever;                  // 0x430
    ANTWorldEntity *m_pLever;       // 0x434: the lever being pulled (slot 138 tells it)
    TUINT8 m_aUnk438[0x43C - 0x438]; // 0x438..0x43B
    TFLOAT m_fUnk43C;                // 0x43C
    TINT m_iPowerupEffect;                  // 0x440: the effect slot (a APowerupEffect *)
    AWeapon *m_pWeaponInUse;              // 0x444: the weapon in use (Danny stores his ghost fist)
    TINT m_iUsingSpecial;                  // 0x448
    ANTCharEntity *m_pPossessedCharacter;      // 0x44C: the character Danny possesses (ADannyBehaviour's slot 25)
    TFLOAT m_fHoldTime;                // 0x450: Danny's damage scale
    TINT m_iPossessionLocked;                  // 0x454
    APlayerMarkerHudElement *m_pPlayerMarker;         // 0x458: the HUD element built by APlayerEntity::CreateMessageBox
    ATaggedText m_oMessage;          // 0x45C..0x4DB: the HUD message's property block
    TINT m_iTokens;                // 0x4DC: ATriggerCounter's slot 43
    AWalkerChains *m_pChains;               // 0x4E0: the entity whose slot 24 APlayerInputComponent reads
    TINT m_iJumped;                  // 0x4E4
    TUINT8 m_aUnk4E8[0x4EC - 0x4E8]; // 0x4E8..0x4EB
    TINT m_iTeamRespawning;                  // 0x4EC
    TINT m_iShieldQueued;                  // 0x4F0
    TFLOAT m_fUnk4F4;                // 0x4F4
    TINT m_iTeamRespawnStep;                  // 0x4F8
    ALocationIcon *m_pLocationIcon;         // 0x4FC: the "LocationIcon" picture
    TINT m_iRecharging;                  // 0x500
    TFLOAT m_fRespawnTime;                // 0x504
    TINT m_iWaitingToRespawn;                  // 0x508
    TINT m_iAttackPressIgnored;                  // 0x50C
    T2DynamicVector<ATargetMarkers *> *m_pTargetMarkers; // 0x510: the five target-finding components
    TINT m_iActionHeld;                  // 0x514: the action button was held while possessing
    TFLOAT m_fPossessionTime;                // 0x518
    AFollowPositions *m_pFollowPositions;         // 0x51C
    TFLOAT m_fIdleTime;                // 0x520
    TINT m_iPlayingIdle;                  // 0x524
    TUINT32 m_uiFlags528;            // 0x528: set by AHardDeathZone
    TINT m_iGrowsBack;                  // 0x52C
    TFLOAT m_fQueuedJumpTime;                // 0x530
    TFLOAT m_fActionDelay;                // 0x534
    TUINT8 m_aUnk538[0x540 - 0x538]; // 0x538..0x53F (the TClass size is 0x540)
};

inline TINT APlayerEntity::GetEnergy() const { return m_iEnergy; }
inline TBOOL APlayerEntity::IsEmpty() const { return m_iEnergy + m_iPendingEnergy <= 0; }
inline TBOOL APlayerEntity::HasPendingEnergy() const { return m_iPendingEnergy != 0; }
inline TBOOL APlayerEntity::HasChains() const { return m_pChains != TNULL; }

#endif
