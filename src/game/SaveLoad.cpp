// Unit 0x7F23EF68-0x7F240B04 (was game/Unk7F23EF68.cpp): SaveLoad
// (include/game/SaveLoad.h), the save/load jobs (include/game/ASaveLoadJobs.h),
// the file-stream job runner (TUnk80195F10, in include/game/ALoadingScreenState.h)
// and the save data / options (TUnk7F240314, TUnk7F2402AC, in
// include/game/AApplication.h).

#include <new>
#include "game/SaveLoad.h"
#include "game/TUnk801956BC.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F23FA40.h"
#include "game/ASaveLoadJobs.h"
#include "game/AApplication.h"
#include "game/AKeyFrameLibraryManager.h"
#include "game/ALoadingScreenState.h"
#include "toshi/TUtil.h"
#include "game/ASoundManager.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F060BF0.h"
#include "game/TUnk80195710.h"
#include "game/TUnk8019599C.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/TStringManager.h"
#include "toshi/TFile.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TTRB.h"
#include "toshi/TSkeleton.h"
#include "toshi/TModel.h"
#include "game/TLevelEntry.h"

extern const TCHAR *lbl_80195F18 __asm__("lbl_80195F18");


TDEFINE_CLASS_NORUNTIME(SaveLoad, ANTGameState, 0x10000, 1);

// --- TUnk80195F10 ---

TUnk80195F10::TUnk80195F10()
{
    ms_pSingleton = this;
    m_ActiveJobs.m_oRoot.m_pNext = &m_ActiveJobs.m_oRoot;
    m_ActiveJobs.m_oRoot.m_pPrev = &m_ActiveJobs.m_oRoot;
    m_PendingJobs.m_oRoot.m_pNext = &m_PendingJobs.m_oRoot;
    m_PendingJobs.m_oRoot.m_pPrev = &m_PendingJobs.m_oRoot;
    m_pCurrentJob = TNULL;
    m_pUnk410 = TNULL;
    m_iUnk414 = 1;
    m_FileStream.Create(0x8000, 10, TThread::FLAGS_NONE);
}

TUnk80195F10::~TUnk80195F10()
{
    m_FileStream.Destroy();
    TFree(m_pUnk410);
    ms_pSingleton = TNULL;
}

void TUnk80195F10::Unk7F23F04C()
{
    if (m_pCurrentJob != TNULL) {
        TBOOL bDone = m_pCurrentJob->RunJob();
        if (bDone == 1) {
            m_pCurrentJob->m_bIsFinished = bDone;
            m_pCurrentJob = TNULL;
            if (Unk7F23F7A4(&m_PendingJobs)) {
                TUnk80195710::ms_pSingleton->Unk7F03A078(0);
                TUnk80195710::ms_pSingleton->Unk7F03A324(0, 1.0f);
            }
        }
    }
    else {
        if (!Unk7F23F7A4(&m_PendingJobs)) {
            m_pCurrentJob = (AMainThreadJob *)Unk7F23F7B8(&m_PendingJobs);
            m_pCurrentJob->BeginJob();
        }
    }
}

TBOOL TUnk80195F10::Unk7F23F120()
{
    if (!Unk7F23F7A4(&m_PendingJobs) || m_pCurrentJob != TNULL) {
        return TTRUE;
    }
    return TFALSE;
}

void TUnk80195F10::Unk7F23F170(T2GenericDList::Node *a_pNode)
{
    ((AMainThreadJob *)a_pNode)->m_bIsFinished = TFALSE;
    Unk7F23F7EC(&m_ActiveJobs, a_pNode);
}

void TUnk80195F10::Unk7F23F19C(T2GenericDList::Node *a_pNode)
{
    if (!Unk7F23F120()) {
        TUnk80195710::ms_pSingleton->Unk7F03A324(1, 1.0f);
        TUnk80195710::ms_pSingleton->Unk7F03A078(1);
    }
    ((AMainThreadJob *)a_pNode)->m_bIsFinished = TFALSE;
    Unk7F23F818(&m_PendingJobs, a_pNode);
}

