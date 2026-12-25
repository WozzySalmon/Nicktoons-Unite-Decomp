#ifndef GAME_APROPINTERACTABLE_H
#define GAME_APROPINTERACTABLE_H

#include "game/ACarryableProp.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/APropTravelator.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"
#include "toshi/TRef.h"
#include "toshi/T2Array.h"
#include "toshi/TQuaternion.h"

class TPString8;
class ANamedAnimation;
class AEntityParams;
class ACollisionObject;
class AModelInstance;
class AGhost;

enum TUnk7F16810C { TUnk7F16810C_0 = 0, TUnk7F16810C_1 = 1 };

// The flags word at 0x1D0 (a one-word bit set, Toshi's TBitField<32>). The
// constructor clears it with a loop that counts down. The setter takes a bit
// number and indexes the word with a_iBit / 32 (the original's
// `li r9, 0; lwzx`); the test IsSet takes a mask.
struct AFlagWord {
    AFlagWord()
    {
        for (TINT i = 0; i >= 0; i--)
            m_au[i] = 0;
    }
    // Sets or clears bit a_iBit (TBitField::Set's form: the word index
    // a_iBit / 32 stays in a register, `li r9, 0; lwzx`).
    void Set(TINT a_iBit, TBOOL a_bSet)
    {
        TUINT32 uiBit = 1 << (a_iBit % 32);
        if (a_bSet)
            m_au[a_iBit / 32] |= uiBit;
        else
            m_au[a_iBit / 32] &= ~uiBit;
    }
    // TTRUE when bit a_iBit is set (TBitField::IsSet's form).
    TBOOL IsBitSet(TINT a_iBit) const
    {
        return (m_au[a_iBit / 32] & (1 << (a_iBit % 32))) != 0;
    }
    // TTRUE when any bit of a_uiMask is set.
    TBOOL IsSet(TUINT32 a_uiMask) const
    {
        TBOOL b = TTRUE;
        if (!(m_au[0] & a_uiMask))
            b = TFALSE;
        return b;
    }
    TUINT32 m_au[1];
};

