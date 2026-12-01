#ifndef GAME_APARTICLEEMITTERTYPE_H
#define GAME_APARTICLEEMITTERTYPE_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F2342E4.h"

class TSkeletonInstance;

// An emitter type (0xF0 bytes; its code is in game/Unk7F231408.cpp, not
// decompiled yet). It reads its affectors and tests and passes itself to
// them. Only the members they use are known; the rest is padding.
class AParticleEmitterType {
public:
    TUINT8 m_aUnk00[0x10];
    TVector4 m_vUnk10; // 0x10: AProjectileCleft reads its w
    TUINT8 m_aUnk20[0x24 - 0x20];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;   // 0x2C: default size range
    TFLOAT m_fUnk30;   // 0x30
    TUINT8 m_aUnk34[0x44 - 0x34];
    TFLOAT m_fUnk44;   // 0x44: scale range
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;   // 0x4C: rotation ranges
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x74 - 0x6C];
    TUINT32 m_uiUnk74; // 0x74: a colour (AParticleColour fades from it)
    TUINT32 m_uiUnk78; // 0x78: the colour it fades to
    TUINT8 m_aUnk7C[0xA8 - 0x7C];
    TINT m_iUnkA8;     // 0xA8: a particle count (AShieldTimmy, AShieldJimmy, AShieldBob)
    void *m_pUnkAC;    // 0xAC: the emit strategy
    TUINT8 m_aUnkB0[0xC0 - 0xB0];
    TVector4 m_vUnkC0; // 0xC0: four floats copied into new particles
    TUnk7F2342E4 m_oUnkD0; // 0xD0: the particle test the emitters call
    TUINT32 m_uiUnkDC; // 0xDC: flags (0x10: AParticleAttractor's position follows the emitter)
    void *m_pUnkE0;    // 0xE0: an object with a listener list at 0x10
    TSkeletonInstance *m_pUnkE4; // 0xE4
    TUINT8 m_aUnkE8[0xF0 - 0xE8];
};

#endif
