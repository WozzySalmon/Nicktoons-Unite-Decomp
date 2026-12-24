#ifndef GAME_APLACEDPARTICLE_H
#define GAME_APLACEDPARTICLE_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class AParticle;
class AParticleEmitter;

// A particle placed by hand each time it is updated (0x28 bytes): it starts
// an effect (g_strAbilityPodGlowShadow), keeps the effect's emitter at 0 and the one
// particle it makes at 4, and gives that particle a position, a colour word
// and a size. AAbilityPod's glow uses it. The code is in
// game/APlacedParticle.cpp; the functions keep their addresses' names.
class APlacedParticle {
public:
    APlacedParticle();

    // Gives the particle back.
    ~APlacedParticle();
    void SetSize(TFLOAT a_fUnk);
    void SetColour(TINT a_iUnk);
    void SetPosition(TVector4 &a_rVec);
    // Starts the effect, then places the particle.
    void Start();
    // Gives the particle back and forgets the effect.
    void Stop();
    // Replaces the particle by a new one with the stored values.
    void UpdateParticle();

    AParticleEmitter *m_pEmitter; // 0x0: the effect's emitter
    AParticle *m_pParticle;        // 0x4: the particle it made
    TUINT8 m_aUnk08[0x8];       // 0x8..0xF
    TVector4 m_vPosition;          // 0x10: the particle's position
    TINT m_iColour;              // 0x20: its colour word
    TFLOAT m_fSize;            // 0x24: its size
};

#endif
