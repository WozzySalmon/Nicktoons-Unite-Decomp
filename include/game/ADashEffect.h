#ifndef GAME_ADASHEFFECT_H
#define GAME_ADASHEFFECT_H

#include "toshi/Defines.h"

class AParticle;
class AParticleSystemGeneric;

// The dash effect of the Doomsday trooper: two particle effects ("charge1" and
// "charge2") that grow while it charges. The trooper embeds it at +0x400.
class ADashEffect {
public:
    ADashEffect();
    ~ADashEffect();
    void Start();
    void Stop();
    void Update(void *a_pUnk, TFLOAT a_fDeltaTime);

    AParticleSystemGeneric *m_apSystems[2]; // 0x00
    AParticle *m_apParticles[2];            // 0x08: the first particle of each effect
    TINT m_iState;                          // 0x10: 1 while running
    TFLOAT m_fSize;                         // 0x14: grows to 1.0
};

#endif
