// Unit 0x7F12AB84-0x7F12ADAC: TUnk7F12AB84, the pool of 24 DoodleBob state
// objects (include/game/TUnk7F12AB84.h).
#include <new>
#include "game/TUnk7F12AB84.h"
#include "game/TUnk7F129738.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"

extern TPString8 lbl_80196C24 __asm__("lbl_80196C24");

// The stack's Push and Pop are written out after the manager's functions.
template<> void TUnk7F12AD64List::Push(TUnk7F129738 *const &a_rItem);
template<> TUnk7F129738 *&TUnk7F12AD64List::Pop();

TUnk7F12AB84::TUnk7F12AB84()
    : m_oList(-1)
{
    CreateDoodles();
}

TUnk7F12AB84::~TUnk7F12AB84()
{
    DestroyDoodles();
}

void TUnk7F12AB84::CreateDoodles()
{
    TUINT32 i = 0;
    do {
        TUnk7F129738 *pObj = new TUnk7F129738(&lbl_80196C24, TNULL, TVector4::VEC_ZERO);
        m_oList.Push(pObj);
        i++;
    } while (i <= 0x17);
}

void TUnk7F12AB84::DestroyDoodles()
{
    TUINT32 i = 0;
    do {
        TUnk7F129738 *&rpObj = m_oList.Pop();
        if (rpObj != TNULL)
            delete rpObj;
        i++;
    } while (i <= 0x17);
}

TUnk7F129738 *TUnk7F12AB84::TakeDoodle()
{
    return m_oList.Pop();
}

void TUnk7F12AB84::ReturnDoodle(TUnk7F129738 *a_pObj)
{
    a_pObj->Unk7F129E50();
    m_oList.Push(a_pObj);
}

template<> void TUnk7F12AD64List::Push(TUnk7F129738 *const &a_rItem)
{
    m_iTop++;
    if (m_iTop <= 0x17)
        m_aItems[m_iTop] = a_rItem;
}

template<> TUnk7F129738 *&TUnk7F12AD64List::Pop()
{
    return m_aItems[m_iTop--];
}
