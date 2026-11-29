#ifndef GAME_APARTICLEEMITTER_H
#define GAME_APARTICLEEMITTER_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// The object at 0x0 of the emitter type (the caller of
// AParticleEmitStrategy::Unk5 at 0x7F234660 reads its vector at 0x20).
class TUnk7F234660 {
public:
    TUINT8 m_aUnk00[0x20];
    TVector4 m_vUnk20; // 0x20: the emitter's position
    TUINT8 m_aUnk30[0xF0 - 0x30];
};

// The object the particle system passes to AParticleEmitStrategy::Unk5 as
// its first argument (it holds the emitter type at 0xC). Only the offsets
// the emit strategies read are known.
class TUnk7F2346A0 {
public:
    TUnk7F234660 *m_pUnk0; // 0x0
    TUINT8 m_aUnk04[0x90 - 0x4];
    TVector4 m_vUnk90; // 0x90: the emitter's velocity
};

class AParticleEmitter {
public:
    TUINT8 m_aUnk00[0xC];
    TUnk7F2346A0 *m_pUnkC; // 0xC
};

#endif
