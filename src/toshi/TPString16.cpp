// Unit 0x7F29D968-0x7F29E2B4: Toshi's 16-bit pooled strings, the 16-bit
// version of TPString8.cpp (TPooledString16, TPString16Pool and two
// TPString16::Create), then the copies of the map templates the pool uses.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TPString16.h"

// Not emitted in the game, but GCC emits the string of an inline function
// even when it is never called: its L"%d" is the first string of this unit's
// .rodata, and no other unit has it, so it is defined here.
inline TPString16 TPString16::Create(TPString16Pool *a_pPool, TINT a_iNumber)
{
    TString16 strNumber;
    return Create(a_pPool, strNumber.Format(TS16_LITERAL("\000%\000d\000"), a_iNumber));
}

TFreeList TPooledString16::ms_oFreeList(sizeof(TPooledString16), 0, 64, "TPooledString16");
const TString16 TPString16::ms_sEmpty;

TPooledString16::TPooledString16(const TWCHAR *a_wszString, TPString16Pool *a_pPool, T2Allocator *a_pAllocator)
    : m_pAllocator(a_pAllocator), m_oString(a_wszString, a_pAllocator)
{
    m_pPool = a_pPool;
}

TPooledString16::~TPooledString16()
{
    if (m_pPool)
        m_pPool->Remove(this);
}

void TPooledString16::Delete()
{
    T2Allocator *pAllocator = m_pAllocator;
    pAllocator->Delete(this);
}

TPString16Pool::TPString16Pool(T2Allocator *a_pAllocator)
    : m_pAllocator(a_pAllocator), m_oMap(a_pAllocator)
{
}

TPString16Pool::~TPString16Pool()
{
    Map::Iterator it = m_oMap.Begin();
    Map::Iterator itEnd = m_oMap.End();
    for (; it != itEnd; ++it)
        ;
}

void TPString16Pool::Remove(TPooledString16 *a_pString)
{
    Map::Iterator it = m_oMap.FindLast(a_pString->m_oString.GetString());
    if (it == m_oMap.End()) {
        if (a_pString->m_oString.Length() != 0)
            Unk7F29DE40();
        return;
    }
    m_oMap.Remove(it);
}

TPString16 TPString16::Create(TPString16Pool *a_pPool, const TWCHAR *a_wszString)
{
    if (a_wszString == TNULL || TStringManager::String16Length(a_wszString) == 0)
        return TPString16();

    TPString16Pool::Map::Iterator it = a_pPool->m_oMap.FindLast(a_wszString);
    TPooledString16 *pString;
    TBOOL bFound = !(a_pPool->m_oMap.End() == it); if (bFound) {
        pString = it->m_Second;
    } else {
        T2Allocator *pAllocator = a_pPool->m_pAllocator;
        TPooledString16 *pNew = pAllocator->New<TPooledString16>(a_wszString, a_pPool, pAllocator);
        a_pPool->m_oMap.Insert(pNew->m_oString.GetString(), pNew);
        pString = pNew;
    }
    return TPString16(pString);
}

TPString16 TPString16::Create(TPString16Pool *a_pPool, const TString16 &a_rString)
{
    return Create(a_pPool, a_rString.GetString());
}

void TPString16Pool::Unk7F29DE40()
{
    TINT i = 0;
    Map::Iterator it = m_oMap.Begin();
    Map::Iterator itEnd = m_oMap.End();
    for (; it != itEnd; ++it) {
        TString16 strLine;
        strLine.Format(TS16_LITERAL("\000[\000%\0004\000d\000]\000 \0000\000x\000%\000p\000 \000%\000s\000\n\000"), i++, it->m_Second->m_oString.GetString(), it->m_Second->m_oString.GetString())
            .Unk7F29FDE4();
    }
}
