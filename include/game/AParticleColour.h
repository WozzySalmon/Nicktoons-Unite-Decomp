#ifndef GAME_APARTICLECOLOUR_H
#define GAME_APARTICLECOLOUR_H

#include "game/AParticleAffector.h"

// Fades a particle's colour from its emitter type's colour to C0 (four
// ints, red to alpha) over its life, or over its test's range (0x2C
// bytes). Unk5 tints C0's red, green and blue. The code is in
// src/game/AParticleColour.cpp.
class AParticleColour : public AParticleAffector {
    TDECLARE_CLASS();

public:
    virtual ~AParticleColour() {}

    virtual void Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType) __asm__("fn_7F22DF4C");
    virtual void Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime) __asm__("fn_7F22E0CC");
    virtual void Unk5(TUINT32 a_uiColour) __asm__("fn_7F22E2B8");

    TINT m_iUnk14;    // 0x14
    TINT m_iUnk18;    // 0x18
    TINT m_iUnk1C;    // 0x1C
    TINT m_iUnk20;    // 0x20
    TUINT32 m_uiUnk24; // 0x24
    TUINT32 m_uiUnk28; // 0x28
};

#endif
