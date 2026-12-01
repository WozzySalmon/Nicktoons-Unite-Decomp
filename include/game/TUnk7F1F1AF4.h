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
// constructor with TMalloc). Its constructor and its two overrides are the
// first functions of game/AShieldVlad.cpp. Its vtable is lbl_8009E2E0.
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
}; // 0x4C, allocated as 0x50

// The name passed to the particle effect and the impact-effect constant.
extern TPString8 lbl_8019724C __asm__("lbl_8019724C");
extern const TFLOAT lbl_80198388;
// 1.0f in the .rodata before this unit's "bad_alloc" (another source file's
// constant): a literal here would be this unit's own and costs an instruction.
extern const TFLOAT lbl_8009E2DC;

#endif
