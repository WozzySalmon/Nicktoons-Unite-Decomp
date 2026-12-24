#ifndef GAME_TUNK7F076240ELEM_H
#define GAME_TUNK7F076240ELEM_H

#include "toshi/T2DynamicVector.h"
#include "toshi/T2SortedVector.h"

// An 8-byte element of the array sorted by Unk7F076240: the pointer whose
// object is stored in the sorted array, and the value sorted on (a hash
// search's result, AEntityHashResult, has the same layout).
struct TUnk7F076240Elem {
    void *m_pUnk0;  // 0x0
    TFLOAT m_fUnk4; // 0x4
};

// The list's order: below 0, a_pFirst goes before a_pSecond.
struct TUnk7F076214SortResults {
    TINT operator()(TUnk7F076240Elem *a_pFirst, TUnk7F076240Elem *a_pSecond) const;
};

typedef T2SortedVector<TUnk7F076240Elem *, T2DynamicVector<TUnk7F076240Elem *>, TUnk7F076214SortResults> TUnk7F076240List;

// Adds the a_iCount elements to the sorted list.
void Unk7F076240(TUnk7F076240Elem *a_pElems, TINT a_iCount, TUnk7F076240List *a_pList);

#endif
