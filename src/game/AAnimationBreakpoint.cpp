// Unit 0x7F02132C-0x7F022DFC (was game/Unk7F02132C.cpp): the animation
// breakpoint database and AAnimationBreakpoint's base class.
// The manager is declared with AApplication in include/game/AApplication.h.

#include <new>
#include "game/AAnimationBreakpoint.h"
#include "game/AAnimationBreakpointSound.h"
#include "game/AApplication.h"
#include "game/TUnk7F021D50.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05EF50.h"
#include "game/ATimmyWeapon.h"
#include "game/ANamedAnimationSet.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "toshi/TFile.h"
#include "toshi/TModel.h"
#include "toshi/T2DList.h"

// Strings the database's loader uses. They live in the previous source
// file's .rodata range, so they are only referenced here.
// The out-of-line T2DList copies used by this unit. Their original names
// are fn_... and are mapped to these mangled names in link.json.
template <> TBOOL T2DList<AAnimatableObject>::IsEmpty() const;
template <> AAnimatableObject *T2DList<AAnimatableObject>::PopFront();
template <> void T2DList<AAnimatableObject>::DeleteAll();
template <> T2DList<AAnimatableObject>::Iterator T2DList<AAnimatableObject>::Begin() const;
template <> T2DList<AAnimatableObject>::Iterator T2DList<AAnimatableObject>::End() const;
template <> void T2DList<AAnimatableObject>::PushBack(AAnimatableObject *);
template <> TBOOL T2DList<TUnk7F021D50>::IsEmpty() const;
template <> TUnk7F021D50 *T2DList<TUnk7F021D50>::PopFront();
template <> void T2DList<TUnk7F021D50>::DeleteAll();
template <> T2DList<TUnk7F021D50>::Iterator T2DList<TUnk7F021D50>::Begin() const;
template <> T2DList<TUnk7F021D50>::Iterator T2DList<TUnk7F021D50>::End() const;
template <> void T2DList<TUnk7F021D50>::PushBack(TUnk7F021D50 *);
template <> TUnk7F021D50 *T2DList<TUnk7F021D50>::PopBack();


// The pooled property names, filled in by TPString8Initialiser tables.
extern TPString8 g_strInclude __asm__("lbl_80196C94");
extern TPString8 g_strName __asm__("lbl_80196CFC");
extern TPString8 g_strNamedAnimation __asm__("lbl_80196CF4");
extern TPString8 g_strNamedAnimationSet __asm__("lbl_80196D04");
extern TPString8 g_strSound __asm__("lbl_80196D6C");
extern TPString8 g_strType __asm__("lbl_80196DD8");
extern TPString8 g_strTime __asm__("lbl_80196DCC");
extern TPString8 *lbl_80195688 __asm__("lbl_80195688");
extern TPString8 *lbl_8019568C __asm__("lbl_8019568C");

TUnk7F02132C *TUnk7F02132C::ms_pSingleton = TNULL;

TUnk7F02132C::TUnk7F02132C()
{
    ms_pSingleton = this;
    m_iUnk14 = 0;
    m_pTrb18 = TNULL;
    m_pMain1C = TNULL;
}

TUnk7F02132C::~TUnk7F02132C()
{
    m_oList04.DeleteAll();
    m_oList0C.DeleteAll();
    ms_pSingleton = TNULL;
}

TBOOL TUnk7F02132C::Init(const TCHAR *a_szFile)
{
    if (a_szFile) {
        m_pTrb18 = new TTRB;
        if (m_pTrb18->Load(a_szFile, 0) == TTRB::ERROR_OK)
            m_pMain1C = (TUnk7F02132C::Data *)m_pTrb18->GetSymbolAddress("Main");
    }
    return TTRUE;
}

void TUnk7F02132C::Shutdown()
{
    if (m_pTrb18) {
        delete m_pTrb18;
        m_pTrb18 = TNULL;
        m_pMain1C = TNULL;
    }
}

void TUnk7F02132C::Unk7F021478()
{
    m_oList0C.DeleteAll();
}

AAnimatableObject *TUnk7F02132C::Unk7F02149C(void *a_pFound, TINT a_iUnk1, TINT a_iUnk2)
{
    AAnimatableObject *pObject = new AAnimatableObject;
    m_oList04.PushBack(pObject);
    if (pObject->Unk7F020AA0(a_pFound, a_iUnk1, a_iUnk2))
        Unk7F0215AC(pObject);
    return pObject;
}

