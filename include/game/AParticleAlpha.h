#ifndef GAME_APARTICLEALPHA_H
#define GAME_APARTICLEALPHA_H

#include "game/AParticleAffector.h"

// Fades a particle's alpha from InitAlpha (by default the emitter type's
// alpha) to Alpha over its life, or over its test's range (0x18 bytes).
// Its constructor is implicit, its destructor inline. The code is in
// src/game/AParticleAlpha.cpp.
class AParticleAlpha : public AParticleAffector {
    TDECLARE_CLASS();

public:
    virtual ~AParticleAlpha() {}

    virtual void Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType) __asm__("fn_7F22D4C4");
    virtual void Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime) __asm__("fn_7F22D5BC");

    TUINT8 m_uiInitAlpha; // 0x14
    TUINT8 m_uiAlpha;     // 0x15
};

#endif
