// Unit 0x7F140B88-0x7F140E5C: APropDoorToggle.
// The door toggles open/closed when a character walks through it once.

#include <new>
// TRenderName.h has an unused inline function with the "[ERROR]" string
// that the original emits after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AAnimatableObject.h"
#include "game/APropDoorToggle.h"

TDEFINE_CLASS(APropDoorToggle, APropDoor, 0x10000, 16);

APropDoorToggle::APropDoorToggle() : APropDoor() {}

APropDoorToggle::~APropDoorToggle() {}

void APropDoorToggle::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    APropDoor::Unk7F082B5C(a_fDeltaTime);
    TBOOL bValid = m_pAnimD0->m_oUnk18.Unk7F024BC8() ? TTRUE : TFALSE;
    if (!bValid) {
        if (m_iUnk170 == 0)
            m_iUnk170 = 1;
        else if (m_iUnk170 == 2)
            m_iUnk170 = 3;
    }
}

void APropDoorToggle::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 == 1)
        APropDoor::Unk7F13F93C();
    else if (m_iUnk170 == 3)
        APropDoor::Unk7F13F9B4();
}
