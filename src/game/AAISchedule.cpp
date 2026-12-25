// Unit 0x7F1C01DC-0x7F1C2378 (was game/AAISchedule.cpp): AAISchedule and
// AAISchedulePure (include/game/AAISchedule.h), OpenToshi's
// Entities/AI/Schedule/AAISchedule.cpp in an older form (no path-build
// jobs; the behaviour's slots 33 and 34 start the owner's states).
#include <new>
// The original's .rodata has TRenderName.h's message after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AAISchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AAIDefaultSchedules.h"
#include "game/AAINavigator.h"
#include "game/AEnemy.h"
#include "game/AJellyFishHarvester.h"
#include "game/AMotorComponent.h"
#include "game/ANTCharEntity.h"
#include "game/APlayerEntity.h"
#include "toshi/T2GlobalAllocator.h"

extern T2GlobalAllocator g_oGlobalAllocator;

// TTRUE if the owner's state a_iState is a moving one (in
// game/AEntityComponentList.cpp).
TBOOL IsJumpState(TINT a_iState);

typedef AAISchedule::CustomInterruptMap InterruptMap;
typedef InterruptMap::Tree InterruptTree;
typedef AAISchedule::CustomInterruptList InterruptList;

// The copies of the template members are defined at the end, in the
// game's order; declaring them first keeps GCC from writing its own copies.
template <> InterruptTree::T2RedBlackTree(T2Allocator *);
template <> InterruptTree::~T2RedBlackTree();
template <> InterruptMap::T2Map(T2Allocator *);
template <> InterruptMap::~T2Map();
template <> InterruptMap::Iterator InterruptMap::Begin();
template <> InterruptMap::Iterator InterruptMap::End();
template <> void InterruptTree::DeleteNodes(InterruptTree::Iterator *, InterruptTree::Iterator *);
template <> void InterruptMap::Clear();
template <> TINT InterruptList::Size() const;
template <> AAISchedule::CustomInterrupt *InterruptList::PushBack();
template <> InterruptTree::Iterator InterruptTree::Insert(const InterruptMap::Pair &);
template <> InterruptMap::Iterator InterruptMap::Insert(const TINT &, const InterruptList &);

TClass *AAISchedule::GetClass() const { return &ms_oClass; }
TObject *AAISchedule::CreateTObject() { return new AAISchedule(); }
TObject *AAISchedule::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AAISchedule(); }
void AAISchedule::InitialiseClass() {}
void AAISchedule::DeinitialiseClass() {}
TClass AAISchedule::ms_oClass("AAISchedule", &AAISchedulePure::ms_oClass, AAISchedule::CreateTObject,
                              AAISchedule::CreateTObjectInPlace, AAISchedule::InitialiseClass,
                              AAISchedule::DeinitialiseClass, 0x10000, sizeof(AAISchedule), 4);

TDEFINE_CLASS_NORUNTIME(AAISchedulePure, ANTEntityComponent, 0x10000, 1);

// TTRUE stops every schedule's task (only this unit reads it).
TBOOL g_bPauseSchedules = TFALSE;

AAISchedule::AAISchedule()
    : m_pManager(TNULL), m_iRunning(TFALSE), m_pBehaviour(TNULL), m_pNavigator(TNULL), m_oCustomInterrupts(&g_oGlobalAllocator)
{
    m_pManager = new AAIScheduleManager();
}

AAISchedule::~AAISchedule()
{
    m_oCustomInterrupts.Clear();
    delete m_pManager;
}

