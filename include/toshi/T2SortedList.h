#ifndef TOSHI_T2SORTEDLIST_H
#define TOSHI_T2SORTEDLIST_H

#include "toshi/Defines.h"
#include "toshi/T2DList.h"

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

// The same over a T2DList (OpenBarnyard's form; 8 bytes, no member): Push
// finds the insertion point inline (FindInsertionPoint folded in) and
// calls the list's out-of-line InsertBefore. The sound manager's command
// lists use it; its callers unlink an item themselves before pushing it
// again (an inline ReInsert gives other stack slots).
template <class T, class SortResults>
class T2SortedList<T, T2DList<T>, SortResults> : public T2DList<T> {
public:
    typedef typename T2DList<T>::Iterator Iterator;

    Iterator Push(T *a_pValue)
    {
        Iterator it;
        for (it = T2DList<T>::Begin(); it != T2DList<T>::End(); ++it) {
            if (SortResults()(*a_pValue, *(T *)it) < 0)
                break;
        }
        return T2DList<T>::InsertBefore(it, a_pValue);
    }
};

#endif
