#ifndef GAME_AABILITYPOD_H
#define GAME_AABILITYPOD_H

#include "game/AAnimatableObject.h"
#include "game/AWorldPropAnimated.h"
#include "game/AModelInstance.h"
#include "game/APlacedParticle.h"
#include "game/AParticleBurst.h"
#include "game/ALinearPair.h"
#include "toshi/TSortedArray.h"
#include "toshi/T2Locale.h"

class APlayerEntity;
class TPString8;
class TPooledString8;
class TPString8Static;
class AEntityParams;

// The hints shown when a player gets an ability: the ability id and its
// localised text, sorted by id.
typedef TKeyedArray<TINT, TWCHAR *> AAbilityPodHints;

class ANamedAnimationSettings;

// A 0x290-byte animated world prop that turns an ability pickup into a
// character-specific effect (ring, volume light or tube), then gives the
// nearest matching player the ability and its hint. Its unit is
// src/game/AAbilityPod.cpp. The names of the inherited virtual functions are
// the ones in AWorldPropAnimated/ANTWorldEntity; everything else is named
// after its address.
class AAbilityPod : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    AAbilityPod();
    virtual ~AAbilityPod();

    virtual void Tick(TFLOAT a_fDeltaTime);       // slot 11
    virtual void PreRenderUpdate();                          // slot 22
    // slot 35 (the original vtable has it there, not in slot 23)
    virtual void PostCreate();
    virtual TVector4 GetReactionForce(const TVector4 &a_rcVec, AMotorComponent *a_pMotor); // slot 31
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition);        // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties);                            // slot 34
    virtual TBOOL CanInteract();                         // slot 48
    virtual TINT PushesCharacters();                          // slot 54
    virtual TFLOAT GetMarkerHeight();                        // slot 69

    void InitColours();

    // Adds the hint text a_iString for ability a_iAbility (the constructor's
    // twelve calls; written straight into the constructor it doesn't match).
    // TSTRIPPED: the original has no copy of it.
    void AddHint(TINT a_iAbility, TINT a_iString) TSTRIPPED;

    void CreateModels();
    void AddPodAnimation(TPString8 *a_pName, AAnimatableObject *a_pAnim, TINT a_iUnk);
    AModelInstance *CreatePlainModel(TPString8 *a_pName);
    AAnimatableObject *CreateAnimatedModel(TPString8 *a_pName);
    void SetPodState(TINT a_iState);
    void ShowPodMessage();
    void Unk7F1201BC(AEntityParams *a_pProperties);
    TBOOL IsOpen();
    TBOOL IsLoopDone();
    TINT IsForAnyPlayer();
    TBOOL IsPlayerNear();

    TINT m_iPickupState;                  // 0x170: the pickup's state (0, 1 or 2)
    TINT m_iAbility;                  // 0x174: the ability id from "Ability"
    AAbilityPodHints m_oHints;       // 0x178
    TINT m_iForAnyPlayer;                  // 0x188: the pickup's activation state
    TFLOAT m_fPodTime;                // 0x18C
    TINT m_iAbilityOwner;                  // 0x190: the ability group
    APlayerEntity *m_pPlayer194;     // 0x194
    TFLOAT m_fBobTime;                // 0x198
    TINT m_iUnk19C;                  // 0x19C
    TVector4 m_vUsePosition;              // 0x1A0
    TINT m_iOldStateHidden;                  // 0x1B0
    TINT m_iNewStateShown;                  // 0x1B4
    TINT m_iHintID;                  // 0x1B8: the "HintID" index
    AAnimatableObject *m_pAnim1BC;   // 0x1BC
    AModelInstance *m_pModel1C0;     // 0x1C0
    AModelInstance *m_pModel1C4;     // 0x1C4
    AModelInstance *m_pModel1C8;     // 0x1C8
    TUINT8 m_aUnk1CC[4];             // 0x1CC..0x1CF
    APlacedParticle m_oGlow;          // 0x1D0..0x1F7
    TUINT8 m_aPad1F8[8];             // 0x1F8..0x1FF
    AParticleBurst m_oGasBurst;          // 0x200..0x257
    TUINT8 m_aPad254[0xC];           // 0x254..0x25F
    TPString8 m_pStr260;             // 0x260
    TPString8 m_pStr264;             // 0x264
    ALinearPair m_oGlowScroll;          // 0x268..0x27B
    ALinearPair m_oScroll;          // 0x27C..0x28F
};

inline TINT AAbilityPod::PushesCharacters() { return 1; }
inline TFLOAT AAbilityPod::GetMarkerHeight() { return (m_iForAnyPlayer != 0) ? -1.4f : -0.4f; }

inline void AAbilityPod::AddHint(TINT a_iAbility, TINT a_iString)
{
    m_oHints.Add(a_iAbility, T2Locale::ms_pSingleton->GetString(a_iString));
}

#endif
