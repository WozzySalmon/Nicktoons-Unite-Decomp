// Unit 0x7F1C01DC-0x7F1C2378 (was game/Unk7F1C01DC.cpp): AAISchedule and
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

extern T2GlobalAllocator lbl_80197624;

// TTRUE if the owner's state a_iState is a moving one (in
// game/Unk7F074AB4.cpp).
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
TBOOL g_bUnk80195D04 __asm__("lbl_80195D04") = TFALSE;

AAISchedule::AAISchedule()
    : m_pUnk18(TNULL), m_iUnk1C(TFALSE), m_pUnk20(TNULL), m_pUnk24(TNULL), m_oCustomInterrupts(&lbl_80197624)
{
    m_pUnk18 = new AAIScheduleManager();
}

AAISchedule::~AAISchedule()
{
    m_oCustomInterrupts.Clear();
    delete m_pUnk18;
}

void AAISchedule::UpdateTask(TINT a_iUnk, TFLOAT a_fDeltaTime)
{
    switch (a_iUnk) {
    case 6: {
        TBOOL bTimedOut = (m_pUnk18->GetTaskTimeLimit() > 0.0f) && (m_pUnk18->GetTaskTime() > m_pUnk18->GetTaskTimeLimit());
        TBOOL bNear = m_pUnk24->IsNearEndGoal(0.5f);
        if (bTimedOut || bNear) {
            if (!StartTask(m_pUnk18->GetCurrentTask())) {
                OnTaskFailed(m_pUnk18->GetCurrentTask());
                return;
            }
        }
        UpdateMoveTask(a_fDeltaTime);
        break;
    }
    case 5:
        if (m_pUnk18->GetTaskTimeLimit() > 0.0f && m_pUnk18->GetTaskTime() > m_pUnk18->GetTaskTimeLimit()) {
            OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
            return;
        }
    case 4:
        UpdateMoveTask(a_fDeltaTime);
        break;
    case 15:
        if (m_pUnk18->GetTaskTimeLimit() > 0.0f && m_pUnk18->GetTaskTime() > m_pUnk18->GetTaskTimeLimit())
            OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
        break;
    case 9:
        if ((((ANTWorldEntity *)m_pUnk0C)->m_ucUnkB8 & 1) || ((ANTWorldEntity *)m_pUnk0C)->GetState() != 3)
            OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
        break;
    case 10:
        if ((((ANTWorldEntity *)m_pUnk0C)->m_ucUnkB8 & 1) || ((ANTWorldEntity *)m_pUnk0C)->GetState() != 0x81)
            OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
        break;
    case 11:
        if ((((ANTWorldEntity *)m_pUnk0C)->m_ucUnkB8 & 1) || ((ANTWorldEntity *)m_pUnk0C)->GetState() != 0xB)
            OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
        break;
    case 12:
    case 13:
    case 14: {
        TBOOL bDone = TTRUE;
        if (m_pUnk18->GetTaskTimeLimit() == 0.0f || m_pUnk18->GetTaskTime() <= m_pUnk18->GetTaskTimeLimit())
            bDone = TFALSE;
        ANTWorldEntity *pOwner = (ANTWorldEntity *)m_pUnk0C;
        if (!((AMotorComponent *)pOwner->m_oComponents.m_pMotor)->IsOnGround())
            bDone = TFALSE;
        if (((ANTWorldEntity *)m_pUnk0C)->IsA(&AEnemy::ms_oClass)) {
            ANTWorldEntity &rOwner = *(ANTWorldEntity *)m_pUnk0C;
            if (static_cast<AEnemy &>(rOwner).IsHitAnimationDone())
                bDone = TFALSE;
        }
        if (((ANTWorldEntity *)m_pUnk0C)->GetState() == 0xC)
            bDone = TFALSE;
        if (m_pUnk18->m_fUnkC > 5.0f)
            bDone = TTRUE;
        if (bDone) {
            OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
            ((AMotorComponent *)((ANTWorldEntity *)m_pUnk0C)->m_oComponents.m_pMotor)->SetSteeringEnabled(1);
        }
        break;
    }
    case 0:
    case 1:
    case 2:
    case 7:
        OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
        break;
    }
}

