#ifndef GAME_TUNK7F1F6E64_H
#define GAME_TUNK7F1F6E64_H

#include "toshi/Defines.h"

// A 0x14-byte animated-value object with two values at 0 and 4, its vtable
// pointer at 8 and two speeds at 0xC and 0x10. The base object's vtable
// lbl_800A06E0 has the destructor fn_7F1F69F0 in slot 1, __pure_virtual in
// slot 2 and fn_7F1F69DC in slot 3; its inline destructor restores that
// vtable. fn_7F1F6E64 builds the derived object (vtable lbl_800A07C8, whose
// slot 2 is fn_7F1F6ED4) and is called from APropPrismMain's constructor.
// Its unit, game/Unk7F1F69B8.cpp, is still the original's code, so those
// functions keep their addresses' names.
class TUnk7F1F69B8 {
public:
    TUnk7F1F69B8() __asm__("fn_7F1F69B8");

    TFLOAT m_fUnk0; // 0x0
    TFLOAT m_fUnk4; // 0x4

    virtual ~TUnk7F1F69B8() {} // slot 1, vtable pointer at 0x8
    virtual void Unk7F1F6ED4(TFLOAT a_fDelta) = 0; // slot 2: __pure_virtual in the base vtable
    virtual void Unk7F1F69DC() __asm__("fn_7F1F69DC"); // slot 3
};

class TUnk7F1F6E64 : public TUnk7F1F69B8 {
public:
    TUnk7F1F6E64(TFLOAT a_fUnk0, TFLOAT a_fUnk4) __asm__("fn_7F1F6E64");
    // Advances both values by a_fDelta, wrapping them when they reach 1.0.
    void Unk7F1F6ED4(TFLOAT a_fDelta) __asm__("fn_7F1F6ED4"); // slot 2 override

    TFLOAT m_fUnkC;  // 0xC
    TFLOAT m_fUnk10; // 0x10
};

#endif