TBOOL TUnk80195F10::Unk7F23F7A4(T2GenericDList *a_pList)
{
    return a_pList->m_oRoot.m_pNext == &a_pList->m_oRoot;
}

T2GenericDList::Node *TUnk80195F10::Unk7F23F7B8(T2GenericDList *a_pList)
{
    T2GenericDList::Node *pNode = a_pList->m_oRoot.m_pNext;
    pNode->Remove();
    return pNode;
}

void TUnk80195F10::Unk7F23F7EC(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode)
{
    a_pNode->InsertBefore(&a_pList->m_oRoot);
}

void TUnk80195F10::Unk7F23F818(T2GenericDList *a_pList, T2GenericDList::Node *a_pNode)
{
    a_pNode->InsertBefore(&a_pList->m_oRoot);
}

// --- AKeyframeLibStreamJob ---

void AKeyframeLibStreamJob::Process()
{
    m_pLibrary = TNULL;
    m_pLibrary = TRenderInterface::GetSingleton()->m_oKeyframeLibraryManager.LoadLibrary(m_szName);
    m_szName[0] = '\0';
}

AKeyframeLibStreamJob::~AKeyframeLibStreamJob()
{
}

// --- AMainThreadJob ---

AMainThreadJob::~AMainThreadJob()
{
}

// --- AModelLoaderJob ---

AModelLoaderJob::AModelLoaderJob()
{
    m_oStreamJob.m_pSemaphore = TNULL;
    m_pModelRef = TNULL;
    m_pModel = TNULL;
    m_bCanBeCanceled = TFALSE;
}

AModelLoaderJob::~AModelLoaderJob()
{
}

void AModelLoaderJob::InitJob(TManagedModel *a_pModelRef, TTRB *a_pTRB, const TCHAR *a_szFileName)
{
    m_pModelRef = a_pModelRef;
    m_pModel = a_pTRB ? (TModel *)a_pTRB : TNULL;
    m_FileName = a_szFileName;
    m_bCanBeCanceled = TFALSE;
}

void AModelLoaderJob::BeginJob()
{
    m_pModel = (TModel *)TRenderInterface::ms_pSingleton->CreateResource(TNULL, m_FileName, TNULL);
    m_oStreamJob.Init((TTRB *)m_pModel, m_FileName);
    TUnk80195F10::ms_pSingleton->m_FileStream.AddStream(&m_oStreamJob);
}

