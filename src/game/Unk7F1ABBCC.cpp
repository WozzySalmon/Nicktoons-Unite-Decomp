// Unit 0x7F1ABBCC-0x7F1ACA78: the streaming areas (include/game/ALevelPieceManager.h)
// and the pools of nodes they load terrain pieces with.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TTRB.h"
#include "game/ALoadingScreenState.h"
#include "game/AApplication.h"
#include "game/ASaveLoadJobs.h"
#include "game/ATerrainInterface.h"
#include "game/AModel.h"
#include "game/AModelManager.h"
#include "game/ALevelWorld.h"
#include "game/ALevelPieceManager.h"

// The memory functions the terrain's files are loaded with (their unit is
// still the original's code).
void *MallocDefault(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk,
                  void *a_pUserData) __asm__("MallocDefault__FUcUlsUlPv");
void FreeDefault(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk,
                 void *a_pUserData) __asm__("FreeDefault__FUcPvsUlT1");

// The renderer's function (TRenderGCInterface's) that the singleton is used with.
void Unk7F2BA138(TRenderInterface *a_pRenderer) __asm__("Unk7F2BA138__18TRenderGCInterface");

extern ALevelWorld *lbl_80195918 __asm__("lbl_80195918");

// A terrain piece that is in (0x18 bytes).
class TUnk7F1ABBCCLoaded : public T2SList<TUnk7F1ABBCCLoaded>::Node {
public:
    TUnk7F1ABBCCLoaded() : m_pSection(TNULL), m_iMatLib(0) {}

    ATerrainSection *m_pSection; // 0x4
    TString8 m_oName;            // 0x8
    TINT m_iMatLib;              // 0x14
};

// A terrain piece that is loading (0x98 bytes): the material library's job
// and the model's entry.
class TUnk7F1ABBCCLoading : public T2SList<TUnk7F1ABBCCLoading>::Node {
public:
    TUnk7F1ABBCCLoading() : m_pTRB(TNULL), m_pEntry(TNULL) {}

    AMatLibLoaderJob m_oJob;      // 0x4
    TTRB *m_pTRB;                 // 0x78
    AModel *m_pEntry;       // 0x7C
    TString8 m_oName;             // 0x80
    TString8 m_oMatLibName;       // 0x8C
};

// The two pools (lbl_80197468 and lbl_8019746C).
static T2SList<TUnk7F1ABBCCLoaded> s_oFreeLoaded;
static T2SList<TUnk7F1ABBCCLoading> s_oFreeLoading;

ALevelPieceManager::ALevelPieceManager() : m_oAreas(&lbl_80197624, 0x40, 0x3C), m_pCurrent(TNULL), m_iUnk48(0), m_iUnk50(1)
{
}

ALevelPieceManager::~ALevelPieceManager()
{
    while (!m_oLoaded.IsEmpty())
        s_oFreeLoaded.PushBack(m_oLoaded.PopBack());
    m_oVisible.Clear();
    m_oAreas.Clear();
    m_iUnk48 = 1;
}

void ALevelPieceManager::AddArea(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const char **a_pUnk3,
                               TINT a_iUnk4)
{
    m_oAreas.Push()->Init((const TVector3 *)&a_rUnk1, (const TVector3 *)&a_rUnk2, a_pUnk3, a_iUnk4);
}

// Lets go of every piece that is in (the terrain piece, its model and its
// material library stay with the list).
void ALevelPieceManager::UnloadPieces()
{
    T2SList<TUnk7F1ABBCCLoaded>::Iterator it(m_oLoaded.Begin());
    T2SList<TUnk7F1ABBCCLoaded>::Iterator end(m_oLoaded.End());
    for (; it != end; it++) {
        ATerrainInterface::ms_pSingleton->RemoveSection(it->m_pSection);
        AModelManager::ms_pSingleton->UnloadModel(it->m_oName);
    }
}

void ALevelPieceManager::UnloadPieceLibraries()
{
    T2SList<TUnk7F1ABBCCLoaded>::Iterator it(m_oLoaded.Begin());
    T2SList<TUnk7F1ABBCCLoaded>::Iterator end(m_oLoaded.End());
    for (; it != end; it++)
        ATextureLibraryManager::ms_pSingleton->UnloadLibrary(it->m_iMatLib);
}

// Fills the two pools.
void CreateStreamPools()
{
    for (TINT i = 0; i < 16; i++)
        s_oFreeLoaded.PushBack(new TUnk7F1ABBCCLoaded);
    for (TINT j = 0; j < 16; j++)
        s_oFreeLoading.PushBack(new TUnk7F1ABBCCLoading);
}

void DestroyStreamPools()
{
    T2GenericSList::Node *pLoadedEnd = s_oFreeLoaded.T2GenericSList::End();
    while (s_oFreeLoaded.T2GenericSList::Begin() != pLoadedEnd)
        delete s_oFreeLoaded.PopFront();
    s_oFreeLoading.DeleteAll();
}

