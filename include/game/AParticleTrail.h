#ifndef GAME_APARTICLETRAIL_H
#define GAME_APARTICLETRAIL_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

class AParticleEmitter;

// A particle trail (0x44 bytes) that AWalker keeps at +0xAD0: it starts a
// particle effect with a direction (Start), then every frame emits the
// effect's particles along the line from the last position to the new one
// (Update), giving each the target size and rate it took from the
// effect's AParticleScale. The constructor and the functions keep their
// addresses' names; the code is in game/AParticleTrail.cpp.
class AParticleTrail {
public:
    AParticleTrail(const TPString8 &a_rName, TFLOAT a_fStep);
    // Starts the effect named m_strName with the direction as its velocity.
    void Start(const TVector4 &a_rVec);
    // Stops the effect.
    void Stop();
    void Update(const TVector4 &a_rVec, TFLOAT a_fDeltaTime);
    // Emits one particle at the position and ages it by the time.
    void EmitAt(const TVector4 &a_rPosition, TFLOAT a_fDeltaTime);

    AParticleEmitter *m_pEmitter; // 0x00
    TPString8 m_strName;          // 0x04
    TUINT8 m_aUnk08[0x8];         // 0x08..0x0F
    TVector4 m_vLastPosition;            // 0x10: the last position
    TVector4 m_vLastVelocity;            // 0x20: the velocity of the last step
    TFLOAT m_fUnusedTime;              // 0x30: time not yet used
    TINT m_iState;                // 0x34: 0 stopped, 1 starting, 2 running
    TFLOAT m_fTimeStep;              // 0x38: the time step
    TFLOAT m_fTargetScale;              // 0x3C: the scale the particles close in on
    TFLOAT m_fScaleRate;              // 0x40: its rate
};

#endif
