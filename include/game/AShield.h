#ifndef GAME_ASHIELD_H
#define GAME_ASHIELD_H

#include "game/ANTWorldEntityAnimated.h"

class TUnk7F1ED53C;

// AShield (0x180 bytes), the parent of the shields in this part of the
// game. Its main vtable, lbl_8009CC90, differs from
// ANTWorldEntityAnimated's (lbl_80055178) in slots 1, 11, 14, 22, 33 and
// 66, and adds six slots at 81-86 (tools/vtdiff.py). Only the members
// read by game/AShieldCrockerValve.cpp are named.
class AShield : public ANTWorldEntityAnimated {
    TDECLARE_CLASS();

public:
    ~AShield(); // slot 1: fn_7F1EC6D8 (renamed _._7AShield)

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F1ED094"); // slot 11
    virtual void Unk7F084118() __asm__("fn_7F1ED258"); // slot 14
    virtual void Unk7F083C50() __asm__("fn_7F1ED338"); // slot 22
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) __asm__("fn_7F1ECDA0"); // slot 33
    virtual void Unk7F082B04(const TVector4 &a_rcColour) __asm__("fn_7F1ECA78"); // slot 66

    virtual void Unk7F1ECAC4() __asm__("fn_7F1ECAC4"); // slot 81
    virtual void Unk7F1ECBF8() __asm__("fn_7F1ECBF8"); // slot 82
    virtual void Unk7F1ECD24() __asm__("fn_7F1ECD24"); // slot 83
    virtual void Unk7F1ED4CC() __asm__("fn_7F1ED4CC"); // slot 84
    virtual void Unk7F1ED4D4() __asm__("fn_7F1ED4D4"); // slot 85
    virtual void Unk7F1ED4DC() __asm__("fn_7F1ED4DC"); // slot 86

    TUnk7F1ED53C *m_apUnk150[3]; // 0x150, 0x154, 0x158
    TINT m_iUnk15C;              // 0x15C: 1 while a shield is up
    TUINT8 m_aUnk160[0x20];      // 0x160..0x17F
};

#endif
