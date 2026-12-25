#ifndef GAME_APROPFLEABOSSGENERATOR_H
#define GAME_APROPFLEABOSSGENERATOR_H

#include "game/AAnimationBreakpointParticles.h"
#include "game/AModelInstance.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AWorldPropStatic.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"

// A world prop that makes fleabot bosses: a generator with four named dummy
// models and three charge-up effects. 0x190 bytes. Its unit is
// game/APropFleabossGenerator.cpp. The virtual functions are the ones whose
// addresses appear in _vt.22APropFleabossGenerator (tools/vtdiff.py against
// AWorldPropStatic's _vt.16AWorldPropStatic); the destructor is also the TObject and
// ATriggerUtil destructor slot.
class APropFleabossGenerator : public AWorldPropStatic {
    TDECLARE_CLASS();

public:
    APropFleabossGenerator();
    virtual ~APropFleabossGenerator();

    virtual void Tick(TFLOAT a_fDeltaTime);                  // slot 11
    virtual void OnVisibilityChanged(TBOOL a_bOn);                          // slot 19
    virtual void PreRenderUpdate();                                     // slot 22
    virtual void ProcessParams(AEntityParams *a_pProperties);          // slot 34 and ATriggerUtil slot 2
    virtual void PostCreate();                                     // slot 35

    TRef<AModelInstance> m_oChargeModel1;      // 0x110
    TRef<AModelInstance> m_oChargeModel2;      // 0x114
    TRef<AModelInstance> m_apModels[3];   // 0x118
    TRef<AModelInstance> m_oGlowModel1;      // 0x124
    TRef<AModelInstance> m_oGlowModel2;      // 0x128
    AParticleSystemGeneric *m_apEffects[3];      // 0x12C
    TINT m_iCentreBone;                   // 0x138: the "dummy05" bone
    ALinearPair m_oChargeScroll1;           // 0x13C
    ALinearPair m_oChargeScroll2;           // 0x150
    ALinearPair m_oGlowScroll;           // 0x164
    TINT m_aiDummyBones[4];               // 0x178..0x184: "dummy0%d" bones
    TFLOAT m_fFlickerTime;                 // 0x188
    TUINT8 m_aUnk18C[4];              // 0x18C..0x18F
};

#endif
