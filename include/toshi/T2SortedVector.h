#ifndef TOSHI_T2SORTEDVECTOR_H
#define TOSHI_T2SORTEDVECTOR_H

#include "toshi/Defines.h"
#include "toshi/T2Allocator.h"

// A vector kept sorted (OpenToshi's T2SortedVector): Container is the
// vector (T2Vector), SortResults compares two items. Its result: below 0,
// the first goes before the second; above 0, after it; 0, they are equal
// (a new item goes after the equal ones). OpenToshi derives privately; here
// the vector's own functions are used directly too.
template <class T, class Container, class SortResults>
class T2SortedVector : public Container {
public:
    typedef typename Container::Iterator Iterator;

    T2SortedVector() {}
    // For the dynamic containers (ANamedAnimation's breakpoint list).
    T2SortedVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : Container(a_pAllocator, a_iInitialSize, a_iGrowSize)
    {
    }

    // The place a_rcValue goes, by binary search; a_rbNotUnique tells if
    // an equal item is there.
    Iterator FindInsertionPoint(const T &a_rcValue, TBOOL &a_rbNotUnique)
    {
        TINT iSearchStart = 0;
        TINT iSearchEnd = Container::Size() - 1;
        a_rbNotUnique = TFALSE;

        while (iSearchStart <= iSearchEnd) {
            TINT iMiddle = (iSearchStart + iSearchEnd) / 2;
            TINT iSortResult = SortResults()(a_rcValue, Container::Data()[iMiddle]);

            if (iSortResult < 0) {
                iSearchEnd = iMiddle - 1;
            } else if (iSortResult > 0) {
                iSearchStart = iMiddle + 1;
            } else {
                // Skips the equal items, so the new one goes after them.
                for (iMiddle++; iMiddle <= iSearchEnd && SortResults()(a_rcValue, Container::Data()[iMiddle]) == 0; iMiddle++)
                    ;

                a_rbNotUnique = TTRUE;
                return Iterator(this, iMiddle);
            }
        }

        return Iterator(this, iSearchStart);
    }

    Iterator Push(const T &a_rValue)
    {
        TBOOL bNotUnique = TFALSE;
        return Container::InsertBefore(FindInsertionPoint(a_rValue, bNotUnique), a_rValue);
    }
};

#endif
