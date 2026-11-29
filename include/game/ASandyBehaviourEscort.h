#ifndef GAME_ASANDYBEHAVIOURESCORT_H
#define GAME_ASANDYBEHAVIOURESCORT_H

#include "game/AAIBehaviour.h"
#include "toshi/TVector4.h"

// Placeholder for Sandy's escort behaviour (0x100 bytes). Its unit,
// game/Unk7F0B48CC.cpp, is not decompiled yet; the two functions below
// compute a position for the escort and the functions at the end are used by
// ASanyEscortSchedule's overrides.
class ASandyBehaviourEscort : public AAIBehaviour {
public:
    TBOOL Unk7F0B5194(TVector4 &a_rOut) __asm__("fn_7F0B5194");
    TBOOL Unk7F0B53A8(TVector4 &a_rOut) __asm__("fn_7F0B53A8");
    void Unk7F0B5524() __asm__("fn_7F0B5524");
    TBOOL Unk7F0B5534(TFLOAT a_fUnk) __asm__("fn_7F0B5534");
    TBOOL Unk7F0B558C() __asm__("fn_7F0B558C");
    void *Unk7F0B5594() __asm__("fn_7F0B5594");

    TUINT8 m_aUnkE0[0x100 - 0xE0]; // 0xE0..0xFF
};

#endif
