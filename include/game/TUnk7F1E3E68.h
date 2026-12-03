#ifndef GAME_TUNK7F1E3E68_H
#define GAME_TUNK7F1E3E68_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F1F6E64.h"

// One of the fleabot boss's two shockwave rings (0x60 bytes): four models
// (the "fx_flearobotshockwave", "fx_fleabossvolumelight",
// "fx_fleabossshockwave" and "fx_fleabossshockwaveadd" effects), a timer, a
// growth rate and a radius, and the shield-pushing search over the players.
// The functions keep their addresses' names; the code is in
// game/Unk7F1E3E68.cpp.
class TUnk7F1E3E68 {
public:
    TUnk7F1E3E68() __asm__("fn_7F1E3E68");
    ~TUnk7F1E3E68();
    // Makes the four models on first use, hides them when the ground below
    // the position can't take the ring, and starts the ring there.
    void Unk7F1E3FBC(const TVector4 &a_rPosition, void *a_pFilter, TINT a_iMode, void *a_pOwner) __asm__("fn_7F1E3FBC");
    void Unk7F1E47F4(TFLOAT a_fDeltaTime) __asm__("fn_7F1E47F4");
    // Gives the four models back.
    void Unk7F1E4D84() __asm__("fn_7F1E4D84");
    // TTRUE when all four models exist.
    TBOOL Unk7F1E4E2C() __asm__("fn_7F1E4E2C");
    static void Unk7F1E4E6C(TFLOAT a_fDeltaTime) __asm__("fn_7F1E4E6C");

    TRef<AModelInstance> m_aModels[4]; // 0x00
    TFLOAT m_fUnk10;                   // 0x10: the ring's age
    TFLOAT m_fUnk14;                   // 0x14: the radius' growth speed
    TFLOAT m_fUnk18;                   // 0x18: the radius
    TUnk7F1F6E64 m_oUnk1C;             // 0x1C
    TINT m_iUnk30;                     // 0x30: 0 or 1, the ring's kind
    TUINT8 m_aUnk34[0xC];              // 0x34..0x3F
    TVector4 m_vUnk40;                 // 0x40: where the ring is
    void *m_pUnk50;                    // 0x50: the entity that made it
    TUINT8 m_aUnk54[0xC];              // 0x54..0x5F
};

#endif
