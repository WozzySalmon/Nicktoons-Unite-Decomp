// Unit 0x7F2955DC-0x7F295EE8 (split from toshi/TScheduler.cpp): Toshi's
// scheduler, as in OpenBarnyard. TNodeTree<TTask>::DeleteRecurse, its
// template copy, comes last.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TScheduler.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"

// Set by the first update (OpenBarnyard's TSystemManager::ms_bWasEverUpdated).
TBOOL g_bWasEverUpdated = TFALSE;

TScheduler::TScheduler()
{
    m_DeltaTime = 0.0f;
    m_TotalTime = 0.0f;
    m_MaxDeltaTime = 0.25f;
    m_Unk1 = 0.0f;
    m_uiNumFrames = 0;
    m_Unk2 = TFALSE;
    m_UseDebugDeltaTime = TFALSE;
    m_DebugDeltaTime = 0.01f;
    m_UseDebugDeltaTimeMult = TFALSE;
    m_DebugDeltaTimeMult = 1.0f;
}

TScheduler::~TScheduler()
{
    DestroyAllTasks();
}

void TScheduler::DestroyAllTasks()
{
    if (m_TaskTree.ChildOfRoot() != TNULL) {
        DestroyTaskRecurse(m_TaskTree.ChildOfRoot());
        DestroyDyingTasks(m_TaskTree.ChildOfRoot());
    }
}

void TScheduler::Update()
{
    if (!g_bWasEverUpdated)
        g_bWasEverUpdated = TTRUE;

    TFLOAT fDeltaTime = TKernelInterface::ms_pSingleton->GetSystemTimer()->GetDelta();
    m_TotalTime += fDeltaTime;
    m_uiNumFrames += 1;
    m_DeltaTime = fDeltaTime;

    if (fDeltaTime < 0.0f)
        m_DeltaTime = 0.0f;
    else if (fDeltaTime > m_MaxDeltaTime)
        m_DeltaTime = m_MaxDeltaTime;

    if (m_UseDebugDeltaTime)
        m_DeltaTime = m_DebugDeltaTime;
    if (m_UseDebugDeltaTimeMult)
        m_DeltaTime *= m_DebugDeltaTimeMult;

    DestroyDyingTasks(m_TaskTree.ChildOfRoot());
    UpdateActiveTasks(m_TaskTree.ChildOfRoot());
}

void TScheduler::UpdateActiveTasks(TTask *a_pTask)
{
    TTask *pTask = a_pTask;
    while (pTask != TNULL) {
        TTask *pNext = pTask->Next();
        if (pNext == a_pTask)
            pNext = TNULL;
        TBOOL bRecurse;
        if (pTask->IsCreated() == TTRUE && pTask->IsActive() == TTRUE)
            bRecurse = pTask->OnUpdate(m_DeltaTime);
        else
            bRecurse = TTRUE;
        if (pTask->Child() != TNULL && bRecurse == TTRUE)
            UpdateActiveTasks(pTask->Child());
        pTask = pNext;
    }
}

void TScheduler::DestroyTaskRecurse(TTask *a_pTask)
{
    for (TNodeTree<TTask>::Iterator it(a_pTask); it.Get() != TNULL; it.Next()) {
        it.Get()->m_State |= TTask::State_Dying;
        if (it.Get()->Child() != TNULL)
            DestroyTaskRecurse(it.Get()->Child());
    }
}

void TScheduler::DestroyDyingTasks(TTask *a_pTask)
{
    if (a_pTask != TNULL) {
        TTask *pTask = a_pTask->Prev();
        while (pTask != TNULL) {
            TTask *pNext = pTask->Prev();
            if (pTask == a_pTask)
                pNext = TNULL;
            if (pTask->m_State & TTask::State_Dying) {
                DeleteTask(pTask);
            } else if (pTask->Child() != TNULL) {
                DestroyDyingTasks(pTask->Child());
            }
            pTask = pNext;
        }
    }
}

void TScheduler::DeleteTask(TTask *a_pTask)
{
    a_pTask->OnPreDestroy();
    DeleteTaskRecurse(a_pTask->Child());
    DeleteTaskAtomic(a_pTask);
}

void TScheduler::DeleteTaskRecurse(TTask *a_pTask)
{
    if (a_pTask != TNULL) {
        TTask *pTask = a_pTask->Prev();
        while (pTask != TNULL) {
            TTask *pNext = pTask->Prev();
            if (pNext == pTask)
                pNext = TNULL;
            DeleteTaskAtomic(pTask);
            pTask = pNext;
        }
    }
}

// TTRUE when the task's parent is a task (not the tree's root).
static inline TBOOL HasParentTask(TScheduler *a_pScheduler, TTask *a_pParent)
{
    return a_pParent != TNULL && a_pParent != a_pScheduler->m_TaskTree.GetRoot();
}

void TScheduler::DeleteTaskAtomic(TTask *a_pTask)
{
    if (a_pTask != TNULL) {
        TBOOL bCanDelete = TTRUE;
        TNodeTree<TTask>::TNode *pNode = a_pTask;
        TTask *pParent = ((a_pTask->m_Tree ? a_pTask->m_Tree->GetRoot() : TNULL) == pNode->Parent())
                             ? TNULL
                             : pNode->Parent();

        if (HasParentTask(this, pParent) == TTRUE && pParent->IsDying() == TFALSE)
            bCanDelete = pParent->OnChildDying(a_pTask);

        if (bCanDelete == TTRUE) {
            if (a_pTask->Child() != TNULL)
                DeleteTaskRecurse(a_pTask->Child());

            TClass *pClass = a_pTask->GetClass();
            a_pTask->OnDestroy();
            m_TaskTree.Remove(a_pTask, TFALSE);
            delete a_pTask;

            if (HasParentTask(this, pParent) == TTRUE)
                pParent->OnChildDied(pClass, a_pTask);
        }
    }
}

void TScheduler::Unk7F295DE0()
{
}

void TScheduler::SetDebugSlowTime(TBOOL a_bSlowTime)
{
    m_MaxDeltaTime = a_bSlowTime ? 0.005f : 0.25f;
}

void TScheduler::SetDebugDeltaTimeMult(TBOOL a_bUse, TFLOAT a_fMult)
{
    m_UseDebugDeltaTimeMult = a_bUse;
    m_DebugDeltaTimeMult = a_fMult;
    TMath::Clip(m_DebugDeltaTimeMult, 0.0f, 100.0f);
}

TBOOL TScheduler::IsDebugSlowTime() const
{
    return m_MaxDeltaTime == 0.005f;
}
