#ifndef GAME_ASTACK_H
#define GAME_ASTACK_H

#include "toshi/Defines.h"

// OpenToshi's AStack: a fixed stack whose top index is -1 when empty. It has
// no constructor: its owner calls Reset (AAISteer's constructor).
template <class T, TINT C>
class AStack {
public:
    void Reset() { m_iTop = -1; }
    TINT Size() const { return m_iTop + 1; }
    T &operator[](TINT a_iIndex) { return m_aItems[a_iIndex]; }
    TBOOL IsFull() const { return m_iTop >= C - 1; }
    void Push(T &a_rItem)
    {
        m_iTop++;
        if (m_iTop >= C)
            return;
        m_aItems[m_iTop] = a_rItem;
    }

    TINT m_iTop;   // 0x0
    T m_aItems[C]; // 0x4
};

#endif