AAnimatableObject *TUnk7F02132C::Unk7F021524(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2)
{
    AAnimatableObject *pObject = new AAnimatableObject;
    m_oList04.PushBack(pObject);
    if (pObject->Unk7F0207F8(a_szName, a_iUnk1, a_iUnk2))
        Unk7F0215AC(pObject);
    return pObject;
}

void TUnk7F02132C::Unk7F0215AC(AAnimatableObject *a_pObject)
{
    if (m_pMain1C == TNULL)
        return;
    TRef<AModelInstance> oModel(a_pObject->GetModelRef());
    TString8 *pName = oModel->Unk7F05BBD0();
    oModel = (AModelInstance *)TNULL;

    TUnk7F02132C::Data *pMain = m_pMain1C;
    for (TINT i = 0; i < pMain->m_iCount; i++) {
        TUnk7F02132C::Entry *pEntry = &pMain->m_aEntries[i];
        if (pName->CompareNoCase(pEntry->m_szModel, -1) != 0)
            continue;
        TRef<ANamedAnimationSet> oSet(a_pObject->m_oUnk18.m_pNamedAnimationSet);
        TUnk7F022F6C *pAnimation = oSet->Unk7F023F90(pEntry->m_szAnimation);
        oSet = TNULL;
        if (pAnimation == TNULL)
            continue;
        TBOOL bFound = TFALSE;
        TINT j = 0;
        TUnk7F022F6C::BreakpointList &oBreakpoints = pAnimation->m_oBreakpoints;
        while (j < oBreakpoints.m_iCount) {
            AAnimationBreakpointSound *pBreakpoint = oBreakpoints.m_ppBreakpoints[j];
            if (pBreakpoint->GetClass() == &AAnimationBreakpointSound::ms_oClass &&
                pBreakpoint->m_iSoundId == pEntry->m_iSound &&
                pBreakpoint->m_fTime == pEntry->m_fTime)
                bFound = TTRUE;
            else
                j++;
        }
        if (bFound == TFALSE) {
            AAnimationBreakpoint *pBreakpoint = AAnimationBreakpoint::CreateBreakpoint(g_strSound, TTRUE);
            static_cast<AAnimationBreakpointSound *>(pBreakpoint)->Unk7F026C10(pEntry->m_fTime, pEntry->m_iSound);
            pAnimation->Unk7F0235F4(pBreakpoint, pName);
        }
    }
}

void TUnk7F02132C::Unk7F0218E8(void *a_pObject)
{
    if (a_pObject) {
        static_cast<T2DList<AAnimatableObject>::Node *>((AAnimatableObject *)a_pObject)->Remove();
        delete (AAnimatableObject *)a_pObject;
    }
}

void *TUnk7F02132C::Unk7F021938(const TPString8 *a_pName)
{
    T2DList<TUnk7F021D50>::Iterator it = m_oList0C.Begin(), end = m_oList0C.End();
    while (it != end) {
        TUnk7F021D50 *pEntry = it;
        if (pEntry->m_strName == *a_pName)
            return pEntry;
        it++;
    }
    return TNULL;
}

void TUnk7F02132C::Unk7F0219C4(TFile *a_pFile, const TCHAR *a_szName)
{
    TUnk7F021D50 *pEntry = new TUnk7F021D50;
    m_oList0C.PushBack(pEntry);
    pEntry->Unk7F021E68(a_pFile, a_szName);
}

void TUnk7F02132C::Unk7F021A2C()
{
    while (!m_oList0C.IsEmpty()) {
        TUnk7F021D50 *pEntry = m_oList0C.PopBack();
        if (pEntry)
            delete pEntry;
    }
}

void TUnk7F02132C::Update(TFLOAT a_fDeltaTime)
{
    if (m_iUnk14 != 0)
        return;
    T2DList<AAnimatableObject>::Iterator it = m_oList04.Begin(), end = m_oList04.End();
    while (it != end) {
        AAnimatableObject *pObject = it;
        pObject->Unk7F0206E8(a_fDeltaTime);
        it++;
    }
}

template <> TBOOL T2DList<AAnimatableObject>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> AAnimatableObject *T2DList<AAnimatableObject>::PopFront()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pNext;
    AAnimatableObject *pItem = AAnimatableObject::FromListNode(static_cast<T2DList<AAnimatableObject>::Node *>(pNode));
    pItem->GetListNode().Remove();
    return pItem;
}

template <> void T2DList<AAnimatableObject>::DeleteAll()
{
    while (!IsEmpty()) {
        AAnimatableObject *pObject = PopFront();
        if (pObject)
            delete pObject;
    }
}

