// Unit 0x7F076214-0x7F07642C: the sorted insert of APlayerEntity's target
// finder results (fn_7F076240), written with OpenToshi's T2SortedVector
// code on the plain T2DynamicVector, and the vector's template instances
// it offers (Size, the Iterator constructor and Insert).
#include <new>
#include "game/TUnk7F076240Elem.h"
#include "toshi/T2DynamicVector.h"

// The sort results of fn_7F076240's list (OpenToshi's T2SortedVector
// SortResults): below 0, a_pFirst goes before a_pSecond.
struct TUnk7F076214SortResults {
    TINT operator()(TUnk7F076240Elem *a_pFirst, TUnk7F076240Elem *a_pSecond) const;
};

TINT TUnk7F076214SortResults::operator()(TUnk7F076240Elem *a_pFirst, TUnk7F076240Elem *a_pSecond) const
{
    return Unk7F28FD20(a_pFirst->m_fUnk4 - a_pSecond->m_fUnk4);
}

typedef T2DynamicVector<TUnk7F076240Elem *> TUnk7F076240List;

// OpenToshi's T2SortedVector::FindInsertionPoint on the plain vector.
static inline TUnk7F076240List::Iterator FindInsertionPoint(TUnk7F076240List *a_pList, TUnk7F076240Elem *const &a_rcValue,
                                                            TBOOL &a_rbNotUnique)
{
    TINT iSearchStart = 0;
    TINT iSearchEnd = a_pList->Size() - 1;
    a_rbNotUnique = TFALSE;

    while (iSearchStart <= iSearchEnd) {
        TINT iMiddle = (iSearchStart + iSearchEnd) / 2;
        TINT iSortResult = TUnk7F076214SortResults()(a_rcValue, a_pList->At(iMiddle));

        if (iSortResult < 0) {
            iSearchEnd = iMiddle - 1;
        } else if (iSortResult > 0) {
            iSearchStart = iMiddle + 1;
        } else {
            for (iMiddle++; iMiddle <= iSearchEnd && TUnk7F076214SortResults()(a_rcValue, a_pList->At(iMiddle)) == 0; iMiddle++)
                ;

            a_rbNotUnique = TTRUE;
            return TUnk7F076240List::Iterator(a_pList, iMiddle);
        }
    }

    return TUnk7F076240List::Iterator(a_pList, iSearchStart);
}

// OpenToshi's T2SortedVector::Push on the plain vector.
static inline TUnk7F076240List::Iterator Push(TUnk7F076240List *a_pList, TUnk7F076240Elem *const &a_rValue)
{
    TBOOL bNotUnique = TFALSE;
    return a_pList->Insert(FindInsertionPoint(a_pList, a_rValue, bNotUnique), a_rValue);
}

// Adds the a_iCount elements to the sorted list.
void Unk7F076240(TUnk7F076240Elem *a_pElems, TINT a_iCount, TUnk7F076240List *a_pList)
{
    for (TUINT i = 0; i < a_iCount; i++)
        Push(a_pList, &a_pElems[i]);
}
