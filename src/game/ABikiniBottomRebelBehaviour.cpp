// Unit 0x7F0ADE48-0x7F0AE18C: ABikiniBottomRebelBehaviour.
// The class declaration is in include/game/ABikiniBottomRebelBehaviour.h.

#include <new>
#include "game/ABikiniBottomRebelBehaviour.h"
#include "game/ABikiniBottomRebelSchedule.h"
#include "game/ANTWorldEntity.h"

TDEFINE_CLASS(ABikiniBottomRebelBehaviour, AAIBehaviour, 0x10000, 16);

ABikiniBottomRebelBehaviour::ABikiniBottomRebelBehaviour() {}

ABikiniBottomRebelBehaviour::~ABikiniBottomRebelBehaviour() {}

void ABikiniBottomRebelBehaviour::SelectSchedule()
{
    // ANTEntityComponent's m_pUnk0C is the behaviour's owner. Slot 12 of
    // its first ABikiniBottomRebelSchedule component is called with 1.
    ((ANTWorldEntity *)m_pUnk0C)->FindComponent<ABikiniBottomRebelSchedule>()->StartSchedule(1);
}

TBOOL ABikiniBottomRebelBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x93:
        ((ANTWorldEntity *)m_pUnk0C)->SetState(0x6d, -1.0f);
        break;
    case 4:
        if (a_iArg1 == 0)
            ((ANTWorldEntity *)m_pUnk0C)->SetState(0, -1.0f);
        else
            ((ANTWorldEntity *)m_pUnk0C)->SetState(1, -1.0f);
        break;
    default:
        return TFALSE;
    }
    return TTRUE;
}
