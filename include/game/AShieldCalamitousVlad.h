#ifndef GAME_ASHIELDCALAMITOUSVLAD_H
#define GAME_ASHIELDCALAMITOUSVLAD_H

#include "game/ACalamitous.h"
#include "game/AShieldVlad.h"
#include "game/TUnk7F1ED53C.h"

// AShieldCalamitousVlad (0x1B0 bytes), a shield whose effect colours are
// offset by the vector at 0x1A0. Its unit is game/Unk7F1F429C.cpp; its main
// vtable is lbl_8009FC70 and its TObject vtable lbl_8009FF30. The six
// overridden slots are the differences from AShieldVlad's lbl_8009E3A0.
class AShieldCalamitousVlad : public AShieldVlad {
    TDECLARE_CLASS();

public:
    AShieldCalamitousVlad(TINT a_iUnk, const TVector4 &a_rcVec);
    virtual ~AShieldCalamitousVlad(); // slot 1: fn_7F1F4348 (renamed _._21AShieldCalamitousVlad)

    virtual void Unk7F1ECAC4(); // slot 81
    virtual void Unk7F1ECBF8(); // slot 82
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcVec); // slot 14
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33

    // Stand-ins for functions the original's linker removed: their constants
    // stayed in .rodata between the constructor's 1.0f and the vtable.
    TSTRIPPED TFLOAT UnkStrippedMinusOne();
    TSTRIPPED TFLOAT UnkStrippedZero();

    TVector4 m_vecUnk1A0; // 0x1A0
};

#endif
