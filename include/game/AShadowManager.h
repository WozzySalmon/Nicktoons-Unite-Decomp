#ifndef GAME_ASHADOWMANAGER_H
#define GAME_ASHADOWMANAGER_H

#include "toshi/Defines.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"
#include "toshi/TSingleton.h"
#include "game/AKeyframedValue.h"
#include "game/AParticleEmitter.h"
#include "game/AModelInstance.h"
#include "game/AParticleSystemGeneric.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "game/ALinearPair.h"
#include "game/AColourMarkers.h"

class ANTWorldEntity;
class TString8;

// One 0x30-byte element of the list the singleton at g_pShadowManager keeps.
// Its constructor is AEntityShadow::AEntityShadow (unit game/AEffectManagers.cpp), which links
// the list head to itself and loads the shared model.
class AEntityShadow {
public:
    AEntityShadow(void *a_pOwner, TFLOAT a_fUnk);
    void Update();
    // Clears the shared model pointer (g_pEntityShadowEmitter).
    static void ClearSharedModel();

    struct Link {
        AEntityShadow *m_pUnk0;
        AEntityShadow *m_pUnk4;
        AEntityShadow *m_pUnk8;
    } m_oLink;
    void *m_pOwner;        // 0xC: the entity the marker follows
    AParticle *m_pParticle; // 0x10: the marker's particle, while there is one
    TFLOAT m_fSize;       // 0x14: the particle's size
    TVector4 m_vLastPosition __attribute__((aligned(16))); // 0x20
};

// The object g_pShadowManager points to (constructor AShadowManager::AShadowManager). It keeps a
// list of AEntityShadow at 0x4 and has a virtual destructor.
class AShadowManager : public TSingleton<AShadowManager> {
public:
    AShadowManager();
    virtual ~AShadowManager();
    void AddShadow(void *a_pOwner, TFLOAT a_fUnk);
    void Update();
    void Clear();

    T2DynamicVector<AEntityShadow> m_oList;  // 0x4
};

// Looks up the colour of the effect with the key a_iKey (the name is unknown).
void GetTargetBonePosition(TINT a_iKey, TVector4 *a_pColour) __asm__("GetTargetBonePosition__13ANTCharEntityR8TVector4");

// One of the six 0x124-byte phase glow effects of AGlowManager (constructor
// APhaseGlow::APhaseGlow). Only what the manager reads is named. A glow is free when its
// timer at 0x4 has run out.
class APhaseGlow {
public:
    APhaseGlow();
    virtual ~APhaseGlow();
    void Start(TINT a_iKey);
    void Restart();
    TBOOL Update(TFLOAT a_fDeltaTime);
    void UpdateBillboards();

    TINT m_iKey;                // 0x0
    TFLOAT m_fTimer;            // 0x4
    AKeyframedValue m_oKeys1;      // 0x8
    AKeyframedValue m_oKeys2;      // 0x4C
    AKeyframedValue m_oKeys3;      // 0x90
    AKeyframedValue m_oKeys4;      // 0xD4
    AModelInstance *m_apModels[2]; // 0x118: "fx_phaseglow" and "fx_phaseglowadd"
};

// One of the sixteen 0xA8-byte ring effects (four rows of four) of
// AGlowManager (constructor ARingEffect::ARingEffect). It is free when its timer at 0x14
// has run out.
class ARingEffect {
public:
    ARingEffect();
    TINT Update(TFLOAT a_fDeltaTime);
    void Start(TINT a_iKey, AParticle *a_pUnk1, AParticle *a_pUnk2, AParticle *a_pUnk3, TFLOAT a_fUnk);
    void Restart();
    void FollowEntity();
    // The ring is free while its timer is not above 0 (AGlowManager::FindFreeRing).
    TFLOAT GetTimer() const { return m_fTimer; }

    TINT m_iKey;            // 0x0
    AParticle *m_apParticles[3]; // 0x4
    TFLOAT m_fAngle;        // 0x10
    TFLOAT m_fTimer;        // 0x14
    TFLOAT m_fScale;        // 0x18
    AKeyframedValue m_oCurve1;  // 0x1C
    AKeyframedValue m_oCurve2;  // 0x60
    TFLOAT m_fStartScale;        // 0xA4: the scale Start is given
};

