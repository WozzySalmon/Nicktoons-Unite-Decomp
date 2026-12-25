// Unit 0x7F0AEE64-0x7F0AF118 (was game/ADoodleBobBehaviour.cpp):
// ADoodleBobBehaviour (include/game/ADoodleBobBehaviour.h).

#include <new>
#include "game/ADoodleBobBehaviour.h"
#include "game/ANTWorldEntity.h"

TDEFINE_CLASS(ADoodleBobBehaviour, AAIBehaviour, 0x10000, 16);

ADoodleBobBehaviour::ADoodleBobBehaviour() {}

ADoodleBobBehaviour::~ADoodleBobBehaviour() {}

TFLOAT ADoodleBobBehaviour::UnkStripped()
{
    return 0.0f;
}

void ADoodleBobBehaviour::SelectSchedule()
{
    // ANTEntityComponent's m_pUnk0C is the behaviour's owner (a world
    // entity). Slot 45 of its vtable is tested; when it fails, AAIBehaviour's
    // slot 14 runs.
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
    if (pOwner->IsDead() == 0)
        AAIBehaviour::SelectSchedule();
}

TBOOL ADoodleBobBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x94:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x6e, -1.0f);
        break;
    case 4:
        if (a_iArg1 == 0)
            ((ANTWorldEntity *)m_pOwner)->SetState(0, -1.0f);
        else
            ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        break;
    default:
        return TFALSE;
    }
    return TTRUE;
}