void AAISchedule::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iUnk1C) {
        if (!g_bUnk80195D04) {
            m_pUnk18->Update(a_fDeltaTime);
            UpdateTask(m_pUnk18->GetCurrentTask(), a_fDeltaTime);
        }
    } else if (!m_pUnk20->CheckLure()) {
        if (((ANTWorldEntity *)m_pUnk0C)->IsA(&AEnemy::ms_oClass) &&
            !((ANTWorldEntity *)m_pUnk0C)->IsA(&AJellyFishHarvester::ms_oClass) &&
            ((ANTWorldEntity *)m_pUnk0C)->IsResized()) {
            StartSchedule(0);
            return;
        }
        if (((ANTWorldEntity *)m_pUnk0C)->IsA(&APlayerEntity::ms_oClass) &&
            ((ANTWorldEntity *)m_pUnk0C)->IsResized()) {
            StartSchedule(2);
            return;
        }
        m_pUnk20->SelectSchedule();
    }
}

void AAISchedule::OnTaskFailed(TINT a_iUnk)
{
    m_iUnk1C = TFALSE;
    m_pUnk20->OnScheduleFinished(m_pUnk18->GetSchedule(), (void *)TTRUE);
    if (!m_pUnk20->HandleTaskEnd(m_pUnk18->GetSchedule(), a_iUnk, TTRUE))
        ((ANTWorldEntity *)m_pUnk0C)->SetState(2, -1.0f);
}

void AAISchedule::OnTaskFinished(TINT a_iUnk, TBOOL a_bUnk)
{
    if (m_pUnk18->IsLastTask() || a_bUnk == TTRUE) {
        if (!m_pUnk20->HandleTaskEnd(m_pUnk18->GetSchedule(), a_iUnk, TFALSE))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(2, -1.0f);
        m_iUnk1C = TFALSE;
        m_pUnk20->OnScheduleFinished(m_pUnk18->GetSchedule(), TNULL);
        return;
    }
    m_pUnk18->AdvanceTask();
    if (!StartTask(m_pUnk18->GetCurrentTask())) {
        OnTaskFailed(m_pUnk18->GetCurrentTask());
        m_pUnk20->OnScheduleFinished(m_pUnk18->GetSchedule(), (void *)TTRUE);
        if (!m_pUnk20->HandleTaskEnd(m_pUnk18->GetSchedule(), a_iUnk, TTRUE))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(2, -1.0f);
    }
}

TBOOL AAISchedule::StartTask(TINT a_iUnk)
{
    m_pUnk18->m_fUnkC = 0.0f;
    switch (a_iUnk) {
    case 0: {
        AAINavigator *pNavigator = m_pUnk24;
        TVector4 vGoal = m_pUnk20->GetWanderPosition(3.0f);
        return !pNavigator->BuildPath(vGoal, TNULL, 0.01f, TNULL);
    }
    case 1: {
        AAINavigator *pNavigator = m_pUnk24;
        TVector4 vGoal = m_pUnk20->GetWanderPosition(3.0f);
        return !pNavigator->BuildPath(vGoal, TNULL, 0.01f, TNULL);
    }
    case 2:
    case 6: {
        const TFLOAT fMinDistance = 1.0f;
        TVector4 vGoal = m_pUnk20->GetFollowPosition(TNULL, TNULL);
        TVector4 &rGoal = vGoal;
        const TVector4 &rOwner = ((ANTWorldEntity *)m_pUnk0C)->m_vTranslation;
        TFLOAT fX = vGoal.x - rOwner.x;
        TFLOAT fZ = rGoal.z - rOwner.z;
        if (fX * fX + fZ * fZ <= fMinDistance) {
            OnTaskFinished(a_iUnk, TTRUE);
            return TTRUE;
        }
        TBOOL bMoving;
        if (m_pUnk24->BuildPath(rGoal, TNULL, 0.01f, TNULL)) {
            TFLOAT fDistance = 1.0f;
            rGoal = m_pUnk20->GetFollowPosition(TNULL, &fDistance);
            bMoving = !m_pUnk24->BuildPath(rGoal, TNULL, 0.01f, TNULL);
        } else {
            bMoving = TTRUE;
        }
        if (bMoving) {
            if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), a_iUnk))
                ((ANTWorldEntity *)m_pUnk0C)->SetState(GetMoveState(), -1.0f);
        }
        return bMoving;
    }
    case 4:
    case 5:
        if ((TUINT)(m_pUnk24->GetStateUnk18() - 1) > 1U) {
            OnTaskFinished(a_iUnk, TFALSE);
            return TTRUE;
        }
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), a_iUnk))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(GetMoveState(), -1.0f);
        return TTRUE;
    case 15:
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 0xF))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(2, -1.0f);
    case 7:
        m_pUnk24->Stop(TTRUE);
        return TTRUE;
    case 9:
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 9))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(3, -1.0f);
        return TTRUE;
    case 10:
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 0xA))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(0x81, -1.0f);
        return TTRUE;
    case 11:
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), a_iUnk))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(0xB, -1.0f);
        return TTRUE;
    case 12:
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 0xC))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(0xC, -1.0f);
        return TTRUE;
    case 13:
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), a_iUnk))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(0xD, -1.0f);
        return TTRUE;
    case 14:
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), 0xE))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(0xD, -1.0f);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AAISchedule::StartSchedule(TINT a_iUnk)
{
    if (m_iUnk1C && !CanScheduleInterrupt(a_iUnk))
        return TFALSE;
    const TUnk7F1C2378Pair **pTasks = (const TUnk7F1C2378Pair **)GetScheduleData(a_iUnk);
    m_pUnk18->SetScheduleList(pTasks, a_iUnk);
    m_iUnk1C = TTRUE;
    m_pUnk20->OnScheduleStarted(a_iUnk);
    if (!StartTask(m_pUnk18->GetCurrentTask())) {
        m_pUnk20->OnScheduleFinished(m_pUnk18->GetSchedule(), (void *)TTRUE);
        m_iUnk1C = TFALSE;
    }
    return m_iUnk1C;
}

