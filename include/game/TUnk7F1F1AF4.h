#ifndef GAME_TUNK7F1F1AF4_H
#define GAME_TUNK7F1F1AF4_H

#include "game/TUnk7F1ED53C.h"

class AParticleEmitter;

// One of the 15 records behind the effect's particle effect. The particle
// system only stores its address in a particle's m_iUnk6C; the record's own
// data is never read by this unit.
class TUnk7F1F1AF4Record {
public:
    TUnk7F1F1AF4Record() {}

    TUINT8 m_aUnk00[0x40];
};

// AShieldBob's large shield-impact effect (0x50 bytes, allocated by its
// constructor with TMalloc). Its constructor, destructor and two overrides
// are their own unit, game/TUnk7F1F1AF4.cpp, before game/AShieldVlad.cpp.
class TUnk7F1F1AF4 : public TUnk7F1ED53C {
public:
    TUnk7F1F1AF4();
    virtual ~TUnk7F1F1AF4(); // slot 0

    virtual void Unk7F1ED9E0(const TVector4 &a_rPosition, TVector4 *a_pUnk,
                             void *a_pUnk2); // slot 1
    virtual void Unk7F1EDCD8(TFLOAT a_fDeltaTime); // slot 3

    TUINT8 m_aUnk38[0x8];       // 0x38..0x3F
    AParticleEmitter *m_pUnk40;  // 0x40: a particle effect, with a list at +0x10
    TUnk7F1F1AF4Record *m_pUnk44; // 0x44: 15 records of 0x40 bytes
    TINT m_iUnk48;              // 0x48
    TUINT8 m_aUnk4C[0x4];       // 0x4C..0x4F: not touched by its own code
}; // 0x50 (AShieldBob's constructor allocates that much)

// The name passed to the particle effect and the impact-effect constant.
extern TPString8 lbl_8019724C __asm__("lbl_8019724C");
extern const TFLOAT lbl_80198388;

#endif
