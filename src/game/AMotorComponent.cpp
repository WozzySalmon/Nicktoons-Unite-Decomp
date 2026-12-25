// Unit 0x7F0BB024-0x7F0BB1D8 (was game/AMotorComponent.cpp): AMotorComponent
// (include/game/AMotorComponent.h).

#include <new>
#include "game/AMotorComponent.h"

TDEFINE_CLASS_NORUNTIME(AMotorComponent, ANavigatingComponent, 0x10000, 1);

AMotorComponent::AMotorComponent()
{
}

// Its own vtable pointer store is dead (the base's destructor stores
// ANTEntityComponent's next), and GCC removes it.
AMotorComponent::~AMotorComponent()
{
}

// The original has a function here that nothing calls, so the linker left
// it out: its constants, 0.0f and -1.0f, stayed in .rodata before the
// vtable (or one double, -1/128: the bytes are the same).
TSTRIPPED TFLOAT AMotorComponent_StrippedConstants(TFLOAT a_fValue)
{
    if (a_fValue > 0.0f)
        return a_fValue;
    return -1.0f;
}
