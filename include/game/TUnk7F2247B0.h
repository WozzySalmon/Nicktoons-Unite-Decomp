#ifndef GAME_TUNK7F2247B0_H
#define GAME_TUNK7F2247B0_H

#include "game/TUnk7F2220F8.h"
#include "toshi/TString8.h"

// The "smoke_particles" particle system (0xC0 bytes, vtable lbl_800A5C78, 20
// slots), in .vmtext 0x7F2247B0-0x7F226548. Each particle rises, drifts
// sideways at random, greys and fades as it ages, and plays a four-frame
// sprite animation. Address names; the code is in src/game/Unk7F2247B0.cpp.
class TUnk7F2247B0 : public TUnk7F2220F8 {
public:
    TUnk7F2247B0();
    virtual ~TUnk7F2247B0();

    virtual void SetCount(TINT a_iCount);         // slot 6
    virtual void InitParticles();                         // slot 12: random start values
    virtual void Reset();                         // slot 13
    virtual TBOOL Update(TFLOAT a_fDeltaTime);     // slot 14: moves the particles
    virtual void Render();                         // slot 15: writes the quads
    virtual TBOOL IsType(const TString8 &a_rName) { return a_rName.Compare("smoke_particles") == 0; } // slot 16
    virtual TUnk7F221854 *Create() { return new TUnk7F2247B0(); } // slot 17
    virtual TINT GetType() { return 10; }         // slot 18

    TUnkBytePages m_oFrames;      // 0x70: sprite frame of each particle (0-3)
    TUnkFloatPages m_oFrameTimes; // 0x80: time into the frame (moves on at 1)
    TFLOAT m_fUnk90;              // 0x90: spawn radius round the emitter
    TFLOAT m_fFrameRate;          // 0x94
    TUINT8 m_aUnk98[0x28];        // 0x98
};

#endif
