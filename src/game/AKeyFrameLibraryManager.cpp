// Unit 0x7F052BAC-0x7F053798 (was game/Unk7F051598.cpp): the
// AKeyFrameLibraryManager part of this unit. The other functions in this
// unit are still the original's code.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRenderInterface.h"
#include "game/AKeyFrameLibraryManager.h"

TClass *AKeyFrameLibraryManager::GetClass() const { return &ms_oClass; }
TObject *AKeyFrameLibraryManager::CreateTObject() { return new AKeyFrameLibraryManager(); }
TObject *AKeyFrameLibraryManager::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AKeyFrameLibraryManager(); }
void AKeyFrameLibraryManager::InitialiseClass() {}
void AKeyFrameLibraryManager::DeinitialiseClass() {}
TClass AKeyFrameLibraryManager::ms_oClass("AKeyFrameLibraryManager", &TObject::ms_oClass, AKeyFrameLibraryManager::CreateTObject, AKeyFrameLibraryManager::CreateTObjectInPlace,
                       AKeyFrameLibraryManager::InitialiseClass, AKeyFrameLibraryManager::DeinitialiseClass, 0x10000,
                       sizeof(AKeyFrameLibraryManager), 4);

extern T2GlobalAllocator lbl_80197624;

// GCC writes the map's members out of line in this unit, as in the original.
// Only the copies the original emits are instantiated here.
typedef T2Pair<TString8, TKeyframeLibrary *, Unk7F0534E4Comparator> PairUnk;
typedef T2RedBlackTree<PairUnk, PairUnk> TreeUnk;
typedef T2Map<TString8, TKeyframeLibrary *, Unk7F0534E4Comparator> MapUnk;

// The map's members are explicit specialisations: declared here, defined
// after the manager's functions in the order the original has them.
template<> TreeUnk::T2RedBlackTree(T2Allocator *a_pAllocator);
template<> TreeUnk::~T2RedBlackTree();
template<> MapUnk::T2Map(T2Allocator *a_pAllocator);
template<> MapUnk::~T2Map();
template<> MapUnk::Iterator MapUnk::Begin();
template<> MapUnk::Iterator MapUnk::End();
template<> void MapUnk::Remove(Iterator a_oIterator);
template<> TreeUnk::Iterator TreeUnk::Insert(const PairUnk &a_rValue);
template<> void TreeUnk::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd);
template<> void MapUnk::Clear();
template<> AKeyFrameLibraryManager::LibraryMap::Iterator
AKeyFrameLibraryManager::LibraryMap::Insert(const TString8 &a_rKey, TKeyframeLibrary *const &a_rValue);

// The singleton pointer this class uses lives in the game's .sdata.
template<>
AKeyFrameLibraryManager *TSingleton<AKeyFrameLibraryManager>::ms_pSingleton = TNULL;

static inline TKeyframeLibraryManager *GetLibraryManager()
{
    return &TRenderInterface::GetSingleton()->m_oKeyframeLibraryManager;
}

// Finds a library by its C string name, converting it to a TString8 key
// for each comparison.
static inline AKeyFrameLibraryManager::LibraryMap::Iterator FindLibrary(AKeyFrameLibraryManager::LibraryMap &a_rLibraries, const TCHAR *const &a_szKey)
{
    AKeyFrameLibraryManager::LibraryMap::Node *pNode = static_cast<AKeyFrameLibraryManager::LibraryMap::Node *>(a_rLibraries.m_oRoot.m_pLeft);
    while (pNode != &T2GenericRedBlackTree::ms_oNil) {
        TINT iCmp = Unk7F0534E4Comparator::Compare(pNode->m_Value.m_First, a_szKey);
        if (iCmp == 0) {
            AKeyFrameLibraryManager::LibraryMap::Iterator it(pNode);
            return it;
        }
        pNode = static_cast<AKeyFrameLibraryManager::LibraryMap::Node *>(iCmp > 0 ? pNode->m_pLeft : pNode->m_pRight);
    }
    return static_cast<AKeyFrameLibraryManager::LibraryMap::Node *>(&a_rLibraries.m_oRoot);
}

AKeyFrameLibraryManager::AKeyFrameLibraryManager()
    : m_oLibraries(&lbl_80197624)
{
    m_oMutex.Create();
}

AKeyFrameLibraryManager::~AKeyFrameLibraryManager()
{
    UnloadAllLibraries();
    m_oMutex.Destroy();
}

void AKeyFrameLibraryManager::UnloadAllLibraries()
{
    TMutexLock oLock(&m_oMutex);
    LibraryMap::Node *pNode = m_oLibraries.Begin().GetNode();
    LibraryMap::Node *pEnd = m_oLibraries.End().GetNode();
    LibraryMap::Node *pCurrent = TNULL;
    while (pNode != pEnd) {
        pCurrent = pNode;
        pNode = static_cast<LibraryMap::Node *>(T2GenericRedBlackTree::GetSuccessorOf(pCurrent));
        oLock.Destroy();
        UnloadLibrary(pCurrent);
        oLock.Create(&m_oMutex);
    }
    m_oLibraries.Clear();
}

