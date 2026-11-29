// Unit 0x7F0238EC-0x7F024610 (was game/Unk7F0238EC.cpp): ANamedAnimationSet
// (include/game/ANamedAnimationSet.h), a set of named animations as in
// OpenBarnyard, with the T2Map template copies GCC writes in this unit.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/PPropertyReader.h"
#include "game/ATimmyWeapon.h"
#include "game/ANamedAnimationSet.h"

// The pooled strings this unit reads (filled in by TPString8Initialiser).
extern TPString8 g_strName __asm__("lbl_80196CFC");
extern TPString8 lbl_80196D00;
extern TPString8 lbl_80197140;
extern T2GlobalAllocator lbl_80197624;

static inline T2Allocator *DefaultAllocator()
{
    T2Allocator *pAllocator = &lbl_80197624;
    return pAllocator;
}

TClass *ANamedAnimationSet::GetClass() const { return &ms_oClass; }
TObject *ANamedAnimationSet::CreateTObject() { return new ANamedAnimationSet(); }
TObject *ANamedAnimationSet::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANamedAnimationSet(); }
void ANamedAnimationSet::InitialiseClass() {}
void ANamedAnimationSet::DeinitialiseClass() {}
TClass ANamedAnimationSet::ms_oClass("ANamedAnimationSet", &TObject::ms_oClass, ANamedAnimationSet::CreateTObject, ANamedAnimationSet::CreateTObjectInPlace,
                       ANamedAnimationSet::InitialiseClass, ANamedAnimationSet::DeinitialiseClass, 0x10000,
                       sizeof(ANamedAnimationSet), 4);

ANamedAnimationSet::ANamedAnimationSet()
    : m_oMap(DefaultAllocator()), m_pAllocator(DefaultAllocator())
{
}

ANamedAnimationSet::ANamedAnimationSet(T2Allocator *a_pAllocator)
    : m_oMap(a_pAllocator), m_pAllocator(a_pAllocator)
{
}

ANamedAnimationSet::~ANamedAnimationSet()
{
    for (;;) {
        if (m_oMap.IsEmpty())
            break;
        Map::Iterator it = m_oMap.Begin();
        TUnk7F022F6C *pAnimation = it->m_Second;
        pAnimation->m_iUnk44 = 0;
        if (pAnimation)
            pAnimation->Unk7F022FFC(3);
        m_oMap.Remove(it);
    }
}

void ANamedAnimationSet::Unk7F023B34(TUnk7F022F6C *a_pAnimation)
{
    TUnk7F022F6C *pAnimation = a_pAnimation;
    m_oMap.Insert(pAnimation->m_oExportedName, pAnimation);
}

void ANamedAnimationSet::Unk7F023B6C(TUnk7F022F6C *a_pAnimation)
{
    Map::Node *pNode = static_cast<Map::Node *>(m_oMap.m_oRoot.m_pLeft);
    Map::Node *pFound = reinterpret_cast<Map::Node *>(&m_oMap.m_oRoot);
    if (pNode != &T2GenericRedBlackTree::ms_oNil) {
        for (;;) {
            TINT iCmp = pNode->m_Value.m_First.Compare(a_pAnimation->m_oExportedName);
            if (iCmp == 0) {
                pFound = pNode;
                break;
            }
            pNode = static_cast<Map::Node *>(iCmp > 0 ? pNode->m_pLeft : pNode->m_pRight);
            if (pNode == &T2GenericRedBlackTree::ms_oNil)
                break;
        }
    }
    Map::Iterator it(pFound);
    Map::Iterator oEnd = m_oMap.End();
    TBOOL bValid = it != oEnd;
    if (bValid && it->m_Second->m_iUnkC == 0)
        m_oMap.Remove(it);
}