TBOOL AModelLoaderJob::RunJob()
{
    if (m_oStreamJob.m_bIsProcessed == 0) {
        return TFALSE;
    }
    ((TModel *)m_pModel)->LoadTRB((TTRB *)m_pModel);
    m_pModelRef->SetModel((TModel *)m_pModel);
    return TTRUE;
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

void AMatLibLoaderJob::InitJob(const TCHAR *a_szFileName, TTRB *a_pTRB)
{
    m_FileName = a_szFileName;
    m_pTRB = a_pTRB;
    m_pMatLib = TNULL;
}

void AMatLibLoaderJob::BeginJob()
{
    m_oStreamJob.Init(m_pTRB, m_FileName);
    TUnk80195F10::ms_pSingleton->m_FileStream.AddStream(&m_oStreamJob);
}

TBOOL AMatLibLoaderJob::RunJob()
{
    if (m_oStreamJob.m_bIsProcessed == 0) {
        return TFALSE;
    }
    m_pMatLib = TUnk7F05A498::ms_pSingleton->Unk7F05A644(m_pTRB);
    return TTRUE;
}


// --- TUnk7F23F* destructors and Process methods ---

// fn_7F23F208 is AKeyframeLibStreamJob::Process above
// fn_7F23F250
void TUnk7F23F250::Process()
{
    m_pSelf64 = this;
    m_unk50 = 0;
    TTRBStreamJob::Process();
    TUnk80195F10::ms_pSingleton->Unk7F23F170(&m_oNode54);
}

// fn_7F23F294
void TUnk7F23F294::Process()
{
    ((TUnk7F23F250 *)m_pUnk10)->m_unk50 = TUnk7F060BF0::ms_pSingleton->Unk7F060BF0(((TTRBStreamJob *)m_pUnk10)->m_pTRB, ((TTRBStreamJob *)m_pUnk10)->m_szFileName);
}

// fn_7F23F2D8
void TUnk7F23F2D8::Process()
{
    m_pSelf64 = this;
    m_unk50 = 0;
    TTRBStreamJob::Process();
    TUnk80195F10::ms_pSingleton->Unk7F23F170(&m_oNode54);
}

// fn_7F23F340
void TUnk7F23F340::Process()
{
    TUnk7F23F2D8 *pParent = (TUnk7F23F2D8 *)m_pUnk10;
    ((TModel *)pParent->m_unk50)->LoadTRB(((TTRBStreamJob *)pParent)->m_pTRB);
}

// fn_7F23F36C
void TUnk7F23F36C::Process()
{
    m_pSelf7C = this;
    m_unk68 = 0;
    TTRBStreamJob::Process();
    TUnk80195F10::ms_pSingleton->Unk7F23F170(&m_oNode6C);
    if (m_pUnk80 != TNULL) {
        TUnk80195F10::ms_pSingleton->Unk7F23F170((T2GenericDList::Node *)m_pUnk80);
    }
}

// fn_7F23F3BC
void TUnk7F23F3BC::Process()
{
    TUnk7F23F2D8 *pParent = (TUnk7F23F2D8 *)m_pUnk10;
    ((TManagedModel *)pParent->m_unk50)->SetModel((TModel *)pParent->m_unk50);
    ((AMainThreadJob *)pParent)->m_bIsFinished = TTRUE;
}

// --- Unk7F23F844: deleting dtor for lbl_800A85C8 class ---
void Unk7F23F844(TObject *a_pThis, TINT a_iFlags)
{
    if (a_iFlags & 1) {
        TFree(a_pThis);
    }
}

// --- fn_7F23F878: AMainThreadJob deleting dtor ---
// Already defined as AMainThreadJob::~AMainThreadJob()

// --- fn_7F23F8AC: TFileStreamJob deleting dtor (for AKeyframeLibStreamJob base) ---
// AKeyframeLibStreamJob::~AKeyframeLibStreamJob() defined above

// --- Unk7F23F8E0 ---
void Unk7F23F8E0(TObject *a_pThis, TINT a_iFlags)
{
    if (a_iFlags & 1) {
        TFree(a_pThis);
    }
}

// --- Unk7F23F914 ---
void Unk7F23F914(TObject *a_pThis, TINT a_iFlags)
{
    if (a_iFlags & 1) {
        TFree(a_pThis);
    }
}

// --- Unk7F23F954 ---
void Unk7F23F954(TObject *a_pThis, TINT a_iFlags)
{
    if (a_iFlags & 1) {
        TFree(a_pThis);
    }
}

// --- Unk7F23F988 ---
void Unk7F23F988(TObject *a_pThis, TINT a_iFlags)
{
    if (a_iFlags & 1) {
        TFree(a_pThis);
    }
}

// --- Unk7F23F9C8 ---
void Unk7F23F9C8(TObject *a_pThis, TINT a_iFlags)
{
    if (a_iFlags & 1) {
        TFree(a_pThis);
    }
}

// --- Unk7F23F9FC ---
void Unk7F23F9FC(TObject *a_pThis, TINT a_iFlags)
{
    if (a_iFlags & 1) {
        TFree(a_pThis);
    }
}


// --- TUnk7F240314 / TUnk7F2402AC ---

TUnk7F240314::TUnk7F240314(TUINT a_uiAlignment, TUINT a_uiSize, TUINT a_uiDataOffset, TUINT a_uiHeaderSize)
{
    TUINT uiSize = a_uiDataOffset + (a_uiHeaderSize + 0xD0);
    TUINT uiAllocSize = ((uiSize + a_uiAlignment) - 1) & ~(a_uiAlignment - 1);
    m_uiSize = uiSize;
    m_uiAllocSize = uiAllocSize;
    m_pData = (TUINT8 *)TMemalign(a_uiSize, uiAllocSize);
    TUtil::MemSet(m_pData, 0, m_uiAllocSize);
    m_pUnkC = (TUnk7F240314_C *)(m_pData + a_uiDataOffset);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_uiUnk4 = 0xD0;
    Unk7F240424();
}

TUnk7F240314::~TUnk7F240314()
{
    TFree(m_pData);
}

void TUnk7F240314_C::Unk7F240400()
{
    m_oUnkC0.Unk7F2405E8();
}

void TUnk7F240314::Unk7F240424()
{
    ((TUnk7F240314_C *)m_pUnkC)->Unk7F240400();
}

void TUnk7F240314::Unk7F240448()
{
    TUtil::MemSet(m_pUnkC, 0, 0xC);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_uiUnk4 = 0xD0;
    m_pUnkC->m_uiUnk8 = 0;
}

void TUnk7F240314::Unk7F2404AC()
{
    m_pUnkC->m_uiUnk8 = Unk7F240570();
}

TBOOL TUnk7F240314::Unk7F2404E0()
{
    if (TStringManager::String8CompareNoCase((TCHAR *)m_pUnkC, "NT", 2) == 0) {
        if (m_pUnkC->m_uiUnk4 == 0xD0) {
            if (m_pUnkC->m_uiUnk8 == Unk7F240570()) {
                if (m_pUnkC->m_oUnkC0.Unk7F240878()) {
                    return TTRUE;
                }
            }
        }
    }
    return TFALSE;
}

TUINT32 TUnk7F240314::Unk7F240570()
{
    TUINT32 uiOld = m_pUnkC->m_uiUnk8;
    m_pUnkC->m_uiUnk8 = 0;
    TUINT32 uiCrc = TUtil::CRC32(m_pData, m_uiSize);
    m_pUnkC->m_uiUnk8 = uiOld;
    return uiCrc;
}

void TUnk7F240314::Unk7F2405BC(TUnk7F240314 *a_pOther)
{
    TUtil::MemCopy(m_pData, a_pOther->m_pData, m_uiSize);
}

TINT Unk8001A008() __asm__("fn_8001A008");

void TUnk7F240314_C0::Unk7F2405E8()
{
    m_fUnk0 = 1.0f;
    m_fUnk4 = 0.5f;
    TINT iResult = Unk8001A008();
    TUINT8 iVal = 4;
    if (iResult == 0) {
        iVal = 2;
    }
    m_iUnk8 = iVal;
    m_bUnk9 = 0;
}

void Unk7F240648(TUnk7F240314_C0 *a_pThis)
{
    if (g_oTheApp.m_pUnk48) {
        TPString8 str = TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame", TNULL);
        g_oTheApp.m_pUnk48->Unk7F03D4A4(str, a_pThis->m_fUnk0, 0.0f);
        str = TPString8::Create(TUnk80196050::GetTPString8Pool(), "GUI", TNULL);
        g_oTheApp.m_pUnk48->Unk7F03D4A4(str, a_pThis->m_fUnk0, 0.0f);
        str = TPString8::Create(TUnk80196050::GetTPString8Pool(), "VO", TNULL);
        g_oTheApp.m_pUnk48->Unk7F03D4A4(str, a_pThis->m_fUnk0, 0.0f);
        str = TPString8::Create(TUnk80196050::GetTPString8Pool(), "Music", TNULL);
        g_oTheApp.m_pUnk48->Unk7F03D4A4(str, a_pThis->m_fUnk4, 0.0f);

        TINT8 iVal = 4;
        if (Unk8001A008() == 0) {
            iVal = 2;
        }
        a_pThis->m_iUnk8 = iVal;
        g_oTheApp.m_pUnk48->Unk7F03FD24(a_pThis->Unk7F240914());
    }
    if (TUnk7F02FA7C::ms_pSingleton) {
        TINT b = a_pThis->m_bUnk9 ^ 1;
        TBOOL bNeg = (TBOOL)(b != 0);
        TUnk7F02FA7C::ms_pSingleton->Unk7F02FCFC(!bNeg);
    }
}

TBOOL TUnk7F240314_C0::Unk7F240878()
{
    TFLOAT f0 = m_fUnk0;
    if (f0 < 0.0f || f0 > 1.0f) {
        return TFALSE;
    }
    TFLOAT f4 = m_fUnk4;
    if (f4 < 0.0f || f4 > 1.0f) {
        return TFALSE;
    }
    TUINT8 u8 = m_iUnk8;
    if (u8 != 2 && u8 != 4) {
        return TFALSE;
    }
    return TTRUE;
}

void TUnk7F240314_C0::Unk7F2408E0(TFLOAT a_fValue)
{
    m_fUnk0 = a_fValue;
}

void TUnk7F240314_C0::Unk7F2408E8(TFLOAT a_fValue)
{
    m_fUnk4 = a_fValue;
}

void TUnk7F240314_C0::Unk7F2408F0(TUINT8 a_iValue)
{
    m_iUnk8 = a_iValue;
}

void TUnk7F240314_C0::Unk7F2408F8(TBOOL a_bValue)
{
    if (a_bValue) {
        m_bUnk9 = 1;
    }
    else {
        m_bUnk9 = 0;
    }
}

TUINT8 TUnk7F240314_C0::Unk7F240914()
{
    return m_iUnk8;
}

void TUnk7F2402AC::Init()
{
    m_aUnk00[0] = 0;
    m_aUnk00[3] = 0;
    m_aUnk00[2] = 0;
    {
        TFLOAT fUnk64 = TUnk8019599C::ms_pSingleton->m_pUnk20->m_fUnk64;
        TUINT32 uiBits;
        TUtil::MemCopy(&uiBits, &fUnk64, sizeof(uiBits));
        m_aUnk00[1] = (TUINT16)uiBits;
    }
    for (TINT i = 0; i < 16; i++) {
        m_aUnk8[i] = 3;
        m_aiUnk18[i] = 0;
    }
    m_aUnk8[12] = 0;
    m_aUnk8[0] = 0;
    m_aUnk8[7] = 0;
    m_aUnk8[8] = 0;
}

// fn_7F24091C
void TUnk7F2402AC::Unk7F24091C(TINT16 a_iValue)
{
    TINT16 val = a_iValue;
    if (val <= 0x11) {
        if (val >= 0xE) {
            val = (TINT16)Unk7F06D3D4(val);
        }
    }

    TUINT16 cur = m_aUnk00[2];
    TINT16 v = val;
    if ((TINT16)v < (TINT16)cur) {
        v = (TINT16)cur;
    }
    m_aUnk00[2] = (TUINT16)v;
}

// --- SaveLoad ---

SaveLoad::SaveLoad()
{
}

SaveLoad::~SaveLoad()
{
}

// --- SaveLoad ---

void SaveLoad::Unk34()
{
}

// --- Unk7F2402A8 ---
void Unk7F2402A8()
{
}

// --- Unk7F240244 ---
// Pushes a 4-byte element: Grow(1,4), store, ++m_iNumElements.
void T2GenericDynamicVector::Unk7F240244(void *a_pValue)
{
    Grow(1, 4);
    TINT iNum = m_iNumElements;
    TUINT32 *pData = (TUINT32 *)m_poElements;
    if (pData) {
        pData[iNum] = *(TUINT32 *)a_pValue;
    }
    m_iNumElements = iNum + 1;
}

// --- Unk7F23FA40 ---
TUnk7F23FA40::TUnk7F23FA40()
{
    m_uiUnkC = 0;
    m_uiUnk8 = 1;
    m_uiUnk0 = 0;
    m_uiUnk4 = 0;
}

// --- Big save/load functions (rough) ---

void Unk7F23FA60(void *a_pThis, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3);
TBOOL Unk7F23FBF0(void *a_pThis);
void Unk7F23FCDC(void *a_pThis);
void Unk7F23FD54(void *a_pThis);
void Unk7F23FEC0(void *a_pThis);
void Unk7F23FFEC(void *a_pThis);
void Unk7F240164(void *a_pThis);

void Unk7F23FA60(void *a_pThis, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    pCtx->m_pUnk4 = (TUnk7F23FA60Unk4 *)a_iUnk1;
    pCtx->m_iUnk8 = a_iUnk2;
    pCtx->m_iState = 0;

    TString8 str(TNULL);
    pCtx->m_pFile = TFile::Create(str, 1);

    TFile *pFile = pCtx->m_pFile;
    if (pFile) {
        TUINT8 aHeader[0x1110];
        if (pFile->Read(aHeader, 0x1110) != 0x1110 ||
            TStringManager::String8Compare((const TCHAR *)aHeader, (const TCHAR *)lbl_80195F18, 8) != 0) {
            TFile::Destroy(pCtx->m_pFile);
            return;
        }

        TUnk7F23FA60Header *pHeader = (TUnk7F23FA60Header *)aHeader;
        TUINT32 uiCount = pHeader->m_uiCount;
        TUINT32 i = 0;
        if (uiCount > 0) {
            TUINT8 *pEntry = (TUINT8 *)pHeader->m_aEntries;
            TINT *pFlag = &pHeader->m_aEntries[0].m_iFlag;
            do {
                TINT iFlag = *pFlag;
                if (iFlag == 1) {
                    TUnk7F23FA60Unk4 *pUnk4 = pCtx->m_pUnk4;
                    if (pUnk4) {
                        TString8 name((const TCHAR *)pEntry);
                        pUnk4->m_oUnk48.Unk7F014708(&name);
                    }
                }
                i++;
                pEntry += 0x44;
                pFlag = (TINT *)((TUINT8 *)pFlag + 0x44);
            } while (i < uiCount);
        }

        pCtx->m_pFile->Seek(0x84D4, TSEEK_SET);

        while (Unk7F23FBF0(a_pThis) == TFALSE) {
        }

        return;
    }
}

TBOOL Unk7F23FBF0(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TINT iState = pCtx->m_iState;
    if (iState != 2) {
        switch (iState) {
        case 0:
            Unk7F23FEC0(a_pThis);
            pCtx->m_iState = 1;
            return TFALSE;
        case 1:
            Unk7F23FFEC(a_pThis);
            pCtx->m_iState = 2;
            return TFALSE;
        case 7:
            Unk7F240164(a_pThis);
            TFile::Destroy(pCtx->m_pFile);
            pCtx->m_pUnk4 = TNULL;
            pCtx->m_pFile = TNULL;
            return TTRUE;
        }
    }
    else {
        pCtx->m_pFile->Read(&pCtx->m_uiCount, 4);
        Unk7F23FCDC(a_pThis);
        pCtx->m_iState = pCtx->m_iState + 1;
        return TFALSE;
    }
    return TFALSE;
}

void Unk7F23FCDC(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUINT32 uiState = (TUINT32)pCtx->m_iState;
    TUINT32 uiCount = pCtx->m_uiCount;
    TUINT32 uVar = (uiState - 2) * (uiCount / 5);
    TUINT32 uEnd = uVar + (uiCount / 5);
    if (uiState == 6) {
        uEnd = uiCount;
    }
    for (TUINT32 i = uVar; i < uEnd; i++) {
        Unk7F23FD54(a_pThis);
    }
}

void Unk7F23FD54(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUnk7F23FEntry4C oEntry;
    pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
    if (oEntry.m_uiUnk44 != 0) {
        pCtx->m_pFile->Seek(1, TSEEK_CUR);
    }
    switch (oEntry.m_uiType) {
    case 1:
        if (pCtx->m_iUnk8 == 1) {
        case 0:
        case 2: {
            TString8 str(oEntry.m_szName);
            TBOOL bOk = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F710(pCtx->m_pFile, str);
            if (bOk == TFALSE) {
                TUnk7F23FA60Unk4 *pUnk4 = pCtx->m_pUnk4;
                if (pUnk4) {
                    TString8 str2(oEntry.m_szName);
                    pUnk4->m_oUnk48.Unk7F014708(&str2);
                }
            }
            else {
                pCtx->m_pFile->Seek((TINT)oEntry.m_uiUnk0, TSEEK_CUR);
            }
        } break;
        }
    default: {
        pCtx->m_pFile->Seek((TINT)oEntry.m_uiUnk0, TSEEK_CUR);
    } break;
    }
}

void Unk7F23FEC0(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUINT32 uiCount = 0;
    pCtx->m_pFile->Read(&uiCount, 4);
    TTRB trb;
    TUINT32 i = 0;
    while (i < uiCount) {
        TUnk7F23FEntry48 oEntry;
        pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiUnk44 != 0) {
            pCtx->m_pFile->Seek(1, TSEEK_CUR);
        }
        pCtx->m_pFile->Tell();
        i++;
        TMalloc(0x1C0, TNULL, TNULL, -1);
        TTRB trb2;
        trb2.Load(pCtx->m_pFile, 0);
        TModel *pModel = (TModel *)TUnk7F05A498::ms_pSingleton->Unk7F05A644(&trb2);
        TUnk7F23FA60Unk4 *pUnk4 = pCtx->m_pUnk4;
        if (pUnk4) {
            pUnk4->m_oUnk30.Unk7F240244(&pModel);
        }
        trb2.Close();
    }
    trb.Close();
}

