#ifndef GAME_APARTICLEEMITBOX_H
#define GAME_APARTICLEEMITBOX_H

#include "game/AParticleEmitStrategy.h"
#include "toshi/TVector4.h"

class AParticleEmitter;
class PProperties;

// A box-shaped particle emitter (0x1C bytes). The code is in
// src/game/AParticleEmitBox.cpp.
class AParticleEmitBox : public AParticleEmitStrategy {
    TDECLARE_CLASS();

public:
    AParticleEmitBox();
    virtual ~AParticleEmitBox() {}

    virtual void LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType);
    virtual void PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
        __asm__("fn_7F22F164");

    TFLOAT m_fUnk4;   // 0x4
    TFLOAT m_fUnk8;   // 0x8
    TFLOAT m_fUnkC;   // 0xC
    TFLOAT m_fUnk10;  // 0x10
    TFLOAT m_fUnk14;  // 0x14
    TINT m_iUnk18;    // 0x18
};

#endif
