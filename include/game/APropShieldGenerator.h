#ifndef GAME_APROPSHIELDGENERATOR_H
#define GAME_APROPSHIELDGENERATOR_H

#include "game/AWorldPropAnimated.h"
#include "game/AShield.h"
#include "game/ALinearPair.h"
#include "toshi/TRef.h"

// The world prop that builds and switches the character-specific Calamitous
// shields (0x1E0 bytes, 16-aligned). Its code is in
// src/game/APropShieldGenerator.cpp.
class AParticleSystemGeneric;

class APropShieldGenerator : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropShieldGenerator();
    virtual ~APropShieldGenerator(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual void OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2); // slot 43

    void SetKind(const TString8 &a_rName);
    void SwitchOn();
    void SwitchOff();
    void StartGeneratorEffects();
    void StopGeneratorEffects();
    void Overload();

    TINT m_iShieldState; // 0x170: 0 off, 2 fading out, 3 fading in
    TINT m_iBoss; // 0x174: vlad=1, plankton=2, calamitous=3, crocker=4
    TRef<AModelInstance> m_pFxModel; // 0x178
    TRef<AModelInstance> m_pAddModel; // 0x17C
    TRef<AModelInstance> m_pGlowModel; // 0x180
    TRef<AModelInstance> m_pPulseModel; // 0x184
    TRef<AModelInstance> m_apShieldModels[2]; // 0x188, 0x18C
    ALinearPair m_oFxScroll; // 0x190
    ALinearPair m_oAddScroll; // 0x1A4
    AParticleSystemGeneric *m_apShieldEffects[2]; // 0x1B8, 0x1BC
    TFLOAT m_fShieldTime; // 0x1C0
    TFLOAT m_fUnk1C4; // 0x1C4
    AShield *m_pShield; // 0x1C8
    TINT m_iToggledCallback; // 0x1CC
    TINT m_iToggledOwner; // 0x1D0
    void (*m_pUnk1D4)(void *, TINT); // 0x1D4
    TINT m_iUnk1D8; // 0x1D8
    TUINT8 m_aUnk1DC[4]; // 0x1DC: tail padding

    static TPString8 ms_strGenCalamitous1;
    static TPString8 ms_strGenCalamitous2;
    static TPString8 ms_strGenCrocker1;
    static TPString8 ms_strGenCrocker2;
    static TPString8 ms_strGenPlankton1;
    static TPString8 ms_strGenPlankton2;
    static const TFLOAT ms_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");
    static const TFLOAT ms_fTwoPi __asm__("g_fTwoPi");
};

#endif
