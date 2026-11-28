#ifndef GAME_AANIMATIONBREAKPOINT_H
#define GAME_AANIMATIONBREAKPOINT_H

#include "toshi/TObject.h"
#include "toshi/PPropertyReader.h"

class AAnimatableObject;

// Something that happens at a time of an animation (8 bytes), as in
// OpenBarnyard's Animation/AAnimationBreakpoint.h. Only declared as far as
// its subclasses need: its unit (game/Unk7F02132C.cpp) is still the
// original's code, so the functions keep their addresses' names. Unlike
// OpenBarnyard's, Create comes before SetTime in the vtable and the
// destructor is implicit.
class AAnimationBreakpoint : public TObject {
    TDECLARE_CLASS();

public:
    AAnimationBreakpoint() __asm__("fn_7F022AD4");

    // Reads the time ("Time") unless the breakpoint is untimed (-1).
    virtual TBOOL Create(const PProperties *a_pProperties) __asm__("fn_7F022C84");
    // Changes the time unless the breakpoint is untimed.
    virtual TBOOL SetTime(TFLOAT a_fTime) __asm__("fn_7F022CCC");
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime) = 0;

    TFLOAT m_fTime; // 0x4
};

#endif
