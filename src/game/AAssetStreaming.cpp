// Unit 0x7F23EF68-0x7F23FA40: AAssetStreaming.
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

template <> AAssetStreaming *TSingleton<AAssetStreaming>::ms_pSingleton = TNULL;

// --- AAssetStreaming ---

AAssetStreaming::AAssetStreaming()
    : m_pCurrentJob(TNULL)
{
    m_pUnk410 = TNULL;
    m_iCancelled = 1;
    m_FileStream.Create(0x8000, 10, TThread::FLAGS_NONE);
}

AAssetStreaming::~AAssetStreaming()
{
    m_FileStream.Destroy();
    TFree(m_pUnk410);
}

void AAssetStreaming::RunJobs()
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

TBOOL AAssetStreaming::HasJobs()
{
    if (!IsListEmpty(&m_PendingJobs) || m_pCurrentJob != TNULL) {
        return TTRUE;
    }
    return TFALSE;
}

void AAssetStreaming::AddActiveJob(T2GenericDList::Node *a_pNode)
{
    ((AMainThreadJob *)a_pNode)->m_bIsFinished = TFALSE;
    PushListBack(&m_ActiveJobs, a_pNode);
}

void AAssetStreaming::AddPendingJob(T2GenericDList::Node *a_pNode)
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

// AKeyframeLibStreamJob::Process is AKeyframeLibStreamJob::Process above
// AStreamTexturesJob::Process
void AStreamTexturesJob::Process()
{
    m_oLoadStep.m_pJob = this;
    m_pTextures = 0;
    TTRBStreamJob::Process();
    AAssetStreaming::ms_pSingleton->AddActiveJob(&m_oLoadStep);
}

void AStreamTexturesStep::Process()
{
    m_pJob->m_pTextures = AMaterialLibraryManagerList::ms_pSingleton->LoadTextures(m_pJob->m_pTRB, m_pJob->m_szFileName);
}

void AStreamModelJob::Process()
{
    m_pModel = TRenderInterface::ms_pSingleton->CreateModel(m_szFileName, 0);
    m_oLoadStep.m_pJob = this;
    TTRBStreamJob::Process();
    AAssetStreaming::ms_pSingleton->AddActiveJob(&m_oLoadStep);
}

void AStreamModelStep::Process()
{
    m_pJob->m_pModel->LoadTRB(m_pJob->m_pTRB);
}

void AStreamManagedModelJob::Process()
{
    AStreamModelJob::Process();
    AAssetStreaming *pQueue = AAssetStreaming::ms_pSingleton;
    pQueue->AddActiveJob(&m_oAssignStep);
    if (m_pNextStep != TNULL)
        pQueue->AddActiveJob(m_pNextStep);
}

void AStreamManagedModelStep::Process()
{
    m_pJob->m_pModelRef->SetModel(m_pJob->m_pModel);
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
    AAssetStreaming::ms_pSingleton->m_FileStream.AddStream(&m_oStreamJob);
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
    AAssetStreaming::ms_pSingleton->m_FileStream.AddStream(&m_oStreamJob);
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

TBOOL AAssetStreaming::IsListEmpty(T2GenericDList *a_pList)
{
    return a_pList->m_oRoot.m_pNext == &a_pList->m_oRoot;
}

T2GenericDList::Node *AAssetStreaming::PopListFront(T2GenericDList *a_pList)
{
    T2GenericDList::Node *pNode = a_pList->m_oRoot.m_pNext;
    pNode->Remove();
    return pNode;
}

void AAssetStreaming::PushListBack(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode)
{
    a_pNode->InsertBefore(&a_pList->m_oRoot);
}

void AAssetStreaming::PushPendingBack(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode)
{
    a_pNode->InsertBefore(&a_pList->m_oRoot);
}

// A stand-in for a function the original linker removed: it ran a step's
// destructor directly (not through the vtable). The original writes the
// step's vtable with the others and its destructor first of the inline
// functions, so an out-of-line function used that vtable; the inlined
// destructor call does.
static void UnkStripped(ASaveLoadJob *a_pStep) TSTRIPPED;
static void UnkStripped(ASaveLoadJob *a_pStep)
{
    a_pStep->ASaveLoadJob::~ASaveLoadJob();
}