TBOOL ANamedAnimationSet::Unk7F023C48(const PProperties *a_pProperties, TSkeleton *a_pSkeleton)
{
    TPString8 strName;
    TUnk7F022F6C *pNull;
    void *it;
    a_pProperties->GetRequiredPropertyValue(strName, g_strName);
    m_strName = strName;

    if (!Unk7F023EA8()) {
        TUINT8 aUnused[0x48];
        TUnk7F022F6C *pUnused = (TUnk7F022F6C *)aUnused;
        new (pUnused) TUnk7F022F6C(m_pAllocator);
        pNull = new TUnk7F022F6C(m_pAllocator);
        pNull->Unk7F02312C();
        m_oMap.Insert(lbl_80197140, pNull);
        pUnused->Unk7F022FFC(2);
    }

    it = *(void **)((const TUINT8 *)a_pProperties + 0xC);
    PProperties *pValue;
    while ((pValue = a_pProperties->Unk7F285CBC(lbl_80196D00, &it)) != TNULL)
        Unk7F023DB4(pValue, a_pSkeleton);

    return TTRUE;
}

TBOOL ANamedAnimationSet::Unk7F023DB4(const PProperties *a_pProperties, TSkeleton *a_pSkeleton)
{
    TPString8 strName;
    a_pProperties->GetRequiredPropertyValue(strName, g_strName);
    TUnk7F022F6C *pAnimation = new TUnk7F022F6C(m_pAllocator);
    pAnimation->m_iUnk44 = 1;
    TBOOL bResult = pAnimation->Unk7F02338C(a_pProperties, a_pSkeleton);
    if (bResult) {
        m_oMap.Insert(strName, pAnimation);
    } else {
        pAnimation->m_iUnk44 = bResult;
        if (pAnimation)
            pAnimation->Unk7F022FFC(3);
    }
    return bResult;
}

TUnk7F022F6C *ANamedAnimationSet::Unk7F023EA8()
{
    return Unk7F023ECC(lbl_80197140);
}

TUnk7F022F6C *ANamedAnimationSet::Unk7F023ECC(const TPString8 &a_rName)
{
    Map::Node *pNode = static_cast<Map::Node *>(m_oMap.m_oRoot.m_pLeft);
    Map::Node *pFound = reinterpret_cast<Map::Node *>(&m_oMap.m_oRoot);
    if (pNode != &T2GenericRedBlackTree::ms_oNil) {
        for (;;) {
            TINT iCmp = pNode->m_Value.m_First.Compare(a_rName);
            if (iCmp == 0) {
                pFound = pNode;
                break;
            }
            pNode = static_cast<Map::Node *>(iCmp > 0 ? pNode->m_pLeft : pNode->m_pRight);
            if (pNode == &T2GenericRedBlackTree::ms_oNil)
                break;
        }
    }
    Map::Iterator it(pFound);
    Map::Iterator oEnd = m_oMap.End();
    TBOOL bValid = it != oEnd;
    if (bValid)
        return it->m_Second;
    return TNULL;
}

TUnk7F022F6C *ANamedAnimationSet::Unk7F023F90(const TCHAR *a_szName)
{
    Map::Iterator it = m_oMap.Begin();
    Map::Iterator oEnd = m_oMap.End();
    for (;;) {
        TBOOL bValid = it != oEnd;
        if (!bValid)
            break;
        TUnk7F022F6C *pAnimation = it->m_Second;
        const TString8 *pString = pAnimation->m_oName.m_pPtr ? &pAnimation->m_oName.m_pPtr->m_oString : &TPString8::ms_sEmpty;
        if (pString->CompareNoCase(a_szName, -1) == 0)
            return pAnimation;
        ++it;
    }
    return TNULL;
}

TINT ANamedAnimationSet::Unk7F024040()
{
    TINT iCount = 0;
    Map::Iterator it = m_oMap.Begin();
    Map::Iterator oEnd = m_oMap.End();
    for (;;) {
        TBOOL bValid = it != oEnd;
        if (!bValid)
            break;
        if (it->m_Second->m_iUnkC == 0)
            iCount++;
        ++it;
    }
    return iCount;
}

TUnk7F022F6C *ANamedAnimationSet::Unk7F0240C8(TINT a_iIndex)
{
    TINT iIndex = 0;
    Map::Iterator it = m_oMap.Begin();
    Map::Iterator oEnd = m_oMap.End();
    for (;;) {
        TBOOL bValid = it != oEnd;
        if (!bValid)
            break;
        TUnk7F022F6C *pAnimation = it->m_Second;
        if (pAnimation->m_iUnkC == 0) {
            if (iIndex == a_iIndex)
                return pAnimation;
            iIndex++;
        }
        ++it;
    }
    return TNULL;
}
