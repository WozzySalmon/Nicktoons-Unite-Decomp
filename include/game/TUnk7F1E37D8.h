#ifndef GAME_TUNK7F1E37D8_H
#define GAME_TUNK7F1E37D8_H

#include "toshi/Defines.h"
#include "toshi/TPString8.h"
#include "toshi/TVector4.h"

class AParticleEmitter;

// A particle trail (0x44 bytes) that AWalker keeps at +0xAD0: it starts a
// particle effect with a direction (Unk7F1E382C), then every frame emits the
// effect's particles along the line from the last position to the new one
// (Unk7F1E39DC), giving each the target size and rate it took from the
// effect's AParticleScale. The constructor and the functions keep their
// addresses' names; the code is in game/Unk7F1E37D8.cpp.
class TUnk7F1E37D8 {
public:
    TUnk7F1E37D8(const TPString8 &a_rName, TFLOAT a_fStep) __asm__("fn_7F1E37D8");
    // Starts the effect named m_strName with the direction as its velocity.
    void Unk7F1E382C(const TVector4 &a_rVec) __asm__("fn_7F1E382C");
    // Stops the effect.
    void Unk7F1E3988() __asm__("fn_7F1E3988");
    void Unk7F1E39DC(const TVector4 &a_rVec, TFLOAT a_fDeltaTime) __asm__("fn_7F1E39DC");
    // Emits one particle at the position and ages it by the time.
    void Unk7F1E3D3C(const TVector4 &a_rPosition, TFLOAT a_fDeltaTime) __asm__("fn_7F1E3D3C");

    AParticleEmitter *m_pEmitter; // 0x00
    TPString8 m_strName;          // 0x04
    TUINT8 m_aUnk08[0x8];         // 0x08..0x0F
    TVector4 m_vUnk10;            // 0x10: the last position
    TVector4 m_vUnk20;            // 0x20: the velocity of the last step
    TFLOAT m_fUnk30;              // 0x30: time not yet used
    TINT m_iUnk34;                // 0x34: 0 stopped, 1 starting, 2 running
    TFLOAT m_fUnk38;              // 0x38: the time step
    TFLOAT m_fUnk3C;              // 0x3C: the scale the particles close in on
    TFLOAT m_fUnk40;              // 0x40: its rate
};

#endif
