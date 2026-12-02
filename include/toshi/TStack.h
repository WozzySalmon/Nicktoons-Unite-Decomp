#ifndef TOSHI_TSTACK_H
#define TOSHI_TSTACK_H

#include "toshi/Defines.h"

// Toshi's fixed stack (OpenBarnyard's TStack): the top index, then C items.
// This game's version keeps item 0 unused at the bottom: Push increments the
// top before storing, and Pop stops at 0. The members are instantiated out of
// line in the unit that uses a given TStack.
template <class T, TINT C>
class TStack {
public:
    TStack() : m_iTop(0) {}

    void Push(const T &a_rItem);
    T &Pop();
    TBOOL IsEmpty() const;
    T &Top();
    // True when the stack holds C - 2 items (the pools check it before Push).
    TBOOL IsFull() const;

    TINT m_iTop;   // 0x0
    T m_aItems[C]; // 0x4
};

#endif
