#ifndef GAME_APARTICLEATTRACTOR_H
#define GAME_APARTICLEATTRACTOR_H

#include "game/AParticleAffector.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

// Pulls a particle towards a point in the emitter's space (0x40 bytes,
// 16-byte aligned). The point is a vector property ("Position", at 0x20);
// "Magnitude" and "Radius" (0x30 and 0x34) control the acceleration and
// when the particle snaps to the point. The code is in
// src/game/AParticleAttractor.cpp.
class AParticleAttractor : public AParticleAffector {
    TDECLARE_CLASS();

public:
    AParticleAttractor();
    virtual ~AParticleAttractor() {}

    virtual void Create(const PProperties *a_pProperties, AParticleEmitterType *a_pEmitterType) __asm__("fn_7F22D894");
    virtual void Apply(AParticle *a_pParticle, TFLOAT a_fDeltaTime) __asm__("fn_7F22D8F4");

    TVector3 m_vUnk14;      // 0x14
    TVector4 m_vPosition;   // 0x20: (0, 0, 0, 1) at first
    TFLOAT m_fMagnitude;    // 0x30
    TFLOAT m_fRadius;       // 0x34
    TUINT8 m_aUnk38[8];     // 0x38: padding to the class's 0x40 size
};

#endif
