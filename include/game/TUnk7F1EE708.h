#ifndef GAME_TUNK7F1EE708_H
#define GAME_TUNK7F1EE708_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"

// One of the three 0x10-byte objects a shield keeps at 0x180. The class is
// named after fn_7F1EE708, a member function (it reads the object's fields
// before it writes any, so it is not a constructor); the unit that owns these
// functions is game/Unk7F1EE4F8.cpp (no class registration). fn_7F1EE708
// does not read its vector argument, but all three callers pass one.
class TUnk7F1EE708 {
public:
    TUnk7F1EE708() __asm__("fn_7F1EE4F8");
    void Unk7F1EE708(const TVector4 &a_rcVec) __asm__("fn_7F1EE708");
    void Unk7F1EE794() __asm__("fn_7F1EE794");
    void Unk7F1EE938(const TVector4 &a_rcVec) __asm__("fn_7F1EE938");
    ~TUnk7F1EE708(); // fn_7F1EE5F0
    void Unk7F1EE700(TINT a_iUnk) __asm__("fn_7F1EE700");
    void Unk7F1EE7BC(TFLOAT a_fUnk) __asm__("fn_7F1EE7BC");

    // The glow's ring model.
    TRef<AModelInstance> m_refModel; // 0x0
    TUINT m_uiUnk4;                  // 0x4: which of the three axis pairs (0 to 2)
    TINT m_iUnk8;                    // 0x8: which of the pair (0 or 1)
    TFLOAT m_fUnkC;                  // 0xC: the time into the turn

    // A function the linker removed; its empty string is left in .rodata
    // before the direction table (defined in game/Unk7F1EE4F8.cpp).
    static TSTRIPPED const TCHAR *UnkStripped();
    // The six axis directions the glow is turned to (+X -X, -Y +Y, +Z -Z).
    static const TFLOAT ms_aafDirections[3][2][4];

private:
    // fn_7F1EE820: turns the model to the next direction of the pair.
    void Unk7F1EE820() __asm__("fn_7F1EE820");
    // fn_7F1EE8F8: the model's transparency from the time.
    TFLOAT Unk7F1EE8F8() __asm__("fn_7F1EE8F8");
};

#endif