template <> TBOOL T2DList<TUnk7F021D50>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> TUnk7F021D50 *T2DList<TUnk7F021D50>::PopFront()
{
    TUnk7F021D50 *pItem = static_cast<TUnk7F021D50 *>(m_oRoot.m_pNext);
    pItem->Remove();
    return pItem;
}

template <> void T2DList<TUnk7F021D50>::DeleteAll()
{
    while (!IsEmpty()) {
        TUnk7F021D50 *pEntry = PopFront();
        if (pEntry)
            delete pEntry;
    }
}

template <> void T2DList<AAnimatableObject>::PushBack(AAnimatableObject *a_pItem)
{
    T2GenericDList::Node *pRoot = &m_oRoot;
    T2GenericDList::Node *pBefore = pRoot;
    a_pItem->GetListNode().InsertBefore(pBefore);
}

template <> T2DList<TUnk7F021D50>::Iterator T2DList<TUnk7F021D50>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> T2DList<TUnk7F021D50>::Iterator T2DList<TUnk7F021D50>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <> void T2DList<TUnk7F021D50>::PushBack(TUnk7F021D50 *a_pItem)
{
    a_pItem->InsertBefore(&m_oRoot);
}

template <> TUnk7F021D50 *T2DList<TUnk7F021D50>::PopBack()
{
    TUnk7F021D50 *pItem = static_cast<TUnk7F021D50 *>(m_oRoot.m_pPrev);
    pItem->Remove();
    return pItem;
}

template <> T2DList<AAnimatableObject>::Iterator T2DList<AAnimatableObject>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> T2DList<AAnimatableObject>::Iterator T2DList<AAnimatableObject>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

TUnk7F021D50::TUnk7F021D50()
{
    m_oSets.m_iCount = 0;
    for (TINT i = 0; i < 4; i++)
        m_oSets.m_aSets[i] = TNULL;
    m_pUnk20 = TNULL;
}

TUnk7F021D50::~TUnk7F021D50()
{
    Unk7F0227B8();
    for (TINT i = 3; i >= 0; i--)
        m_oSets.m_aSets[i] = TNULL;
    m_strName.Release(TNULL);
}

void TUnk7F021D50::Unk7F0227B8()
{
    m_oSets.Unk7F0229A8();
}

TRef<ANamedAnimationSet> TUnk7F021D50::Unk7F022808()
{
    return TRef<ANamedAnimationSet>(m_oSets.m_aSets[0]);
}

TUnk7F021D50::SetRef TUnk7F021D50::Unk7F022838(const TPString8 *a_pName)
{
    TINT i = 0;
    while (i < m_oSets.m_iCount) {
        ANamedAnimationSet *pSet = m_oSets.m_aSets[i];
        if (pSet->m_strName == *a_pName)
            return SetRef(pSet);
        i++;
    }
    return SetRef();
}

TBOOL TUnk7F021D50Sets::Unk7F0228EC(TINT a_iUnk) const
{
    return m_iCount == a_iUnk;
}

void TUnk7F021D50Sets::Unk7F022900(const TRef<ANamedAnimationSet> &a_rSet)
{
    TRef<ANamedAnimationSet> *pSlot = &m_aSets[m_iCount];
    *pSlot = a_rSet;
    m_iCount++;
}

void TUnk7F021D50Sets::Unk7F0229A8()
{
    TINT i = 0;
    while (i < m_iCount) {
        TRef<ANamedAnimationSet> ref;
        ref = m_aSets[i];
        m_aSets[i] = ref;
        i++;
    }
    m_iCount = 0;
}

