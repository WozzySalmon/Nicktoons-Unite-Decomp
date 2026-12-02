#ifndef TOSHI_T2SORTEDLIST_H
#define TOSHI_T2SORTEDLIST_H

#include "toshi/Defines.h"

// A list kept sorted (OpenToshi's T2SortedList): Container is the list
// (here a T2SList), SortResults compares two items (below 0: the first goes
// before the second). A new item goes before the first item it sorts
// before. OpenToshi derives privately; here the list's own functions are
// used directly too.
template <class T, class Container, class SortResults>
class T2SortedList : public Container {
public:
    typedef typename Container::Iterator Iterator;

    void Push(T *a_pValue)
    {
        Iterator it = Container::Begin();
        for (; it != Iterator(Container::End()); it++) {
            if (SortResults()(*a_pValue, *(T *)it) < 0)
                break;
        }
        Container::InsertBefore(it, a_pValue);
    }

    SortResults m_oSortResults;
};

#endif
