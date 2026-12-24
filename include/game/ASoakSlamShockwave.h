#ifndef GAME_ASOAKSLAMSHOCKWAVE_H
#define GAME_ASOAKSLAMSHOCKWAVE_H

#include "toshi/TPString8.h"
#include "toshi/TVector4.h"
#include "game/ASoakSlamModel.h"

// The pooled effect names owned by game/ASoakSlamShockwave.cpp: the shockwave's
// ring particles (AWeaponFoamGloves reads the same name) and its splashes.
extern TPString8 g_strSoakSlamImpact __asm__("g_strSoakSlamImpact");
extern TPString8 g_strSoakSlamRipples __asm__("g_strSoakSlamRipples");

class APlayerEntity;
class AParticleEmitter;
class TMatrix44;

// The soak-slam shockwave that ABob makes for its bomb hit (0xE0 bytes, no
// vtable): four models on a time line, a ring of particles that each get a
// matrix, a few splashes spawned at random round the centre, and a growing
// sphere that hits enemies. Address names; the code is in
// src/game/ASoakSlamShockwave.cpp.
class ASoakSlamShockwave {
public:
    ASoakSlamShockwave(APlayerEntity *a_pOwner);
    ~ASoakSlamShockwave();

    // Starts the shockwave at a position with a scale (ABob's "bombHit").
    void Start(const TVector4 &a_rPosition, TFLOAT a_fScale);
    // The per-frame update (ABob's slot 11 passes the time step).
    void Update(TFLOAT a_fDeltaTime);
    // Not in the game: its two constants (-1.0f, 0.0f) end the unit's
    // .rodata after Update's, with no code using them.
    void Stop() TSTRIPPED;

    ASoakSlamModel m_aModels[4];          // 0x00
    TFLOAT m_fTime;                     // 0xA0: -1 when not running
    TFLOAT m_fSpawnTime;                // 0xA4
    TUINT8 m_aUnkA8[0x8];               // 0xA8
    TVector4 m_vPosition;               // 0xB0
    AParticleEmitter *m_pSplashEmitter; // 0xC0
    AParticleEmitter *m_pRingEmitter;   // 0xC4
    TINT m_iSplashesLeft;               // 0xC8
    APlayerEntity *m_pOwner;            // 0xCC
    TFLOAT m_fRadius;                   // 0xD0
    TMatrix44 *m_pMatrices;             // 0xD4: one per ring particle
    TUINT8 m_aUnkD8[0x8];               // 0xD8
};

#endif
