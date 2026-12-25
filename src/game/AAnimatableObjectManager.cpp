// Unit 0x7F02132C-0x7F021D50: AAnimatableObjectManager, the animatable-object manager.
#include <new>
#include "toshi/TTextureFactory.h"
#include "game/AAnimationBreakpoint.h"
#include "game/AAnimationBreakpointSound.h"
#include "game/AApplication.h"
#include "game/AAnimatableObjectType.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/AModelManager.h"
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

template <> TBOOL T2DList<AAnimatableObjectType>::IsEmpty() const;

template <> AAnimatableObjectType *T2DList<AAnimatableObjectType>::PopFront();

template <> void T2DList<AAnimatableObjectType>::DeleteAll();

template <> T2DList<AAnimatableObjectType>::Iterator T2DList<AAnimatableObjectType>::Begin() const;

template <> T2DList<AAnimatableObjectType>::Iterator T2DList<AAnimatableObjectType>::End() const;

template <> void T2DList<AAnimatableObjectType>::PushBack(AAnimatableObjectType *);

template <> AAnimatableObjectType *T2DList<AAnimatableObjectType>::PopBack();

// The pooled property names, filled in by TPString8Initialiser tables.
extern TPString8 g_strInclude __asm__("g_strInclude");
extern TPString8 g_strName __asm__("g_strName");
extern TPString8 g_strNamedAnimation __asm__("g_strModel");
extern TPString8 g_strNamedAnimationSet __asm__("g_strNamedAnimationSet");
extern TPString8 g_strSound __asm__("g_strSound");
extern TPString8 g_strType __asm__("g_strType");
extern TPString8 g_strTime __asm__("g_strTime");

AAnimatableObjectManager::AAnimatableObjectManager()
{
    m_iPaused = 0;
    m_pTrb18 = TNULL;
    m_pMain1C = TNULL;
}

AAnimatableObjectManager::~AAnimatableObjectManager()
{
    m_oList04.DeleteAll();
    m_oList0C.DeleteAll();
}

// The model types folder (nothing left in the code reads it).
const TCHAR *g_szModelTypesFolder __asm__("g_szModelTypesFolder") = "data\\modeltypes\\";

TBOOL AAnimatableObjectManager::Init(const TCHAR *a_szFile)
{
    if (a_szFile) {
        m_pTrb18 = new TTRB;
        if (m_pTrb18->Load(a_szFile, 0) == TTRB::ERROR_OK)
            m_pMain1C = (AAnimatableObjectManager::Data *)m_pTrb18->GetSymbolAddress("Main");
    }
    return TTRUE;
}

// The sound breakpoints' dump file and a null after it (nothing left in the
// code reads them).
const TCHAR *g_aszCurrentSoundBPs[2] __asm__("g_aszCurrentSoundBPs") = { "CurrentSoundBPs.txt", TNULL };

// The original's .rodata has these strings next, from a debug dump of the
// sound breakpoints that the linker stripped.
static TSTRIPPED const TCHAR *AAnimatableObjectManager_StrippedDumpString(TINT a_iIndex)
{
    if (a_iIndex == 0)
        return "Dumped breakpoints for model [%s]\n";
    return "=unknown=";
}

void AAnimatableObjectManager::Shutdown()
{
    if (m_pTrb18) {
        delete m_pTrb18;
        m_pTrb18 = TNULL;
        m_pMain1C = TNULL;
    }
}

void AAnimatableObjectManager::DeleteTypes()
{
    m_oList0C.DeleteAll();
}

AAnimatableObject *AAnimatableObjectManager::CreateObjectFromType(void *a_pFound, TINT a_iUnk1, TINT a_iUnk2)
{
    AAnimatableObject *pObject = new AAnimatableObject;
    m_oList04.PushBack(pObject);
    if (pObject->CreateFromType((AAnimatableObjectType *)a_pFound, a_iUnk1, a_iUnk2))
        AddBreakpoints(pObject);
    return pObject;
}

AAnimatableObject *AAnimatableObjectManager::CreateObjectFromModel(const TCHAR *a_szName, TINT a_iUnk1, TINT a_iUnk2)
{
    AAnimatableObject *pObject = new AAnimatableObject;
    m_oList04.PushBack(pObject);
    if (pObject->CreateFromModel(a_szName, a_iUnk1, a_iUnk2))
        AddBreakpoints(pObject);
    return pObject;
}

