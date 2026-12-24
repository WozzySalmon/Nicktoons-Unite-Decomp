#ifndef GAME_ASMOKEPARTICLES_H
#define GAME_ASMOKEPARTICLES_H

#include "game/APagedParticles.h"
#include "toshi/TString8.h"

// The "smoke_particles" particle system (0xC0 bytes, vtable lbl_800A5C78, 20
// slots), in .vmtext 0x7F2247B0-0x7F226548. Each particle rises, drifts
// sideways at random, greys and fades as it ages, and plays a four-frame
// sprite animation. Address names; the code is in src/game/ASmokeParticles.cpp.
class ASmokeParticles : public APagedParticles {
public:
    ASmokeParticles();
    virtual ~ASmokeParticles();

    virtual void SetCount(TINT a_iCount);         // slot 6
    virtual void InitParticles();                         // slot 12: random start values
    virtual void Reset();                         // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime);     // slot 14: moves the particles
    virtual void Render();                         // slot 15: writes the quads
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("smoke_particles") == 0; } // slot 16
    virtual AParticleSystemBase *Create() { return new ASmokeParticles(); } // slot 17
    virtual TINT GetType() { return 10; }         // slot 18

    TUnkBytePages m_oFrames;      // 0x70: sprite frame of each particle (0-3)
    TUnkFloatPages m_oFrameTimes; // 0x80: time into the frame (moves on at 1)
    TFLOAT m_fSpawnRadius;              // 0x90: spawn radius round the emitter
    TFLOAT m_fFrameRate;          // 0x94
    TUINT8 m_aUnk98[0x28];        // 0x98
};

#endif
