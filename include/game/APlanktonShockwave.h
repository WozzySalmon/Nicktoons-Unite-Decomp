#ifndef GAME_APLANKTONSHOCKWAVE_H
#define GAME_APLANKTONSHOCKWAVE_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/ALinearPair.h"
#include "game/AModelInstance.h"

class ACollisionObject;
class ANTCharEntity;

// The plankton boss's shockwave (0x50 bytes; APlankton keeps two): two
// expanding ring models ("fx_planktonbossshockwave" and its additive twin)
// laid on the floor where the wave starts. The code is in
// src/game/APlanktonShockwave.cpp.
class APlanktonShockwave {
public:
    APlanktonShockwave();
    ~APlanktonShockwave();

    // Starts the wave at a position, finding the floor under it.
    // a_pIgnored is the ray-cast filter (APlankton passes its collision object).
    void Start(const TVector4 &a_rPosition, ACollisionObject *a_pIgnored, ANTCharEntity *a_pEntity);
    // Grows the ring, fades it and hurts the players it passes over.
    void Update(TFLOAT a_fDeltaTime);
    // Gives both models back to the model manager.
    void Release();
    // TTRUE while both models are there.
    TBOOL IsActive();

    TRef<AModelInstance> m_aoRefs[2]; // 0x00, 0x04
    TFLOAT m_fTime;                  // 0x08: the time since the start
    TFLOAT m_fGrowth;                  // 0x0C: how fast the ring grows
    TFLOAT m_fRadius;                  // 0x10: the ring's radius
    ALinearPair m_oScroll;            // 0x14..0x27
    TUINT8 m_aUnk28[0x8];             // 0x28..0x2F
    TVector4 m_vOrigin;                // 0x30: where the wave started
    ANTCharEntity *m_pOwner;          // 0x40: who made it
    TUINT8 m_aUnk44[0xC];             // 0x44..0x4F
};

// Advances the fade value all the rings share (once a frame, from APlankton).
void UpdateWaveScroll(TFLOAT a_fDeltaTime);

#endif
