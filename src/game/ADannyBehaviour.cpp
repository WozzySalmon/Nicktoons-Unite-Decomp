// Unit 0x7F0AE928-0x7F0AEE64: ADannyBehaviour (include/game/ADannyBehaviour.h).

#include <new>
// Nothing here calls it, but the original's .rodata has an empty string and
// its "[ERROR] %s is to long..." message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ADannyBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/APlayerBehaviour.h"
#include "game/AAIEnemyNode.h"
#include "toshi/T2DList.h"
#include "game/AGameplayData.h"

// The largest distance accepted by the search in slot 22.
extern const TFLOAT g_fMaxFloat;

TDEFINE_CLASS(ADannyBehaviour, APlayerBehaviour, 0x10000, 16);

ADannyBehaviour::ADannyBehaviour() {}

ADannyBehaviour::~ADannyBehaviour() {}

void ADannyBehaviour::OnScheduleFinished(TINT a_iSchedule, void *a_pFailed)
{
    if (a_pFailed != TNULL) {
        if (a_iSchedule == 2) {
            TFLOAT fMin = 0.1f;
            TFLOAT fMax = 0.25f;
            m_fThinkDelay = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        } else {
            APlayerBehaviour::OnScheduleFinished(a_iSchedule, a_pFailed);
        }
    } else {
        APlayerBehaviour::OnScheduleFinished(a_iSchedule, TNULL);
    }
}

TBOOL ADannyBehaviour::GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2)
{
    ANTCharEntity *pOwner = (ANTCharEntity *)m_pOwner;
    ANTCharEntity *pUnk = ((APlayerEntity *)pOwner)->m_pPossessedCharacter;
    if (pUnk != TNULL)
        return pUnk->m_oComponents.m_pBehaviour->GetAttackRange(a_pf1, a_pf2);

    switch (pOwner->m_iWeapon) {
    case 0:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fDannyWeapon0;
        return TTRUE;
    case 2:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fDannyWeapon2;
        return TTRUE;
    case 3:
        *a_pf1 = 0.0f;
        *a_pf2 = AGameplayData::ms_pSingleton->m_pPlayerRanges->m_fDannyWeapon3;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pf1, a_pf2);
    }
}

T2GenericDList::Node *ADannyBehaviour::FindBestEnemy()
{
    T2DList<AAIEnemyNode> *pList = (T2DList<AAIEnemyNode> *)((TUINT8 *)this + 0x24);
    AAIEnemyNode *pBest = TNULL;
    TFLOAT fMin = g_fMaxFloat;

    T2DList<AAIEnemyNode>::Iterator it = pList->Begin();
    T2DList<AAIEnemyNode>::Iterator end = pList->End();
    while (it != end) {
        TClass *pClass = &ANTCharEntity::ms_oClass;
        if (((ANTCharEntity *)m_pOwner)->GetClass()->IsA(pClass)
            && ((AAIEnemyNode *)it.m_pNode)->m_pEnemy->GetClass()->IsA(pClass)
            && (((ANTCharEntity *)m_pOwner)->GetPhasedOut() == ((AAIEnemyNode *)it.m_pNode)->m_pEnemy->GetPhasedOut()
                || ((ANTCharEntity *)m_pOwner)->m_iWeapon == 3)) {
            TFLOAT fDist = TVector4::DistanceSq(((ANTCharEntity *)m_pOwner)->m_vTranslation,
                                                ((AAIEnemyNode *)it.m_pNode)->m_pEnemy->m_vTranslation);
            if (fDist < fMin) {
                pBest = (AAIEnemyNode *)it.m_pNode;
                fMin = fDist;
            }
        }
        ++it;
    }
    return (T2GenericDList::Node *)pBest;
}