// The object g_pGlowManager points to (constructor AGlowManager::AGlowManager): six glows, then
// four rows of four rings, and the pointers to the emitters in use.
class AGlowManager : public TSingleton<AGlowManager> {
public:
    AGlowManager();
    virtual ~AGlowManager();
    void StartGlow(TINT a_iKey);
    // StartRing with row 2 (AGorillaBehaviour passes its owner).
    void StartStunRing(TINT a_iKey);
    void StartRing(TINT a_iKey, TINT a_iRow, TINT a_bUnk);
    void Update(TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    APhaseGlow *FindFreeGlow();
    ARingEffect *FindFreeRing(TINT a_iRow);
    APhaseGlow *FindGlow(TINT a_iKey);
    ARingEffect *FindRing(TINT a_iKey, TINT a_iRow);

    AParticleEmitter *m_apEmitters[4]; // 0x4
    AParticleEmitter *m_pEmitter;   // 0x14
    APhaseGlow m_aGlows[6];     // 0x18
    ARingEffect m_aRings[4][4];  // 0x6F0
};

// The base of the 0x24-byte particle effects (an emitter system and a second
// system made from two pooled names). The vtable has the destructor, Init
// (ATwinEffect::Init) and Update (ATwinEffect::Update, which re-randomises the particle's
// size between the two limits at 0x0 and 0x4).
class ATwinEffect {
public:
    ATwinEffect();
    ATwinEffect(TFLOAT a_fMin, TFLOAT a_fMax, const TPString8 &a_rName);
    virtual ~ATwinEffect() {}
    virtual void Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection, TINT a_iMode);
    virtual void Update(TFLOAT a_fDeltaTime);

    void Set(const TPString8 &a_rName1, const TPString8 &a_rName2, TFLOAT a_fMin, TFLOAT a_fMax);
    void Set(const TPString8 &a_rName1, TFLOAT a_fMin, TFLOAT a_fMax);
    void SetPosition(const TVector4 &a_rPosition);
    void SetDirection(const TVector4 &a_rDirection);
    void Stop();

    TFLOAT m_fMin;                   // 0x0
    TFLOAT m_fMax;                   // 0x4
    AParticle *m_pParticle;          // 0x8
    AParticleSystemGeneric *m_pSystem;  // 0xC
    AParticleSystemGeneric *m_pSystem2; // 0x10
    TINT m_iFlip;                    // 0x14
    TPString8 m_oName1;              // 0x18
    TPString8 m_oName2;              // 0x1C
};

// A pulsing version (vtable lbl_8009AFB8): its size swings over a period.
class APulsingTwinEffect : public ATwinEffect {
public:
    APulsingTwinEffect(const TPString8 &a_rName, TFLOAT a_fMin, TFLOAT a_fMax, TFLOAT a_fPeriod);
    virtual ~APulsingTwinEffect() {}
    // Not a virtual: the vtable lbl_8009AFB8 keeps the base's Init.
    void Init(const TVector4 &a_rPosition, const TVector4 &a_rDirection);
    virtual void Update(TFLOAT a_fDeltaTime);

    TFLOAT m_fPeriod; // 0x24
    TFLOAT m_fPhase;  // 0x28
};

