#ifndef GAME_APARTICLEEMITTERSPRITE_H
#define GAME_APARTICLEEMITTERSPRITE_H

#include "game/AParticleEmitter.h"
#include "game/AParticle.h"

// A particle emitter whose particles are camera-facing sprites (0x20 bytes,
// the same layout as AParticleEmitter). The spawn function and the sprite
// corner builder are in src/game/AParticleEmitterSprite.cpp; Unk6 and Unk9
// come from the parent's vtable.
class AParticleEmitterSprite : public AParticleEmitter {
    TDECLARE_CLASS();

public:
    AParticleEmitterSprite();
    virtual ~AParticleEmitterSprite() {}

    virtual AParticle *EmitParticle(TFLOAT a_fUnused);
    virtual TINT GetEmitterType();
    // r5 is overwritten by `lwz r5,0x10(r4)` before it is read: the original
    // has a pointer argument here that does not affect the result.
    virtual TINT GetParticleCorners(AParticle *a_pParticle, void *a_pUnused, TVector4 &a_rCorner0,
                       TVector4 &a_rCorner1, TVector4 &a_rCorner2, TVector4 &a_rCorner3,
                       TFLOAT a_fAngle);
};

// Inline: the original emits its out-of-line copy after the static
// initialiser, as in AParticleEmitterMesh's Unk8.
inline TINT AParticleEmitterSprite::GetEmitterType() { return 4; }

#endif