void Unk7F23FFEC(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUINT32 uiCount = 0;
    pCtx->m_pFile->Read(&uiCount, 4);
    TUINT32 i = 0;
    while (i < uiCount) {
        TUnk7F23FEntry48 oEntry;
        pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiUnk44 != 0) {
            pCtx->m_pFile->Seek(1, TSEEK_CUR);
        }
        TUINT32 uiPos = pCtx->m_pFile->Tell() + oEntry.m_uiUnk0;
        AKeyFrameLibraryManager::GetSingleton()->LoadLibrary(pCtx->m_pFile, oEntry.m_szName);
        if (uiPos != pCtx->m_pFile->Tell()) {
            pCtx->m_pFile->Seek(uiPos, TSEEK_SET);
        }
        TUnk7F23FA60Unk4 *pUnk4 = pCtx->m_pUnk4;
        if (pUnk4) {
            TString8 str(oEntry.m_szName);
            pUnk4->m_oUnk18.Unk7F014708(&str);
        }
        i++;
    }
}

void Unk7F240164(void *a_pThis)
{
    TUnk7F23FA60Context *pCtx = (TUnk7F23FA60Context *)a_pThis;
    TUINT32 uiCount = 0;
    pCtx->m_pFile->Read(&uiCount, 4);
    TUINT32 i = 0;
    while (i < uiCount) {
        TUnk7F23FEntry48 oEntry;
        pCtx->m_pFile->Read(&oEntry, sizeof(oEntry));
        if (oEntry.m_uiUnk44 != 0) {
            pCtx->m_pFile->Seek(1, TSEEK_CUR);
        }
        pCtx->m_pFile->Tell();
        i++;
        TUnk7F02132C::ms_pSingleton->Unk7F0219C4(pCtx->m_pFile, oEntry.m_szName);
    }
}
