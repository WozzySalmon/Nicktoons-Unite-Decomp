#ifndef GAME_APARTICLEEMITLINE_H
#define GAME_APARTICLEEMITLINE_H

#include "game/AParticleEmitStrategy.h"
#include "toshi/TVector4.h"

class AParticleEmitter;
class PProperties;

// A line-shaped particle emitter (0x10 bytes). "Width" (at 0xC) is halved
// and used as the sideways spread of the emitted particles; "HalfAngle"
// (an array of two values at 0x4 and 0x8) gives the range of angles (in
// degrees in the properties, radians in the object) around the line.
// The code is in src/game/AParticleEmitLine.cpp.
class AParticleEmitLine : public AParticleEmitStrategy {
    TDECLARE_CLASS();

public:
    // Only the create functions use it (inlined; the linker dropped the
    // out-of-line copy).
    AParticleEmitLine() TSTRIPPED;
    virtual ~AParticleEmitLine() {}

    virtual void LoadProperties(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType);
    virtual void PickDirectionAndPosition(AParticleEmitter *a_pEmitter, TVector4 *a_pDirection, TVector4 *a_pPosition)
        __asm__("fn_7F23015C");

    TFLOAT m_fUnk4; // 0x4: "HalfAngle", first element
    TFLOAT m_fUnk8; // 0x8: "HalfAngle", second element
    TFLOAT m_fUnkC; // 0xC: "Width" / 2
};

inline AParticleEmitLine::AParticleEmitLine() {}

#endif
