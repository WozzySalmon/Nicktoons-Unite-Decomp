// Unit 0x7F02132C-0x7F021D50: TUnk7F02132C, the animatable-object manager.
#include <new>
#include "toshi/TTextureFactory.h"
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
#include "toshi/TManagedModel.h"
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
    AAnimatableObject *pRoot = static_cast<AAnimatableObject *>(&m_oRoot);
    a_pItem->InsertBefore(pRoot);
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

TUnk7F02132C::TUnk7F02132C()
{
    m_iUnk14 = 0;
    m_pTrb18 = TNULL;
    m_pMain1C = TNULL;
}

TUnk7F02132C::~TUnk7F02132C()
{
    m_oList04.DeleteAll();
    m_oList0C.DeleteAll();
}

// The model types folder (nothing left in the code reads it).
const TCHAR *g_szUnk8019567C __asm__("lbl_8019567C") = "data\\modeltypes\\";

TBOOL TUnk7F02132C::Init(const TCHAR *a_szFile)
{
    if (a_szFile) {
        m_pTrb18 = new TTRB;
        if (m_pTrb18->Load(a_szFile, 0) == TTRB::ERROR_OK)
            m_pMain1C = (TUnk7F02132C::Data *)m_pTrb18->GetSymbolAddress("Main");
    }
    return TTRUE;
}

// The original's .rodata has these strings after Init's, from a debug dump of
// the sound breakpoints that the linker stripped.
static TSTRIPPED const TCHAR *Unk7F02132C_StrippedDumpString(TINT a_iIndex)
{
    if (a_iIndex == 0)
        return "CurrentSoundBPs.txt";
    if (a_iIndex == 1)
        return "Dumped breakpoints for model [%s]\n";
    return "=unknown=";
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
    if (pObject->Unk7F020AA0((TUnk7F021D50 *)a_pFound, a_iUnk1, a_iUnk2))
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
        while (j < oBreakpoints.m_iNumElements) {
            AAnimationBreakpointSound *pBreakpoint = ((AAnimationBreakpointSound **)oBreakpoints.m_poElements)[j];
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
        ++it;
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
        pObject->Update(a_fDeltaTime);
        ++it;
    }
}