// TTRUE while pieces are still loading; a piece whose model is in moves to
// the list of pieces that are in.
TBOOL ALevelPieceManager::UpdateLoading()
{
    T2SList<TUnk7F1ABBCCLoading>::Iterator oNext(m_oLoading.Begin());
    T2SList<TUnk7F1ABBCCLoading>::Iterator oCur(TNULL);
    while (oNext != m_oLoading.End()) {
        oCur = oNext;
        oNext++;
        TUnk7F1ABBCCLoading *pNode = oCur;
        if (pNode->m_pEntry->m_iUnk4C == 0) {
            m_oLoading.Erase(oCur);
            s_oFreeLoading.PushBack(oCur);
            TUnk7F1ABBCCLoaded *pLoaded = static_cast<TUnk7F1ABBCCLoaded *>(s_oFreeLoaded.PopBack());
            m_oLoaded.PushBack(pLoaded);
            pLoaded->m_pSection = ATerrainInterface::ms_pSingleton->AddModel(oCur->m_oName);
            pLoaded->m_oName = oCur->m_oName;
            pLoaded->m_iMatLib = (TINT)oCur->m_oJob.m_pMatLib;
            oCur->m_pTRB = TNULL;
        }
    }
    return !m_oLoading.IsEmpty();
}

void ALevelPieceManager::Update(void *a_pUnk)
{
    TINT i;
    if (m_iUnk48 == 0) {
        m_iUnk48 = 1;
        return;
    }
    if (m_oAreas.Size() == 0)
        return;
    Unk7F1AC5B8();
    if (UpdateLoading())
        return;
    if (m_iUnk48 == 2)
        m_iUnk48 = 1;
    if (m_iUnk50 != 0)
        return;
    FindVisibleAreas(&m_oVisible, a_pUnk);
    if (m_oVisible.Size() == 0)
        return;
    for (i = 0; i < m_oVisible.Size(); i++) {
        if (m_oVisible[i] == m_pCurrent)
            return;
    }
    if (m_oVisible.Size() != 1)
        return;
    ALevelArea *pNew = m_oVisible[0];
    TUnk7F1ACBStack *pOldNames = pNew->GetNames();

    // Lets go of the pieces the new area doesn't list.
    {
        T2SList<TUnk7F1ABBCCLoaded>::Iterator oNext;
        T2SList<TUnk7F1ABBCCLoaded>::Iterator oCur;
        oNext = m_oLoaded.Begin();
        while (oNext != m_oLoaded.End()) {
            oCur = oNext;
            oNext++;
            TBOOL bFound = TFALSE;
            for (i = 0; i < pOldNames->Size(); i++) {
                if (oCur->m_oName.CompareNoCase(*pOldNames->At(i), -1) == 0) {
                    bFound = TTRUE;
                    break;
                }
            }
            if (!bFound) {
                TUnk7F1ABBCCLoaded *pLoaded = oCur;
                Unk7F2BA138(TRenderInterface::ms_pSingleton);
                ATerrainInterface::ms_pSingleton->RemoveSection(pLoaded->m_pSection);
                AModelManager::ms_pSingleton->UnloadModel(pLoaded->m_oName);
                ATextureLibraryManager::ms_pSingleton->UnloadLibrary(pLoaded->m_iMatLib);
                m_oLoaded.Erase(oCur);
                s_oFreeLoaded.PushBack(oCur);
            }
        }
    }
    m_pCurrent = pNew;
    m_iUnk48 = 2;
    TUnk7F1ACBStack *pNames = pNew->GetNames();

    // Starts loading the ones it lists that aren't in yet.
    for (TINT j = 0; j < pNames->Size(); j++) {
        TBOOL bFound = TFALSE;
        T2SList<TUnk7F1ABBCCLoaded>::Iterator oIt(m_oLoaded.Begin());
        T2SList<TUnk7F1ABBCCLoaded>::Iterator oEnd(m_oLoaded.End());
        for (; oIt != oEnd; oIt++) {
            if (oIt->m_oName.CompareNoCase(*pNames->At(j), -1) == 0) {
                bFound = TTRUE;
                break;
            }
        }
        if (!bFound) {
            TUnk7F1ABBCCLoading *pNode = static_cast<TUnk7F1ABBCCLoading *>(s_oFreeLoading.PopBack());
            TString8 oTtl(lbl_80195918->m_oParams.m_szUnk04, TNULL);
            oTtl += pNames->At(j)->m_pBuffer;
            oTtl += ".ttl";
            pNode->m_pTRB = new TTRB;
            pNode->m_pTRB->SetMemoryFunctions(MallocDefault, FreeDefault, TNULL);
            pNode->m_oJob.InitJob(oTtl.m_pBuffer, pNode->m_pTRB);
            AAssetStreaming::ms_pSingleton->AddPendingJob(&pNode->m_oJob);
            pNode->m_oMatLibName = oTtl;
            TString8 oTrb(lbl_80195918->m_oParams.m_szUnk04, TNULL);
            oTrb += pNames->At(j)->m_pBuffer;
            oTrb += ".trb";
            pNode->m_pEntry = AModelManager::ms_pSingleton->LoadModelAsync(oTrb, TString8(pNames->At(j)->m_pBuffer, TNULL),
                                                                        MallocDefault, FreeDefault);
            pNode->m_oName = pNames->At(j)->m_pBuffer;
            m_oLoading.PushBack(pNode);
        }
    }
}

