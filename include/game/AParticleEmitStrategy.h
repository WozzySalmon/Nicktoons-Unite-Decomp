#ifndef GAME_APARTICLEEMITSTRATEGY_H
#define GAME_APARTICLEEMITSTRATEGY_H

#include "toshi/TObject.h"

// Abstract base of the particle emitter shapes (AParticleEmitSphere...). No
// data: 4 bytes, the vtable pointer.
class AParticleEmitStrategy : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AParticleEmitStrategy() {}
    // Pure virtual (vtable slots 4 and 5); what they do needs the derived classes.
    virtual void Unk4() = 0;
    virtual void Unk5() = 0;
};

#endif
