#ifndef GAME_APARTICLEEMITTERQUAD_H
#define GAME_APARTICLEEMITTERQUAD_H

#include "game/AParticleEmitter.h"
#include "game/AParticle.h"
#include "toshi/TVector4.h"

// A particle emitter that emits its particles from a single point, as a
// camera-facing quad. It adds no data to AParticleEmitter (0x20 bytes). The
// code is in src/game/AParticleEmitterQuad.cpp.
class AParticleEmitterQuad : public AParticleEmitter {
    TDECLARE_CLASS();

public:
    AParticleEmitterQuad();
    // The destructor is inline: the original writes its out-of-line copy
    // after the static initialiser.
    virtual ~AParticleEmitterQuad() {}

    virtual AParticle *EmitParticle(TFLOAT a_fUnused);
    virtual TINT GetEmitterType();
    virtual TINT GetParticleCorners(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rA, TVector4 &a_rB,
                       TVector4 &a_rC, TVector4 &a_rD, TFLOAT a_fAngle);
};

// Inline: like Sprite's, this emitter's count is 4 (Mesh's is -1).
inline TINT AParticleEmitterQuad::GetEmitterType() { return 4; }

#endif