void AAISchedule::UpdateTask(TINT a_iTask, TFLOAT a_fDeltaTime)
{
    switch (a_iTask) {
    case 6: {
        TBOOL bTimedOut = (m_pManager->GetTaskTimeLimit() > 0.0f) && (m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit());
        TBOOL bNear = m_pNavigator->IsNearEndGoal(0.5f);
        if (bTimedOut || bNear) {
            if (!StartTask(m_pManager->GetCurrentTask())) {
                OnTaskFailed(m_pManager->GetCurrentTask());
                return;
            }
        }
        UpdateMoveTask(a_fDeltaTime);
        break;
    }
    case 5:
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit()) {
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
            return;
        }
    case 4:
        UpdateMoveTask(a_fDeltaTime);
        break;
    case 15:
        if (m_pManager->GetTaskTimeLimit() > 0.0f && m_pManager->GetTaskTime() > m_pManager->GetTaskTimeLimit())
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        break;
    case 9:
        if ((((ANTWorldEntity *)m_pOwner)->m_ucEntityBits & 1) || ((ANTWorldEntity *)m_pOwner)->GetState() != 3)
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        break;
    case 10:
        if ((((ANTWorldEntity *)m_pOwner)->m_ucEntityBits & 1) || ((ANTWorldEntity *)m_pOwner)->GetState() != 0x81)
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        break;
    case 11:
        if ((((ANTWorldEntity *)m_pOwner)->m_ucEntityBits & 1) || ((ANTWorldEntity *)m_pOwner)->GetState() != 0xB)
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        break;
    case 12:
    case 13:
    case 14: {
        TBOOL bDone = TTRUE;
        if (m_pManager->GetTaskTimeLimit() == 0.0f || m_pManager->GetTaskTime() <= m_pManager->GetTaskTimeLimit())
            bDone = TFALSE;
        ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pOwner;
        if (!((AMotorComponent *)pOwner->m_oComponents.m_pMotor)->IsOnGround())
            bDone = TFALSE;
        if (((ANTWorldEntity *)m_pOwner)->IsA(&AEnemy::ms_oClass)) {
            ANTWorldEntity &rOwner = *(ANTWorldEntity *)m_pOwner;
            if (static_cast<AEnemy &>(rOwner).IsHitAnimationDone())
                bDone = TFALSE;
        }
        if (((ANTWorldEntity *)m_pOwner)->GetState() == 0xC)
            bDone = TFALSE;
        if (m_pManager->m_fTaskTime > 5.0f)
            bDone = TTRUE;
        if (bDone) {
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
            ((AMotorComponent *)((ANTWorldEntity *)m_pOwner)->m_oComponents.m_pMotor)->SetSteeringEnabled(1);
        }
        break;
    }
    case 0:
    case 1:
    case 2:
    case 7:
        OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        break;
    }
}

void AAISchedule::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iRunning) {
        if (!g_bPauseSchedules) {
            m_pManager->Update(a_fDeltaTime);
            UpdateTask(m_pManager->GetCurrentTask(), a_fDeltaTime);
        }
    } else if (!m_pBehaviour->CheckLure()) {
        if (((ANTWorldEntity *)m_pOwner)->IsA(&AEnemy::ms_oClass) &&
            !((ANTWorldEntity *)m_pOwner)->IsA(&AJellyFishHarvester::ms_oClass) &&
            ((ANTWorldEntity *)m_pOwner)->IsResized()) {
            StartSchedule(0);
            return;
        }
        if (((ANTWorldEntity *)m_pOwner)->IsA(&APlayerEntity::ms_oClass) &&
            ((ANTWorldEntity *)m_pOwner)->IsResized()) {
            StartSchedule(2);
            return;
        }
        m_pBehaviour->SelectSchedule();
    }
}

void AAISchedule::OnTaskFailed(TINT a_iTask)
{
    m_iRunning = TFALSE;
    m_pBehaviour->OnScheduleFinished(m_pManager->GetSchedule(), (void *)TTRUE);
    if (!m_pBehaviour->HandleTaskEnd(m_pManager->GetSchedule(), a_iTask, TTRUE))
        ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
}

void AAISchedule::OnTaskFinished(TINT a_iTask, TBOOL a_bStartNext)
{
    if (m_pManager->IsLastTask() || a_bStartNext == TTRUE) {
        if (!m_pBehaviour->HandleTaskEnd(m_pManager->GetSchedule(), a_iTask, TFALSE))
            ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
        m_iRunning = TFALSE;
        m_pBehaviour->OnScheduleFinished(m_pManager->GetSchedule(), TNULL);
        return;
    }
    m_pManager->AdvanceTask();
    if (!StartTask(m_pManager->GetCurrentTask())) {
        OnTaskFailed(m_pManager->GetCurrentTask());
        m_pBehaviour->OnScheduleFinished(m_pManager->GetSchedule(), (void *)TTRUE);
        if (!m_pBehaviour->HandleTaskEnd(m_pManager->GetSchedule(), a_iTask, TTRUE))
            ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
    }
}

