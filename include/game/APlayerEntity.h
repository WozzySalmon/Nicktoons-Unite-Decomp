#ifndef GAME_APLAYERENTITY_H
#define GAME_APLAYERENTITY_H

#include "game/ANTCharEntity.h"
#include "toshi/T2DynamicVector.h"

struct TUnkHudPair;
#include "game/TUnk7F0124B0.h"
class TUnk7F1E6BEC;
class AShield;
class TUnk7F1E5D34;
class TUnk7F1E6BEC;
class APropBomb;
class AAbilityPod;
struct TUnk7F09D4ECQuery;
class AAnimationBreakpoint;
class TUnk7F01DBCC;
class TUnk7F0A8010;
class TUnk7F08861C;
class TUnk7F21B410;

// A player entity (0x540 bytes; its unit is game/Unk7F09B16C.cpp, its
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
    // are the parent's). Its unit, game/Unk7F09B16C.cpp, is still the
    // original's code; without these, a player class's vtable would hold
    // the parent's functions in these slots.
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void UpdateVisibility(void *a_pUnk, TINT a_iCount); // slot 20
    virtual TBOOL IsInFrustum(const TVector4 *a_pPlanes, TINT a_iCount); // slot 21
    virtual TVector4 *GetHalfSize(); // slot 28
    virtual TVector4 GetCentre(); // slot 29
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F0A13D8"); // slot 33
    virtual void PostCreate(); // slot 35
    virtual TINT Unk7F0846AC(); // slot 50
    virtual TINT IsInvulnerable(); // slot 82
    virtual TBOOL SetInvulnerable(TINT a_iUnk) __asm__("fn_7F0A4EBC"); // slot 83
    virtual TBOOL Unk7F07DB8C(); // slot 84
    virtual TINT IsAttacking(); // slot 94
    virtual TINT IsShielding(); // slot 97
    virtual void StartKnockback(TINT a_iUnk, const TVector4 *a_pUnk); // slot 98
    virtual TBOOL Unk7F080464(); // slot 104
    virtual TBOOL Unk7F08046C(); // slot 105
    virtual void Unk7F07F678(TINT a_iUnk) __asm__("fn_7F0A4E68"); // slot 109
    virtual void AddLife(TINT a_iUnk) __asm__("fn_7F0A33AC"); // slot 122
    virtual TFLOAT Unk7F0804E0(); // slot 124
    virtual TFLOAT Unk7F0804EC(); // slot 125
    virtual void *CreateMotor(); // slot 135

    virtual TBOOL SetInSequence(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3); // slot 6
    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetVisible(TINT a_iUnk); // slot 18
    virtual void SetState(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F0A07C4"); // slot 25
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual void StopActions(TINT, TINT, TINT); // slot 68
    virtual TBOOL SetWeapon(TINT a_iState); // slot 95
    virtual void PlayStateAnimation(TINT a_iUnk = 0); // slot 133
    virtual void OnAnimationBreakpoint(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk); // slot 138
    virtual void OnAnimationEnd(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry); // slot 140
    virtual void UpdateStateAnimation(TFLOAT a_fDeltaTime) __asm__("fn_7F0A1DC0"); // slot 141: the movement animation

    // Other functions of this unit that subclasses call.
    TBOOL SetPossessedState(TINT a_iState, TFLOAT a_fTime);
    void UpdateCarryBox(TINT a_iUnk);
    void ClearQueuedVoice();
    // Takes control of a_pTarget (its slot 33 with 0x8B); 1 when it did.
    TINT StartPossession(ANTCharEntity *a_pTarget);
    TINT Unk7F0A6908();

    void CreateHUD(TUnkHudPair a_oPos, TUnkHudPair a_oSize, TFLOAT a_f0, TFLOAT a_f1,
                     TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6) __asm__("fn_7F0A00C4");
    void AddEnergy(TINT a_iUnk);
    void ClearVoice();
    // The steps of using the ability pod at 0x410 (slot 11 calls it).
    void UpdatePodUse();
    TBOOL SetInfiniteEnergy(TINT a_iOn);
    TBOOL SetDamageBoost(TINT a_iOn);
    void ClearCarried();
    void Rumble(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3);
    static void VoiceEndedCallback(void *a_pUnk, TINT a_iSound, void *a_pPlayer);
    void CommandFollow();
    void ResetCommandButton();
    void SetChargeRumble(TINT a_iOn);
    void Unk7F09F8C8() __asm__("fn_7F09F8C8");
    void UpdatePendingEnergy(TFLOAT a_fDeltaTime);
    void MoveCarriedBomb();
    // AWeaponPhaseShift reads the weapon state and clears the collision mask.
    TINT Unk7F0A34A8() __asm__("fn_7F0A34A8");
    void Unk7F0A55FC();
    // TUnk7F01D234's functions (game/ACamera.cpp), called on this object.
    void ShowWeaponPictureHeld() __asm__("ShowWeaponPictureHeld__12TUnk7F01D234");
    void ReleaseWeaponPicture() __asm__("ReleaseWeaponPicture__12TUnk7F01D234");
    // Called by APlayerInputComponent when a controller event stops its repeats.
    void StruggleAgainstChains();
    void SetShielding(TINT a_iUnk);
    // Called by AGiantClam when it grabs and releases a player.
    void ReleaseBomb(TINT a_iUnk);
    TINT IsShieldUp();
    // The shield in this player's 0x3A8 slot (fn_7F0A5660).
    AShield *GetShield();
    ANTWorldEntity *FindTarget(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0A0CE8");
    // Helpers of this unit that its slot 33 (fn_7F0A13D8) calls.
    void Respawn(ANTWorldEntity *a_pSender) __asm__("fn_7F0A2758");
    void DropTokens(ANTWorldEntity *a_pSender) __asm__("fn_7F0A2940");
    // Holds the walker's chains that caught this player (TNULL: freed).
    void SetChains(class TUnk7F1EA950 *a_pChains);
    void SpawnAndPossess();
    void CommandAttackTarget();
    void CommandUseSeesaw(class APropSeesaw *a_pSeesaw);
    void SetCharacterId(TINT a_iId);
    void Shrink(TINT a_iUnk) __asm__("fn_7F0A6F44");
    // Room in front for the carried bomb.
    TINT CanPlaceBomb(TVector4 *a_pDirection);
    // Slot 149's action-button handling while Danny possesses a character.
    void UpdatePossessedAttackButton(TINT a_iPressed);
    // Slot 11's update while Danny possesses a character.
    void UpdatePossession(TFLOAT a_fDeltaTime);
    // Where an AI-controlled player regroups near the visible leader.
    TINT FindRegroupPosition(TVector4 &a_rPosition);
    // Hands the player to its AI (a_iOn 1) or takes it back.
    void SetAIControlled(TINT a_iOn);
    // True when m_iUnk2E4 and m_iUnk2F4 add up to nothing left (ABob's
    // "FireBubbles" then does nothing).
    TBOOL IsEmpty() const TSTRIPPED;
    // The word at 0x2E4 (the energy that HasEnergy and Unk7F0A6908 pay from).
    TINT GetUnk2E4() const TSTRIPPED;
    // ANTCharEntity's slot 33 tests it as a TBOOL before scaling a hit.
    TBOOL HasUnk2F4() const TSTRIPPED;
    // APlayerBehaviour's fn_7F0B1334 tests it as a TBOOL (built in a register).
    TBOOL HasUnk4E0() const TSTRIPPED;
    // The name is a guess. The unit asks for the vector's Clear before its
    // Begin and End, so something before the destructor's loop calls it.
    void ClearComponents() TSTRIPPED;
    // True when the player has at least a_iCost of m_iUnk2E4 and isn't busy.
    TBOOL HasEnergy(TINT a_iCost);
    // Both clear the player's teleport/harvest state (fn_7F0A33DC,
    // fn_7F0A5E1C), called by APropPlayerTeleport.
    void ResetPlayerState();
    void RemoveFollower(ANTWorldEntity *a_pOwner);
    TINT GetNumFollowers();
    void AddFollower(ANTCharEntity *a_pTarget);
    void *GetFollowerPosition(ANTCharEntity *a_pTarget);
    void EndPossession();

    // fn_7F09B870: adds a component to the list at 0x510.
    void AddComponent(TUnk7F08861C *a_pComponent);

    // The aiming direction (see APlayerEntity.cpp).
    static TVector4 GetAimDirection(APlayerEntity *a_pPlayer, const TVector4 &a_rcFrom);

    virtual void SetHumanControlled(TINT a_iUnk); // slot 145: ABob's constructor passes 0
    virtual TBOOL CanJumpAttack(); // slot 146
    virtual TBOOL CanUseWeapon(); // slot 147
    virtual void OnActionButton(TINT a_iUnk); // slot 148
    virtual void UpdateAttackButton(TINT a_iPressed); // slot 149
    virtual TINT OnShieldButton(TINT a_iOn, TINT a_iRetry) __asm__("fn_7F09D14C"); // slot 150: a_iOn 1 = on, else off (a_iRetry: remember the request when the player can't do it yet)
    virtual void OnCommandButton(TINT a_iUnk) __asm__("fn_7F0A2D5C"); // slot 151
    virtual void SwitchToPlayer(TINT a_iPlayer) __asm__("fn_7F0A2DE0"); // slot 152: fn_7F0A2DE0 reads the player index in r4 (5 = none)
    virtual TBOOL TryAttack(TINT a_iUnk, ANTWorldEntity *a_pOther); // slot 153
    virtual TINT Unk7F0A3AE0(); // slot 154
    virtual TBOOL Unk7F0A3BDC(); // slot 155
    virtual void Unk7F0A3CFC(); // slot 156
    virtual void Unk7F0A3D8C(TINT a_iUnk); // slot 157
    virtual TFLOAT GetEffectHeight() = 0; // slot 158: pure, returns a float (AJimmy's fn_7F0997C4 loads f1)
    virtual void Unk7F0A7654(); // slot 159
    virtual TBOOL Unk7F0A56A8(); // slot 160
    virtual void DropBomb(); // slot 161
    virtual void Attack(TINT); // slot 162
    virtual TBOOL CanAttack(TINT); // slot 163
    virtual TINT UseTarget(void *a_pTarget) __asm__("fn_7F09BDF0"); // slot 164: the player tries to use a_pTarget (1 when it did)
    virtual void PickTarget(TINT a_iUnk); // slot 165: picks the target
    virtual void CommandTeam(); // slot 166
    virtual void PlayChargeAnimation(); // slot 167
    virtual void SetWeaponVisible(TINT); // slot 168
    virtual TBOOL IsIgnored(ANTWorldEntity *a_pEntity); // slot 169
    virtual TINT Unk7F0A76F0(); // slot 170
    virtual void UpdateAttackState(); // slot 171
    virtual TINT IgnoresTarget(ANTWorldEntity *a_pOther); // slot 172: AJimmy calls the entity's slots 40 and 42
    // slot 173: scores a_pEntity against the target-finder query (the 16-byte
    // record in game/APlayerEntity.cpp); fn_7F0A0CE8 passes the entity, the
    // query, its mode and a flag. No other unit overrides or calls it.
    virtual void ConsiderTarget(ANTWorldEntity *a_pEntity, TUnk7F09D4ECQuery *a_pQuery, TINT a_iMode, TINT a_iFlag); // slot 173
    virtual void ResetCharge(); // slot 174
    virtual TBOOL CanCharge(); // slot 175
    virtual void StopAttack(); // slot 176: AFlyThroughState::OnInsertion calls it
    virtual TBOOL CanAirAttack(); // slot 177
    virtual void StartJumpAttack(); // slot 178
    virtual TBOOL ShouldPlayIdleAnimation(); // slot 179
    virtual TFLOAT GetIdleDelay(); // slot 180
    virtual void Unk7F0A3F30() __asm__("fn_7F0A3F30"); // slot 181
    virtual TBOOL ShouldSayOutOfEnergy(); // slot 182
    virtual TBOOL Unk7F0A4044(); // slot 183
    virtual TBOOL Unk7F0A4120(); // slot 184
    virtual void SayOutOfEnergy() __asm__("fn_7F0A41E4"); // slot 185
    virtual void Unk7F0A428C() __asm__("fn_7F0A428C"); // slot 186
    virtual void QueueVoice(TINT a_iUnk, TFLOAT a_fUnk); // slot 187: reads r4 and f1
    virtual void PlaySpecialSound(); // slot 188
    virtual void WalkTo(const TVector4 *a_pPosition, const TVector4 *a_pDirection); // slot 189: walk to a position
    virtual void UpdateWalkTo(TFLOAT a_fDeltaTime); // slot 190
    virtual void EndWalkTo(); // slot 191: ends the walk
    virtual TBOOL CanUseSpecial(); // slot 192
    virtual void UseSpecial(TINT); // slot 193
    virtual AWeapon *GetCurrentWeapon(); // slot 194: returns m_pUnk444
    virtual const TCHAR *GetCharacterName() = 0; // slot 195: pure; returns the character's name ("Bob")
    virtual TINT GetNumIdleAnimations(); // slot 196
    virtual TINT PlayIdleAnimation(TINT); // slot 197
    virtual TINT Unk7F0A772C(); // slot 198 (returns an int)

    TINT m_iUnk2E0;                // 0x2E0: starts at 100
    TINT m_iUnk2E4;               // 0x2E4: AWeaponQuarterBackGear's state test
    TINT m_iUnk2E8;                // 0x2E8
    TFLOAT m_fUnk2EC;              // 0x2EC
    TFLOAT m_fUnk2F0;              // 0x2F0
    TINT m_iUnk2F4;               // 0x2F4: AWeaponQuarterBackGear's state test
    TINT m_iUnk2F8;                // 0x2F8
    TFLOAT m_fUnk2FC;              // 0x2FC
    TFLOAT m_fUnk300;              // 0x300
    TINT m_iUnk304;                // 0x304
    TFLOAT m_fUnk308;              // 0x308
    TFLOAT m_fUnk30C;              // 0x30C
    TINT m_iUnk310;                // 0x310: read by APlayerInputComponent's camera-key handler
    TINT m_iUnk314;                // 0x314: player id copied by APickup2
    TINT m_pUnk318;                // 0x318: the player index used for respawns
    TINT m_iUnk31C;                // 0x31C: animation state (ATimmy's weapon/attack state)
    APropBomb *m_pUnk320;         // 0x320: the bomb a player is carrying
    TUINT8 m_aUnk324[0xC];           // 0x324..0x32F
    TVector4 m_vUnk330;              // 0x330: carried prop transform
    TINT m_iUnk340;                  // 0x340: the player's held prop flag
    TINT m_iUnk344;                  // 0x344
    TUINT8 m_aUnk348[0x350 - 0x348]; // 0x348..0x34F
    TVector4 m_vUnk350;              // 0x350
    TVector4 m_vUnk360;              // 0x360
    TVector4 m_vUnk370;              // 0x370
    TINT m_iUnk380;                  // 0x380
    TFLOAT m_fUnk384;                // 0x384
    TINT m_iUnk388;                  // 0x388
    TFLOAT m_fUnk38C;                // 0x38C
    TINT m_iUnk390;                  // 0x390
    TINT m_iUnk394;                  // 0x394
    TFLOAT m_fUnk398;                // 0x398
    TINT m_iUnk39C;                  // 0x39C
    TINT m_iUnk3A0;                  // 0x3A0: compared with a controller slot (TUnk80195D14::HasChosen)
    TINT m_iUnk3A4;                  // 0x3A4
    AShield *m_pUnk3A8;              // 0x3A8: the player's shield
    AShield *m_pUnk3AC;              // 0x3AC: the invulnerability shield
    TUnk7F1E6BEC *m_pUnk3B0;         // 0x3B0: a ribbon effect
    TUnk7F1E5D34 *m_pUnk3B4;         // 0x3B4: the hand effect
    TINT m_iUnk3B8;                  // 0x3B8
    TINT m_iUnk3BC;                  // 0x3BC
    TUINT8 m_aUnk3C0[0x4];           // 0x3C0..0x3C3
    TFLOAT m_fUnk3C4;                // 0x3C4
    TINT m_iUnk3C8;                  // 0x3C8: sound handle (AJimmy's slot 159 stops it)
    TINT m_iUnk3CC;                  // 0x3CC
    TINT m_iUnk3D0;                  // 0x3D0
    TINT m_iUnk3D4;                  // 0x3D4
    TFLOAT m_fUnk3D8;                // 0x3D8
    TINT m_iUnk3DC;                  // 0x3DC
    TFLOAT m_fUnk3E0;                // 0x3E0
    TINT m_iUnk3E4;                  // 0x3E4
    TFLOAT m_fUnk3E8;                // 0x3E8
    TINT m_iUnk3EC;                  // 0x3EC
    TVector4 m_vUnk3F0;              // 0x3F0: the direction slot 190 turns to (w -1: none)
    TINT m_iUnk400;                  // 0x400
    TINT m_iUnk404;                  // 0x404
    TFLOAT m_fUnk408;                // 0x408
    TINT m_iUnk40C;                  // 0x40C
    AAbilityPod *m_pUnk410;          // 0x410: the ability pod being used (0x40C its step)
    TUINT8 m_aUnk414[0x420 - 0x414]; // 0x414..0x41F
    TVector4 m_vUnk420;              // 0x420: where the player stands to use a pod
    TINT m_iUnk430;                  // 0x430
    ANTWorldEntity *m_pUnk434;       // 0x434: the lever being pulled (slot 138 tells it)
    TUINT8 m_aUnk438[0x43C - 0x438]; // 0x438..0x43B
    TFLOAT m_fUnk43C;                // 0x43C
    TINT m_iUnk440;                  // 0x440: the effect slot (a TUnk7F1F8870 *)
    AWeapon *m_pUnk444;              // 0x444: the weapon in use (Danny stores his ghost fist)
    TINT m_iUnk448;                  // 0x448
    ANTCharEntity *m_pUnk44C;      // 0x44C: the character Danny possesses (ADannyBehaviour's slot 25)
    TFLOAT m_fUnk450;                // 0x450: Danny's damage scale
    TINT m_iUnk454;                  // 0x454
    TUnk7F01DBCC *m_pUnk458;         // 0x458: the HUD element built by fn_7F09F8C8
    TUnk7F0124B0 m_oUnk45C;          // 0x45C..0x4DB: the HUD message's property block
    TINT m_iUnk4DC;                // 0x4DC: ATriggerCounter's slot 43
    void *m_pUnk4E0;               // 0x4E0: the entity whose slot 24 APlayerInputComponent reads
    TINT m_iUnk4E4;                  // 0x4E4
    TUINT8 m_aUnk4E8[0x4EC - 0x4E8]; // 0x4E8..0x4EB
    TINT m_iUnk4EC;                  // 0x4EC
    TINT m_iUnk4F0;                  // 0x4F0
    TFLOAT m_fUnk4F4;                // 0x4F4
    TINT m_iUnk4F8;                  // 0x4F8
    TUnk7F21B410 *m_pUnk4FC;         // 0x4FC: the "LocationIcon" picture
    TINT m_iUnk500;                  // 0x500
    TFLOAT m_fUnk504;                // 0x504
    TINT m_iUnk508;                  // 0x508
    TINT m_iUnk50C;                  // 0x50C
    T2DynamicVector<TUnk7F08861C *> *m_pUnk510; // 0x510: the five target-finding components
    TINT m_iUnk514;                  // 0x514: the action button was held while possessing
    TFLOAT m_fUnk518;                // 0x518
    TUnk7F0A8010 *m_pUnk51C;         // 0x51C
    TFLOAT m_fUnk520;                // 0x520
    TINT m_iUnk524;                  // 0x524
    TUINT32 m_uiFlags528;            // 0x528: set by AHardDeathZone
    TINT m_iUnk52C;                  // 0x52C
    TFLOAT m_fUnk530;                // 0x530
    TFLOAT m_fUnk534;                // 0x534
    TUINT8 m_aUnk538[0x540 - 0x538]; // 0x538..0x53F (the TClass size is 0x540)
};

inline TINT APlayerEntity::GetUnk2E4() const { return m_iUnk2E4; }
inline TBOOL APlayerEntity::IsEmpty() const { return m_iUnk2E4 + m_iUnk2F4 <= 0; }
inline TBOOL APlayerEntity::HasUnk2F4() const { return m_iUnk2F4 != 0; }
inline TBOOL APlayerEntity::HasUnk4E0() const { return m_pUnk4E0 != TNULL; }

#endif
