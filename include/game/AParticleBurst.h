#ifndef GAME_APARTICLEBURST_H
#define GAME_APARTICLEBURST_H

// A small burst effect with a pooled name, a particle count, a delay and a
// transform (0x54 bytes; its code is in game/AParticleBurst.cpp). Its virtual
// destructor is inline, yet the original has one copy of it and the vtable
// (_vt.14AParticleBurst) in that unit: #pragma interface, as in T2GlobalAllocator.h.
#pragma interface

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class AParticleBurst {
public:
    AParticleBurst(const TPString8 &a_rName, TINT a_iCount, TFLOAT a_fDelay);
    virtual ~AParticleBurst() {}

    // Copies the matrix to +0x10 and starts the delay (or bursts at once
    // when the delay is 0).
    void StartDelayed(const TMatrix44 &a_rMatrix);
    // Starts the burst: a particle effect at the matrix's position.
    void Burst();
    void Update(TFLOAT a_fDeltaTime);
    void Cancel();
    // The time left (an inline call: the charged freeze ray keeps the
    // object's address from it for the Cancel call). TSTRIPPED: the
    // unit with the vtable emits a copy of every inline member. A getter
    // with a float constant in it (`!= -1.0f`) would also leave that
    // constant in that unit's .rodata.
    TFLOAT GetTimeLeft() const TSTRIPPED;

    TPString8 m_strEffect;     // 0x0: the pooled name of the effect
    TINT m_iCount;             // 0x4: the number of particles
    TFLOAT m_fDelay;           // 0x8: the delay
    TFLOAT m_fTimeLeft;           // 0xC: the time left (-1: not started)
    TMatrix44 m_oTransform;       // 0x10..0x4F
};

inline TFLOAT AParticleBurst::GetTimeLeft() const { return m_fTimeLeft; }

#endif
