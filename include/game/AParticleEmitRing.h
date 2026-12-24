#ifndef GAME_APARTICLEEMITRING_H
#define GAME_APARTICLEEMITRING_H

#include "game/AParticleEmitStrategy.h"
#include "toshi/TVector4.h"

class AParticleEmitter;
class PProperties;

// An emitter shape that puts particles on a ring around the emitter (0x8
// bytes). "Radius" sets its radius. The code is in
// src/game/AParticleEmitRing.cpp.
class AParticleEmitRing : public AParticleEmitStrategy {
    TDECLARE_CLASS();

public:
    virtual void LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType);
    virtual void PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
        __asm__("fn_7F2307DC");

    TFLOAT m_fRadius; // 0x4: "Radius" (required)
};

#endif
