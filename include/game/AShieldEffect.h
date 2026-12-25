#ifndef GAME_ASHIELDEFFECT_H
#define GAME_ASHIELDEFFECT_H

#include "game/AModelInstance.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

// The base of the small shield effects (0x38 bytes): data up to 0x34, then
// its vtable pointer there. Its vtable is _vt.13AShieldEffect, emitted by the AShield
// unit. The two models are counted pointers.
class AShieldEffect {
public:
    AShieldEffect(const TString8 &a_rName, TFLOAT a_fRadius);
    virtual ~AShieldEffect(); // slot 0

    // AShieldDoomsday's slot-33 call passes the effect's position, a second
    // vector and a word stored at 0x14 (read by AShieldEffect::Start).
    virtual void Start(const TVector4 &a_rcPosition, TVector4 *a_pHitPosition, void *a_pAttacker); // slot 1
    virtual void Stop(); // slot 2
    virtual void Update(TFLOAT a_fDeltaTime); // slot 3: AShield's slot 11 passes the frame time (f1)
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 4: AShield's slot 14 passes the position (r4)

    void SetScale(TFLOAT a_fRadius);
    TFLOAT GetOpacity();

    TRef<AModelInstance> m_refModel0;  // 0x0
    TFLOAT m_fEffectTime;                    // 0x4
    TINT m_iRunning;                      // 0x8: read by AShield's FindFreeEffect
    TINT m_iHitSound;                      // 0xC: -1 in the base, 0x41 in the impact effect
    TRef<AModelInstance> m_refModel; // 0x10
    TINT m_iAttacker;                     // 0x14: compared by AShield's HasEffectFor
    TUINT8 m_aUnk18[0x8];              // 0x18..0x1F
    TVector4 m_vOffset;                  // 0x20..0x2F
    TFLOAT m_fRadius;                   // 0x30
};

#endif
