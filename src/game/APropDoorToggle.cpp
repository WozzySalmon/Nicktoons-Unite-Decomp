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

void APropDoorToggle::Tick(TFLOAT a_fDeltaTime)
{
    APropDoor::Tick(a_fDeltaTime);
    TBOOL bValid = m_pAnimatable->m_oAnimations.GetMainAnimation() ? TTRUE : TFALSE;
    if (!bValid) {
        if (m_iDoorState == 0)
            m_iDoorState = 1;
        else if (m_iDoorState == 2)
            m_iDoorState = 3;
    }
}

void APropDoorToggle::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (m_iDoorState == 1)
        APropDoor::Open();
    else if (m_iDoorState == 3)
        APropDoor::Close();
}
