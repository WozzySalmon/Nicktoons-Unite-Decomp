#ifndef GAME_APARTICLEAFFECTOR_H
#define GAME_APARTICLEAFFECTOR_H

#include "toshi/TObject.h"

class PProperties;
class AParticle;
class AParticleTest;
class AParticleEmitterType;

// Changes particles (0x14 bytes, abstract): the base of AParticleAlpha,
// AParticleAttractor, AParticleColour, AParticleDrag, AParticleGravity and
// AParticleScale. No Toshi decomp has it, so the new functions keep their
// addresses' names, and the C++ names are guesses. The code is in
// src/game/AParticleAffector.cpp.
class AParticleAffector : public TObject {
    TDECLARE_CLASS();

public:
    AParticleAffector();
    virtual ~AParticleAffector();

    // Reads the affector's properties, and makes its test from the
    // optional "Test" block (an AParticleTest named by its "ClassName").
    // The emitter type that reads the affector (game/Unk7F231408.cpp's
    // fn_7F231638) passes itself: kept at 0x10 and passed on to the test.
    virtual void Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType) __asm__("fn_7F22D218");
    // Changes a particle (the subclasses check the test first).
    virtual void Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime) = 0;
    // Takes a colour word. Does nothing here; AParticleColour tints its
    // colour with it.
    virtual void Unk5(TUINT32 a_uiColour) __asm__("fn_7F22D3C0");

    AParticleTest *m_pTest;               // 0x4
    TBOOL m_bAffectsPrimary;              // 0x8
    TBOOL m_bAffectsSecondary;            // 0xC
    AParticleEmitterType *m_pEmitterType; // 0x10
};

// Inline, emitted after the static initialiser.
inline void AParticleAffector::Unk5(TUINT32 a_uiColour) {}

#endif
