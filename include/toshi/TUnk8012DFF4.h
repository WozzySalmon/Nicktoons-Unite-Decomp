#ifndef TOSHI_TUNK8012DFF4_H
#define TOSHI_TUNK8012DFF4_H

#include "toshi/Defines.h"

// A fixed stack of at most C items that counts them: item 0 is the bottom
// (toshi/TStack.h keeps item 0 unused instead; IsEmpty and Pop compile the
// same for both). The GUI keeps widget paths in TUnk8012DFF4<TGUIWidget *, 32>:
// the screen's focus path and the widget's two ancestor stacks. The members
// are defined outside the class, so they are template instances (-frepo):
// Push, IsEmpty and Pop are emitted with TGUIScreen, Count, At and Top with
// TGUIWidget, and they are never inlined.
template <class T, TINT C>
class TUnk8012DFF4 {
public:
    TUnk8012DFF4() : m_iCount(0) {}

    void Push(const T &a_rItem);
    TBOOL IsEmpty() const;
    T &Pop();
    TINT Count() const;
    // Counted from the top: At(Count()) is the bottom item.
    T &At(TINT a_iIndex);
    T &Top();

    TINT m_iCount; // 0x0
    T m_aItems[C]; // 0x4
};

template <class T, TINT C>
void TUnk8012DFF4<T, C>::Push(const T &a_rItem)
{
    m_aItems[m_iCount] = a_rItem;
    ++m_iCount;
}

template <class T, TINT C>
TBOOL TUnk8012DFF4<T, C>::IsEmpty() const
{
    return m_iCount == 0;
}

template <class T, TINT C>
T &TUnk8012DFF4<T, C>::Pop()
{
    TINT iCount = m_iCount - 1;
    m_iCount = iCount;
    if (iCount < 0)
        m_iCount = 0;
    return m_aItems[m_iCount];
}

template <class T, TINT C>
TINT TUnk8012DFF4<T, C>::Count() const
{
    return m_iCount;
}

template <class T, TINT C>
T &TUnk8012DFF4<T, C>::At(TINT a_iIndex)
{
    TINT iIndex = m_iCount - a_iIndex;
    if (iIndex < 0)
        return m_aItems[0];
    return m_aItems[iIndex];
}

template <class T, TINT C>
T &TUnk8012DFF4<T, C>::Top()
{
    if (IsEmpty() == TTRUE)
        return m_aItems[0];
    return m_aItems[m_iCount - 1];
}

#endif
