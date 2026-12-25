#ifndef GAME_ASORTEDREF_H
#define GAME_ASORTEDREF_H

#include "toshi/T2DynamicVector.h"
#include "toshi/T2SortedVector.h"

// An 8-byte element of the array sorted by PushRefs: the pointer whose
// object is stored in the sorted array, and the value sorted on (a hash
// search's result, AEntityHashResult, has the same layout).
struct ASortedRef {
    void *m_pObject;  // 0x0
    TFLOAT m_fDistance; // 0x4
};

// The list's order: below 0, a_pFirst goes before a_pSecond.
struct TUnk7F076214SortResults {
    TINT operator()(ASortedRef *a_pFirst, ASortedRef *a_pSecond) const;
};

typedef T2SortedVector<ASortedRef *, T2DynamicVector<ASortedRef *>, TUnk7F076214SortResults> TUnk7F076240List;

// Adds the a_iCount elements to the sorted list.
void PushRefs(ASortedRef *a_pElems, TINT a_iCount, TUnk7F076240List *a_pList);

#endif
