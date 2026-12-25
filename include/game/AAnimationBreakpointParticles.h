#ifndef GAME_AANIMATIONBREAKPOINTPARTICLES_H
#define GAME_AANIMATIONBREAKPOINTPARTICLES_H

#include "game/AAnimationBreakpoint.h"
#include "toshi/TPString8.h"

class AAnimatableObject;
class AParticleSystemGeneric;

// Which object the effect is on: the optional "Target" property, whose only
// value is "This" (the animated object itself).
class AParticleTargetOption {
public:
    AParticleTargetOption();
    TBOOL Create(const PProperties *a_pProperties);
    AAnimatableObject *GetTarget(AAnimatableObject *a_pObject);

    TPooledString8 *m_pUnk00;
    TPString8 m_strUnk04;
};

// Starts or stops ("Mode" is "Start" or "Stop") the particle effect "Effect" at
// the bone "BoneName" of the animated object, as in OpenBarnyard's
// AAnimationBreakpointSoundParticle's Execute. 0x20 bytes. Its destructor is
// inline (its code is after the static initialiser in the original unit).
class AAnimationBreakpointParticles : public AAnimationBreakpoint {
    TDECLARE_CLASS();

public:
    AAnimationBreakpointParticles();

    virtual TBOOL Create(const PProperties *a_pProperties);
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime);

    AParticleTargetOption m_oTargetOption;             // 0x8
    TINT m_iMode;                      // 0x10: 0 starts it, 1 stops it
    TPString8 m_strBone;              // 0x14
    TPString8 m_strEffect;            // 0x18
    AParticleSystemGeneric *m_pEffect;           // 0x1C
};

#endif
