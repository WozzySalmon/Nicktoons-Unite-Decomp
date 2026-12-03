#ifndef GAME_TUNK7F1F53C4_H
#define GAME_TUNK7F1F53C4_H

#include "toshi/TPString8.h"

// The pooled ribbon-effect name owned by game/Unk7F1F53C4.cpp, which also
// starts this effect (fn_7F1F5810); AWeaponFoamGloves reads the same name.
extern TPString8 lbl_80197234 __asm__("lbl_80197234");

class ANTWorldEntity;
class TVector4;

// The 0xE0-byte karate trail effect that ABob makes for its foam gloves
// (fn_7F1F53C4 constructs it for an entity). Its unit is still the
// original's code. fn_7F1F561C is its deleting destructor, called with 3;
// it is declared as a plain member because a non-virtual destructor can't
// take an __asm__ name.
class TUnk7F1F53C4 {
public:
    TUnk7F1F53C4(ANTWorldEntity *a_pOwner) __asm__("fn_7F1F53C4");
    void Unk7F1F561C(TINT a_iFlags) __asm__("fn_7F1F561C");
    // The per-frame update (ABob's slot 11 passes the time step).
    void Unk7F1F59A4(TFLOAT a_fDeltaTime) __asm__("fn_7F1F59A4");
    // Starts a splash at a position with a scale (ABob's "bombHit").
    void Unk7F1F56F4(const TVector4 &a_rvPosition, TFLOAT a_fScale) __asm__("fn_7F1F56F4");

    TUINT8 m_aUnk00[0xE0]; // 0x00..0xDF
};

#endif