// The 0xC0-byte beam effect (AGoddardISD embeds one at 0x430 and APlankton two;
// include/game/AShadowManagerView.h describes the same object under another
// name). Three rows of two models, two animated values, a
// particle effect at 0x44 and two particle systems at 0x74 and 0x78.
class ABeamEffect {
public:
    ABeamEffect();
    ~ABeamEffect();
    void Create(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);
    void Fire(const TVector4 &a_rStart, const TVector4 &a_rEnd);
    void Update(const TVector4 &a_rStart, TFLOAT a_fDeltaTime);
    void StretchModels(const TVector4 &a_rStart, TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    void StopHitEffects();
    void MoveHitEffects();
    void Stop();

    TBOOL IsRunning() const { return m_iPhase != 0; }
    void SetOwner(void *a_pOwner) { m_pOwner = a_pOwner; }
    void SetEnd(const TVector4 &a_rcVec) { m_vEnd = a_rcVec; }

    void *m_pOwner;                      // 0x0
    TRef<AModelInstance> m_aoModels[3][2]; // 0x4
    ALinearPair m_aoValues[2];          // 0x1C
    ATwinEffect m_oEffect;              // 0x44
    TINT m_iCount;                       // 0x68: the rows in use
    TINT m_iPhase;                       // 0x6C
    TFLOAT m_fPhaseTime;                     // 0x70
    AParticleSystemGeneric *m_pSystem1; // 0x74
    AParticleSystemGeneric *m_pSystem2; // 0x78
    TFLOAT m_fGrowDuration;                     // 0x7C
    TFLOAT m_fHoldDuration;                     // 0x80
    TFLOAT m_fFadeDuration;                     // 0x84
    TUINT8 m_aUnk88[8];                  // 0x88..0x8F
    TVector4 m_vStart;                   // 0x90
    TVector4 m_vEnd;                   // 0xA0
    TINT m_iUnkB0;                       // 0xB0
    TUINT8 m_aUnkB4[0xC];                // 0xB4..0xBF
};

// One of the four slots of AColourMarkers: an id (0 when free) and the particle.
// The aiming effect AWeaponShrinkGun keeps five of (include/game/AWeaponShrinkGun.h
// describes it by offsets): three rows of two models, two animated values, a
// target at 0x40 and a particle effect at 0x44.
class AShrinkAimEffect {
public:
    AShrinkAimEffect();
    ~AShrinkAimEffect();
    void Create(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                     TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);
    void Fire(const TVector4 &a_rPos, ANTWorldEntity *a_pTarget);
    void Update(const TVector4 &a_rPos, TFLOAT a_fDeltaTime);
    void StretchModels(const TVector4 &a_rPos, TFLOAT a_fDeltaTime);
    void UpdateBillboards();
    TBOOL IsAiming() const { return m_iPhase != 0; }

    TRef<AModelInstance> m_aoModels[3][2]; // 0x0
    ALinearPair m_aoValues[2];            // 0x18
    ANTWorldEntity *m_pTarget;             // 0x40
    ATwinEffect m_oEffect;                // 0x44
    TINT m_iCount;                         // 0x68
    TINT m_iPhase;                         // 0x6C
    TFLOAT m_fPhaseTime;                       // 0x70
    TUINT8 m_aUnk74[4];                    // 0x74
    TFLOAT m_fFadeDuration;                       // 0x78
    TINT m_iUnk7C;                         // 0x7C
    TVector4 m_vStart;                     // 0x80
};

// The effect of the same shape with its particle effect at 0x50 (constructor
// ALineEffect::ALineEffect).
class ALineEffect {
public:
    ALineEffect();
    ~ALineEffect();
    void Create(const TString8 &a_rName1, const TString8 &a_rName2, const TPString8 &a_rEffectName,
                     TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3);
    void Fire(const TVector4 &a_rStart, const TVector4 &a_rEnd);
    void PlaceModels();
    void Update(const TVector4 &a_rStart, TFLOAT a_fDeltaTime);
    void StretchModels(const TVector4 &a_rStart, TFLOAT a_fDeltaTime);

    TRef<AModelInstance> m_aoModels[3][2]; // 0x0
    ALinearPair m_aoValues[2];            // 0x18
    TVector4 m_vEnd;                     // 0x40
    ATwinEffect m_oEffect;                // 0x50
    TINT m_iCount;                         // 0x74
    TINT m_iPhase;                         // 0x78
    TFLOAT m_fPhaseTime;                       // 0x7C
    TUINT8 m_aUnk80[4];                    // 0x80
    TFLOAT m_fFadeDuration;                       // 0x84
    TUINT8 m_aUnk88[8];                    // 0x88
    TVector4 m_vStart;                     // 0x90
};

#endif
