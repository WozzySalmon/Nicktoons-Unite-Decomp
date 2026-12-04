#ifndef GAME_TUNK7F1E7DC8_H
#define GAME_TUNK7F1E7DC8_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F1F6E64.h"
#include "game/AModelInstance.h"

class ANTCharEntity;

// The plankton boss's shockwave (0x50 bytes; APlankton keeps two): two
// expanding ring models ("fx_planktonbossshockwave" and its additive twin)
// laid on the floor where the wave starts. The code is in
// src/game/Unk7F1E7DC8.cpp.
class TUnk7F1E7DC8 {
public:
    TUnk7F1E7DC8();
    ~TUnk7F1E7DC8();

    // Starts the wave at a position, finding the floor under it.
    // a_pFilter is the ray-cast filter (APlankton passes its collision object).
    void Unk7F1E7F18(const TVector4 &a_rPosition, void *a_pFilter, ANTCharEntity *a_pEntity) __asm__("fn_7F1E7F18");
    // Grows the ring, fades it and hurts the players it passes over.
    void Unk7F1E8444(TFLOAT a_fDeltaTime) __asm__("fn_7F1E8444");
    // Gives both models back to the model manager.
    void Release();
    // TTRUE while both models are there.
    TBOOL IsActive();

    TRef<AModelInstance> m_aoRefs[2]; // 0x00, 0x04
    TFLOAT m_fUnk08;                  // 0x08: the time since the start
    TFLOAT m_fUnk0C;                  // 0x0C: how fast the ring grows
    TFLOAT m_fUnk10;                  // 0x10: the ring's radius
    TUnk7F1F6E64 m_oUnk14;            // 0x14..0x27
    TUINT8 m_aUnk28[0x8];             // 0x28..0x2F
    TVector4 m_vUnk30;                // 0x30: where the wave started
    ANTCharEntity *m_pUnk40;          // 0x40: who made it
    TUINT8 m_aUnk44[0xC];             // 0x44..0x4F
};

// Advances the fade value all the rings share (once a frame, from APlankton).
void Unk7F1E8978(TFLOAT a_fDeltaTime);

#endif
