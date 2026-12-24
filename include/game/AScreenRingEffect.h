#ifndef GAME_ASCREENRINGEFFECT_H
#define GAME_ASCREENRINGEFFECT_H

#include "toshi/Defines.h"
#include "toshi/TRenderName.h"

class TVector4;
class AParticle;
class AParticleSystemGeneric;

// A one-particle ring effect (0xC bytes, no vtable): it plays a particle
// effect, keeps its first particle and grows and fades it over 1.33 seconds,
// sized to a share of the screen width at its position. Address names; the
// code is in src/game/AScreenRingEffect.cpp.
class AScreenRingEffect {
public:
    AScreenRingEffect();
    ~AScreenRingEffect();

    void Start(const TVector4 &a_rPosition);
    void Stop();
    void Update(TFLOAT a_fDeltaTime);
    TFLOAT GetSize();
    // The world width of a quarter of the screen at the particle.
    TFLOAT GetScreenWidth();

    AParticleSystemGeneric *m_pSystem; // 0x0
    AParticle *m_pParticle;            // 0x4
    TFLOAT m_fTime;                    // 0x8: -1 when stopped

private:
    // Strings in the .rodata of both ring units that no code uses.
    const TCHAR *UnkStrippedHAL1() TSTRIPPED;
    const TCHAR *UnkStrippedHAL2() TSTRIPPED;
};

// The two string functions are defined in the ring units (AScreenRingEffect.cpp
// and ADoubleRingEffect.cpp), so other units including this header don't get
// their strings.

// The ring with a second effect at its start (0xC bytes). Address names; the
// code is in src/game/ADoubleRingEffect.cpp.
class ADoubleRingEffect {
public:
    ADoubleRingEffect();
    ~ADoubleRingEffect();

    void Start(const TVector4 &a_rPosition);
    void Stop();
    void Update(TFLOAT a_fDeltaTime);
    TBOOL IsActive();

    AScreenRingEffect m_oRing; // 0x0
};

#endif
