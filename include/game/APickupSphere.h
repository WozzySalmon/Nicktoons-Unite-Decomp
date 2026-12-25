#ifndef GAME_APICKUP_SPHERE_H
#define GAME_APICKUP_SPHERE_H

#include "game/APickup2.h"
#include "game/AOscillatingValue.h"
#include "game/AGroundParticle.h"
#include "game/AModelInstance.h"
#include "toshi/TRef.h"

// The 0x240-byte parent of APickupSmall and APickupMega. Its unit has its real
// source in src/game/APickupSphere.cpp. The main vtable is _vt.13APickupSphere, the
// ATriggerUtil table _vt.13APickupSphere.12ATriggerUtil and the TObject table
// _vt.13APickupSphere.7TObject.
class APickupSphere : public APickup2 {
    TDECLARE_CLASS();

public:
    // The full argument list APickupLife passes: three names, a colour
    // vector and eight floats (the ones beyond the third are read from
    // f4..f8 by APickupSphere::APickupSphere). The old four-argument declaration did not
    // match what the constructor's code reads.
    APickupSphere(TINT a_iMessage, const TString8 &a_rName, const TString8 &a_rName2,
                  const TString8 &a_rName3, const TVector4 &a_rVector,
                  TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4,
                  TFLOAT a_f5, TFLOAT a_f6, TFLOAT a_f7, TFLOAT a_f8);
    virtual ~APickupSphere(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void PreRenderUpdate(); // slot 22
    virtual void PostCreate(); // slot 35
    virtual void OnCollected(); // slot 72
    virtual void Activate(); // slot 77
    virtual void Deactivate(); // slot 78
    virtual void SetPickupFrozen(TINT a_iFrozen); // slot 79
    virtual void SetFade(TFLOAT a_fOpacity); // slot 80
    virtual void SetRippleFade(TFLOAT a_fAlpha); // slot 81
    virtual void SetMeshFade(TFLOAT a_fMeshFade); // slot 82

    void UpdateSpherePosition(TFLOAT a_fUnk);

    TRef<AModelInstance> m_aModels[2]; // 0x180..0x187: the models by name
    AOscillatingValue m_oHover; // 0x188..0x19F: how far it floats up and down
    AGroundParticle m_oGroundParticle;            // 0x1A0..0x20F: the scale controller
    TVector4 m_vBasePosition; // 0x210..0x21F: its position without the floating
    TFLOAT m_fParticleScale;                  // 0x220: the effect's particle scale
    TFLOAT m_fSpin1;                  // 0x224: rotation speed
    TFLOAT m_fSpin2;                  // 0x228: rotation speed
    TFLOAT m_fTurnSpeed1; // 0x22C: the model's turning speed
    TFLOAT m_fTurnSpeed2; // 0x230: the second model's turning speed
    TINT m_iEffectRunning;                    // 0x234: the effect is running
    TUINT8 m_aUnk238[8];               // 0x238..0x23F
};

#endif
