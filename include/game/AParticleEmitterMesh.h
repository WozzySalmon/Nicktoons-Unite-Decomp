#ifndef GAME_APARTICLEEMITTERMESH_H
#define GAME_APARTICLEEMITTERMESH_H

#include "game/AParticleEmitter.h"
#include "game/AParticle.h"

// A particle emitter that fills a volume and emits particles from random
// points in it (0x20 bytes, like its parent; it adds no data). The virtual
// functions the parent leaves pure are the ones that create a particle,
// report a count and render the particles. The code is in
// src/game/AParticleEmitterMesh.cpp.
class AParticleEmitterMesh : public AParticleEmitter {
    TDECLARE_CLASS();

public:
    AParticleEmitterMesh();
    virtual ~AParticleEmitterMesh();

    virtual void Update(TFLOAT a_fDeltaTime);
    virtual AParticle *EmitParticle(TFLOAT a_fUnused) __asm__("fn_7F234604");
    virtual TINT GetEmitterType();
    virtual void Render();
    virtual TINT GetParticleCorners(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0, TVector4 &a_rCorner1,
                       TVector4 &a_rCorner2, TVector4 &a_rCorner3, TFLOAT a_fUnk);
};

// Inline: the original writes its out-of-line copy after the static
// initialiser and leaves the destructor before it.
inline TINT AParticleEmitterMesh::GetEmitterType() { return -1; }

#endif