TBOOL AAISchedule::StartTask(TINT a_iTask)
{
    m_pManager->m_fTaskTime = 0.0f;
    switch (a_iTask) {
    case 0: {
        AAINavigator *pNavigator = m_pNavigator;
        TVector4 vGoal = m_pBehaviour->GetWanderPosition(3.0f);
        return !pNavigator->BuildPath(vGoal, TNULL, 0.01f, TNULL);
    }
    case 1: {
        AAINavigator *pNavigator = m_pNavigator;
        TVector4 vGoal = m_pBehaviour->GetWanderPosition(3.0f);
        return !pNavigator->BuildPath(vGoal, TNULL, 0.01f, TNULL);
    }
    case 2:
    case 6: {
        const TFLOAT fMinDistance = 1.0f;
        TVector4 vGoal = m_pBehaviour->GetFollowPosition(TNULL, TNULL);
        TVector4 &rGoal = vGoal;
        const TVector4 &rOwner = ((ANTWorldEntity *)m_pOwner)->m_vTranslation;
        TFLOAT fX = vGoal.x - rOwner.x;
        TFLOAT fZ = rGoal.z - rOwner.z;
        if (fX * fX + fZ * fZ <= fMinDistance) {
            OnTaskFinished(a_iTask, TTRUE);
            return TTRUE;
        }
        TBOOL bMoving;
        if (m_pNavigator->BuildPath(rGoal, TNULL, 0.01f, TNULL)) {
            TFLOAT fDistance = 1.0f;
            rGoal = m_pBehaviour->GetFollowPosition(TNULL, &fDistance);
            bMoving = !m_pNavigator->BuildPath(rGoal, TNULL, 0.01f, TNULL);
        } else {
            bMoving = TTRUE;
        }
        if (bMoving) {
            if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask))
                ((ANTWorldEntity *)m_pOwner)->SetState(GetMoveState(), -1.0f);
        }
        return bMoving;
    }
    case 4:
    case 5:
        if ((TUINT)(m_pNavigator->GetStateUnk18() - 1) > 1U) {
            OnTaskFinished(a_iTask, TFALSE);
            return TTRUE;
        }
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask))
            ((ANTWorldEntity *)m_pOwner)->SetState(GetMoveState(), -1.0f);
        return TTRUE;
    case 15:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xF))
            ((ANTWorldEntity *)m_pOwner)->SetState(2, -1.0f);
    case 7:
        m_pNavigator->Stop(TTRUE);
        return TTRUE;
    case 9:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 9))
            ((ANTWorldEntity *)m_pOwner)->SetState(3, -1.0f);
        return TTRUE;
    case 10:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xA))
            ((ANTWorldEntity *)m_pOwner)->SetState(0x81, -1.0f);
        return TTRUE;
    case 11:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask))
            ((ANTWorldEntity *)m_pOwner)->SetState(0xB, -1.0f);
        return TTRUE;
    case 12:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xC))
            ((ANTWorldEntity *)m_pOwner)->SetState(0xC, -1.0f);
        return TTRUE;
    case 13:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), a_iTask))
            ((ANTWorldEntity *)m_pOwner)->SetState(0xD, -1.0f);
        return TTRUE;
    case 14:
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), 0xE))
            ((ANTWorldEntity *)m_pOwner)->SetState(0xD, -1.0f);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AAISchedule::StartSchedule(TINT a_iSchedule)
{
    if (m_iRunning && !CanScheduleInterrupt(a_iSchedule))
        return TFALSE;
    const AAITask **pTasks = (const AAITask **)GetScheduleData(a_iSchedule);
    m_pManager->SetScheduleList(pTasks, a_iSchedule);
    m_iRunning = TTRUE;
    m_pBehaviour->OnScheduleStarted(a_iSchedule);
    if (!StartTask(m_pManager->GetCurrentTask())) {
        m_pBehaviour->OnScheduleFinished(m_pManager->GetSchedule(), (void *)TTRUE);
        m_iRunning = TFALSE;
    }
    return m_iRunning;
}

TBOOL AAISchedule::CanScheduleInterrupt(TINT a_iUnk)
{
    if (!m_iRunning)
        return TTRUE;

    const TINT *pRecord = m_pManager->GetRecord();
    for (TINT i = 0; i < pRecord[4]; i++) {
        if (((const TINT *)pRecord[3])[i] == a_iUnk)
            return TTRUE;
    }

    CustomInterruptMap::Iterator it = m_oCustomInterrupts.Find(m_pManager->GetSchedule());
    if (it != m_oCustomInterrupts.End()) {
        CustomInterruptList &rList = it->m_Second;
        for (TINT j = 0; j < rList.Size(); j++) {
            CustomInterrupt &rInterrupt = rList.m_aItems[j];
            for (TINT k = 0; k < rInterrupt.m_iNumSchedules; k++) {
                if (rInterrupt.m_pSchedules[k] == a_iUnk)
                    return TTRUE;
            }
        }
    }
    return TFALSE;
}

