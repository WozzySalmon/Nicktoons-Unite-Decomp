// Unit 0x7F0AE928-0x7F0AEE64: ADannyBehaviour (include/game/ADannyBehaviour.h).

#include <new>
// Nothing here calls it, but the original's .rodata has an empty string and
// its "[ERROR] %s is to long..." message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/ADannyBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk7F0AEBDCNode.h"
#include "toshi/T2DList.h"
#include "game/TUnk8019599C.h"

// The largest distance accepted by the search in slot 22.
extern const TFLOAT lbl_801984EC __asm__("lbl_801984EC");

TDEFINE_CLASS(ADannyBehaviour, APlayerBehaviour, 0x10000, 16);

ADannyBehaviour::ADannyBehaviour() {}

ADannyBehaviour::~ADannyBehaviour() {}

void ADannyBehaviour::OnScheduleFinished(TINT a_iUnk, void *a_pUnk)
{
    if (a_pUnk != TNULL) {
        if (a_iUnk == 2) {
            TFLOAT fMin = 0.1f;
            TFLOAT fMax = 0.25f;
            m_fUnk18 = fMin + (fMax - fMin) * ARandom::GetSingleton()->m_oRandom.GetFloat();
        } else {
            APlayerBehaviour::OnScheduleFinished(a_iUnk, a_pUnk);
        }
    } else {
        APlayerBehaviour::OnScheduleFinished(a_iUnk, TNULL);
    }
}

TBOOL ADannyBehaviour::GetAttackRange(TFLOAT *a_pf1, TFLOAT *a_pf2)
{
    ANTCharEntity *pOwner = (ANTCharEntity *)m_pUnk0C;
    ANTCharEntity *pUnk = ((APlayerEntity *)pOwner)->m_pUnk44C;
    if (pUnk != TNULL)
        return pUnk->m_oComponents.m_pBehaviour->GetAttackRange(a_pf1, a_pf2);

    switch (pOwner->m_iUnk174) {
    case 0:
        *a_pf1 = 0.0f;
        *a_pf2 = TUnk8019599C::ms_pSingleton->m_pUnk48->m_fUnk1C;
        return TTRUE;
    case 2:
        *a_pf1 = 0.0f;
        *a_pf2 = TUnk8019599C::ms_pSingleton->m_pUnk48->m_fUnk24;
        return TTRUE;
    case 3:
        *a_pf1 = 0.0f;
        *a_pf2 = TUnk8019599C::ms_pSingleton->m_pUnk48->m_fUnk20;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pf1, a_pf2);
    }
}

T2GenericDList::Node *ADannyBehaviour::FindBestEnemy()
{
    T2DList<TUnk7F0AEBDCNode> *pList = (T2DList<TUnk7F0AEBDCNode> *)((TUINT8 *)this + 0x24);
    TUnk7F0AEBDCNode *pBest = TNULL;
    TFLOAT fMin = lbl_801984EC;

    T2DList<TUnk7F0AEBDCNode>::Iterator it = pList->Begin();
    T2DList<TUnk7F0AEBDCNode>::Iterator end = pList->End();
    while (it != end) {
        TClass *pClass = &ANTCharEntity::ms_oClass;
        if (((ANTCharEntity *)m_pUnk0C)->GetClass()->IsA(pClass)
            && ((TUnk7F0AEBDCNode *)it.m_pNode)->m_pUnk08->GetClass()->IsA(pClass)
            && (((ANTCharEntity *)m_pUnk0C)->GetPhasedOut() == ((TUnk7F0AEBDCNode *)it.m_pNode)->m_pUnk08->GetPhasedOut()
                || ((ANTCharEntity *)m_pUnk0C)->m_iUnk174 == 3)) {
            TFLOAT fDist = TVector4::DistanceSq(((ANTCharEntity *)m_pUnk0C)->m_vTranslation,
                                                ((TUnk7F0AEBDCNode *)it.m_pNode)->m_pUnk08->m_vTranslation);
            if (fDist < fMin) {
                pBest = (TUnk7F0AEBDCNode *)it.m_pNode;
                fMin = fDist;
            }
        }
        ++it;
    }
    return (T2GenericDList::Node *)pBest;
}
