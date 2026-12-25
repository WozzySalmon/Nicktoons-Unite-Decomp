#ifndef GAME_ASHOCKWAVE_H
#define GAME_ASHOCKWAVE_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"
#include "game/AParticleBurst.h"

class AParticle;

// The base of the missile's 0xC0-byte helper at +0x80 (AMissileEffect): a burst
// effect (the AParticleBurst at 0x20, whose vtable pointer is at 0x70) and the
// values of the shot it lays out. It has no virtual functions: its
// destructor (AShockwave::~AShockwave, renamed in symbols.txt) stores the effect's
// vtable at 0x70, releases its pooled name and frees the object when bit 0
// of the flag is set. The code is in game/AShockwave.cpp.
class AShockwave {
public:
    // r4 is the mask stored at 0x1C, r5 the effect's pooled name and f1 the
    // value stored at 0x84. The shockwave pool's array of shots
    // (AShockwaveManager) is built with the default arguments: "dust_ring".
    AShockwave(TINT a_iMask = -0x93, const TPString8 &a_rName = ms_strDustRing, TFLOAT a_fScale = 1.0f);
    ~AShockwave();
    // Starts the shot (a ray cast down from the position lays the effect on
    // the floor); the derived helper calls it with its owner and the
    // particle it made.
    void Start(void *a_pEntity, AParticle *a_pParticle, TINT a_iAttackType, const TVector4 &a_rPosition,
                     TINT a_iPhase, TFLOAT a_fScale, TFLOAT a_fGrowth, TFLOAT a_fSpeed, TFLOAT a_fUnk4);
    // Advances the shot; TFALSE when it has ended (AShockwave::Update).
    TBOOL Update(TFLOAT a_fDeltaTime);

    // The pooled "dust_ring" (game/APooledStrings.cpp).
    static TPString8 ms_strDustRing __asm__("g_strDustRing");

    void *m_pOwner;          // 0x00: the owner
    TINT m_iAttackType;           // 0x04
    AParticle *m_pParticle;  // 0x08: the shot's particle
    TFLOAT m_fTimeLeft;         // 0x0C
    TFLOAT m_fSize;         // 0x10
    TFLOAT m_fGrowth;         // 0x14
    TINT m_iPhase;           // 0x18
    TINT m_iMask;          // 0x1C: the collision mask
    AParticleBurst m_oDustRing;   // 0x20..0x73
    TUINT8 m_aUnk74[0xC];    // 0x74..0x7F
    TINT m_iStartColour;           // 0x80
    TFLOAT m_fScale;         // 0x84
    TFLOAT m_fDuration;         // 0x88
    TFLOAT m_fGrowDuration;         // 0x8C
    TFLOAT m_fSpeed;         // 0x90
    TFLOAT m_fHeight;         // 0x94
    TUINT8 m_aUnk98[0x8];    // 0x98..0x9F
};

#endif
