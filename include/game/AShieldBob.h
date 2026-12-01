#ifndef GAME_ASHIELDBOB_H
#define GAME_ASHIELDBOB_H

#include "game/AShield.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "toshi/TRef.h"

// AShieldBob (0x1A0 bytes), the SpongeBob shield. Its main vtable is
// lbl_8009DF58 and its TObject vtable lbl_8009E218; tools/vtdiff.py against
// AShield's lbl_8009CC90 gives slots 1, 11, 14, 81, 82 and 83.
class AShieldBob : public AShield {
    TDECLARE_CLASS();

public:
    AShieldBob(void *a_pUnk);

    virtual ~AShieldBob(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F1ECAC4(); // slot 81
    virtual void Unk7F1ECBF8(); // slot 82
    virtual void Unk7F1ECD24(const TVector4 &a_rcPosition, const TVector4 &a_rcDirection); // slot 83

    // Piecewise function of the glow's phase, used by slot 11 only.
    TFLOAT Unk7F1F18F4();



    TRef<AModelInstance> m_aModel[2]; // 0x180, 0x184
    TFLOAT m_fUnk188;             // 0x188: the glow's phase
    AParticleEmitter *m_pUnk18C;   // 0x18C
    TFLOAT m_fUnk190;             // 0x190: the particles' timer
    TUINT8 m_aUnk194[0xC];        // 0x194..0x19F
};


#endif
