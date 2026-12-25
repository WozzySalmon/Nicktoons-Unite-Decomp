#ifndef GAME_ASHIELDBOB_H
#define GAME_ASHIELDBOB_H

#include "game/AShield.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TRef.h"

// AShieldBob (0x1A0 bytes), the SpongeBob shield. Its main vtable is
// _vt.10AShieldBob and its TObject vtable _vt.10AShieldBob.7TObject; tools/vtdiff.py against
// AShield's _vt.7AShield gives slots 1, 11, 14, 81, 82 and 83.
class AShieldBob : public AShield {
    TDECLARE_CLASS();

public:
    AShieldBob(void *a_pOwner);

    virtual ~AShieldBob(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14
    virtual void Raise(); // slot 81
    virtual void Lower(); // slot 82
    virtual void OnShieldBroken(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection); // slot 83

    // Piecewise function of the glow's phase, used by slot 11 only.
    TFLOAT GetGlowOpacity();

    TRef<AModelInstance> m_aModel[2]; // 0x180, 0x184
    TFLOAT m_fGlowPhase;             // 0x188: the glow's phase
    AParticleEmitter *m_pParticleEmitter;   // 0x18C
    TFLOAT m_fParticleTime;             // 0x190: the particles' timer
    TUINT8 m_aUnk194[0xC];        // 0x194..0x19F
};


#endif
