// Unit 0x7F23EF68-0x7F23FA40: TUnk80195F10.
#include <new>
#include "toshi/TSkeleton.h"
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/SaveLoad.h"
#include "game/ASaveLoadJobs.h"
#include "game/ALoadingScreenState.h"
#include "game/AMaterialLibraryManagerList.h"
#include "game/AMusicManager.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TModel.h"

// --- TUnk80195F10 ---

TUnk80195F10::TUnk80195F10()
    : m_pCurrentJob(TNULL)
{
    m_pUnk410 = TNULL;
    m_iUnk414 = 1;
    m_FileStream.Create(0x8000, 10, TThread::FLAGS_NONE);
}

TUnk80195F10::~TUnk80195F10()
{
    m_FileStream.Destroy();
    TFree(m_pUnk410);
}

void TUnk80195F10::RunJobs()
{
    if (m_pCurrentJob != TNULL) {
        TBOOL bDone = m_pCurrentJob->RunJob();
        if (bDone == 1) {
            m_pCurrentJob->m_bIsFinished = bDone;
            m_pCurrentJob = TNULL;
            if (IsListEmpty(&m_PendingJobs)) {
                AMusicManager::ms_pSingleton->HoldCommands(0);
                AMusicManager::ms_pSingleton->SetPausedOverTime(0, 1.0f);
            }
        }
    }
    else {
        if (!IsListEmpty(&m_PendingJobs)) {
            m_pCurrentJob = (AMainThreadJob *)PopListFront(&m_PendingJobs);
            m_pCurrentJob->BeginJob();
        }
    }
}

TBOOL TUnk80195F10::HasJobs()
{
    if (!IsListEmpty(&m_PendingJobs) || m_pCurrentJob != TNULL) {
        return TTRUE;
    }
    return TFALSE;
}

void TUnk80195F10::AddActiveJob(T2GenericDList::Node *a_pNode)
{
    ((AMainThreadJob *)a_pNode)->m_bIsFinished = TFALSE;
    PushListBack(&m_ActiveJobs, a_pNode);
}

void TUnk80195F10::AddPendingJob(T2GenericDList::Node *a_pNode)
{
    if (!HasJobs()) {
        AMusicManager::ms_pSingleton->SetPausedOverTime(1, 1.0f);
        AMusicManager::ms_pSingleton->HoldCommands(1);
    }
    ((AMainThreadJob *)a_pNode)->m_bIsFinished = TFALSE;
    PushPendingBack(&m_PendingJobs, a_pNode);
}

// --- AKeyframeLibStreamJob ---

void AKeyframeLibStreamJob::Process()
{
    m_pLibrary = TNULL;
    m_pLibrary = TRenderInterface::GetSingleton()->m_oKeyframeLibraryManager.LoadLibrary(m_szName);
    m_szName[0] = '\0';
}

// --- TUnk7F23F* destructors and Process methods ---

// fn_7F23F208 is AKeyframeLibStreamJob::Process above
// fn_7F23F250
void TUnk7F23F250::Process()
{
    m_oStep54.m_pJob = this;
    m_unk50 = 0;
    TTRBStreamJob::Process();
    TUnk80195F10::ms_pSingleton->AddActiveJob(&m_oStep54);
}

// fn_7F23F294
void TUnk7F23F294::Process()
{
    m_pJob->m_unk50 = AMaterialLibraryManagerList::ms_pSingleton->LoadTextures(m_pJob->m_pTRB, m_pJob->m_szFileName);
}

// fn_7F23F2D8
void TUnk7F23F2D8::Process()
{
    m_pModel50 = TRenderInterface::ms_pSingleton->CreateModel(m_szFileName, 0);
    m_oStep54.m_pJob = this;
    TTRBStreamJob::Process();
    TUnk80195F10::ms_pSingleton->AddActiveJob(&m_oStep54);
}

// fn_7F23F340
void TUnk7F23F340::Process()
{
    m_pJob->m_pModel50->LoadTRB(m_pJob->m_pTRB);
}

