#ifndef GAME_APICKUPUNLIMITEDPOWER_H
#define GAME_APICKUPUNLIMITEDPOWER_H

#include "game/APickupMega.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AUnlimitedPowerEffect.h"
#include "game/AWeaponWaterSprayImpl.h"

// A 0x340-byte mega pickup that turns into any of six small pickups. Its
// three 0x18-byte helpers describe the small pickups' effects. The code is
// in src/game/APickupUnlimitedPower.cpp.
class APickupUnlimitedPower : public APickupMega {
    TDECLARE_CLASS();

public:
    APickupUnlimitedPower();
    virtual ~APickupUnlimitedPower();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void OnVisibilityChanged(TBOOL a_bOn);
    virtual void PreRenderUpdate();
    virtual void OnCollected();
    virtual TINT GetAmount(); // slot 73, pure in APickup2
    virtual void Activate();
    virtual void Deactivate();
    virtual void SetPickupFrozen(TINT a_iUnk); // slot 79

    AUnlimitedPowerEffect m_aHelpers[3];       // 0x2E0..0x327
    TINT m_aiBones[3];                // 0x328..0x333
    AParticleSystemGeneric *m_apEffects[2];  // 0x334..0x33B
    TUINT8 m_aUnk33C[0x340 - 0x33C];  // 0x33C..0x33F
};

// Inline in the original: emitted after the static initialiser.
inline APickupUnlimitedPower::~APickupUnlimitedPower() {}
inline TINT APickupUnlimitedPower::GetAmount() { return -1; }

#endif
