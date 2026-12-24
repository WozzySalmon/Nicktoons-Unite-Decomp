#ifndef GAME_APROJECTILESHADOW_H
#define GAME_APROJECTILESHADOW_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class AProjectile;
class AParticle;

// A projectile's shadow (0x10 bytes): a particle from the shared "shadow"
// emitter laid on the floor under the projectile, tilted to the floor and
// faded with the height. Its unit is game/AProjectileShadow.cpp.
class AProjectileShadow {
public:
    AProjectileShadow(AProjectile *a_pOwner, TUINT32 a_uiColour, TFLOAT a_fScale);
    ~AProjectileShadow();

    // Takes a particle (and makes the emitter for the first shadow).
    void Start();
    // Gives the particle back (and the emitter with the last one).
    void Stop();
    void UpdateBelowOwner();
    // Lays the particle on the floor below the owner moved by a_rOffset,
    // looking down a_fDistance at most.
    void UpdateAt(const TVector4 &a_rOffset, TFLOAT a_fDistance);
    // Sets the particle's colour, its alpha scaled by a_fAlpha.
    void SetShadowAlpha(TFLOAT a_fAlpha);

    AProjectile *m_pProjectile; // 0x0: the owner
    TUINT32 m_uiColour;     // 0x4: the colour (0xRRGGBBAA)
    AParticle *m_pParticle;   // 0x8: the particle
    TFLOAT m_fSize;       // 0xC: the size
};

#endif
