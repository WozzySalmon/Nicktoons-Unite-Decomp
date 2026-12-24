// Unit 0x7F038FAC-0x7F038FFC: TUnk7F038FAC.
#include <new>
#include "game/ALoadingScreenState.h"

// A picture that takes itself out of its parent when it goes (vtable
// lbl_800496A0, the last thing of its source file). Nothing builds one; its
// destructor is here because its vtable is.
class TUnk7F038FAC : public T2GUIRectangle {
public:
    virtual ~TUnk7F038FAC();

    // Stand-ins for the functions the original linker removed: their
    // constants (0.0f, 1.0f, 10.0f, 20.0f and an int conversion; 0.5f, an int
    // conversion, 1.0f, 4.0f and 2.0f) are the start of the unit's .rodata.
    static TFLOAT UnkStripped0(TFLOAT a_fValue, TINT a_iCount) TSTRIPPED;
    static TFLOAT UnkStripped1(TFLOAT a_fValue, TINT a_iCount) TSTRIPPED;
};

TFLOAT TUnk7F038FAC::UnkStripped0(TFLOAT a_fValue, TINT a_iCount)
{
    if (a_fValue == 0.0f)
        return 0.0f;
    a_fValue += 1.0f;
    a_fValue *= 10.0f;
    a_fValue -= 20.0f;
    return a_fValue / (TFLOAT)a_iCount;
}

TFLOAT TUnk7F038FAC::UnkStripped1(TFLOAT a_fValue, TINT a_iCount)
{
    a_fValue *= 0.5f;
    a_fValue += (TFLOAT)a_iCount;
    a_fValue += 1.0f;
    a_fValue *= 4.0f;
    return a_fValue - 2.0f;
}

TUnk7F038FAC::~TUnk7F038FAC()
{
    RemoveFromParent();
}