void TUnk7F021D50::Unk7F021E68(TFile *a_pFile, const TCHAR *a_szName)
{
    TTRB oTrb;
    if (oTrb.Load(a_pFile, 0) != TTRB::ERROR_OK)
        return;
    void *pSymbol = oTrb.GetSymbolAddress("Main");
    if (pSymbol == TNULL)
        return;
    PProperties oProps;
    {
        const TString8 *pName = m_strName;
        if ((TUINT)pName->m_iExcessLen >> 8 <= 0) {
            TPString8 strNew = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szName, 0);
            m_strName = strNew;
        }
    }
    {
        if (PProperties::Unk7F2854F0(pSymbol, oProps) != TFALSE) {
            PProperties *pInclude = oProps.Unk7F2862CC(g_strInclude);
            TPString8 strName;
            pInclude->GetRequiredPropertyValue(strName, g_strName);
            TString8 strPath;
            strPath.Format("%s%s.ini", lbl_80195688[0].GetString8().m_pBuffer, strName.GetString8().m_pBuffer);
            TPString8 strPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), strPath, 0);
            TString8 strFile(strPooled.GetString8().m_pBuffer, 0);
            m_pUnk20 = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F088(strFile);

            TBOOL bFound = TFALSE;
            TPString8 strSubName;
            void *pState = oProps.m_llProperties.Begin();
            if (pInclude->GetRequiredPropertyValue(strSubName, g_strInclude) != TFALSE) {
                TString8 strSubPath;
                strSubPath.Format("%s%s", lbl_8019568C[0].GetString8().m_pBuffer, strSubName.GetString8().m_pBuffer);
                PPropertyReader oReader;
                PProperties oIncluded;
                if (oReader.Unk7F287CBC(strSubPath, oIncluded, TNULL, 0) != TFALSE) {
                    void *pSubState = oIncluded.m_llProperties.Begin();
                    PProperties *pSet;
                    while ((pSet = oIncluded.Unk7F285CBC(g_strNamedAnimationSet, &pSubState)) != TNULL) {
                        Unk7F022520(pSet);
                        bFound = TTRUE;
                    }
                }
                oReader.Unk7F287240(2);
            }
            pState = oProps.m_llProperties.Begin();
            PProperties *pSet;
            while ((pSet = oProps.Unk7F285CBC(g_strNamedAnimationSet, &pState)) != TNULL) {
                Unk7F022520(pSet);
                bFound = TTRUE;
            }
            if (bFound == TFALSE)
                Unk7F022520(TNULL);
        } else {
            TString8 strPath;
            strPath.Format("%s.trb", lbl_80195688[0].GetString8().m_pBuffer, a_szName);
            TPString8 strPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), strPath, 0);
            TString8 strFile(strPooled.GetString8().m_pBuffer, 0);
            m_pUnk20 = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F088(strFile);
            Unk7F022520(TNULL);
        }
    }
}

TBOOL TUnk7F021D50::Unk7F022520(PProperties *a_pProperties)
{
    TUnk7F021D50Sets oSet;
    TSkeleton *pSkeleton = m_pUnk20->m_pUnk04->m_pUnk10;

    if (a_pProperties != TNULL) {
        TPString8 strName;
        a_pProperties->GetRequiredPropertyValue(strName, g_strName);
        SetRef oFound = Unk7F022838(&strName);
        oSet.m_aSets[0] = oFound;
    }
    if (oSet.Unk7F0228EC(0)) {
        ANamedAnimationSet *pSet = new ANamedAnimationSet(&lbl_80197624);
        oSet.m_aSets[0] = pSet;
        m_oSets.Unk7F022900(oSet.m_aSets[0]);
    }
    if (a_pProperties != TNULL)
        return oSet.m_aSets[0]->Unk7F023C48(a_pProperties, pSkeleton);
    return TTRUE;
}

TDEFINE_CLASS_NORUNTIME(AAnimationBreakpoint, TObject, 0x10000, 1);

AAnimationBreakpoint::AAnimationBreakpoint()
{
    m_fTime = 0.0f;
}

AAnimationBreakpoint *AAnimationBreakpoint::CreateBreakpoint(const TPString8 &a_rcType, TBOOL a_bTimed)
{
    TString8 oName;
    oName.Format("AAnimationBreakpoint%s", a_rcType.GetString8().m_pBuffer);
    TString8 *pName = &oName;
    const TClass *pClass = TClass::Find(pName->m_pBuffer, &ms_oClass);
    if (pClass == TNULL)
        return TNULL;
    AAnimationBreakpoint *pBreakpoint = (AAnimationBreakpoint *)pClass->CreateObject();
    if (a_bTimed == TFALSE)
        pBreakpoint->m_fTime = -1.0f;
    return pBreakpoint;
}

AAnimationBreakpoint *AAnimationBreakpoint::Unk7F022B1C(const PProperties *a_pProperties, TBOOL a_bTimed)
{
    TPString8 oType;
    a_pProperties->GetRequiredPropertyValue(oType, g_strType);
    AAnimationBreakpoint *pBreakpoint = CreateBreakpoint(oType, a_bTimed);
    pBreakpoint->Create(a_pProperties);
    return pBreakpoint;
}

TBOOL AAnimationBreakpoint::Create(const PProperties *a_pProperties)
{
    if (m_fTime != -1.0f)
        a_pProperties->GetRequiredPropertyValue(m_fTime, g_strTime);
    return TTRUE;
}

TBOOL AAnimationBreakpoint::SetTime(TFLOAT a_fTime)
{
    if (m_fTime != -1.0f)
        m_fTime = a_fTime;
    return TTRUE;
}
