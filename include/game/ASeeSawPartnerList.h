#ifndef GAME_ASEESAWPARTNERLIST_H
#define GAME_ASEESAWPARTNERLIST_H

#include "toshi/Defines.h"

// The small container APlayerSchedule builds while choosing a see-saw
// partner: the index of the last item (starts at -1) followed by at most
// N items. It is a template: the original emits its three functions with
// the other template instances (after T2DynamicVector<AAILink *>::Begin,
// in the order they are first used), and Add takes its item by const
// reference. The member functions are defined in src/game/APlayerSchedule.cpp
// after their only user, so they are called rather than inlined.
template <class T, TINT N>
class ASeeSawPartnerList {
public:
    void Add(const T &a_rItem);
    TINT Count() const;
    T *Get(TINT a_iIndex);

    TINT m_iCount;  // 0x0: starts at -1
    T m_aItems[N];  // 0x4
};

#endif
