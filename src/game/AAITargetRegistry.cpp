// Unit 0x7F1C2928-0x7F1C2F6C: AAITargetRegistry.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/ALevelWorldView.h"
#include "game/ACameraController.h"
#include "game/AApplication.h"
#include "game/AAIScheduleManager.h"
#include "game/AAITargetRegistry.h"
#include "game/ASubquestItemManager.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerManager.h"
#include "game/AAINetwork.h"
#include "game/AJoinManager.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/AHudData.h"
#include "game/APlayerInputComponent.h"
#include "game/ALivesManager.h"
#include "game/AGameplayData.h"
#include "toshi/TStringManager.h"
#include "game/ATokenManager.h"
#include "toshi/TUtil.h"
#include "game/AInputDeviceManager.h"
#include "toshi/TMath.h"

AAITargetRegistry::AAITargetRegistry()
{
}

AAITargetRegistry::~AAITargetRegistry()
{
}

void AAITargetRegistry::CreatePool()
{
    for (TINT i = 0; i < 8; i++) {
        AAITargetRegistryNode *pNode = new AAITargetRegistryNode;
        pNode->m_pTarget = TNULL;
        pNode->m_iCount = 0;
        pNode->m_iAttackState = 0;
        m_oSpare.PushBack(pNode);
    }
}

void AAITargetRegistry::DestroyPool()
{
    m_oSpare.DeleteAll();
    m_oUsed.DeleteAll();
}

TBOOL AAITargetRegistry::IsTaken(ANTCharEntity *a_pEntity)
{
    T2DList<AAITargetRegistryNode>::Iterator it = m_oUsed.Begin();
    T2DList<AAITargetRegistryNode>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pTarget == a_pEntity)
            return TTRUE;
    }
    return TFALSE;
}

TINT AAITargetRegistry::GetCount(ANTCharEntity *a_pEntity)
{
    T2DList<AAITargetRegistryNode>::Iterator it = m_oUsed.Begin();
    T2DList<AAITargetRegistryNode>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pTarget == a_pEntity)
            return it->m_iCount;
    }
    return 0;
}

TINT AAITargetRegistry::GetAttackState(ANTCharEntity *a_pEntity)
{
    T2DList<AAITargetRegistryNode>::Iterator it = m_oUsed.Begin();
    T2DList<AAITargetRegistryNode>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pTarget == a_pEntity)
            return it->m_iAttackState;
    }
    return 0;
}

void AAITargetRegistry::SetAttackState(ANTCharEntity *a_pEntity, TINT a_iState)
{
    T2DList<AAITargetRegistryNode>::Iterator it = m_oUsed.Begin();
    T2DList<AAITargetRegistryNode>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pTarget == a_pEntity) {
            it->m_iAttackState = a_iState;
            return;
        }
    }
}

void AAITargetRegistry::AddRef(ANTCharEntity *a_pEntity)
{
    if (m_oSpare.IsEmpty())
        return;
    if (!IsTaken(a_pEntity)) {
        AAITargetRegistryNode *pNode = m_oSpare.PopBack();
        pNode->m_pTarget = a_pEntity;
        pNode->m_iCount = 1;
        m_oUsed.PushBack(pNode);
    } else {
        T2DList<AAITargetRegistryNode>::Iterator it = m_oUsed.Begin();
        T2DList<AAITargetRegistryNode>::Iterator itEnd = m_oUsed.End();
        for (; it != itEnd; ++it) {
            if (it->m_pTarget == a_pEntity)
                it->m_iCount++;
        }
    }
}

void AAITargetRegistry::RemoveRef(ANTCharEntity *a_pEntity)
{
    T2DList<AAITargetRegistryNode>::Iterator it = m_oUsed.Begin();
    T2DList<AAITargetRegistryNode>::Iterator itEnd = m_oUsed.End();
    for (; it != itEnd; ++it) {
        if (it->m_pTarget == a_pEntity) {
            it->m_iCount--;
            if (it->m_iCount <= 0) {
                it->m_iCount = 0;
                it->m_iAttackState = 0;
                T2DList<AAITargetRegistryNode>::Iterator itErase = it;
                m_oUsed.Erase(itErase);
                m_oSpare.PushBack(it);
            }
            return;
        }
    }
}