void AAnimatableObjectManager::AddBreakpoints(AAnimatableObject *a_pObject)
{
    if (m_pMain1C == TNULL)
        return;
    TString8 *pName = a_pObject->GetModelRef()->GetModelName();
    for (TINT i = 0; i < m_pMain1C->m_iCount; i++) {
        if (pName->CompareNoCase(m_pMain1C->m_pEntries[i].m_szModel, -1) != 0)
            continue;
        ANamedAnimation *pAnimation = a_pObject->m_oAnimations.GetNamedAnimationSet()->FindByExportedName(m_pMain1C->m_pEntries[i].m_szAnimation);
        if (pAnimation == TNULL)
            continue;
        TBOOL bFound = TFALSE;
        for (TINT j = 0; j < pAnimation->m_oBreakpoints.Size(); j++) {
            AAnimationBreakpointSound *pBreakpoint = (AAnimationBreakpointSound *)pAnimation->m_oBreakpoints.At(j);
            if (pBreakpoint->GetClass() == &AAnimationBreakpointSound::ms_oClass &&
                pBreakpoint->m_iSoundId == m_pMain1C->m_pEntries[i].m_iSound &&
                pBreakpoint->m_fTime == m_pMain1C->m_pEntries[i].m_fTime) {
                bFound = TTRUE;
                break;
            }
        }
        if (bFound == TFALSE) {
            AAnimationBreakpoint *pBreakpoint = AAnimationBreakpoint::CreateBreakpoint(g_strSound, TTRUE);
            static_cast<AAnimationBreakpointSound *>(pBreakpoint)->SetSound(m_pMain1C->m_pEntries[i].m_iSound, m_pMain1C->m_pEntries[i].m_fTime);
            pAnimation->AddBreakpoint(pBreakpoint, a_pObject->GetModelRef()->GetSkeleton());
        }
    }
}

void AAnimatableObjectManager::DestroyObject(void *a_pObject)
{
    if (a_pObject) {
        static_cast<T2DList<AAnimatableObject>::Node *>((AAnimatableObject *)a_pObject)->Remove();
        delete (AAnimatableObject *)a_pObject;
    }
}

void *AAnimatableObjectManager::FindType(const TPString8 *a_pName)
{
    T2DList<AAnimatableObjectType>::Iterator it = m_oList0C.Begin(), end = m_oList0C.End();
    while (it != end) {
        AAnimatableObjectType *pEntry = it;
        if (pEntry->m_strName == *a_pName)
            return pEntry;
        ++it;
    }
    return TNULL;
}

void AAnimatableObjectManager::AddType(TFile *a_pFile, const TCHAR *a_szName)
{
    AAnimatableObjectType *pEntry = new AAnimatableObjectType;
    m_oList0C.PushBack(pEntry);
    pEntry->Load(a_pFile, a_szName);
}

void AAnimatableObjectManager::RemoveAllTypes()
{
    while (!m_oList0C.IsEmpty()) {
        AAnimatableObjectType *pEntry = m_oList0C.PopBack();
        if (pEntry)
            delete pEntry;
    }
}

void AAnimatableObjectManager::Update(TFLOAT a_fDeltaTime)
{
    if (m_iPaused != 0)
        return;
    T2DList<AAnimatableObject>::Iterator it = m_oList04.Begin(), end = m_oList04.End();
    while (it != end) {
        AAnimatableObject *pObject = it;
        pObject->Update(a_fDeltaTime);
        ++it;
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

template <> TBOOL T2DList<AAnimatableObjectType>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> AAnimatableObjectType *T2DList<AAnimatableObjectType>::PopFront()
{
    AAnimatableObjectType *pItem = static_cast<AAnimatableObjectType *>(m_oRoot.m_pNext);
    pItem->Remove();
    return pItem;
}

template <> void T2DList<AAnimatableObjectType>::DeleteAll()
{
    while (!IsEmpty()) {
        AAnimatableObjectType *pEntry = PopFront();
        if (pEntry)
            delete pEntry;
    }
}

template <> void T2DList<AAnimatableObject>::PushBack(AAnimatableObject *a_pItem)
{
    AAnimatableObject *pRoot = static_cast<AAnimatableObject *>(&m_oRoot);
    a_pItem->InsertBefore(pRoot);
}

template <> T2DList<AAnimatableObjectType>::Iterator T2DList<AAnimatableObjectType>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> T2DList<AAnimatableObjectType>::Iterator T2DList<AAnimatableObjectType>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <> void T2DList<AAnimatableObjectType>::PushBack(AAnimatableObjectType *a_pItem)
{
    a_pItem->InsertBefore(&m_oRoot);
}

template <> AAnimatableObjectType *T2DList<AAnimatableObjectType>::PopBack()
{
    AAnimatableObjectType *pItem = static_cast<AAnimatableObjectType *>(m_oRoot.m_pPrev);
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
