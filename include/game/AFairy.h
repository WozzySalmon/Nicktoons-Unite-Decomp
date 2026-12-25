#ifndef GAME_AFAIRY_H
#define GAME_AFAIRY_H

#include "game/AWorldPropAnimated.h"
#include "game/AModelInstance.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TRef.h"

class ANamedAnimation;

// The fairy (0x190 bytes, 16-aligned): an animated world prop with a named
// animation, a counted model, a bone index and a glow effect. Its code is in
// src/game/AFairy.cpp (was game/AFairy.cpp).
class AFairy : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    AFairy();
    virtual ~AFairy();

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void PreRenderUpdate(); // slot 22
    virtual void HandleMessage(void *a_pSender, TINT a_iMessage, TVector4 *a_pPosition); // slot 33
    virtual void ProcessParams(AEntityParams *a_pProperties); // slot 34
    virtual TBOOL CanInteract(); // slot 48

    TBOOL HasArrived(TFLOAT a_fDeltaTime);

    TINT m_iCanInteract;                    // 0x170
    ANamedAnimation *m_pAnim174;          // 0x174: the "anim_dest" animation
    TRef<AModelInstance> m_pGlowModel;    // 0x178: the counted "fx_fairyglow" model
    TINT m_iSpineBone;                    // 0x17C: the "c_spine" bone
    TFLOAT m_fAnimationTime;                  // 0x180: the fairy's animation time
    TFLOAT m_fGlowTime;                  // 0x184: the glow's timer
    AParticleEmitter *m_pGlowEffect;        // 0x188: the glow effect
    TUINT8 m_aUnk18C[0x4];             // 0x18C..0x18F
};

#endif
