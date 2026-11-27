// Unit 0x7F2965EC-0x7F296B00 (split from game/Unk7F295128.cpp): the
// scheduler's task, as in OpenBarnyard.

#include <new>
#include "toshi/TTask.h"
#include "toshi/TMemory.h"

TDEFINE_CLASS_NORUNTIME(TTask, TObject, 0x10000, 1);

TTask::TTask()
{
    m_State = 0;
}

TTask::~TTask()
{
}

TBOOL TTask::Create()
{
    if (!IsCreated()) {
        if (!OnCreate()) {
            OnDestroy();
            m_Tree->Remove(this, TFALSE);
            delete this;
            return TFALSE;
        }
        m_State |= State_Created;
        Activate(TTRUE);
    }
    return TTRUE;
}

TBOOL TTask::CreateFailed()
{
    if (!IsCreated()) {
        m_Tree->Remove(this, TFALSE);
        delete this;
    }
    return TFALSE;
}

void TTask::Activate(TBOOL a_bActivate)
{
    TUINT32 uiOldState = m_State;
    m_State &= ~State_Active;
    TUINT32 uiState = m_State;
    if (a_bActivate == TTRUE)
        uiState |= State_Active;
    m_State = uiState;
    if (uiOldState != uiState) {
        if (a_bActivate == TTRUE)
            OnActivate();
        else
            OnDeactivate();
    }
}

TBOOL TTask::Reset()
{
    TTask *pNode = Child();
    TTask *pFirst = pNode;
    TBOOL bResult = TTRUE;
    while (pNode != TNULL) {
        bResult = (bResult != TFALSE) & (pNode->Reset() != TFALSE);
        pNode = pNode->Next();
        if (pNode == pFirst)
            break;
    }
    return bResult;
}

TBOOL TTask::IsCreated() const
{
    return (m_State & State_Created) ? TTRUE : TFALSE;
}

TBOOL TTask::IsActive() const
{
    return (m_State >> 1) & 1;
}

TBOOL TTask::IsDying() const
{
    return (m_State >> 2) & 1;
}

TBOOL TTask::OnCreate()
{
    return TTRUE;
}

TBOOL TTask::OnUpdate(TFLOAT a_fDeltaTime)
{
    return TTRUE;
}

void TTask::OnPreDestroy()
{
}

void TTask::OnDestroy()
{
}

TBOOL TTask::OnChildDying(TTask *a_pChild)
{
    return TTRUE;
}

void TTask::OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask)
{
}

void TTask::OnActivate()
{
}

void TTask::OnDeactivate()
{
}
