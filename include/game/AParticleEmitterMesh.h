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

    virtual void Unk6(TFLOAT a_fDeltaTime) __asm__("fn_7F2345E4");
    virtual AParticle *Unk7(TFLOAT a_fUnused) __asm__("fn_7F234604");
    virtual TINT Unk8() __asm__("fn_7F2353E8");
    virtual void Unk9() __asm__("fn_7F2350EC");
    virtual TINT Unk10(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0, TVector4 &a_rCorner1,
                       TVector4 &a_rCorner2, TVector4 &a_rCorner3, TFLOAT a_fUnk) __asm__("fn_7F235348");
};

// Inline: the original writes its out-of-line copy after the static
// initialiser and leaves the destructor before it.
inline TINT AParticleEmitterMesh::Unk8() { return -1; }

#endif
