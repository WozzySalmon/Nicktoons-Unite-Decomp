#ifndef GAME_TUNK7F1E16F0_H
#define GAME_TUNK7F1E16F0_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class AProjectile;
class AParticle;

// A projectile's shadow (0x10 bytes): a particle from the shared "shadow"
// emitter laid on the floor under the projectile, tilted to the floor and
// faded with the height. Its unit is game/Unk7F1E16F0.cpp.
class TUnk7F1E16F0 {
public:
    TUnk7F1E16F0(AProjectile *a_pOwner, TUINT32 a_uiColour, TFLOAT a_fScale) __asm__("fn_7F1E16F0");
    ~TUnk7F1E16F0();

    // Takes a particle (and makes the emitter for the first shadow).
    void Unk7F1E1740() __asm__("fn_7F1E1740");
    // Gives the particle back (and the emitter with the last one).
    void Unk7F1E187C() __asm__("fn_7F1E187C");
    void Unk7F1E18F0() __asm__("fn_7F1E18F0");
    // Lays the particle on the floor below the owner moved by a_rOffset,
    // looking down a_fDistance at most.
    void Unk7F1E194C(const TVector4 &a_rOffset, TFLOAT a_fDistance) __asm__("fn_7F1E194C");
    // Sets the particle's colour, its alpha scaled by a_fAlpha.
    void Unk7F1E1CBC(TFLOAT a_fAlpha) __asm__("fn_7F1E1CBC");

    AProjectile *m_pUnk0; // 0x0: the owner
    TUINT32 m_uiUnk4;     // 0x4: the colour (0xRRGGBBAA)
    AParticle *m_pUnk8;   // 0x8: the particle
    TFLOAT m_fUnkC;       // 0xC: the size
};

#endif