// fn_7F23F36C
void TUnk7F23F36C::Process()
{
    TUnk7F23F2D8::Process();
    TUnk80195F10 *pQueue = TUnk80195F10::ms_pSingleton;
    pQueue->AddActiveJob(&m_oStep6C);
    if (m_pUnk80 != TNULL)
        pQueue->AddActiveJob(m_pUnk80);
}

// fn_7F23F3BC
void TUnk7F23F3BC::Process()
{
    m_pJob->m_pModelRef68->SetModel(m_pJob->m_pModel50);
    m_pJob->m_bIsProcessed = TTRUE;
}

// --- AModelLoaderJob ---

AModelLoaderJob::AModelLoaderJob()
    : m_pModelRef(TNULL), m_pTRB(TNULL), m_pModel(TNULL)
{
}

AModelLoaderJob::~AModelLoaderJob()
{
}

void AModelLoaderJob::InitJob(TManagedModel *a_pModelRef, TTRB *a_pTRB, const TCHAR *a_szFileName)
{
    m_pModelRef = a_pModelRef;
    m_pTRB = a_pTRB;
    m_FileName = a_szFileName;
    m_pModel = TNULL;
}

void AModelLoaderJob::BeginJob()
{
    m_pModel = TRenderInterface::ms_pSingleton->CreateModel(m_FileName, 0);
    m_oStreamJob.Init(m_pTRB, m_FileName.m_pBuffer);
    TUnk80195F10::ms_pSingleton->m_FileStream.AddStream(&m_oStreamJob);
}

TBOOL AModelLoaderJob::RunJob()
{
    TTRBStreamJob *pJob = &m_oStreamJob;
    if (pJob->m_bIsProcessed) {
        m_pModel->LoadTRB(pJob->m_pTRB);
        m_pModelRef->SetModel(m_pModel);
        return TTRUE;
    }
    return TFALSE;
}

// --- AMatLibLoaderJob ---

AMatLibLoaderJob::AMatLibLoaderJob()
{
    m_pTRB = TNULL;
    m_pMatLib = TNULL;
}

AMatLibLoaderJob::~AMatLibLoaderJob()
{
}

void AMatLibLoaderJob::BeginJob()
{
    m_oStreamJob.Init(m_pTRB, m_FileName.m_pBuffer);
    TUnk80195F10::ms_pSingleton->m_FileStream.AddStream(&m_oStreamJob);
}

TBOOL AMatLibLoaderJob::RunJob()
{
    TTRBStreamJob *pJob = &m_oStreamJob;
    if (pJob->m_bIsProcessed) {
        m_pMatLib = ATextureLibraryManager::ms_pSingleton->RegisterLibrary(pJob->m_pTRB);
        return TTRUE;
    }
    return TFALSE;
}

void AMatLibLoaderJob::InitJob(const TCHAR *a_szFileName, TTRB *a_pTRB)
{
    m_FileName = a_szFileName;
    m_pTRB = a_pTRB;
    m_pMatLib = TNULL;
}

TBOOL TUnk80195F10::IsListEmpty(T2GenericDList *a_pList)
{
    return a_pList->m_oRoot.m_pNext == &a_pList->m_oRoot;
}

T2GenericDList::Node *TUnk80195F10::PopListFront(T2GenericDList *a_pList)
{
    T2GenericDList::Node *pNode = a_pList->m_oRoot.m_pNext;
    pNode->Remove();
    return pNode;
}

void TUnk80195F10::PushListBack(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode)
{
    a_pNode->InsertBefore(&a_pList->m_oRoot);
}

void TUnk80195F10::PushPendingBack(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode)
{
    a_pNode->InsertBefore(&a_pList->m_oRoot);
}

// A stand-in for a function the original linker removed: it ran a step's
// destructor directly (not through the vtable). The original writes the
// step's vtable with the others and its destructor first of the inline
// functions, so an out-of-line function used that vtable; the inlined
// destructor call does.
static void UnkStripped(TUnk7F23F844 *a_pStep) TSTRIPPED;
static void UnkStripped(TUnk7F23F844 *a_pStep)
{
    a_pStep->TUnk7F23F844::~TUnk7F23F844();
}