TBOOL AKeyFrameLibraryManager::UnrefLibrary(const TCHAR *a_szName)
{
    LibraryMap::Iterator it = FindLibrary(m_oLibraries, a_szName);
    LibraryMap::Node *pEnd = m_oLibraries.End().GetNode();
    if (it.GetNode() != pEnd) {
        GetLibraryManager()->UnloadLibrary(it->m_Second);
        m_oLibraries.Remove(it);
    }
}

void AKeyFrameLibraryManager::UnloadLibrary(LibraryMap::Node *&a_rpNode)
{
    TMutexLock oLock(&m_oMutex);
    LibraryMap::Node *pEnd = m_oLibraries.End().GetNode();
    if (a_rpNode != pEnd) {
        GetLibraryManager()->UnloadLibrary(a_rpNode->m_Value.m_Second);
        m_oLibraries.Remove(LibraryMap::Iterator(a_rpNode));
    }
}

TBOOL AKeyFrameLibraryManager::LoadLibrary(const TCHAR *a_szName, TTRB *a_pTRB)
{
    TMutexLock oLock(&m_oMutex);

    {
        LibraryMap::Iterator it = FindLibrary(m_oLibraries, a_szName);
        LibraryMap::Iterator oEnd = m_oLibraries.End();
        if (it != oEnd)
            return TTRUE;
    }

    TRenderInterface *pRenderInterface = TRenderInterface::GetSingleton();
    TString8 sPath;
    sPath.Format("%s.tkl", a_szName);
    TKeyframeLibrary *pLibrary = pRenderInterface->m_oKeyframeLibraryManager.LoadLibrary(sPath.m_pBuffer);
    if (pLibrary != TNULL) {
        m_oLibraries.Insert(TString8(a_szName, TNULL), pLibrary);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AKeyFrameLibraryManager::LoadLibrary(TFile *a_pFile, const TCHAR *a_szName)
{
    TMutexLock oLock(&m_oMutex);

    {
        LibraryMap::Iterator it = FindLibrary(m_oLibraries, a_szName);
        LibraryMap::Iterator oEnd = m_oLibraries.End();
        if (it != oEnd)
            return TTRUE;
    }

    TRenderInterface *pRenderInterface = TRenderInterface::GetSingleton();
    TString8 sPath;
    sPath.Format("%s.tkl", a_szName);
    TKeyframeLibrary *pLibrary = pRenderInterface->m_oKeyframeLibraryManager.LoadLibrary(a_pFile);
    if (pLibrary != TNULL) {
        m_oLibraries.Insert(TString8(a_szName, TNULL), pLibrary);
        return TTRUE;
    }
    return TFALSE;
}

template<> TreeUnk::T2RedBlackTree(T2Allocator *a_pAllocator)
    : T2GenericRedBlackTree(a_pAllocator)
{
}

template<> TreeUnk::~T2RedBlackTree()
{
}

template<> MapUnk::T2Map(T2Allocator *a_pAllocator)
    : TreeUnk(a_pAllocator)
{
}

template<> MapUnk::~T2Map()
{
}

template<> MapUnk::Iterator MapUnk::Begin()
{
    return TreeUnk::Begin();
}

template<> MapUnk::Iterator MapUnk::End()
{
    return TreeUnk::End();
}

template<>
void TreeUnk::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Iterator it = *a_pIt;
    while (it != *a_pEnd) {
        Node *pNode = it.GetNode();
        ++it;
        Delete(pNode);
    }
}

template<>
void MapUnk::Clear()
{
    Iterator it = Begin();
    Iterator end = End();
    this->DeleteNodes(&it, &end);
}

template<> void MapUnk::Remove(Iterator a_oIterator)
{
    Node *pDeleted = static_cast<Node *>(DeleteNode(a_oIterator.m_pNode));
    m_pAllocator->Delete(pDeleted);
}

template<> TreeUnk::Iterator TreeUnk::Insert(const PairUnk &a_rValue)
{
    Node *pNode = m_pAllocator->New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = static_cast<Node *>(PairUnk::Compare(pCurrent->m_Value, a_rValue) > 0 ? pCurrent->m_pLeft : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || PairUnk::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template<>
AKeyFrameLibraryManager::LibraryMap::Iterator
AKeyFrameLibraryManager::LibraryMap::Insert(const TString8 &a_rKey, TKeyframeLibrary *const &a_rValue)
{
    Pair oPair(a_rKey);
    Pair *pPair = &oPair;
    pPair->m_Second = a_rValue;
    return Tree::Insert(oPair);
}