TBOOL AAISchedule::CanScheduleInterrupt(TINT a_iUnk)
{
    if (!m_iUnk1C)
        return TTRUE;

    const TINT *pRecord = m_pUnk18->GetRecord();
    for (TINT i = 0; i < pRecord[4]; i++) {
        if (((const TINT *)pRecord[3])[i] == a_iUnk)
            return TTRUE;
    }

    CustomInterruptMap::Iterator it = m_oCustomInterrupts.Find(m_pUnk18->GetSchedule());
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
    m_pUnk20 = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAIBehaviour>();
    m_pUnk24 = ((ANTWorldEntity *)m_pUnk0C)->FindComponent<AAINavigator>();
    m_iUnk1C = TFALSE;
    m_pUnk18->Reset();
}

void AAISchedule::UpdateMoveTask(TFLOAT a_fDeltaTime)
{
    AAINavigator *pNavigator = m_pUnk24;
    TINT iState = pNavigator->GetStateUnk18();
    if ((TUINT)(iState - 1) > 1U) {
        if (pNavigator->GetResult() != AAINavigator::RESULT_Reached)
            OnTaskFailed(m_pUnk18->GetCurrentTask());
        else
            OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
        m_pUnk24->Stop(TTRUE);
        return;
    }
    if (iState == 2) {
        TINT iResult = pNavigator->GetResult();
        pNavigator->Stop(TTRUE);
        if (iResult != AAINavigator::RESULT_Reached)
            OnTaskFailed(m_pUnk18->GetCurrentTask());
        else
            OnTaskFinished(m_pUnk18->GetCurrentTask(), TFALSE);
        return;
    }

    TINT iMoveState = GetMoveState();
    TBOOL bWasMoving = IsJumpState(iMoveState);
    TBOOL bStarted = TFALSE;
    if (bWasMoving)
        bStarted = IsJumpState(((ANTWorldEntity *)m_pUnk0C)->GetState()) == TFALSE;
    TBOOL bStopped = TFALSE;
    if (!bWasMoving)
        bStopped = IsJumpState(((ANTWorldEntity *)m_pUnk0C)->GetState()) == TTRUE;
    if (bStarted || bStopped) {
        if (!m_pUnk20->HandleTaskStart(m_pUnk18->GetSchedule(), m_pUnk18->GetCurrentTask()))
            ((ANTWorldEntity *)m_pUnk0C)->SetState(iMoveState, -1.0f);
    }
}

TINT AAISchedule::GetMoveState()
{
    switch (m_pUnk24->GetMoveType()) {
    case 0:
        break;
    case 1:
        if (((ANTWorldEntity *)m_pUnk0C)->m_oUnk84.IsSet(2) == TTRUE)
            return 0x14;
        return 1;
    }
    return 1;
}

void *AAISchedule::GetScheduleData(TINT a_iUnk)
{
    return lbl_8012CD70.Get(a_iUnk);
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
