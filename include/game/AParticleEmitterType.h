#ifndef GAME_APARTICLEEMITTERTYPE_H
#define GAME_APARTICLEEMITTERTYPE_H

#include "toshi/TObject.h"

// An emitter type (0xF0 bytes; its code is in game/Unk7F231408.cpp, not
// decompiled yet). It reads its affectors and tests and passes itself to
// them. Only the members they use are known; the rest is padding.
class AParticleEmitterType {
public:
    TUINT8 m_aUnk00[0x74];
    TUINT32 m_uiUnk74; // 0x74: a colour (AParticleColour fades from it)
    TUINT8 m_aUnk78[0xDC - 0x78];
    TUINT32 m_uiUnkDC; // 0xDC: flags (0x10: AParticleAttractor's position follows the emitter)
    TUINT8 m_aUnkE0[0xF0 - 0xE0];
};

#endif
