#ifndef GAME_APOPPERSHIELDEFFECT_H
#define GAME_APOPPERSHIELDEFFECT_H

#include "game/AShieldEffect.h"
#include "game/AParticleEmitter.h"

// One of the three small effects allocated by AShieldPopper (0x70 bytes,
// allocated with TMalloc in its constructor). A burst of star particles: its
// vtable is lbl_800A0090, and all five virtual functions differ from
// AShieldEffect's. Its code is in game/APopperShieldEffect.cpp.
class APopperShieldEffect : public AShieldEffect {
public:
    APopperShieldEffect();
    virtual ~APopperShieldEffect();
    virtual void Start(const TVector4 &a_rcPosition, TVector4 *a_pHitPosition, void *a_pAttacker);
    virtual void Stop();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void SetPosition(const TVector4 &a_rcPosition);

    // Stops the star emitter and forgets it.
    void StopStars();

    TFLOAT m_fTimeLeft;             // 0x40: time left
    AParticleEmitter *m_pStarEmitter;  // 0x44: the star emitter
    TVector4 m_vBurstDirection;           // 0x50: the direction of the burst
    TFLOAT m_fStarTime;             // 0x60: time since the last star
};

#endif