// A general-purpose world prop with a large set of properties read from its
// "properties" object: weight, hit points, destruction delays, animation and
// trigger names, lists of classes it interacts with and shrink behaviour.
// 0x370 bytes, 16-aligned. Its unit is game/APropInteractable.cpp.
class APropInteractable : public ACarryableProp {
    TDECLARE_CLASS();

public:
    APropInteractable(TINT a_iUnk1 = 0, TINT a_iUnk2 = 0);
    virtual ~APropInteractable(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetMatrix(const TMatrix44 &a_rcTransform); // slot 12
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual TINT IsVisible(); // slot 17
    virtual void SetVisible(TINT a_iVisible); // slot 18
    virtual void PreRenderUpdate(); // slot 22
    virtual void OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup); // slot 32
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34 and ATriggerUtil slot 2
    virtual void PostCreate(); // slot 35
    virtual TFLOAT GetEyeHeight(); // slot 36
    virtual TINT CanBeShrunk(); // slot 40
    virtual bool IsResizing(); // slot 41
    virtual TINT IsResized(); // slot 42
    virtual void OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData); // slot 43
    virtual TINT IsDead(); // slot 45
    virtual TBOOL IsAttackableProp(); // slot 47
    virtual TBOOL CanInteract(); // slot 48
    virtual TBOOL CanBePickedUpBy(ANTWorldEntity *a_pOther); // slot 49
    virtual TINT CanBeFrozen(); // slot 56
    virtual void GetIceCubeSize(TVector4 &a_rOut); // slot 57
    virtual void OnFrozen(TINT a_iFrozen); // slot 58
    virtual void OnIceCubeBroken(); // slot 59
    virtual void SetHalfSize(const TVector4 &a_rcColour); // slot 66
    virtual TFLOAT GetMarkerHeight(); // slot 69

    virtual void SetHeldLook(TINT a_iHeld); // slot 84
    virtual TBOOL CanBeThrown(); // slot 85, inline
    virtual TBOOL IsHeld(); // slot 86, inline
    virtual void OnReleased(); // slot 87
    virtual TINT CanBePickedUp(); // slot 88 (AInteractionMarkers tests the result)
    virtual TBOOL IsPickupHitAttack(TINT a_iAttack); // slot 89
    virtual TBOOL IsShakable(); // slot 90, inline
    virtual void SetHurtsOnTouch(TUnk7F16810C a_eUnk); // slot 91, inline
    virtual void SetShielded(TUnk7F16810C a_eUnk); // slot 92, inline
    virtual AGhost *GetGhost(); // slot 93, inline: m_iGhost
    virtual TBOOL SetGhost(AGhost *a_pGhost); // slot 94: sets m_iGhost if it's 0
    virtual void SetFreezeable(TUnk7F16810C a_eUnk); // slot 95, inline
    // Tells the entities in the splash radius (m_fSplashDamageRadius) that it hit them.
    virtual void ApplySplashDamage(); // slot 96
    virtual TINT GetSplashDamage(); // slot 97, inline

    void RespawnProp();
    void UpdatePhysics(TFLOAT a_fDeltaTime);
    void UpdateRandomAnimation(TFLOAT a_fDeltaTime);
    TBOOL IsHitBy(TObject *a_pObject);
    TBOOL IsInClassList(TObject *a_pObject, TClassVector *a_pList);
    // Throws m_iNoOfPickups pickups of kind m_iPickupType towards the player a_pUnk
    // stands for.
    void ThrowPickups(TINT a_iUnk);
    // Plays the named animation (when the name isn't empty) and keeps its
    // length; a prop at rest goes to state 8.
    void PlayStateNamedAnimation(TPString8 a_strName);
    void TriggerOnUse();
    void TriggerOnBreak();
    void TriggerPropTargets();
    TINT IsBusy();
    void Unk7F1669A0();
    // The index of a size name ("Small", "Medium", "Large"; 0 if none).
    TINT GetSizeByName(const TCHAR *a_szName);
    void Break();
    void FinishBreaking();
    void StartBreakEffects();
    void ThrowDebris();
    // Sets m_iPropMaterial to the index of a material name ("default", "barrel",
    // "wood", ...).
    void SetMaterialByName(const TCHAR *a_szName);
    TFLOAT PlayBreakAnimation();
    // TTRUE when nothing collides at the prop's position.
    TBOOL HasRoomToGrow();
    // The snap-to prop (APropSnapTo) in reach of the entity at 0x184, if any.
    ANTWorldEntity *FindSnapTo();
    // TTRUE when a_rcPos is inside the box a_rcCentre +- a_rcExtent.
    TBOOL IsInsideBoxAt(const TVector4 &a_rcPos, const TVector4 &a_rcCentre, const TVector4 &a_rcExtent);
    TVector4 m_vPropVelocity; // 0x170
    TFLOAT m_fObjectWeight; // 0x180, "ObjectWeight"
    ANTWorldEntity *m_pPropThrower; // 0x184
    TUINT8 m_aUnk188[8]; // 0x188..0x18F
    TVector4 m_vRespawnPosition; // 0x190
    TINT m_iPropState; // 0x1A0: state machine
    TFLOAT m_fRespawn; // 0x1A4, "Respawn"
    TFLOAT m_fRespawnTime; // 0x1A8
    TFLOAT m_fDamping; // 0x1AC
    TFLOAT m_fGroundFriction; // 0x1B0
    TINT16 m_iHitPoints; // 0x1B4, "HitPoints"
    TINT16 m_iHitPointsLeft; // 0x1B6
    TFLOAT m_fSplashDamageRadius; // 0x1B8, "SplashDamageRadius"
    TINT16 m_iSplashDamage; // 0x1BC, "SplashDamage"
    TUINT8 m_aUnk1BE[2]; // 0x1BE..0x1BF
    TFLOAT m_fUnk1C0; // 0x1C0
    TUINT8 m_aUnk1C4[4]; // 0x1C4..0x1C7
    TFLOAT m_fDestructionDelay; // 0x1C8, "DestructionDelay"
    TFLOAT m_fDestructionTime; // 0x1CC
    AFlagWord m_oFlags1D0; // 0x1D0: flags
    TINT m_iType1D4; // 0x1D4
    TPString8 m_strAnimationOnDestroy; // 0x1D8: an animation name
    TPString8 m_strAnimationOnInteract; // 0x1DC
    TPString8 m_strAnimationOnTouch; // 0x1E0: the animation played on touch
    TPString8 m_strAnimationOnTrigger; // 0x1E4: the animation played on slot 43
    TPString8 m_strAnimationOnAttack; // 0x1E8
    TFLOAT m_fHitCooldown; // 0x1EC
    TFLOAT m_fShrinkTime; // 0x1F0: shrink timer
    TRef<AModelInstance> m_pFilter1F4; // 0x1F4
    ACollisionObject *m_pFilter1F8; // 0x1F8
    ACollisionObject *m_pFullSizeCollision; // 0x1FC: the collision object to put back at 0x20
    TINT m_iShrinkState; // 0x200: shrink state
    TUINT8 m_aUnk204[0xC]; // 0x204..0x20F
    TVector4 m_vShrinkScale; // 0x210: shrink scale
    TFLOAT m_fRattleTime; // 0x220
    TFLOAT m_fRattleDelay; // 0x224
    TUINT8 m_aUnk228[8]; // 0x228..0x22F
    TVector4 m_vShrunkenScale; // 0x230
    TFLOAT m_fScaleProgress; // 0x240
    TINT16 m_iNoOfPickups; // 0x244, "NoOfPickups"
    TINT16 m_iPickupType; // 0x246, "PickupType"
    TINT m_iBroken; // 0x248
    TPString8 m_strPickupTarget24C; // 0x24C, "PickupTarget"
    ANTWorldEntity *m_pPickupTarget; // 0x250: the entity named by "PickupTarget"
    TClassVector m_oClasses254; // 0x254, "CanTriggerOnTouch"
    TClassVector m_oClasses26C; // 0x26C, "CanTriggerOnSpecialAttack"
    TClassVector m_oClasses284; // 0x284, "CanDamageOnAttack"
    TClassVector m_oClasses29C; // 0x29C, "CanAnimateOnAttack"
    TINT m_iCauseDamageOnTouch; // 0x2B4, "CauseDamageOnTouch"
    TFLOAT m_fRandomAnimationDelay; // 0x2B8
    TINT16 m_iNumRandomAnimations; // 0x2BC: number of random animations
    TUINT8 m_aUnk2BE[2]; // 0x2BE..0x2BF
    TString8 m_strRandomAnimation; // 0x2C0
    TFLOAT m_fMaxRandomAnimTime; // 0x2CC, "MaxRandomAnimTime"
    TFLOAT m_fMinRandomAnimTime; // 0x2D0, "MinRandomAnimTime"
    TFLOAT m_fInitialDelayRandomAnim; // 0x2D4, "InitialDelayRandomAnim"
    // 0x2D8: the ghost hiding in the prop (told when the prop is hit). An
    // integer, not a pointer: with a pointer member the constructor's code
    // differs (the flag stores lose their base register).
    TINT m_iGhost;
    T2Array<TPString8, 5> m_aAnimations2DC; // 0x2DC..0x2EF, "RandomAnimations"
    ANamedAnimation *m_apAnimations2F0[5]; // 0x2F0..0x303: built from m_aAnimations2DC
    ANamedAnimation *m_pAnimation304; // 0x304
    TFLOAT m_fGhostAlphaTime; // 0x308: ghost alpha timer
    ANTWorldEntity *m_pMovingTo; // 0x30C: an entity the prop is moving to (cleared on arrival)
    TQuaternion m_qTargetRotation; // 0x310: a rotation read from the transform (PostCreate)
    TQuaternion m_qStartRotation; // 0x320: the same, read first
    TFLOAT m_fPullRate; // 0x330
    TFLOAT m_fPullTime; // 0x334
    TPString8 m_strAnimationOnFrozen; // 0x338
    ANamedAnimation *m_pAnimation33C; // 0x33C
    TINT m_iCallback; // 0x340: a function, or 0
    TINT m_iCallbackArg; // 0x344: what it is called with
    TINT m_iPropMaterial; // 0x348: the material (SetMaterialByName); picks the explosion effect
    TINT m_aiBones34C[4]; // 0x34C..0x35B: the explosion bone indices (-1: the prop's position)
    TINT m_iNumExplosions; // 0x35C: the number of explosions
    TINT m_iLastAttack; // 0x360
    TUINT8 m_aUnk364[0xC]; // 0x364..0x36F
};


// Unk87 and the inline Unk91/92/95 are defined in game/APropInteractable.cpp.

#endif