void AAISchedule::AppendCustomInterruptToSchedule(TINT a_eSchedule, const TINT *a_pSchedules, TINT a_iNumSchedules)
{
    CustomInterruptMap::Iterator it = m_oCustomInterrupts.Find(a_eSchedule);
    CustomInterrupt *pInterrupt;
    if (it != m_oCustomInterrupts.End()) {
        pInterrupt = it->m_Second.PushBack();
    } else {
        CustomInterruptList oList;
        oList.m_iNumElements = 0;
        pInterrupt = m_oCustomInterrupts.Insert(a_eSchedule, oList)->m_Second.PushBack();
    }
    pInterrupt->m_pSchedules = a_pSchedules;
    pInterrupt->m_iNumSchedules = a_iNumSchedules;
}

void AAISchedule::ResetComponent()
{
    m_pBehaviour = ((ANTWorldEntity *)m_pOwner)->FindComponent<AAIBehaviour>();
    m_pNavigator = ((ANTWorldEntity *)m_pOwner)->FindComponent<AAINavigator>();
    m_iRunning = TFALSE;
    m_pManager->Reset();
}

void AAISchedule::UpdateMoveTask(TFLOAT a_fDeltaTime)
{
    AAINavigator *pNavigator = m_pNavigator;
    TINT iState = pNavigator->GetStateUnk18();
    if ((TUINT)(iState - 1) > 1U) {
        if (pNavigator->GetResult() != AAINavigator::RESULT_Reached)
            OnTaskFailed(m_pManager->GetCurrentTask());
        else
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        m_pNavigator->Stop(TTRUE);
        return;
    }
    if (iState == 2) {
        TINT iResult = pNavigator->GetResult();
        pNavigator->Stop(TTRUE);
        if (iResult != AAINavigator::RESULT_Reached)
            OnTaskFailed(m_pManager->GetCurrentTask());
        else
            OnTaskFinished(m_pManager->GetCurrentTask(), TFALSE);
        return;
    }

    TINT iMoveState = GetMoveState();
    TBOOL bWasMoving = IsJumpState(iMoveState);
    TBOOL bStarted = TFALSE;
    if (bWasMoving)
        bStarted = IsJumpState(((ANTWorldEntity *)m_pOwner)->GetState()) == TFALSE;
    TBOOL bStopped = TFALSE;
    if (!bWasMoving)
        bStopped = IsJumpState(((ANTWorldEntity *)m_pOwner)->GetState()) == TTRUE;
    if (bStarted || bStopped) {
        if (!m_pBehaviour->HandleTaskStart(m_pManager->GetSchedule(), m_pManager->GetCurrentTask()))
            ((ANTWorldEntity *)m_pOwner)->SetState(iMoveState, -1.0f);
    }
}

TINT AAISchedule::GetMoveState()
{
    switch (m_pNavigator->GetMoveType()) {
    case 0:
        break;
    case 1:
        if (((ANTWorldEntity *)m_pOwner)->m_oEntityFlags.IsSet(2) == TTRUE)
            return 0x14;
        return 1;
    }
    return 1;
}

void *AAISchedule::GetScheduleData(TINT a_iSchedule)
{
    return g_oDefaultSchedules.Get(a_iSchedule);
}

template <> InterruptTree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> InterruptTree::~T2RedBlackTree()
{
}

template <> InterruptMap::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <> InterruptMap::~T2Map()
{
}

template <> InterruptMap::Iterator InterruptMap::Begin()
{
    return Tree::Begin();
}

template <> InterruptMap::Iterator InterruptMap::End()
{
    return Tree::End();
}

template <> void InterruptTree::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.m_pNode;
        ++it;
        Delete(pNode);
    }
}

template <> void InterruptMap::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    DeleteNodes(&it, &end);
}

template <> TINT InterruptList::Size() const
{
    return m_iNumElements;
}

template <> AAISchedule::CustomInterrupt *InterruptList::PushBack()
{
    return &m_aItems[m_iNumElements++];
}

template <> InterruptTree::Iterator InterruptTree::Insert(const InterruptMap::Pair &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = static_cast<Node *>(InterruptMap::Pair::Compare(pCurrent->m_Value, a_rValue) > 0 ? pCurrent->m_pLeft : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || InterruptMap::Pair::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <> InterruptMap::Iterator InterruptMap::Insert(const TINT &a_rKey, const InterruptList &a_rValue)
{
    return Tree::Insert(Pair(a_rKey, a_rValue));
}
