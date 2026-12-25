// Unit 0x7F1A938C-0x7F1A9868 (was game/AGorillaBehaviour.cpp):
// AGorillaBehaviour (include/game/AGorillaBehaviour.h).

#include <new>
#include "game/AAISchedule.h"
#include "game/AGorillaBehaviour.h"
#include "game/AGorillaSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/AGlowManagerView.h"

// A free helper in game/ANTCharEntity.cpp: true for ids in [0x3b, 0x64].
TBOOL IsEnemyAttack(TINT a_iType) __asm__("IsEnemyAttack__Fi");

TDEFINE_CLASS(AGorillaBehaviour, AAIBehaviour, 0x10000, 16);

AGorillaBehaviour::AGorillaBehaviour() {}

void AGorillaBehaviour::SelectSchedule()
{
    if (m_fThinkDelay <= 0.0f) {
        UpdateEnvironment();
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0);
    }
}

void AGorillaBehaviour::HandleMessage(TObject *a_pSender, TINT a_iId, const TVector4 &a_rcUnk)
{
    if (IsEnemyAttack(a_iId) && a_iId != 0x37 && a_iId != 0x36) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AGorillaSchedule>()->StartSchedule(0x88);
        AGlowManagerView::ms_pSingleton->StartStunRing(m_pOwner);
    }
}

TBOOL AGorillaBehaviour::HandleTaskStart(TINT a_iArg1, TINT a_iArg2)
{
    // The order of the cases is the original's code layout: GCC gives the
    // last one its own copy of the call and merges the other four.
    switch (a_iArg2) {
    case 0xf:
        ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
        break;
    case 5:
        ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        break;
    case 4:
        ((ANTWorldEntity *)m_pOwner)->SetState(1, -1.0f);
        break;
    case 9:
        ((ANTWorldEntity *)m_pOwner)->SetState(3, -1.0f);
        break;
    case 0x99:
        ((ANTWorldEntity *)m_pOwner)->SetState(0x70, -1.0f);
        break;
    }
    return TTRUE;
}
