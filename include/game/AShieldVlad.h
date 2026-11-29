#ifndef GAME_ASHIELDVLAD_H
#define GAME_ASHIELDVLAD_H

#include "game/AShield.h"
#include "game/TUnk7F1F0B4C.h"

// AShieldVlad (0x1A0 bytes), the parent of AShieldCalamitousVlad. Its unit is
// game/Unk7F1F1AF4.cpp and its main vtable is lbl_8009E3A0; the declarations
// below are the slots that differ from AShield's lbl_8009CC90
// (tools/vtdiff.py). Slot 14 reads the vector in r4 in fn_7F1F25B8.
class AShieldVlad : public AShield {
    TDECLARE_CLASS();

public:
    AShieldVlad(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F1F1F60");
    virtual ~AShieldVlad(); // slot 1: fn_7F1F22DC (renamed _._11AShieldVlad)

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1F2554"); // slot 11
    virtual void Unk7F084118(const TVector4 &a_rcVec) __asm__("fn_7F1F25B8"); // slot 14
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F1F2480"); // slot 33
    virtual void Unk7F1ECAC4() __asm__("fn_7F1F2398"); // slot 81
    virtual void Unk7F1ECBF8() __asm__("fn_7F1F242C"); // slot 82
    virtual void Unk7F1ECD24(const TVector4 &a_rPosition, const TVector4 &a_rDirection) __asm__("fn_7F1F2640"); // slot 83

    TUnk7F1F0B4C m_aUnk180[3]; // 0x180, 0x188, 0x190 (8 bytes each)
    TUINT8 m_aUnk198[8];         // 0x198..0x19F
};

#endif
