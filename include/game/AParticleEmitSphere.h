#ifndef GAME_APARTICLEEMITSPHERE_H
#define GAME_APARTICLEEMITSPHERE_H

#include "game/AParticleEmitStrategy.h"
#include "toshi/TVector4.h"

class AParticleEmitter;
class PProperties;

// A sphere-shaped particle emitter (0xC bytes): "Radius" (default 0) is the
// distance from the emitter at which particles start, in a random direction.
// "InwardVelocity" and "InheritDir" change the direction the particles get.
// The class name is a string in this unit; the two property names are pooled
// strings read by Unk4. The code is in src/game/AParticleEmitSphere.cpp.
class AParticleEmitSphere : public AParticleEmitStrategy {
    TDECLARE_CLASS();

public:
    AParticleEmitSphere();
    virtual ~AParticleEmitSphere() {}

    virtual void LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType);
    virtual void PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition);

    TFLOAT m_fRadius;  // 0x4: "Radius"
    TUINT8 m_uiFlags;  // 0x8: bit 0 "InwardVelocity", bit 1 "InheritDir"
};

#endif
