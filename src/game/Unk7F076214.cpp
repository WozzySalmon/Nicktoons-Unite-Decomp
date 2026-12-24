// Unit 0x7F076214-0x7F07642C: the sorted list of APlayerEntity's target
// finder results (a T2SortedVector), and the vector's template instances it
// offers (Size, the Iterator constructor and InsertBefore).
#include <new>
#include "game/TUnk7F076240Elem.h"

TINT TUnk7F076214SortResults::operator()(TUnk7F076240Elem *a_pFirst, TUnk7F076240Elem *a_pSecond) const
{
    return Unk7F28FD20(a_pFirst->m_fUnk4 - a_pSecond->m_fUnk4);
}

void Unk7F076240(TUnk7F076240Elem *a_pElems, TINT a_iCount, TUnk7F076240List *a_pList)
{
    for (TUINT i = 0; i < a_iCount; i++)
        a_pList->Push(&a_pElems[i]);
}
