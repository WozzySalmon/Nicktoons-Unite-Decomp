// Unit 0x7F1A938C-0x7F1A9868 (was game/AGorillaBehaviour.cpp):
// AGorillaBehaviour (include/game/AGorillaBehaviour.h).

#include <new>
#include "game/AAISchedule.h"
#include "game/AGorillaBehaviour.h"
#include "game/AGorillaSchedule.h"
#include "game/ANTWorldEntity.h"
#include "game/AShadowManager.h"
#include "game/AAttackTables.h"

TDEFINE_CLASS(AGorillaBehaviour, AAIBehaviour, 0x10000, 16);

AGorillaBehaviour::AGorillaBehaviour() {}

void AGorillaBehaviour::SelectSchedule()
{
    if (m_fThinkDelay <= 0.0f) {
        UpdateEnvironment();
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AAISchedule>()->StartSchedule(0);
    }
}

void AGorillaBehaviour::HandleMessage(TObject *a_pSender, TINT a_iMessage, const TVector4 &a_rcPosition)
{
    if (IsEnemyAttack(a_iMessage) && a_iMessage != 0x37 && a_iMessage != 0x36) {
        ((ANTWorldEntity *)m_pOwner)->FindComponent<AGorillaSchedule>()->StartSchedule(0x88);
        AGlowManager::ms_pSingleton->StartStunRing((ANTCharEntity *)m_pOwner);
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
