#ifndef GAME_APARTICLESCALE_H
#define GAME_APARTICLESCALE_H

#include "game/AParticleAffector.h"

// Moves a particle's scale (AParticle's 0x5C) towards TargetSize at Rate
// per second (0x20 bytes): by default it closes that part of the gap each
// second; with InterpolateMode "linear" it steps by Rate per second. The
// code is in src/game/AParticleScale.cpp.
class AParticleScale : public AParticleAffector {
    TDECLARE_CLASS();

public:
    enum Mode {
        MODE_LINEAR = 0,
        MODE_LERP = 2,
    };

    AParticleScale();
    virtual ~AParticleScale() {}

    virtual void Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType) __asm__("fn_7F22EC9C");
    virtual void Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime) __asm__("fn_7F22ED7C");

    TFLOAT m_fTargetSize; // 0x14
    TFLOAT m_fRate;       // 0x18
    TINT m_eMode;         // 0x1C
};

#endif
