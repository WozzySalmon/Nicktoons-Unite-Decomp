#ifndef GAME_APARTICLEEMITCONE_H
#define GAME_APARTICLEEMITCONE_H

#include "game/AParticleEmitStrategy.h"
#include "toshi/TVector4.h"

class AParticleEmitter;
class PProperties;

// A cone-shaped particle emitter (0xC bytes). "ConeHalfAngle" is an array of
// two floats in degrees (radians in the object) giving the range of the angle
// away from the emitter's direction. The code is in
// src/game/AParticleEmitCone.cpp.
class AParticleEmitCone : public AParticleEmitStrategy {
    TDECLARE_CLASS();

public:
    virtual void LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType);
    virtual void PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
        __asm__("fn_7F22FB44");

    TFLOAT m_fUnk4; // 0x4: "ConeHalfAngle"[0], in radians
    TFLOAT m_fUnk8; // 0x8: "ConeHalfAngle"[1], in radians
};

#endif
