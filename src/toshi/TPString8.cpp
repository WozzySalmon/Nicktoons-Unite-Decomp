// Unit 0x7F29E2B4-0x7F29F0EC: Toshi's pooled strings (OpenBarnyard's
// TPString8.cpp): TPooledString8, TPString8Pool, the TPString8 functions and
// TPString8Initialiser, then the copies of the map templates the pool uses.

#define TPSTRING8_CREATE_RETURNS_THIS
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TPString8Pool.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

// The game's asserts are compiled out but still evaluate their expression
// (TPString8Pool::Remove calls End() and drops the result).
#define TASSERT(X) ((void)(X))

TFreeList TPooledString8::ms_oFreeList(sizeof(TPooledString8), 0, 64, "TPooledString8");
const TString8 TPString8::ms_sEmpty;
TPString8Initialiser *TPString8Initialiser::ms_pHeadInitialiser = TNULL;

TPooledString8::TPooledString8(const TCHAR *a_szString, TPString8Pool *a_pPool, T2Allocator *a_pAllocator)
    : m_oString(a_szString, a_pAllocator)
{
    m_pPool = a_pPool;
}

TPooledString8::~TPooledString8()
{
    if (m_pPool)
        m_pPool->Remove(this);
}

void TPooledString8::Delete()
{
    if (m_pPool)
        m_pPool->GetAllocator()->Delete(this);
    else
        delete this;
}

TINT TPString8::Compare(const TPString8 &a_rOther) const
{
    if (m_pPtr > a_rOther.m_pPtr)
        return 1;
    if (m_pPtr < a_rOther.m_pPtr)
        return -1;
    return 0;
}

TINT TPString8::CompareStrings(const TPString8 &a_rOther) const
{
    return GetString8().Compare(a_rOther.GetString8(), -1);
}

TString8 operator+(const TString8 &a_rString, const TPString8 &a_rPString)
{
    TString8 strResult(a_rString);
    strResult += a_rPString.GetString8();
    return strResult;
}

TPString8Pool::TPString8Pool(const TCHAR *a_szFile, TINT a_iUnk, TINT a_iUnk2, T2Allocator *a_pAllocator, void *a_pUnk)
    : m_pAllocator(a_pAllocator), m_pUnk4(a_pUnk), m_oMap(a_pAllocator)
{
    m_uiUnk20 = 0;
    m_uiUnk24 = 0;
    m_uiUnk28 = 0;
    m_uiUnk2C = 0;
    TPString8Initialiser::InitialiseStatic(this);
}

TPString8Pool::~TPString8Pool()
{
    TPString8Initialiser::DeinitialiseStatic(this);

    Map::Iterator it = m_oMap.Begin();
    Map::Iterator itEnd = m_oMap.End();
    for (; it != itEnd; ++it) {
        TPooledString8 *pString = it->m_Second;
        if (pString) {
            pString->m_pPool = TNULL;
            m_pAllocator->Delete(pString);
        }
    }
}

void TPString8Pool::Unk7F29E624(TINT a_iCount)
{
}

TPString8::TPString8(TPString8Pool *a_pPool, const TCHAR *a_szString)
{
    TPString8 oString;
    oString.Create(a_pPool, a_szString);
    m_pPtr = TNULL;
    *this = oString;
}

void TPString8Pool::Unk7F29E6BC(TPString8 *a_pString)
{
}

void TPString8Pool::Remove(TPooledString8 *a_pString)
{
    Map::Iterator it = m_oMap.FindLast(a_pString->m_oString.m_pBuffer);
    TASSERT(it != m_oMap.End());
    m_oMap.Remove(it);
}

TPString8 *TPString8::Create(TPString8Pool *a_pPool, const TCHAR *a_szString, TBOOL *a_pWasInPool)
{
    if (a_szString == TNULL || TStringManager::String8Length(a_szString) == 0) {
        m_pPtr = TNULL;
    }
    else {
        TPString8Pool::Map::Iterator it = a_pPool->m_oMap.FindLast(a_szString);
        TPString8Pool::Map::Node *pEnd = a_pPool->m_oMap.End().GetNode();
        if (pEnd != it.GetNode()) {
            if (a_pWasInPool)
                *a_pWasInPool = TTRUE;
            m_pPtr = it->m_Second;
            Increment();
        }
        else {
            T2Allocator *pAllocator = a_pPool->m_pAllocator;
            TPooledString8 *pString = pAllocator->New<TPooledString8>(a_szString, a_pPool, pAllocator);
            a_pPool->m_oMap.Insert(pString->GetString(), pString);
            m_pPtr = pString;
            Increment();
        }
    }
    return this;
}

TPString8 *TPString8::Create(TPString8Pool *a_pPool, TINT a_iNumber)
{
    TString8 strNumber;
    Create(a_pPool, strNumber.Format("%d", a_iNumber));
    return this;
}

TPString8 *TPString8::Create(TPString8Pool *a_pPool, const TString8 &a_rString, TBOOL *a_pWasInPool)
{
    Create(a_pPool, a_rString.m_pBuffer, a_pWasInPool);
    return this;
}

TPString8Initialiser::TPString8Initialiser(StringMap *a_pStrings, TUINT a_uiCount, TBOOL a_bCanReinitialise)
{
    m_pStrings = a_pStrings;
    m_iCount = a_uiCount;
    m_pNextInitialiser = ms_pHeadInitialiser;
    m_bCanReinitialise = a_bCanReinitialise;
    ms_pHeadInitialiser = this;
}

void TPString8Initialiser::InitialiseStatic(TPString8Pool *a_pPool)
{
    for (TPString8Initialiser *pInit = ms_pHeadInitialiser; pInit; pInit = pInit->m_pNextInitialiser)
        pInit->Initialise(a_pPool);
}

void TPString8Initialiser::DeinitialiseStatic(TPString8Pool *a_pPool)
{
    for (TPString8Initialiser *pInit = ms_pHeadInitialiser; pInit; pInit = pInit->m_pNextInitialiser)
        pInit->Deinitialise(a_pPool);
}

void TPString8Initialiser::Initialise(TPString8Pool *a_pPool)
{
    TINT i;

    if (m_bCanReinitialise) {
        for (i = 0; i < m_iCount; i++) {
            if (m_pStrings[i].m_pString8)
                m_pStrings[i].m_pString8->m_pPtr = TNULL;
        }
    }

    a_pPool->Unk7F29E624(m_iCount);

    for (i = 0; i < m_iCount; i++) {
        StringMap *pStrings = m_pStrings;
        TPString8 oString(a_pPool, pStrings[i].m_szCString);
        *pStrings[i].m_pString8 = oString;
    }
}

void TPString8Initialiser::Deinitialise(TPString8Pool *a_pPool)
{
    TINT i;
    for (i = 0; i < m_iCount; i++) {
        a_pPool->Unk7F29E6BC(m_pStrings[i].m_pString8);
        *m_pStrings[i].m_pString8 = TPString8((TPooledString8 *)TNULL);
    }
    if (m_bCanReinitialise) {
        for (i = 0; i < m_iCount; i++)
            m_pStrings[i].m_pString8->Decrement();
    }
}
