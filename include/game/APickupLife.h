#ifndef GAME_APICKUPLIFE_H
#define GAME_APICKUPLIFE_H

#include "game/APickupSphere.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TString8.h"

// A life pickup (0x250 bytes, 16-byte aligned). The code is in
// src/game/APickupLife.cpp (was game/APickupLife.cpp). The 0x240 object is an
// AAnimatableObject; its model instance and named animation set are used to
// play "LifePickUpGlow" while the pickup's glow fades.
class APickupLife : public APickupSphere {
    TDECLARE_CLASS();

public:
    APickupLife();
    virtual ~APickupLife(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void PreRenderUpdate(); // slot 22
    virtual void OnCollected(); // slot 72
    virtual TINT GetAmount(); // slot 73
    virtual void Activate(); // slot 77
    virtual void Deactivate(); // slot 78
    virtual void SetPickupFrozen(TINT a_iFrozen); // slot 79

    void CreateModel(const TString8 &a_rName);
    void CreateAnimations();

    AAnimatableObject *m_pAnimatable; // 0x240
    ANamedAnimation *m_pAnimation;      // 0x244: the named animation
    TFLOAT m_fGlow;             // 0x248: the glow strength, clamped to 1..1.5
    TUINT8 m_aUnk24C[4];          // 0x24C
};

#endif
