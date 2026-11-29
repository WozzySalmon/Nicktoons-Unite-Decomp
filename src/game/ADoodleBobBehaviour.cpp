// Unit 0x7F0AEE64-0x7F0AF118 (was game/Unk7F0AEE64.cpp):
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

void ADoodleBobBehaviour::Unk7F1B7760()
{
    // ANTEntityComponent's m_pUnk0C is the behaviour's owner (a world
    // entity). Slot 45 of its vtable is tested; when it fails, AAIBehaviour's
    // slot 14 runs.
    ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
    if (pOwner->Unk7F084688() == 0)
        AAIBehaviour::Unk7F1B7760();
}

TBOOL ADoodleBobBehaviour::Unk7F1B9C20(TINT a_iArg1, TINT a_iArg2)
{
    switch (a_iArg2) {
    case 0x94:
        ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0x6e, -1.0f);
        break;
    case 4:
        if (a_iArg1 == 0)
            ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(0, -1.0f);
        else
            ((ANTWorldEntity *)m_pUnk0C)->Unk7F084810(1, -1.0f);
        break;
    default:
        return TFALSE;
    }
    return TTRUE;
}
