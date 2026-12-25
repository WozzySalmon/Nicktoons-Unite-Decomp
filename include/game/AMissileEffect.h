#ifndef GAME_AMISSILEEFFECT_H
#define GAME_AMISSILEEFFECT_H

#pragma interface

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AShockwave.h"

// The missile's 0xC0-byte helper at projectile +0x80: a AShockwave member
// (0xA0 bytes), the owner at 0xA0, a value at 0xA4, the pooled name of the
// particle effect at 0xA8, the effect at 0xAC and a vtable pointer at 0xB0
// (the class introduces its virtual destructor, AMissileEffect::~AMissileEffect). Its code is in
// game/AMissileEffect.cpp. The destructor is inline (the missile inlines it
// into its own); #pragma interface here and #pragma implementation in that
// unit keep its one out-of-line copy there.
class AMissileEffect {
    // (The original object is 0xC0 bytes: the vtable pointer at 0xB0 is
    // followed by padding, as in AEntityShadow.)
public:
    // r4 is the owner entity in AWeaponFoamGloves and 0 in the missile;
    // a_pUnk1 is the effect's pooled name (a TPString8 *), a_pUnk2 the
    // burst's and a_iUnk3 the mask the base keeps.
    AMissileEffect(void *a_pEntity, TINT a_iUnk2, void *a_pUnk1, void *a_pUnk2,
                 TINT a_iUnk3, TFLOAT a_fUnk);
    virtual ~AMissileEffect() {}

    void SetEffectOwner(TINT a_iFlags);
    void StartShot(const TVector4 &a_rPos, TINT a_iUnk, TFLOAT a_fUnk);
    // Advances the shot and lets the effect go when it has ended.
    void Update(TFLOAT a_fDeltaTime);
    // The foam gloves start a ribbon effect on this helper.
    // The float comes before the two ints: the gloves' calls set f1 before
    // r5 and r6 (AWeaponFoamGloves::ReleaseGloves).
    void StartRibbon(const TVector4 &a_rVec, TFLOAT a_fUnk, TINT a_iUnk1, TINT a_iUnk2);
    // The -1.0f in the original's .rodata before the vtable: an inline
    // function the linker removed (name and use unknown).
    TFLOAT UnkStripped() TSTRIPPED;

    AShockwave m_oShot;                // 0x00: the shot
    void *m_pOwnerA0;                     // 0xA0
    TINT m_iUnkA4;                        // 0xA4
    TPString8 m_strEffect;                 // 0xA8
    AParticleSystemGeneric *m_pEffectAC;  // 0xAC
    // 0xB0: the vtable pointer
} __attribute__((aligned(16)));

#endif
