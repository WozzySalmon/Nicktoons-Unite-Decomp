#ifndef GAME_TUNK7F1E1E94_H
#define GAME_TUNK7F1E1E94_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class AParticle;
class AParticleEmitter;

// A particle placed by hand each time it is updated (0x28 bytes): it starts
// an effect (lbl_80196E1C), keeps the effect's emitter at 0 and the one
// particle it makes at 4, and gives that particle a position, a colour word
// and a size. AAbilityPod's glow uses it. The code is in
// game/Unk7F1E1E94.cpp; the functions keep their addresses' names.
class TUnk7F1E1E94 {
public:
    TUnk7F1E1E94() __asm__("fn_7F1E1E94");

    // The caller passes 2 to destroy it and 3 to destroy and free it (it is
    // GCC's in-charge destructor, called by hand).
    void Unk7F1E1EE8(TINT a_iMode) __asm__("fn_7F1E1EE8");
    void Unk7F1E1F28(TFLOAT a_fUnk) __asm__("fn_7F1E1F28");
    void Unk7F1E1F4C(TINT a_iUnk) __asm__("fn_7F1E1F4C");
    void Unk7F1E1F70(TVector4 &a_rVec) __asm__("fn_7F1E1F70");
    // Starts the effect, then places the particle.
    void Unk7F1E1FB8() __asm__("fn_7F1E1FB8");
    // Gives the particle back and forgets the effect.
    void Unk7F1E201C() __asm__("fn_7F1E201C");
    // Replaces the particle by a new one with the stored values.
    void Unk7F1E2060() __asm__("fn_7F1E2060");

    AParticleEmitter *m_pUnk00; // 0x0: the effect's emitter
    AParticle *m_pUnk04;        // 0x4: the particle it made
    TUINT8 m_aUnk08[0x8];       // 0x8..0xF
    TVector4 m_vUnk10;          // 0x10: the particle's position
    TINT m_iUnk20;              // 0x20: its colour word
    TFLOAT m_fUnk24;            // 0x24: its size
};

#endif
