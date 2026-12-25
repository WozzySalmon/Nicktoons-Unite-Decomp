// Unit 0x7F0238EC-0x7F024610 (was game/ANamedAnimationSet.cpp): ANamedAnimationSet
// (include/game/ANamedAnimationSet.h), a set of named animations as in
// OpenBarnyard, with the T2Map template copies GCC writes in this unit.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/PPropertyReader.h"
#include "game/ATimmyWeapon.h"
#include "game/ANamedAnimationSet.h"

// The pooled strings this unit reads (filled in by TPString8Initialiser).
extern TPString8 g_strName __asm__("g_strName");
extern TPString8 g_strPooledNamedAnimation;
extern TPString8 g_strNull;
extern T2GlobalAllocator g_oGlobalAllocator;

static inline T2Allocator *DefaultAllocator()
{
    T2Allocator *pAllocator = &g_oGlobalAllocator;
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
        ANamedAnimation *pAnimation = it->m_Second;
        pAnimation->m_iOwnedBySet = 0;
        delete pAnimation;
        m_oMap.Remove(it);
    }
}

void ANamedAnimationSet::AddAnimation(ANamedAnimation *a_pAnimation)
{
    ANamedAnimation *pAnimation = a_pAnimation;
    m_oMap.Insert(pAnimation->m_oName, pAnimation);
}

void ANamedAnimationSet::RemoveAnimation(ANamedAnimation *a_pAnimation)
{
    Map::Iterator it = m_oMap.Find(a_pAnimation->m_oName);
    Map::Iterator oEnd = m_oMap.End();
    TBOOL bValid = it != oEnd;
    if (bValid && it->m_Second->m_iOwnedBySet == 0)
        m_oMap.Remove(it);
}

TBOOL ANamedAnimationSet::Create(const PProperties *a_pProperties, TSkeleton *a_pSkeleton)
{
    TPString8 strName;
    ANamedAnimation *pNull;
    a_pProperties->GetRequiredPropertyValue(strName, g_strName);
    m_strName = strName;

    if (!GetNullAnimation()) {
        ANamedAnimation oUnused(m_pAllocator);
        pNull = new ANamedAnimation(m_pAllocator);
        pNull->CreateNull();
        m_oMap.Insert(g_strNull, pNull);
    }

    TQList<PProperty>::Iterator it(a_pProperties->m_llProperties.Begin());
    PProperties *pValue;
    while ((pValue = a_pProperties->GetNextProperties(g_strPooledNamedAnimation, (void **)&it)) != TNULL)
        CreateAnimation(pValue, a_pSkeleton);

    return TTRUE;
}

TBOOL ANamedAnimationSet::CreateAnimation(const PProperties *a_pProperties, TSkeleton *a_pSkeleton)
{
    TPString8 strName;
    a_pProperties->GetRequiredPropertyValue(strName, g_strName);
    ANamedAnimation *pAnimation = new ANamedAnimation(m_pAllocator);
    pAnimation->m_iOwnedBySet = 1;
    TBOOL bResult = pAnimation->CreateFromProperties(a_pProperties, a_pSkeleton);
    if (bResult) {
        m_oMap.Insert(strName, pAnimation);
    } else {
        pAnimation->m_iOwnedBySet = bResult;
        delete pAnimation;
    }
    return bResult;
}

ANamedAnimation *ANamedAnimationSet::GetNullAnimation()
{
    return GetAnimation(g_strNull);
}

ANamedAnimation *ANamedAnimationSet::GetAnimation(const TPString8 &a_rName)
{
    Map::Iterator it = m_oMap.Find(a_rName);
    Map::Iterator oEnd = m_oMap.End();
    TBOOL bValid = it != oEnd;
    if (bValid)
        return it->m_Second;
    return TNULL;
}

ANamedAnimation *ANamedAnimationSet::FindByExportedName(const TCHAR *a_szName)
{
    Map::Iterator it = m_oMap.Begin();
    Map::Iterator oEnd = m_oMap.End();
    for (;;) {
        TBOOL bValid = it != oEnd;
        if (!bValid)
            break;
        ANamedAnimation *pAnimation = it->m_Second;
        const TString8 *pString = pAnimation->m_oExportedName.GetPtr() ? &pAnimation->m_oExportedName.GetPtr()->m_oString : &TPString8::ms_sEmpty;
        if (pString->CompareNoCase(a_szName, -1) == 0)
            return pAnimation;
        ++it;
    }
    return TNULL;
}

TINT ANamedAnimationSet::GetNumLoaded()
{
    TINT iCount = 0;
    Map::Iterator it = m_oMap.Begin();
    Map::Iterator oEnd = m_oMap.End();
    for (;;) {
        TBOOL bValid = it != oEnd;
        if (!bValid)
            break;
        if (it->m_Second->m_iOverlay == 0)
            iCount++;
        ++it;
    }
    return iCount;
}

ANamedAnimation *ANamedAnimationSet::GetLoaded(TINT a_iIndex)
{
    TINT iIndex = 0;
    Map::Iterator it = m_oMap.Begin();
    Map::Iterator oEnd = m_oMap.End();
    for (;;) {
        TBOOL bValid = it != oEnd;
        if (!bValid)
            break;
        ANamedAnimation *pAnimation = it->m_Second;
        if (pAnimation->m_iOverlay == 0) {
            if (iIndex == a_iIndex)
                return pAnimation;
            iIndex++;
        }
        ++it;
    }
    return TNULL;
}