// Lists the areas the point is in.
void ALevelPieceManager::FindVisibleAreas(TUnk7F1ABBCCVisible *a_pVisible, const void *a_pUnk)
{
    a_pVisible->Clear();
    const TSphere &rSrc = *(const TSphere *)((const TUINT8 *)a_pUnk + 0x40);
    TSphere oSphere = rSrc;
    oSphere.m_fRadius = 0.1f;
    for (TINT i = 0; i < m_oAreas.Size(); i++) {
        if (m_oAreas.At(i)->TouchesPoint(&oSphere.m_Origin)) {
            ALevelArea *pArea = m_oAreas.At(i);
            a_pVisible->Push(pArea);
        }
    }
}

void ALevelPieceManager::Unk7F1AC5B8()
{
}

// Brings a piece in at once.
void ALevelPieceManager::LoadPieceNow(const TCHAR *a_szName)
{
    TString8 oTrb(lbl_80195918->m_oParams.m_szUnk04, TNULL);
    oTrb += a_szName;
    oTrb += ".trb";
    TUnk7F1ABBCCLoaded *pNode = static_cast<TUnk7F1ABBCCLoaded *>(s_oFreeLoaded.PopBack());
    m_oLoaded.PushBack(pNode);
    TString8 oTtl(lbl_80195918->m_oParams.m_szUnk04, TNULL);
    oTtl += a_szName;
    oTtl += ".ttl";
    pNode->m_iMatLib = ATextureLibraryManager::ms_pSingleton->LoadLibrary(oTtl);
    AModelManager::ms_pSingleton->LoadModel(oTrb, TString8(a_szName, TNULL));
    pNode->m_pSection = ATerrainInterface::ms_pSingleton->AddModel(a_szName);
    pNode->m_oName = a_szName;
}

// The block stack's functions for the names (TUnk7F1ACBStack), for the
// areas and for the list of visible areas, as this unit has them.
void TUnk7F1ACBStack::PopBack()
{
    TString8 *pString = (TString8 *)((TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems]
                                     + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize);
    pString->~TString8();
    Pop();
}

void TUnk7F1ACBStack::Clear()
{
    while (m_iCount != 0)
        PopBack();
}

void TUnk7F1ABBCCAreas::Pop()
{
    ALevelArea *pArea = (ALevelArea *)((TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems]
                                           + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize);
    pArea->~ALevelArea();
    PopRaw();
}

void TUnk7F1ABBCCAreas::Clear()
{
    while (m_iCount != 0)
        Pop();
}

void TUnk7F1ABBCCVisible::Clear()
{
    for (TINT i = 0; i < m_iCount; i++)
        m_apItems[i] = TNULL;
    m_iCount = 0;
}

ALevelArea *TUnk7F1ABBCCAreas::Back()
{
    return (ALevelArea *)((TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems]
                            + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize);
}

ALevelArea *TUnk7F1ABBCCAreas::Push()
{
    PushRaw();
    ALevelArea *pArea = Back();
    if (pArea != TNULL)
        new (pArea) ALevelArea;
    return pArea;
}

TINT TUnk7F1ABBCCAreas::Size() const
{
    return m_iCount;
}

TINT TUnk7F1ABBCCVisible::Size() const
{
    return m_iCount;
}

TINT TUnk7F1ACBStack::Size() const
{
    return m_iCount;
}

TString8 *TUnk7F1ACBStack::At(TINT a_iIndex)
{
    return (TString8 *)((TUINT8 *)Blocks()[a_iIndex / m_iBlockItems] + (a_iIndex % m_iBlockItems) * m_iItemSize);
}

ALevelArea *TUnk7F1ABBCCAreas::At(TINT a_iIndex)
{
    return (ALevelArea *)((TUINT8 *)Blocks()[a_iIndex / m_iBlockItems] + (a_iIndex % m_iBlockItems) * m_iItemSize);
}

void TUnk7F1ABBCCVisible::Push(ALevelArea *const &a_rpArea)
{
    m_apItems[m_iCount] = a_rpArea;
    m_iCount++;
}

// The original's last function constant, -1.0f, is read by no code: a
// constant of a function the linker removed (TSTRIPPED). This stand-in gives it.
static TSTRIPPED TFLOAT Unk7F1ABBCC_StrippedConstant()
{
    return -1.0f;
}
