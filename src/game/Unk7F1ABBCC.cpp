// Unit 0x7F1ABBCC-0x7F1ACA78: the streaming areas (include/game/TUnk80195C50.h)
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
#include "game/TUnk7F05ABDC.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F06A114.h"
#include "game/TUnk80195C50.h"

// The memory functions the terrain's files are loaded with (their unit is
// still the original's code).
void *Unk7F0067A8(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk,
                  void *a_pUserData) __asm__("fn_7F0067A8");
void Unk7F0067D0(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk,
                 void *a_pUserData) __asm__("fn_7F0067D0");

// The renderer's function (TRenderGCInterface's) that the singleton is used with.
void Unk7F2BA138(TRenderInterface *a_pRenderer) __asm__("Unk7F2BA138__18TRenderGCInterface");

extern TUnk7F06A114 *lbl_80195918 __asm__("lbl_80195918");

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
    TUnk7F05ABDC *m_pEntry;       // 0x7C
    TString8 m_oName;             // 0x80
    TString8 m_oMatLibName;       // 0x8C
};

// The two pools (lbl_80197468 and lbl_8019746C).
static T2SList<TUnk7F1ABBCCLoaded> s_oFreeLoaded;
static T2SList<TUnk7F1ABBCCLoading> s_oFreeLoading;

TUnk80195C50::TUnk80195C50() : m_oAreas(&lbl_80197624, 0x40, 0x3C), m_pCurrent(TNULL), m_iUnk48(0), m_iUnk50(1)
{
}

TUnk80195C50::~TUnk80195C50()
{
    while (m_oLoaded.Begin() != m_oLoaded.End())
        s_oFreeLoaded.PushBack(m_oLoaded.PopBack());
    m_oVisible.Clear();
    m_oAreas.Clear();
    m_iUnk48 = 1;
}

void TUnk80195C50::Unk7F1ABD14(const TVector4 &a_rUnk1, const TVector4 &a_rUnk2, const char **a_pUnk3,
                               TINT a_iUnk4)
{
    m_oAreas.Push()->Init((const TVector3 *)&a_rUnk1, (const TVector3 *)&a_rUnk2, a_pUnk3, a_iUnk4);
}

// Lets go of every piece that is in (the terrain piece, its model and its
// material library stay with the list).
void TUnk80195C50::Unk7F1ABD64()
{
    T2SList<TUnk7F1ABBCCLoaded>::Iterator it(m_oLoaded.Begin());
    T2SList<TUnk7F1ABBCCLoaded>::Iterator end(m_oLoaded.End());
    for (; it != end; it++) {
        ATerrainInterface::ms_pSingleton->Unk7F046080(it->m_pSection);
        TUnk7F05EF50::ms_pSingleton->Unk7F05FC38(it->m_oName);
    }
}

void TUnk80195C50::Unk7F1ABDD8()
{
    T2SList<TUnk7F1ABBCCLoaded>::Iterator it(m_oLoaded.Begin());
    T2SList<TUnk7F1ABBCCLoaded>::Iterator end(m_oLoaded.End());
    for (; it != end; it++)
        TUnk7F05A498::ms_pSingleton->Unk7F05A778(it->m_iMatLib);
}

// Fills the two pools.
void Unk7F1ABE3C()
{
    for (TINT i = 0; i < 16; i++)
        s_oFreeLoaded.PushBack(new TUnk7F1ABBCCLoaded);
    for (TINT j = 0; j < 16; j++)
        s_oFreeLoading.PushBack(new TUnk7F1ABBCCLoading);
}

void Unk7F1ABF0C()
{
    T2GenericSList::Node *pLoadedEnd = s_oFreeLoaded.End();
    while (s_oFreeLoaded.Begin() != pLoadedEnd)
        delete static_cast<TUnk7F1ABBCCLoaded *>(s_oFreeLoaded.PopFront());
    while (s_oFreeLoading.Begin() != s_oFreeLoading.End())
        delete static_cast<TUnk7F1ABBCCLoading *>(s_oFreeLoading.PopFront());
}

// TTRUE while pieces are still loading; a piece whose model is in moves to
// the list of pieces that are in.
TBOOL TUnk80195C50::Unk7F1ABFCC()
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
            pLoaded->m_pSection = ATerrainInterface::ms_pSingleton->Unk7F045F84(oCur->m_oName);
            pLoaded->m_oName = oCur->m_oName;
            pLoaded->m_iMatLib = (TINT)oCur->m_oJob.m_pMatLib;
            oCur->m_pTRB = TNULL;
        }
    }
    return !m_oLoading.IsEmpty();
}

static inline TUnk7F1ABBCCVisible *GetVisible(TUnk80195C50 *a_pOwner)
{
    return &a_pOwner->m_oVisible;
}

