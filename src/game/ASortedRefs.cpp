// Unit 0x7F076214-0x7F07642C: the sorted list of APlayerEntity's target
// finder results (a T2SortedVector), and the vector's template instances it
// offers (Size, the Iterator constructor and InsertBefore).
#include <new>
#include "game/ASortedRef.h"
#include "toshi/TMath.h"

TINT ASortedRefSort::operator()(ASortedRef *a_pFirst, ASortedRef *a_pSecond) const
{
    return TMath::Compare(a_pFirst->m_fDistance - a_pSecond->m_fDistance);
}

void PushRefs(ASortedRef *a_pElems, TINT a_iCount, TUnk7F076240List *a_pList)
{
    for (TUINT i = 0; i < a_iCount; i++)
        a_pList->Push(&a_pElems[i]);
}
