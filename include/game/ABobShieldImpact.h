#ifndef GAME_ABOBSHIELDIMPACT_H
#define GAME_ABOBSHIELDIMPACT_H

#include "game/AShieldEffect.h"

class AParticleEmitter;

// One of the 15 records behind the effect's particle effect. The particle
// system only stores its address in a particle's m_iUnk6C; the record's own
// data is never read by this unit.
class ABobShieldImpactRecord {
public:
    ABobShieldImpactRecord() {}

    TUINT8 m_aUnk00[0x40];
};

// AShieldBob's large shield-impact effect (0x50 bytes, allocated by its
// constructor with TMalloc). Its constructor, destructor and two overrides
// are their own unit, game/ABobShieldImpact.cpp, before game/AShieldVlad.cpp.
class ABobShieldImpact : public AShieldEffect {
public:
    ABobShieldImpact();
    virtual ~ABobShieldImpact(); // slot 0

    virtual void Start(const TVector4 &a_rPosition, TVector4 *a_pUnk,
                             void *a_pUnk2); // slot 1
    virtual void Update(TFLOAT a_fDeltaTime); // slot 3

    TUINT8 m_aUnk38[0x8];       // 0x38..0x3F
    AParticleEmitter *m_pEmitter;  // 0x40: a particle effect, with a list at +0x10
    ABobShieldImpactRecord *m_pRecords; // 0x44: 15 records of 0x40 bytes
    TINT m_iJustStarted;              // 0x48
    TUINT8 m_aUnk4C[0x4];       // 0x4C..0x4F: not touched by its own code
}; // 0x50 (AShieldBob's constructor allocates that much)

// The name passed to the particle effect and the impact-effect constant.
extern TPString8 g_strPooledSplashShieldImpact __asm__("g_strPooledSplashShieldImpact");
extern const TFLOAT g_fShieldForwardOffset;

#endif
