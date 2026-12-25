// Unit 0x7F12AB84-0x7F12ADAC: ADoodleBobPool, the pool of 24 DoodleBob state
// objects (include/game/ADoodleBobPool.h).
#include <new>
#include "game/ADoodleBobPool.h"
#include "game/ADoodleLure.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"

template <> ADoodleBobPool *TSingleton<ADoodleBobPool>::ms_pSingleton = TNULL;

extern TPString8 g_strDoodleBob;

// The stack's Push and Pop are written out after the manager's functions.
template<> void TUnk7F12AD64List::Push(ADoodleLure *const &a_rItem);
template<> ADoodleLure *&TUnk7F12AD64List::Pop();

ADoodleBobPool::ADoodleBobPool()
    : m_oList(-1)
{
    CreateDoodles();
}

ADoodleBobPool::~ADoodleBobPool()
{
    DestroyDoodles();
}

void ADoodleBobPool::CreateDoodles()
{
    TUINT32 i = 0;
    do {
        ADoodleLure *pObj = new ADoodleLure(&g_strDoodleBob, TNULL, TVector4::VEC_ZERO);
        m_oList.Push(pObj);
        i++;
    } while (i <= 0x17);
}

void ADoodleBobPool::DestroyDoodles()
{
    TUINT32 i = 0;
    do {
        ADoodleLure *&rpObj = m_oList.Pop();
        if (rpObj != TNULL)
            delete rpObj;
        i++;
    } while (i <= 0x17);
}

ADoodleLure *ADoodleBobPool::TakeDoodle()
{
    return m_oList.Pop();
}

void ADoodleBobPool::ReturnDoodle(ADoodleLure *a_pObj)
{
    a_pObj->Stop();
    m_oList.Push(a_pObj);
}

template<> void TUnk7F12AD64List::Push(ADoodleLure *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 0x17)
        m_aItems[m_iTop] = a_rItem;
}

template<> ADoodleLure *&TUnk7F12AD64List::Pop()
{
    return m_aItems[m_iTop--];
}