void TUnk80195C50::Unk7F1AC0D4(void *a_pUnk)
{
    TINT i;
    if (m_iUnk48 == 0) {
        m_iUnk48 = 1;
        return;
    }
    if (m_oAreas.Size() == 0)
        return;
    Unk7F1AC5B8();
    if (Unk7F1ABFCC())
        return;
    if (m_iUnk48 == 2)
        m_iUnk48 = 1;
    if (m_iUnk50 != 0)
        return;
    Unk7F1AC4F8(&m_oVisible, a_pUnk);
    if (m_oVisible.Size() == 0)
        return;
    i = 0;
    TUnk7F1ACA78 **ppArea = GetVisible(this)->m_apItems;
    for (; i < m_oVisible.Size(); i++) {
        if (*ppArea++ == m_pCurrent)
            return;
    }
    if (m_oVisible.Size() != 1)
        return;
    TUnk7F1ACA78 *pNew = GetVisible(this)->m_apItems[0];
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
                ATerrainInterface::ms_pSingleton->Unk7F046080(pLoaded->m_pSection);
                TUnk7F05EF50::ms_pSingleton->Unk7F05FC38(pLoaded->m_oName);
                TUnk7F05A498::ms_pSingleton->Unk7F05A778(pLoaded->m_iMatLib);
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
            pNode->m_pTRB->SetMemoryFunctions(Unk7F0067A8, Unk7F0067D0, TNULL);
            pNode->m_oJob.InitJob(oTtl.m_pBuffer, pNode->m_pTRB);
            TUnk80195F10::ms_pSingleton->Unk7F23F19C(&pNode->m_oJob);
            pNode->m_oMatLibName = oTtl;
            TString8 oTrb(lbl_80195918->m_oParams.m_szUnk04, TNULL);
            oTrb += pNames->At(j)->m_pBuffer;
            oTrb += ".trb";
            pNode->m_pEntry = TUnk7F05EF50::ms_pSingleton->Unk7F05FAA0(oTrb, TString8(pNames->At(j)->m_pBuffer, TNULL),
                                                                        Unk7F0067A8, Unk7F0067D0);
            pNode->m_oName = pNames->At(j)->m_pBuffer;
            m_oLoading.PushBack(pNode);
        }
    }
}

// Lists the areas the point is in.
void TUnk80195C50::Unk7F1AC4F8(TUnk7F1ABBCCVisible *a_pVisible, const void *a_pUnk)
{
    a_pVisible->Clear();
    const TSphere &rSrc = *(const TSphere *)((const TUINT8 *)a_pUnk + 0x40);
    TSphere oSphere = rSrc;
    oSphere.m_fRadius = 0.1f;
    for (TINT i = 0; i < m_oAreas.Size(); i++) {
        if (m_oAreas.At(i)->Unk7F1ACB20(&oSphere.m_Origin)) {
            TUnk7F1ACA78 *pArea = m_oAreas.At(i);
            a_pVisible->Push(pArea);
        }
    }
}

void TUnk80195C50::Unk7F1AC5B8()
{
}

// Brings a piece in at once.
void TUnk80195C50::Unk7F1AC5BC(const TCHAR *a_szName)
{
    TString8 oTrb(lbl_80195918->m_oParams.m_szUnk04, TNULL);
    oTrb += a_szName;
    oTrb += ".trb";
    TUnk7F1ABBCCLoaded *pNode = static_cast<TUnk7F1ABBCCLoaded *>(s_oFreeLoaded.PopBack());
    m_oLoaded.PushBack(pNode);
    TString8 oTtl(lbl_80195918->m_oParams.m_szUnk04, TNULL);
    oTtl += a_szName;
    oTtl += ".ttl";
    pNode->m_iMatLib = TUnk7F05A498::ms_pSingleton->Unk7F05A5E4(oTtl);
    TUnk7F05EF50::ms_pSingleton->Unk7F05F858(oTrb, TString8(a_szName, TNULL));
    pNode->m_pSection = ATerrainInterface::ms_pSingleton->Unk7F045F84(a_szName);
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
    TUnk7F1ACA78 *pArea = (TUnk7F1ACA78 *)((TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems]
                                           + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize);
    pArea->~TUnk7F1ACA78();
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

TUnk7F1ACA78 *TUnk7F1ABBCCAreas::Back()
{
    return (TUnk7F1ACA78 *)((TUINT8 *)Blocks()[(m_iCount - 1) / m_iBlockItems]
                            + ((m_iCount - 1) % m_iBlockItems) * m_iItemSize);
}

TUnk7F1ACA78 *TUnk7F1ABBCCAreas::Push()
{
    PushRaw();
    TUnk7F1ACA78 *pArea = Back();
    if (pArea != TNULL)
        new (pArea) TUnk7F1ACA78;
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

TUnk7F1ACA78 *TUnk7F1ABBCCAreas::At(TINT a_iIndex)
{
    return (TUnk7F1ACA78 *)((TUINT8 *)Blocks()[a_iIndex / m_iBlockItems] + (a_iIndex % m_iBlockItems) * m_iItemSize);
}

void TUnk7F1ABBCCVisible::Push(TUnk7F1ACA78 *const &a_rpArea)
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
