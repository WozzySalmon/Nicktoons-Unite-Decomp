#ifndef GAME_ABOB_H
#define GAME_ABOB_H

#include "game/APlayerEntity.h"

class AAIBehaviour;
class AWeaponDoodleBob;
class AWeaponFoamGloves;
class AWeaponWaterSpray;
class AWeaponBubbleWand;
class AAnimatableObject;
class AAnimationBreakpoint;
class AAnimationEvent;
class AParticleEmitter;

// Bob, one of the four player characters (0x5C0 bytes, parent
// APlayerEntity). Its unit, game/ABob.cpp, registers the class with
// TClass. No Toshi decomp has this class, so its own functions are named
// after their vtable slots or their addresses. The overrides keep the
// shared slot names and argument lists from the parent headers.
class ABob : public APlayerEntity {
    TDECLARE_CLASS();

public:
    ABob();
    virtual ~ABob(); // slot 1

    // Overrides of shared slots, in vtable order. The parent function is
    // named in the comment; the types are the parent's declarations.
    virtual TBOOL SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor); // slot 6
    virtual void Tick(TFLOAT); // slot 11
    virtual TINT IsVisible(); // slot 17
    virtual void SetVisible(TINT); // slot 18
    virtual void SetState(TINT, TFLOAT); // slot 25
    virtual TFLOAT GetEyeHeight(); // slot 36
    virtual void OnDeath(); // slot 46
    virtual void UpdateAttachments(); // slot 55
    virtual void StopActions(void *, TINT, const TVector4 *); // slot 68
    // Inline: GCC writes it after the static initialiser, and its 0.4f
    // after the static initialiser's constants.
    virtual TFLOAT GetMarkerHeight() // slot 69
    {
        TFLOAT fHeight = 0.4f;
        TFLOAT fOffset = 0.4f;
        return fHeight - fOffset;
    }
    virtual TINT GetTouchAttack(TINT); // slot 93
    virtual TBOOL SetWeapon(TINT); // slot 95
    virtual TBOOL AttackDrawsHelp(); // slot 116
    virtual void UpdateJumpStates(TFLOAT a_fDeltaTime); // slot 131
    virtual void UpdateScale(TFLOAT a_fDeltaTime); // slot 132
    virtual void PlayStateAnimation(TINT); // slot 133
    virtual AAIBehaviour *CreateBehaviour(); // slot 134
    virtual void CreateSchedule(); // slot 136
    virtual void OnAnimationBreakpoint(AAnimatableObject *a_pObject, AAnimationBreakpoint *a_pBreakpoint); // slot 138
    virtual void OnAnimationEnd(AAnimatableObject *a_pObject, AAnimationEvent *a_pEvent); // slot 140
    virtual void UpdateStateAnimation(TFLOAT); // slot 141
    virtual TBOOL CanJumpAttack(); // slot 146
    virtual TBOOL CanUseWeapon(); // slot 147
    virtual void UpdateAttackButton(TINT); // slot 149
    virtual TBOOL CanSwitchWeapon(); // slot 155
    virtual TFLOAT GetEffectHeight(); // slot 158: pure in the parent
    virtual void OnKilledEnemy(); // slot 159
    virtual TBOOL CanSwapPlayer(); // slot 160
    virtual void Attack(TINT); // slot 162
    virtual TBOOL CanAttack(TINT); // slot 163
    virtual void PlayChargeAnimation(); // slot 167
    virtual void SetWeaponVisible(TINT); // slot 168
    virtual void UpdateAttackState(); // slot 171
    virtual TBOOL CanCharge(); // slot 175
    virtual void StopAttack(); // slot 176
    virtual TBOOL CanAirAttack(); // slot 177
    virtual void PlaySpecialSound(); // slot 188
    virtual TBOOL CanUseSpecial(); // slot 192
    virtual void UseSpecial(TINT); // slot 193
    virtual const TCHAR *GetCharacterName(); // slot 195: pure in the parent
    virtual TINT GetNumIdleAnimations(); // slot 196
    virtual TINT PlayIdleAnimation(TINT); // slot 197
    virtual void SetSoaked(TINT a_iSoaked); // slot 199: new in ABob; sets m_iSoaked

    // Other members of this unit.
    void FireWeapon();
    void Unk7F08D040();
    TBOOL Unk7F08D0C4(TINT);
    void Unk7F08D1A0();
    void DripWater();
    void Unk7F08DEE0(TFLOAT);
    void Unk7F08E034();
    void CreateSoakedModel();
    TBOOL IsAtWater();
    void UseWater(TINT);
    TBOOL CanSoak();
    TBOOL HasSoakUpgrade();

    // ABob's own data starts at 0x540; the fields below 0x540 are in
    // ANTCharEntity.h and APlayerEntity.h.
    TINT m_iHandBone; // 0x540: the right hand ("ch_r_locator")
    TINT m_iEmitterBone;    // 0x544: the emitter joint
    AWeaponBubbleWand *m_pBubbleWand;   // 0x548: the wand
    AWeaponWaterSpray *m_pWaterSpray;   // 0x54C: the water spray
    AWeaponFoamGloves *m_pFoamGloves;   // 0x550: the foam gloves
    AWeaponDoodleBob *m_pDoodleBob; // 0x554: the Doodlebob
    class ASoakSlamShockwave *m_pSlamShockwave; // 0x558: the soak-slam shockwave (its bomb hit)
    TINT m_iSoaked;    // 0x55C: 0 or 1 (soaked)
    AAnimatableObject *m_pSoakedModel; // 0x560: the soaked model
    TINT m_iFloatingUp;    // 0x564
    TINT m_iFloatingDown;    // 0x568
    TINT m_iThrowingWaterbomb;    // 0x56C
    TINT m_aiDripBones[8]; // 0x570..0x58F: drip joint names
    TFLOAT m_fSoakTimer;  // 0x590: the soak timer
    AParticleEmitter *m_pDripEmitter; // 0x594: the drip emitter (DripWater takes a particle from it)
    TINT m_iCanSoakAttack;    // 0x598
    TFLOAT m_fSoakLevel;  // 0x59C: the soak level
    TINT m_iLastKarate;    // 0x5A0: the last random karate animation
    TINT m_iKarateHit;    // 0x5A4
    TINT m_iCharged;    // 0x5A8
    TINT m_iWeaponBeforeSoak;    // 0x5AC
    TINT m_iBobVibration;    // 0x5B0
    TUINT8 m_aUnk5B4[0xC]; // 0x5B4..0x5BF (the TClass size is 0x5C0)
};

#endif
