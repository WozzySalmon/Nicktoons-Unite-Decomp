#ifndef GAME_APICKUPDAMAGEBOOST_H
#define GAME_APICKUPDAMAGEBOOST_H

#include "game/APickupSmall.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/ADamageBoostEffect.h"
#include "toshi/TMatrix44.h"

// A small damage-boost pickup (0x420 bytes, 16-byte aligned): an APickupSmall
// with three 0x80-byte helpers, a matrix and a particle effect. The names of
// its slots come from APickupSphere.h/APickup2.h (tools/vtdecl.py); the code
// is in src/game/APickupDamageBoost.cpp.
class APickupDamageBoost : public APickupSmall {
    TDECLARE_CLASS();

public:
    APickupDamageBoost();

    // The original emits the destructor and slot 73 after the static
    // initialiser.
    virtual ~APickupDamageBoost() {}

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void OnVisibilityChanged(TBOOL a_bOn); // slot 19
    virtual void PreRenderUpdate(); // slot 22
    virtual void OnCollected(); // slot 72
    virtual TINT GetAmount(); // slot 73
    virtual void Activate(); // slot 77
    virtual void Deactivate(); // slot 78
    virtual void SetPickupFrozen(TINT a_iFrozen); // slot 79

    ADamageBoostEffect m_aEffects[3]; // 0x250..0x3CF: three 0x80-byte helpers
    TMatrix44 m_mSpin;           // 0x3D0 (translation row at 0x400)
    AParticleSystemGeneric *m_pEffect;   // 0x410
    TUINT8 m_aUnk414[0xC];         // 0x414..0x41F
};

#endif
