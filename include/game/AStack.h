#ifndef GAME_ASTACK_H
#define GAME_ASTACK_H

#include "toshi/Defines.h"

// OpenToshi's AStack: a fixed stack whose top index is -1 when empty. Only
// the constructor is inline: the other members are defined outside the
// class, so the units call their out-of-line copies (AAISteer's).
template <class T, TINT C>
class AStack {
public:
    AStack() : m_iTop(-1) {}

    void Reset();
    TINT Size() const;
    T &operator[](TINT a_iIndex);
    TBOOL IsFull() const;
    void Push(T &a_rItem);

    TINT m_iTop;   // 0x0
    T m_aItems[C]; // 0x4
};

template <class T, TINT C>
void AStack<T, C>::Reset()
{
    m_iTop = -1;
}

template <class T, TINT C>
TINT AStack<T, C>::Size() const
{
    return m_iTop + 1;
}

template <class T, TINT C>
T &AStack<T, C>::operator[](TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <class T, TINT C>
TBOOL AStack<T, C>::IsFull() const
{
    return m_iTop >= C - 1;
}

template <class T, TINT C>
void AStack<T, C>::Push(T &a_rItem)
{
    m_iTop++;
    if (m_iTop >= C)
        return;
    m_aItems[m_iTop] = a_rItem;
}

#endif
