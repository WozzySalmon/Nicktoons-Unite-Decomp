#ifndef GAME_AANIMATIONBREAKPOINT_H
#define GAME_AANIMATIONBREAKPOINT_H

#include "toshi/TObject.h"
#include "toshi/PPropertyReader.h"

class AAnimatableObject;

// Something that happens at a time of an animation (8 bytes), as in
// OpenBarnyard's Animation/AAnimationBreakpoint.h. Unlike OpenBarnyard's,
// Create comes before SetTime in the vtable and the destructor is implicit.
class AAnimationBreakpoint : public TObject {
    TDECLARE_CLASS();

public:
    AAnimationBreakpoint();

    // Reads the time ("Time") unless the breakpoint is untimed (-1).
    virtual TBOOL Create(const PProperties *a_pProperties);
    // Changes the time unless the breakpoint is untimed.
    virtual TBOOL SetTime(TFLOAT a_fTime);
    virtual void Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime) = 0;

    // OpenBarnyard's name: creates a breakpoint of class
    // AAnimationBreakpoint<Type>, untimed unless a_bTimed is true.
    static AAnimationBreakpoint *CreateBreakpoint(const TPString8 &a_rcType, TBOOL a_bTimed);
    // Reads the "Type" property and calls Create on the new breakpoint.
    static AAnimationBreakpoint *CreateFromProperties(const PProperties *a_pProperties, TBOOL a_bTimed);

    TFLOAT m_fTime; // 0x4
};

#endif
