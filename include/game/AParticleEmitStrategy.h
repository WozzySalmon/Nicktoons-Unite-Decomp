#ifndef GAME_APARTICLEEMITSTRATEGY_H
#define GAME_APARTICLEEMITSTRATEGY_H

#include "toshi/TObject.h"

class AParticleEmitter;
class AParticleEmitterType;
class PProperties;
class TVector4;

// Abstract base of the particle emitter shapes (AParticleEmitSphere...). No
// data: 4 bytes, the vtable pointer.
class AParticleEmitStrategy : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AParticleEmitStrategy() {}
    // Pure virtual (vtable slots 4 and 5); their arguments are the ones the
    // derived classes' code reads (the original declarations had none).
    // AParticleEmitterType::Create passes the type as slot 4's second
    // argument; no strategy reads it.
    virtual void LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType) = 0;
    virtual void PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition) = 0;
};

#endif
